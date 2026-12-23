#pragma once
// Local x runs upstream along the new wharf. z points inland, y=0 at the lip.
// The produce boat comes alongside 68 m downriver of the timber quay's datum.
namespace northfair {
inline bool enabled(){return ports::ready&&!ports::bare&&!ports::bareFair;}
inline const ports::Frame& frame(){return ports::banks[ports::Timber];}
constexpr float offset=-75, paving=1.59f, lane=14, bend=22;
inline V point(V p){return frame().point(p+side(offset));}
inline V local(V p){return frame().local(p)-side(offset);}
inline float apron(float x,float z){
    if(z<=9.f)return .05f*z;
    if(z<23.f){
        float t=sat((z-9.f)/14.f);
        float y=.45f+(paving-.45f)*t;
        // Meet the log quay without a step. Let the face rise at the back.
        return y+(.05f*z-y)*smooth(20.f,28.f,x)*(1.f-smooth(21.f,23.f,z));
    }
    if(z<=53.f)return paving;
    float ground=on(point({x,0,z})).y-frame().o.y;
    // The hillside can overtake an interpolated ramp on the inside of the turn.
    float road=ground+.008f+.038f*(1-smooth(50.f,54.f,x));
    return road+fmaxf(0,paving-road)*(1-smooth(53.f,62.f,z));
}
inline V floor(float x,float z){return {x,apron(x,z),z};}
inline V turn(float t,float dr=0){
    float r=bend-lane+dr;
    return floor(bend-r*cosf(t*pi*.5f),54.f+r*sinf(t*pi*.5f));
}
// Storefront hours and the partly unloaded / dispatched versions use the
// same clock as the sound groups. The snapshot export is a morning market.
enum Watch {Arrival,Sale,Dispatch,Empties,Count};
constexpr float start[]={4.75f,6.5f,7.5f,14.f};
constexpr float finish[]={9.5f,14.f,12.f,18.f};
constexpr int goods=-4860,staff=-4861;
inline bool visible(int which,float hour){
    if(hour<0)hour=8.4f;
    return hour>=start[which]&&hour<finish[which];
}
inline Pose state(const Mesh::Hand& h,float hour,bool people){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!visible(int(h.initial),hour)||(h.door==staff&&!people);
    return p;
}
inline constexpr int groups=3;
inline const V talks[]={{7.39f,3.07f,15.6f},{-4.8f,3.13f,34.1f},{12,3.09f,42.3f}};
inline float gain(int i,float hour){
    return smooth(start[i],start[i]+.4f,hour)*smooth(finish[i],finish[i]-.53f,hour);
}
}
