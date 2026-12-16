#pragma once
extern "C" void setCafeDoor(int lot,float aperture);
namespace lane::echo {
constexpr int seconds=12, frames=seconds*24;
constexpr const wchar_t* names[]={L"白猫喫茶の入口",L"天球儀工房の角",L"石橋の下"};
constexpr const wchar_t* ids[]={L"cafe",L"corner",L"arch"};
inline Camera view(int id,float t){
    if(id==0){
        const auto& shop=city::heroFront[city::MilkCafe];
        float door=-.328f*shop.width;
        // A stationary ear just off the door axis. No camera motion can
        // account for the three different levels of the same saucer.
        return {shop.pt(door+1.06f,1.58f,4.63f),shop.pt(door+.98f,1.86f,.1f),53};
    }
    if(id==1){
        const auto& shop=city::heroFront[city::Orrery];
        float turn=smooth(1.8f,5.f,t)*(1-smooth(6.45f,9.65f,t));
        V eye=shop.pt(7.48f,1.6f,4.95f-turn*10.3f);
        return {eye,shop.pt(2.23f+turn*1.6f,2.1f,.64f-turn*1.06f),62};
    }
    float x=(t-6)*1.71f;
    return {V(x,1.51f,-5.52f),V(x+10,1.61f,-5.47f),66};
}
inline rain::Take shot(int id,float t){
    auto take=footway::walk(t);
    take.camera=view(id,t);return take;
}
inline Listener pose(int id,float t,bool bypass){
    Listener q{};
    q.camera=view(id,t);q.hour=6.11;q.wind=.37f;
    q.shopAudition=q.headphones=q.citySound=true;
    q.study=id;q.bypass=bypass;q.waves=id==2?.74f:.38f;
    return q;
}
inline void film(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);
    daybook::prepare(shot(0,0));
    for(int id=0;id<3;id++){
        auto folder=dir/ids[id];std::filesystem::create_directory(folder);
        for(int k=0;k<frames;k+=quick?24:1){
            auto take=shot(id,k/24.f);
            rain::skyClock=take.observation;
            setCafeDoor(city::shopLots[city::MilkCafe],id==0?acoustic::visitOpening(k/24.f-4.24f):0);
            auto name=folder/(std::to_wstring(k)+L".png");
            shoot(take.camera,w,w*9/16,spp,take.dusk,take.time,name.wstring());
        }
    }
}
inline void record(const std::filesystem::path& dir){
    if(!std::filesystem::create_directory(dir))throw std::runtime_error("Choose a new echo folder");
    Sounds bank;
    for(int id=0;id<3;id++)for(bool bypass:{true,false}){
        Mixer m(bank);
        if(!m.prepareHeadphones())throw std::runtime_error("HRTF unavailable");
        auto name=std::wstring(ids[id])+(bypass?L"_direct.wav":L"_city.wav");
        std::ofstream out(dir/name,std::ios::binary);
        out.exceptions(std::ios::badbit|std::ios::failbit);
        auto u=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
        out<<"RIFF";u(36+seconds*rate*4);out<<"WAVEfmt ";u(16);u(1,2);u(2,2);
        u(rate);u(rate*4);u(4,2);u(16,2);out<<"data";u(seconds*rate*4);
        int peak=0;
        for(int i=0;i<seconds*100;i++){
            PCM samples;
            m.render(pose(id,i*.01f,bypass),samples);
            for(int j=0;j<block;j++){
                float t=(i*block+j)/float(rate);
                float fade=smooth(0,.16f,t)*(1-smooth(seconds-.64f,float(seconds),t));
                for(int c:{2*j,2*j+1}){
                    samples[c]=short(std::lround(samples[c]*fade));
                    peak=std::max(peak,abs(int(samples[c])));
                }
            }
            out.write(reinterpret_cast<const char*>(samples.data()),sizeof(samples));
        }
        out.close();
        if(peak<320||peak>=32700)throw std::runtime_error("Check echo recording level");
        printf("ECHO %d %s peak %.5f\n",id,bypass?"direct":"city",peak/32768.f);
    }
}
inline void check(){
    using namespace acoustic;
    auto require=[](bool ok,const char* what){if(!ok)throw std::runtime_error(what);};
    require(town.bodies.size()==city::properties.size()&&!town.tree.empty(),"Missing building map");
    auto& cafe=city::heroFront[city::MilkCafe];
    auto& corner=city::heroFront[city::Orrery];
    V table=innerTable(),ear=view(0,0).eye,bird=corner.pt(-1.6f,3.68f,1.63f);
    auto closed=route(ear,table,0),opened=route(ear,table,1);
    auto toRoom=route(table,ear,1),same=route(cafe.pt(0,1.6f,-2),table,0);
    float clear=route(view(1,0).eye,bird,0).gain,blind=route(view(1,6).eye,bird,0).gain;
    printf("ECHO MAP %zu lots, %zu nodes, cup %.4f / %.4f, corner %.4f / %.4f\n",
           town.bodies.size(),town.tree.size(),closed.gain,opened.gain,clear,blind);
    require(Space(table).indoors==1&&Space(ear).indoors==0&&same.gain==1,"Same room or street");
    require(opened.gain>8*closed.gain&&opened.cut>8*closed.cut,"Door transmission");
    require(fabsf(opened.gain-toRoom.gain)<1.e-5f&&
            dot(unit(opened.point-ear),unit(threshold()-ear))>.999f,"Portal bearing");
    require(clear>.95f&&blind>.18f&&blind<.4f,"Corner occlusion");
    require(route(ear,doorway(),0).gain==1&&route(ear,ear,0).gain==1,"Unobstructed bell");
    require(route(ear,cafe.pt(-1,22,-4),0).gain>.95f,"Over the roof");
    require(visitOpening(-1)==0&&visitOpening(1)==1&&visitOpening(4)==0,"Door duration");
    for(float z:{-5.52f,5.52f}){
        V a(-10,1.5f,z),b(10,1.5f,z);
        require(Space((a+b)*.5f).vault>.99f&&Space(a).vault==0&&pier(a,b)==0,"Arch traversal");
        require(Space({0,6.5f,z}).vault==0&&pier({0,6.5f,z},{0,1.5f,z})>1,"Deck isolation");
    }
    require(pier(V(0,1.4f,5.52f),V(0,1.4f,-5.52f))>0,"Central pier");
    // Reference traversal versus the spatial index, independent of the lot order.
    Dice rng{42132693u};
    for(int i=0;i<120;i++){
        V a(rng.range(-40,28),rng.range(3,19),rng.range(-90,12));
        V b(rng.range(-40,28),rng.range(3,19),rng.range(-90,12));
        float ref=0;
        for(auto& e:town.bodies)ref+=e.thickness(a,b-a,len(b-a));
        require(fabsf(fminf(10,town.query(a,b).solid)-fminf(10,ref))<.001f,"Building index mismatch");
    }
    auto tail=[](V eye){
        Returns fx;fx.set(eye,true,true);
        double e=0,last=0;
        for(int i=0;i<rate;i++){
            Stereo x{},wind{};if(!i)x={1,1};fx.apply(x,wind);
            double p=x.l*x.l+x.r*x.r;
            if(i>1200)e+=p;
            if(i>rate*9/10)last+=p;
        }
        return std::pair<double,double>(e,last);
    };
    auto stone=tail(view(2,6).eye),quay=tail(view(2,0).eye);
    printf("ECHO TAIL arch %.6f open %.6f final %.9f\n",stone.first,quay.first,stone.second);
    require(stone.first>.01&&quay.first==0&&stone.second<1.e-5,"Arch decay");
    Sounds bank;
    PCM x{},y{},z{};
    std::vector<double> times;
    for(int id=0;id<3;id++){
        Mixer live(bank),base(bank),again(bank);
        require(live.prepareHeadphones()&&base.prepareHeadphones()&&again.prepareHeadphones(),"HRTF required");
        int changed=0,peak=0,openedBlocks=0;
        for(int i=0;i<seconds*100;i++){
            Listener q=pose(id,i*.01f,false);
            auto begin=steady_clock::now();live.render(q,x);times.push_back(millis(begin));
            again.render(q,y);require(x==y,"Echo repeatability");
            q.bypass=true;base.render(q,z);
            changed+=x!=z;openedBlocks+=live.aperture>.02f;
            for(int k=0;k<Spatial::voices;k++){
                auto& a=live.voices[k];auto& b=base.voices[k];
                require(a.clip==b.clip&&a.cursor==b.cursor&&len(a.pos-b.pos)==0,"A/B source mismatch");
            }
            for(auto sample:x)peak=std::max(peak,abs(int(sample)));
        }
        printf("ECHO PAIR %d changed %d peak %.4f open %d\n",id,changed,peak/32768.f,openedBlocks);
        require(changed>90&&peak>300&&peak<32700&&((id==0)==(openedBlocks>0)),"Check effect");
    }
    Mixer night(bank),day(bank);
    Listener q=pose(0,0,false);
    for(int j=0;j<1200;j++){
        q.hour=23;night.render(q,x);
        require(night.visitor<0&&night.aperture==0,"Closed cafe");
        for(auto& v:night.voices)require(!v.clip,"After hours");
        q.hour=7;day.render(q,y);
        if(j==557)require(day.aperture>.9f&&x!=y,"No stereo aperture");
    }
    auto stats=[](const char* name,std::vector<double>& v){
        std::sort(v.begin(),v.end());
        printf("ECHOBENCH %s %zu blocks p50 %.4f p95 %.4f p99 %.4f max %.4f >=10ms %zu\n",
            name,v.size(),v[v.size()/2],v[v.size()*95/100],v[v.size()*99/100],v.back(),
            size_t(v.end()-std::lower_bound(v.begin(),v.end(),10.)));
    };
    stats("three",times);
    Mixer stress(bank);require(stress.prepareHeadphones(),"Stress setup");
    times.clear();
    for(int i=0;i<600;i++){
        q=pose(i/200,(i%200)*.06f,false);
        for(int j=0;j<Spatial::voices;j++)if(!stress.voices[j].clip)
            stress.play(bank.birds[j%6],cafe.pt(.51f*j-6,2.4f,1-1.4f*(j%4)),11,.012f);
        auto begin=steady_clock::now();stress.render(q,x);times.push_back(millis(begin));
    }
    stats("26",times);
    printf("ECHOCHECK PASS routes, portal, corners, arches, decay, stereo, HRTF, time and replay\n");
}
} // namespace lane::echo
