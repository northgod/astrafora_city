#pragma once
// u in [0,212] runs east, downstream of the original apple hall.
// z is the depth of the wharf, measured inland. Heights are port-relative.
namespace northgate {inline bool enabled();}
namespace wholesale {
#include "wholesale_day.hpp"
inline bool dense=false;
constexpr int signal=-4930,porter=-4931;
constexpr float top=3.08f;
inline bool enabled(){return northfair::enabled()&&!ports::bareTrade;}
inline V point(V p){return northfair::frame().point({-103-p.x,p.y,p.z});}
inline V local(V p){V q=northfair::frame().local(p);return {-103-q.x,q.y,q.z};}
inline float berth(int i){return (i+.5f)*26.5f;}
inline unsigned mask(float hour){
    int i=std::clamp(int((hour<0?7.2f:hour)*12.f+.0001f),0,287);
    return shifts[dense?1:0][i];
}
inline bool shown(int part,float hour){return (mask(hour)&(1u<<part))!=0;}
inline Pose state(const Mesh::Hand& h,float hour){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!shown(int(h.initial),hour);
    return p;
}
inline float surface(float u,float z){
    if(z<=23)return northfair::apron(-28,z);
    float y=1.59f+(top-1.59f)*sat((z-44)/31.f);
    if(u<9&&z<74){
        float q=northfair::apron(-28,z);
        y+=(q-y)*(1-smooth(0,9,u))*(1-smooth(67,74,z));
    }
    if(z>117){
        float g=on(point({u,0,z})).y-northfair::frame().o.y;
        float h=g+.036f;
        // Meet the widened walk before its near edge, even at the lower
        // (western) end. Keep the historic grading in comparison views.
        y=fmaxf(h,top+(h-top)*smooth(117,northgate::enabled()?136.f:149.f,z));
    }
    return y;
}
inline V foot(float u,float z){return {u,surface(u,z),z};}
inline bool lot(V pos){
    if(!enabled())return false;
    V q=local(pos);
    return q.x>-3&&q.x<216&&q.z>-4&&q.z<151;
}
constexpr float pad[]={15,72,31,80,23,39,88,124,158,201,137,166,149,174};
constexpr float span=212;
}
