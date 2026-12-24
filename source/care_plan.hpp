#pragma once
// Coordinates measured east and north of the clock tower. Local +z leads
// through the front door. The school infirmary stays behind the gate.
namespace care {
enum Place {Home, Clinic, Watch, Outside};
struct Plot {float east,north,half,depth,edge;};
constexpr Plot sites[]={{-179,-445,10.65f,15.32f,1.99f},{-141,-458,10.15f,12.84f,2.27f},{-254,-808,10.4f,11.9f,4.96f}};
inline bool bare=false;
inline bool enabled(){return !bare&&!previousTown;}
inline bool beforeBower=false;
inline bool hasBower(){return enabled()&&!beforeBower;}
inline V axisX(int i){return i==Clinic?N:-N;}
inline V axisZ(int i){return i==Clinic?E:-E;}
inline V base[3];
inline V at(int i,V p){
    if(i==Outside)return on(world(p.x,p.z))+up(p.y);
    return base[i]+axisX(i)*p.x+axisZ(i)*p.z+up(p.y);
}
inline V local(int i,V p){
    V q=p-base[i];return {dot(q,axisX(i)),q.y,dot(q,axisZ(i))};
}
// A neighbourhood shelter in the south half of the forecourt. Keep the
// street entrance independent from the family rooms and their door schedule.
constexpr float bowerX=7.46f,bowerZ=-5.36f;
inline V bowerOrigin;
inline V gardenPoint(V p){
    return bowerOrigin+axisX(Home)*p.x+axisZ(Home)*p.z+up(p.y);
}
constexpr float lip=-1.86f,toe=-10.7f;
// Keep all eight shops on the circular square. Borrow a little space from
// six gaps so the third becomes a cart lane; the end plots stay anchored.
constexpr float fan[]={0,0,-.034f,-.068f,.116f,.087f,.058f,.029f,0};
constexpr float bearing=.88f+3.5f*.336f+(fan[3]+fan[4])*.5f;
// These points follow the bridge survey (renderer x,z), not the hill grid.
// The two bays empty onto a shared apron, then take turns in the narrow lane.
inline const V bellWay[]={
    {-24.2f,0,101.4f},{-24.071f,0,98.51f},{-24.79f,0,95.51f},
    {-27.453f,0,91.34f},{-29.72f,0,88.01f},{-30.03f,0,85.77f},
    flat(S::basin)+disk(bearing)*29.1f,
    // Ease left of the existing tree just beyond the shop thresholds.
    flat(S::basin)+disk(bearing-.028f)*24.56f,
    flat(S::basin)+disk(bearing-.047f)*20.86f,
    flat(S::basin)+disk(bearing-.034f)*17.8f,
    flat(S::basin)+disk(bearing)*15.61f,
    {-20.11f,0,69.06f},{-17.15f,0,67.97f}
};
inline V verge(int i,float across){
    auto last=int(std::size(bellWay))-1;
    V d=unit(bellWay[i<last?i+1:last]-bellWay[i?i-1:0]);
    return bellWay[i]+rightOf(d)*across;
}
inline V path(int i,float u,float across){
    return on(mix(verge(i,across),verge(i+1,across),u));
}
inline void survey(){
    for(int i=0;i<Outside;i++){
        auto s=sites[i];base[i]=world(s.east,s.north);
        // Set the floor from actual ground across the footprint. The wide
        // landings use the same profile as the wheels and stretcher probes.
        float top=-100;
        for(int k=0;k<=12;k++)for(int j=0;j<=9;j++){
            V p=at(i,{(k/6.f-1)*(s.half+.21f),0,lip+(s.depth-lip+.28f)*j/9});
            top=fmaxf(top,on(p).y);
        }
        base[i].y=top+.16f;
    }
    bowerOrigin=on(at(Home,{bowerX,0,bowerZ}));
    float high=bowerOrigin.y;
    for(int x=-7;x<=7;x++)for(int z=-4;z<=4;z++)
        high=fmaxf(high,on(gardenPoint({x*.46f,0,z*.45f})).y);
    bowerOrigin.y=high+.049f;
}
inline V approach(int i,float x,float z){
    if(z>=lip)return at(i,{x,0,z});
    V p=at(i,{x,0,z});
    if(z<toe)return on(p);
    float e=sites[i].edge;
    auto foot=[&](float u){return on(at(i,{u,0,toe}))+up(.027f);};
    return mix(mix(foot(-e),foot(e),.5f+.5f*x/e),at(i,{x,0,lip}),(z-toe)/(lip-toe));
}
// Replace only the colour of the forecourts, keeping the exact surveyed
// terrain and the existing routes across the hill and the fountain plaza.
inline bool paving(Mesh& m,V a,V b,V c,Paint old){
    if(!enabled())return false;
    for(int i=0;i<Outside;i++){
        if(sq(flat(a-base[i]))>136*136)continue;
        auto s=sites[i];
        float left=-s.half-2,right=s.half+2,start=i==Watch?-19.f:-19.08f;
        auto code=[&](V p){auto q=local(i,p);return (q.x<left?1:q.x>right?2:0)|(q.z<start?4:q.z>2?8:0);};
        if(code(a)&code(b)&code(c))continue;
        northgate::Poly land;land.add(a);land.add(b);land.add(c);
        auto cut=[&](V p,V n){land.cut(at(i,p),n).emit(m,old);return land.n<3;};
        if(cut(side(left),axisX(i))||cut(side(right),-axisX(i))||
           cut(along(start),axisZ(i))||cut(along(2),-axisZ(i)))return true;
        land.emit(m,Paint(i==Watch?0xa29489:0xbda996,Street));
        return true;
    }
    return false;
}
constexpr int shiftTag=-4961,staffTag=-4962;
enum Duty {Lessons,HomeNight,Class,HomeOpen,Relief,Regular,Inventory,Evening,Count};
inline bool visible(int k,float h){
    if(h<0)h=12.25f;
    switch(k){
        case Lessons:return h>=7&&h<17;
        case HomeNight:return h<7||h>=19;
        case Class:return h>=12&&h<13;
        case HomeOpen:return h>=7&&h<19;
        case Relief:return h>=13&&h<17;
        case Regular:return h>=7&&h<13;
        case Inventory:return h>=8&&h<11;
        case Evening:return h>=17||h<7;
        default:return false;
    }
}
inline Pose state(const Mesh::Hand& h,float hour,bool people){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!visible(int(h.initial),hour)||(h.door==staffTag&&!people);
    return p;
}
}
