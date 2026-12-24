#pragma once
namespace clockRain {
inline V sunAt(double d,double hour){
    astro::Epoch time{d,hour,1};
    time.cycle=true;
    return astro::orbit(time).sun.vector();
}
// Share weather responses, not a city tint. Each key encodes local measured
// access to the sky, incidence, the driving wind and the nearest drip edge.
// A two-course strip receives the same daily weather as the clock.
struct District {
    std::vector<Sample> table;
    float maxError=0;
};
inline District district(const Climate& history,bool audit){
    int referencePoints=0;
    double meanError=0;
    float maxError=0;
    namespace cm=cityMap;
    District data;
    data.table.resize(cm::count*stored);
    float solarShape[cm::sectors][bins]{};
    for(int sector=0;sector<cm::sectors;sector++){
        float angle=sector*pi*.25f;
        V facing=sector==8?up():astro::east()*sinf(angle)-astro::north()*cosf(angle);
        float year=0;
        for(int b=0;b<bins;b++)for(int t=0;t<rays;t++){
            V sun=sunAt((b+.5)*astro::year/bins,5.+2*t);
            float contribution=fmaxf(0,dot(facing,sun))*smooth(0,.09f,sun.y);
            solarShape[sector][b]+=contribution;
            year+=contribution;
        }
        for(auto& weight:solarShape[sector])weight=weight*bins/fmaxf(.01f,year);
    }
    for(int id=0;id<cm::classes;id++){
        int sector=id%cm::sectors,light=(id/cm::sectors)%cm::solar;
        int exposure=id/(cm::sectors*cm::solar);
        int lip=exposure/cm::slants;
        float access=(exposure%cm::slants)/3.f;
        float clear=light*(10.f/(cm::solar-1));
        bool horizontal=sector==8;
        bool sheltered=!horizontal&&!access&&!lip;
        int wind=(sector&1)?4+sector/2:sector/2;
        Patch above{},stone[cm::bands]{};
        above.area=1.65f;above.cap=1.35f;above.shelter=.38f+.62f*access;
        for(auto& p:stone){
            p.cap=1.36f;p.area=.64f;p.shelter=.118f+.882f*access;
        }
        int page=1;
        // During the audit keep pore water across every reference boundary
        // for a representative set of exposures, all the way to year 1000.
        bool checkLong=audit&&((id*43)%cm::classes<32);
        int total=days*(checkLong?200:1);
        for(int step=0;step<total;step++){
            int d=step%days;
            const Day& day=history[d];
            float sun=fminf(12.f,clear*solarShape[sector][day.bin])*day.transmission;
            float rain=sheltered?0:day.mm*(horizontal?1.f:day.impact[wind]);
            float overflow=balance(above,day,sun,rain*above.shelter,dates[d]);
            float contact=horizontal?0:overflow*(lip==0?.77f:lip==1?.44f:.25f);
            for(int m=0;m<cm::bands;m++){
                auto& p=stone[m];
                float wick=m==1?.87f*day.soil:0;
                float spill=m==2&&!sheltered?.28f*day.mm+.34f*overflow:0;
                float water=p.shelter*rain+wick+(contact+spill+.031f*lip*day.mm)/p.area;
                balance(p,day,sun,water,dates[d]);
                if(!dates[d].newYear)continue;
                int y=step/days*5+dates[d].newYear;
                if(step>=days){
                    if(y==100||y==1000||y==requested){
                        Sample reference=data.table[slot(y)*cm::count+m*cm::classes+id];
                        float err=std::max({fabsf(p.moss-reference.moss/255.f),
                            fabsf(p.marks-reference.mark/255.f),fabsf(p.wet/(step+1)-reference.damp/255.f)});
                        maxError=fmaxf(maxError,err);meanError+=err;referencePoints++;
                    }
                    continue;
                }
                data.maxError=fmaxf(data.maxError,deviation(p));
                p.time.remember(d+1,p.wet);
                if(d+1==ages[page]){
                    auto dst=data.table.data()+m*cm::classes+id;
                    dst[page*cm::count]={byte(p.time.log.cycle.colonies),byte(p.time.log.cycle.streaks),byte(p.wet/(d+1)),0};
                    if(d+1==days)p.time.project(dst,cm::count,p.wet,0);
                }
            }
            if(step<days&&d+1==ages[page])page++;
        }
    }
    if(audit){
        printf("LONG DIRECT reference points %d mean error %.8f max %.8f incl RGBA8 conversion\n",referencePoints,meanError/referencePoints,maxError);
        if(!referencePoints||!(maxError<.01f))throw std::runtime_error("Century reduction drift");
    }
    if(!(data.maxError<.00005f))throw std::runtime_error("City monthly versus daily mismatch");
    return data;
}
inline void auditExterior(const Mesh& mesh,const std::vector<cityMap::Face>& survey,const District& result){
    const auto size=city::properties.size();
    std::vector<int> activity(size),sky(size);
    std::array<int,64> paint{};
    std::array<int,cityMap::classes> keys{};
    int exterior=0;
    for(size_t i=0;i<survey.size();i++){
        auto code=survey[i].signedKey;
        if(!code)continue;
        int k=mesh.tris[i].mat.mode,lot=readHouse(k);
        if(k<0||k>=Card||std::abs(code)>cityMap::classes)
            throw std::runtime_error("Weather lookup bounds");
        if(lot>=0){
            activity.at(lot)++;
            if((std::abs(code)-1)/(cityMap::sectors*cityMap::solar)%cityMap::slants)sky[lot]++;
        }
        keys[std::abs(code)-1]++;paint[k]++;exterior++;
    }
    for(auto& moving:mesh.parts)if(survey.at(moving.index).signedKey)
        throw std::runtime_error("Moving part in long-term survey");
    int seen[3]{},totals[3]{},covered=0;
    for(size_t i=0;i<size;i++){
        int trade=city::properties[i].trade,group=trade>=0?0:trade==-1?1:2;
        totals[group]++;seen[group]+=activity[i]!=0;
        if(!sky[i]){
            V p=city::properties[i].p;
            if(covered<6)printf("SHELTER lot %zu at %.2f %.2f %.2f surfaces %d\n",i,p.x,p.y,p.z,activity[i]);
            ++covered;
        }
    }
    printf("EXTERIOR %d of %zu triangles, %d classes in use, shops %d/%d homes %d/%d town %d/%d\n",
           exterior,survey.size(),int(std::count_if(keys.begin(),keys.end(),[](int v){return v>0;})),
           seen[0],totals[0],seen[1],totals[1],seen[2],totals[2]);
    printf("MATERIAL stone %d civic %d dorm-coded %d wood %d wall %d roof %d street %d\n",paint[Stone],
        paint[CivicBlock]+paint[CivicCarving],paint[IgnisSilk],paint[Wood],paint[Wall],paint[Shingle],paint[Street]);
    printf("SHELTER %d addresses with no recorded slanted rain\n",covered);
    if(std::count(activity.begin(),activity.end(),0)>0)throw std::runtime_error("Unsampled address");
    if(!paint[Stone]||!paint[CivicBlock]||!paint[IgnisSilk]||!paint[Shingle]||!paint[Street]||
       !seen[0]||!seen[1]||!seen[2])throw std::runtime_error("Missing exterior class");
    for(int i=0;i<cityMap::count;i++){
        auto baseline=result.table[i];
        if(baseline.moss||baseline.mark||baseline.damp)throw std::runtime_error("Street cleaning baseline");
    }
}
inline void checkSelection(){
    if(yearOf(age)!=requested)throw std::runtime_error("Launch age");
    selectAge(0);
    int last=-1,steps=0;
    do{
        if(yearOf(age)<=last||steps>=stored)throw std::runtime_error("Invalid year order");
        if(!city::riverbed::history.empty()&&city::riverbed::elapsed()!=12*yearOf(age))
            throw std::runtime_error("City and bed date mismatch");
        last=yearOf(age);steps++;selectAge(nextAge());
    }while(age!=0);
    if(last!=1000||steps<stored-1)throw std::runtime_error("Missing climate presets");
    selectAge(slot(requested));
    printf("CITY CLIMATE PASS %d steps from 0 to 1000, restored %d\n",steps,yearOf(age));
}
inline void bake(const Mesh& mesh,bool study,bool audit,const StageLayout& pool){
    using Timer=std::chrono::steady_clock;
    auto begin=Timer::now();
    auto field=survey();
    auto history=season();
    auto tower=std::async(std::launch::async,[&](){return calculate(field,history);});
    auto cityTable=std::async(std::launch::async,[&](){return district(history,audit);});
    std::array<V,24> sky;
    for(int b=0;b<4;b++)for(int h=0;h<6;h++)
        sky[b*6+h]=sunAt((b+.125)*astro::year/4,5.75+h*2.5);
    std::vector<cityMap::Face> map(audit?mesh.tris.size():0);
    cityInspect(int(mesh.tris.size()),city::S::clock,sky.data(),audit?map.data():nullptr);
    auto measured=Timer::now();
    auto report=tower.get();
    auto result=cityTable.get();
    clockUpload(report.pages.data());cityUpload(result.table.data());
    selectAge(slot(requested));
    double ms=std::chrono::duration<double,std::milli>(Timer::now()-begin).count();
    size_t fields=pool.leaves?size_t(pool.fixedTris+pool.roomTris):mesh.tris.size();
    size_t bytes=sizeof(Sample)*(report.pages.size()+result.table.size())+fields*sizeof(cityMap::Face);
    printf("CITY BAKE years %d seed %u days %d bytes %zu survey %.2f ms total %.2f ms\n",yearOf(age),seed,days,bytes,
           std::chrono::duration<double,std::milli>(measured-begin).count(),ms);
    printf("REDUCTION 60 months -> 5 years city max absolute error %.9g tower %.9g\n",result.maxError,report.maxError);
    if(audit)auditExterior(mesh,map,result);
    if(study)verify(report,history,field);
}
}
