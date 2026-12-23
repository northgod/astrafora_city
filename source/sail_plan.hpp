#pragma once
// East outlet. Reuse the surveyed frame of the instrument works, 66 m
// downstream. X points back to their quay. Z grows inland. Y=0 at the loft.
namespace sail {
inline bool bare=false;
// The brass gable sign and both dyed seals come from one full-size pattern.
template<class Stamp> inline void emblem(Stamp draw){
    draw(0,V(-.051f,.73f,0),V(-.065f,-.16f,0),V(-.68f,-.16f,0),V());
    draw(1,V(.036f,.496f,0),V(.036f,-.151f,0),V(.612f,-.111f,0),V());
    draw(2,V(-.66f,-.247f,0),V(.69f,-.21f,0),V(.373f,-.479f,0),V(-.419f,-.479f,0));
}
constexpr float step=66, datum=3.22f, water=-3.365f, quay=8.58f;
constexpr float pier=-2.59f, lip=-.11f;
constexpr float start=-41, end=94, halfWidth=9.5f, post=5.06f, spacing=3.38f;
inline V point(V a){return relay::point(a+V(-step,datum-relay::floor,0));}
inline V local(V p){
    V d=p-point({});return {dot(d,relay::upstream),d.y,dot(d,relay::inland)};
}
inline bool reach(V p){return !bare&&p.x>=start&&p.x<=end&&fabsf(p.z)<halfWidth;}
inline float bed(float x,float z){
    // A compacted central track and slower pockets behind the outer piles.
    float bank=smooth(3.32f,9.1f,fabsf(z));
    float acc=bank*(.47f+.075f*sinf(.82f*x+.29f*z)+.067f*cosf(2.47f*z-.6f*x));
    return water-3.18f+acc+.043f*sinf(x*.36f+z*1.8f)+.031f*cosf(.26f*x-2.8f*z);
}
inline float immersion(V eye){
    auto b=local(eye);
    if(!reach(b)||b.y<bed(b.x,b.z)-.04f)return 0;
    float h;
    return island.surface(eye,h)>=256&&eye.y<h?h-eye.y:0;
}
inline float path(float x,float z){
    float pitch=lip*smooth(16.5f,quay,z);
    float seam=relay::floor-datum+relay::paving(z,2.f);
    return pitch+(seam-pitch)*smooth(34.5f,46.2f,x);
}
// Splash sources sit just above the wet edge.
inline V soundPoint(float x){return point({x,water+.09f,post});}
}
