#pragma once
// Included after clock_weather, once the city mesh and the street renderer
// share one survey. All times below are elapsed months, independent of the
// minute-by-minute sky in a shot.
extern "C" void bindBed(const BedHeight*,int,V,float,V,float,float,float);
extern "C" void bindCork(float);
namespace city::riverbed {
struct Station {
    Lead lead{};
    float water=0;
    void measure(V p){
        if(!survey(p,lead)||island.surface(worldAt(p),water)<256)
            throw std::runtime_error("Keeper's lead missed the surveyed channel");
    }
    float depth(V fill)const{return water-lead.level(fill);}
};
struct Soundings {
    Station hook,shoulder,marks[3];
    double supply=0,capacity=0;
    static constexpr float call=.30f;
    void set(){
        hook.measure(local(angling::bob()));
        V deep(265,0,51.7f);
        shoulder.measure({265,0,46.f});
        marks[0].measure(deep);
        marks[1].measure({270,0,52.1f});
        marks[2].measure({274,0,52.5f});
        // Calibrate the five-year load to the original cross section.
        // Use the actual triangle, including its interpolation, for decisions.
        supply=profile(deep).relief;
        capacity=fminf(.86f*marks[0].lead.weights.y,marks[0].depth({})-shoulder.depth({}));
        if(capacity<=call||supply<=0)throw std::runtime_error("No headroom under scow");
    }
    float pool(V fill)const{
        return (marks[0].depth(fill)+marks[1].depth(fill)+marks[2].depth(fill))/3;
    }
    float loss(V fill)const{return marks[0].depth({})-marks[0].depth(fill);}
};
inline Soundings leads;
// Daily transport is affine within a month. Compose the retention of the
// old layer and the surviving fraction of new arrivals in calendar order.
struct Layer {
    double keep=1,add=0;
    void day(double lift,double load){
        keep*=1-lift;add=add*(1-lift)+load;
    }
    double next(double mass)const{return keep*mass+add;}
};
struct Weather {
    float runoff=0,scour=0,light=0,heat=0;
    double load=0;
    Layer sand,mud;
};
using Seasons=std::array<Weather,60>;
#include "fishery.hpp"
inline Seasons rainBook(double rainScale=1){
    Seasons table{};
    auto weather=clockRain::season();
    double normal=0,flow=0,q=0;
    int i=0,count=0;
    for(int d=0;d<clockRain::days;d++){
        const auto& a=weather[d];
        auto& w=table.at(i);
        float rain=float(rainScale*a.mm);
        w.runoff+=rain*(.30f+1.14f*a.soil)/80.f;
        w.scour+=fmaxf(0,rain-8.f)*a.soil*.01f;
        flow=.6*flow+.4*a.mm*(.5+.5*a.soil);
        normal+=.18+flow*(1+flow/4);
        q=.6*q+.4*rain*(.5+.5*a.soil);
        double load=.18+q*(1+q/4),fast=std::max(0.,q-5.);
        w.load+=load;
        w.sand.day(std::min(.03,.001*fast),load*.58*.95/(1+.05*q));
        w.mud.day(std::min(.14,.012*fast),load*.42*.64/(1+.17*q));
        w.light+=a.heat*a.transmission;
        w.heat+=a.heat;
        count++;
        if(clockRain::dates[d].monthEnd){w.light/=count;w.heat/=count;count=0;i++;}
    }
    if(i!=int(table.size())||count)throw std::runtime_error("River weather calendar");
    double unitLoad=leads.supply/normal;
    for(auto& w:table){
        w.load*=unitLoad;w.sand.add*=unitLoad;w.mud.add*=unitLoad;
    }
    return table;
}
inline Month advance(Month s,const Weather& w,int elapsed,bool managed){
    // Small catchment proxy, not a hydraulic or dissolved-oxygen solver.
    // Flood water scours the bend faster than the broad, sheltered basin.
    float supply=w.runoff;
    auto settle=[&](float old,float capacity,float gain,float wash){
        return std::clamp(old*(1.f-wash*w.scour)+supply*gain*(1-old/capacity),0.f,capacity);
    };
    s.fill.x=settle(s.fill.x,.31f,.0091f,.152f);
    s.fill.z=settle(s.fill.z,.21f,.0031f,.042f);
    double previous=s.sand+s.mud;
    s.sand=w.sand.next(s.sand);s.mud=w.mud.next(s.mud);
    if(s.sand+s.mud>leads.capacity){
        double keep=leads.capacity/(s.sand+s.mud);
        s.sand*=keep;s.mud*=keep;
    }
    s.arrived+=w.load;
    s.outflow+=w.load+previous-s.sand-s.mud;
    s.fill.y=float((s.sand+s.mud)/leads.marks[0].lead.weights.y);
    float fines=smooth(.19f,.84f,s.fill.y+float(s.mud));
    s.organic=sat(s.organic+.084f*(fines-s.organic)-.059f*w.scour*s.organic);
    // Rhizomes can extend only across established deposits. Growth takes
    // time, and prolonged shading from suspended fines can reverse it.
    float light=sat(w.light*2);
    float opportunity=smooth(.022f,.245f,s.fill.y)*(.041f+.094f*light);
    s.cover=sat(s.cover+opportunity*(1-s.cover)-
        s.cover*(.006f+.046f*w.scour+.17f*smooth(.58f,.94f,s.organic)));
    // Honour last month's sounding, then read the lead for next month.
    if(managed&&s.waiting){
        s.works++;s.last=elapsed;
        s.lifted+=s.sand+s.mud;
        s.sand=s.mud=0;
        s.fill.x*=.33f; // take the shoals on the approach, too
        s.fill.y=0;
        s.cover=0;s.organic*=.31f; // spare the old margin (fill.z)
    }
    s.waiting=managed&&leads.loss(s.fill)>=Soundings::call;
    return s;
}
inline int firstWork=0;
inline std::vector<int> variable;
inline float growth(const Colony& c,const Month& s){
    if(c.threshold<0)return 1.f-.22f*s.organic*smooth(192,230,c.p.x);
    float habitat=s.cover*(.78f+.22f*smooth(.04f,.44f,dot(s.fill,c.root.weights)));
    if(habitat<=c.threshold)return 0;
    return .15f+.85f*smooth(c.threshold,c.threshold+.28f,habitat);
}
inline int clumps(const Month& s){
    int n=0;
    for(auto& c:colonies)if(c.threshold>=0&&growth(c,s)>0)n++;
    return n;
}
inline void seek(int month,bool unmanaged){
    if(history.empty())return;
    if(month<0||month>limit)throw std::runtime_error("River month outside 0..12000");
    int next=month+(unmanaged?span:0);
    const Month& s=history.at(next);
    fishery::place(next);
    if(street){
        std::vector<BedHeight> patch;
        patch.reserve(variable.size());
        for(int j:variable){
            int id=street->bedFaces.at(j);
            if(street->tris.at(id).mat.mode!=RiverBed)throw std::runtime_error("Invalid sorted river face");
            patch.push_back(facets[j].heights(id,s.fill));
        }
        const auto& water=fishery::logbook[next];
        bindBed(patch.data(),int(patch.size()),s.fill,sat(.89f*s.organic+float(s.mud)),
                {water[0].water.cloud,water[1].water.cloud,water[2].water.cloud},
                water[backwater::Basin].water.cloud,water[backwater::Outfall].water.cloud,angling::pull);
    }
    for(auto& c:colonies){
        c.rise=c.root.level(s.fill)-c.p.y;
        c.scale=growth(c,s);
    }
    page=next;
}
inline void seek(int month){seek(month,idle());}
inline void init(){
    if(facets.empty())return;
    auto startTime=steady_clock::now();
    leads.set();
    Seasons seasons=rainBook();
    variable.clear();
    for(int i=0;i<int(facets.size());i++){
        auto& f=facets[i];
        if(dot(f.wa+f.wb+f.wc,V(1))>0)variable.push_back(i);
    }
    history.assign(2*span,Month{});
    firstWork=0;
    for(int m=1;m<=limit;m++){
        auto& w=seasons[(m-1)%60];
        history[m]=advance(history[m-1],w,m,true);
        history[m+span]=advance(history[m-1+span],w,m,false);
        if(!firstWork&&history[m].last==m)firstWork=m;
    }
    fishery::compile(seasons);
    seek(clockRain::requested*12,false);
    printf("RIVER JOURNAL %.2f ms, %zu adjustable faces (%zu B/seek), first pass month %d, %d passes/1000y\n",
           duration<double,std::milli>(steady_clock::now()-startTime).count(),variable.size(),
           variable.size()*sizeof(BedHeight),firstWork,history[limit].works);
}
inline int landmark(int month){
    if(month==0)return 12;
    if(month==firstWork-1)return firstWork;
    if(month==firstWork)return firstWork+12;
    if(month==firstWork+12)return 0;
    return firstWork-1;
}
inline std::wstring reading(){
    const Month& s=current();
    int m=elapsed();
    const wchar_t* action=idle()?L"手入れなし":m==0?L"起点・砂さらい直後":
        s.last==m?L"砂さらい直後":s.waiting?L"翌月に砂さらい":L"見回り";
    wchar_t label[192];
    swprintf_s(label,L"川底 %d年%dか月　深み %.2f m　浅瀬 %.2f m　堆積 %.1f cm　%s　通算 %d回　筋の草 %d株",
        m/12,m%12,leads.marks[0].depth(s.fill),leads.shoulder.depth(s.fill),
        100*leads.loss(s.fill),action,s.works,clumps(s));
    return label;
}
}
