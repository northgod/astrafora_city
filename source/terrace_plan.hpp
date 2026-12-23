#pragma once
// In city::ignis. Both leaves fold outwards. Keep the hands and the
// waiting visitor clear of the whole sweep, even at a low frame rate.
namespace terrace {
constexpr float x=dining::doorX,z=dining::doorZ,width=dining::leaf;
constexpr float cap=hallY+1.051f+.0875f;
constexpr float bellAt=16.f,interval=1.21f,meowAt=11.6f,duration=32.f;
constexpr int strikes=11;
constexpr int spray=-65;
inline float time=-1;
inline V hingeAt(float s){return {x,hallY,z+s*width};}
inline bool clear(V p,float a){
    if(p.x<x-.46f||p.x>x+width+.46f||fabsf(p.z-z)>width+.46f)return true;
    float angle=pi*.5f*a;
    V d(sinf(angle),0,-cosf(angle)),r(p.x-x,0,fabsf(p.z-z)-width);
    float along=std::clamp(dot(r,d),0.f,width);
    return len(r-d*along)>(along>.89f?.392f:.33f);
}
inline bool canSwing(V p,float from,float to){
    int count=1+int(fabsf(to-from)*64);
    for(int i=1;i<=count;i++)if(!clear(p,from+(to-from)*i/count))return false;
    return true;
}
inline float openingAt(float t){return smooth(1.15f,2.7f,t)*(1-smooth(5.65f,7.36f,t));}
inline float hourAt(float t){return 23.f+(t-bellAt)/3600.f;}
inline bool visible(float t){return t>=7.5f&&t<bellAt;}
// A pair can meet on the centre line, then step aside to let the lights close.
inline const V al={41.89f,22.24f,1.52f},leticia={42.04f,22.39f,.31f};
inline V watcher(float t){return {43.f,cap,-1.76f-.94f*(1-smooth(8.f,11.45f,t))};}
}
