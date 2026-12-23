#pragma once
namespace cut {
inline oldChannel::Chart chart{};
inline bool bare=false;
inline float zero=0;
// One-sided tangents at the two junctions. The inlet arrives at W from a
// different bearing. Sampling it for an outlet normal folds the two banks.
inline V axis(float s){
    auto point=[](float q){return routes[10].point(zero+q);};
    if(s<0)return point(0)+unit(point(3)-point(0))*s;
    if(s>1605.7f)return point(1605.7f)+unit(point(1605.7f)-point(1602.7f))*(s-1605.7f);
    return point(s);
}
inline V heading(float s){return unit(flat(axis(s+4)-axis(s-4)));}
inline V at(float s,float y,float z){return flat(axis(s))+rightOf(heading(s))*z+up(y);}
// Local tangent planes. X downstream on the left bank, upstream on the
// right. Z always inland. The adjoining towpath curves with s.
struct WorkBank {
    float s,floor;
    float turn=1,offset=0;
    V point(V p)const{
        V d=heading(s)*turn;
        return flat(axis(s))+d*p.x+up(floor+p.y)+rightOf(d)*(p.z+offset);
    }
};
constexpr WorkBank paperBank{210,4.62f},dyeBank{1036,3.74f};
constexpr WorkBank craftBank{360,3.694f,-1,25.4f};
inline bool noCourt=false;
inline float footfall=1;
inline const V firstPan(-4.8f,.01f,22.84f);
inline bool worksFront(float s,float sign,float halfWidth){
    return !mills::bare&&sign>0&&(fabsf(s-paperBank.s)<halfWidth||fabsf(s-dyeBank.s)<halfWidth);
}
inline void survey(){
    V D=unit(E-N),Z=rightOf(D),p=intake::pond;
    float start=0,err=1e9f;
    auto& path=routes[10].path;
    for(size_t i=1;i<path.size();i++){
        V a=path[i-1],b=path[i];
        float d=len(b-a),f=factor(p,a,b),gap=sq(p-mix(a,b,f));
        if(gap<err){zero=start+d*f;err=gap;}
        start+=d;
    }
    if(err>.005f||sq(axis(1605.7f)-world(-520,-789.0659f))>.18f)
        throw std::runtime_error("Review the Astra pond and school bend");
    if(bare)return;
    V court=craftBank.point({}),across=heading(craftBank.s)*craftBank.turn;
    chart.courtX=court.x;chart.courtZ=court.z;
    chart.courtDX=across.x;chart.courtDZ=across.z;
    chart.footfall=noCourt?0:footfall;
    chart.x=p.x;chart.z=p.z;chart.dx=D.x;chart.dz=D.z;
    float lo=-95;
    for(int i=0;i<chart.count;i++){
        float v=i*chart.step-chart.offset,hi=lo+(i?17.f:90.f);
        if(dot(axis(lo)-p,D)>v||dot(axis(hi)-p,D)<v)throw std::runtime_error("Old channel chainage");
        for(int k=0;k<16;k++){
            float m=.5f*(lo+hi);
            if(dot(axis(m)-p,D)<v)lo=m;else hi=m;
        }
        chart.marks[i]={dot(axis(lo)-p,Z),lo};
    }
}
// Two real abutments, a landing and a timber yard. Source positions stay
// on the stones as the listener moves; no loops attached to the camera.
struct SoundPoint {float s,z,amplitude;bool workshop=false;};
inline const SoundPoint points[]={
    {86,-13,.52f},{109.8f,6.8f,.96f},{121.4f,-6.6f,.92f},{156,10.8f,.63f},
    {238,-13,.31f},{323,13.5f,.35f},{391,-10,.77f},{409,-12,.54f},
    {489,13,.34f},{582,-13,.31f},{682,13,.37f},{729,-12.7f,.49f},
    {754,-10,.88f},{777,10,.94f},{846,-13,.36f},{937,13,.32f},
    {1028,-13,.32f},{1110,10,.54f},{1196,-13,.33f},{1291,13,.36f},
    {1387,-13,.36f},{1486,13,.34f},{1565,-12,.42f},
    {paperBank.s,11.8f,.44f,true},{dyeBank.s,11.8f,.49f,true}
};
struct Echo {V p;float level=0;};
inline Echo sound(V eye){
    auto q=chart.locate(eye);
    Echo out;
    if(q.reach<=0||fabsf(q.z)>63||eye.y>65)return out;
    // The mixer queries this at 100 Hz. Keep the route walks off its hot path.
    static const auto locations=[](){
        std::array<V,std::size(points)> p{};
        for(size_t i=0;i<p.size();i++)p[i]=at(points[i].s,axis(points[i].s).y+.13f,points[i].z);
        return p;
    }();
    float best=1e9f;
    for(size_t i=0;i<locations.size();i++){
        auto& v=points[i];
        if(v.workshop&&mills::bare)continue;
        float a=v.s-q.s,b=v.z-q.z;
        float d=a*a+b*b;
        if(d<best){
            best=d;
            out.p=locations[i];
            out.level=v.amplitude*smooth(51,18,sqrtf(d));
        }
    }
    return out;
}
}
