#pragma once
// At a bend a small shoal may be driven to the surface. A lie belongs to
// the river. Entering earshot never starts a timer or consumes an RNG.
namespace city::boil {
using feedingRun::Strike;
struct Lie {
    V p,down;
    unsigned key;
    int census; // western observation station, or -1 for the open canal
};
inline std::vector<Lie> lies;
constexpr float watch=788.f,contact=34.75f,lead=2.75f;
inline void survey(){
    lies.clear();
    if(cut::bare)return;
    auto add=[](V p,V dir,unsigned key,int census=-1){
        float y;
        if(island.surface(p,y)<256)return false;
        p.y=y;
        for(int j=0;j<12;j++){
            V edge=p+disk(j*tau/12)*3.25f;
            if(island.surface(edge,y)<256||fabsf(y-p.y)>.09f)return false;
        }
        for(auto& site:lies)if(sq(site.p-p)<34*34)return false;
        lies.push_back({p,unit(flat(dir)),key,census});
        return true;
    };
    if(!add(cut::at(watch,0,6.9f),cut::heading(watch),1))
        throw std::runtime_error("West bridge feeding margin is dry");
    add(intake::at(88,0,-9),intake::D,2,backwater::Bend);
    add(intake::at(226,0,-10),intake::D,3,backwater::Fan);
    add(intake::at(270,0,48),intake::D,4,backwater::Basin);
    if(!mills::bare)add(intake::at(327,0,-17),intake::L,5,backwater::Outfall);
    // One set of measured centres along the Astra, including the turn
    // into the school canal. Leave pier throats and busy slipways clear.
    auto& r=routes[10];
    for(int k=0;cut::zero+72+46*k<r.length-18;k++){
        float s=72.f+46*k;
        if(fabsf(s-115)<16||fabsf(s-765)<16||fabsf(s-393)<13||fabsf(s-watch)<46)continue;
        V p=r.point(cut::zero+s),d=unit(flat(r.point(cut::zero+s+2)-r.point(cut::zero+s-2)));
        float offset=k%2?6.7f:-6.7f;
        if(!add(p+rightOf(d)*offset,d,21+k))add(p-rightOf(d)*offset,d,21+k);
    }
    printf("BOIL %zu surveyed feeding margins on the Astra\n",lies.size());
}
inline bool hunting(const Lie& site,int page){
    if(site.census<0)return true;
    const auto& book=riverbed::fishery::logbook;
    if(book.empty())return false;
    const auto& n=book[page][site.census].present;
    return n[backwater::Roach]&&(n[backwater::Trout]||n[backwater::Perch]);
}
// Independent windows with jitter. Quiet windows are deliberate. At the
// bridge the first observed chase doubles as a repeatable camera cue.
inline Strike event(const Lie& site,int window,float time){
    uint32_t seed=scramble(site.key*0x91e10da5u+uint32_t(window)*0x6c8e9cf5u);
    bool first=site.key==1&&window==0;
    float at=first?contact:52.f*window+5.4f+39.f*rnd(seed);
    float power=first?1.f:.57f+.52f*rnd(seed);
    if(!first&&rnd(seed)<.175f)power=0;
    float turn=first?.76f:(rnd(seed)-.5f)*2.44f;
    V crossFlow=rightOf(site.down);
    V aim=site.down*cosf(turn)+crossFlow*sinf(turn);
    if(!first&&rnd(seed)>.5f)aim=-aim;
    V p=site.p;
    if(!first)p+=site.down*(2.8f*rnd(seed)-1.4f)+crossFlow*(1.35f*rnd(seed)-.675f);
    return {p,aim,site.down*(.113f+.137f*rnd(seed)),time-at,power,seed};
}
template<class Emit> inline void nearby(V eye,float time,float radius,Emit emit){
    if(time<0||lies.empty())return;
    int slot=int(floorf(time/52.f)),page=riverbed::page.load();
    for(auto& site:lies){
        // City sq() is only the plan distance. A high bridge, the bed
        // and the waterline must not all have the same audible radius.
        V delta=eye-site.p;
        if(dot(delta,delta)>(radius+2)*(radius+2))continue;
        Strike e=event(site,slot,time);
        delta=eye-e.p;
        if(e.power>0&&e.age>=-.61f&&e.age<4.35f&&dot(delta,delta)<radius*radius&&hunting(site,page))emit(e);
    }
}
inline void fill(V eye,float time,feedingRun::Frame& frame){
    frame.count=0;
    auto cue=visitors::now();
    if(cue.site>=0&&cue.age>=-.61f&&cue.age<5.85f){
        auto e=visitors::strike(cue);
        if(len(eye-e.p)<65.f)frame.events[frame.count++]=e;
    }
    nearby(eye,time,48.f,[&](Strike e){
        if(frame.count<feedingRun::visible)frame.events[frame.count++]=e;
    });
}
}
extern "C" void canalStrikes(V eye,float time,feedingRun::Frame* events){
    city::boil::fill(eye,time,*events);
}
