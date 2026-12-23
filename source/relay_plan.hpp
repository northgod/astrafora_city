#pragma once
// Right bank of the 18 m reach below the last bridge. The survey fixes
// the channel centre. +X is upstream, +Z inland, Y=0 the loading floor.
namespace relay {
inline bool bare=false;
constexpr float east=1183.81f,north=-354.77f,floor=3.32f;
const V origin=world(east,north,floor);
const V upstream=unit(N*.906111f-E*.423041f),inland=rightOf(upstream);
inline V point(V p){return origin+upstream*p.x+up(p.y)+inland*p.z;}
constexpr float waterY=-3.45f,edge=8.78f,front=19.f,back=43.f;
constexpr float gate=10.5f,halfAxle=.59f;
inline V keel(){return {-9.2f,waterY,6.43f};}
// Curve inland at the bridge, passing behind its parapet to meet the road.
inline float road(float x){return 13.9f+4.63f*smooth(63,92,x);}
inline V groundAt(float x,float z){
    V p(x,0,z);
    p.y=on(point(p)).y-floor;
    return p;
}
inline float track(float lane,float z){
    // The jib swings a load to the left of the inbound door.
    return gate*lane+(lane<0?-1.29f:.64f)*smooth(21,10.5f,z);
}
inline float paving(float z,float offset){
    float fall=.0105f*fminf(0,z-front);
    float groove=smooth(.22f,.017f,fabsf(fabsf(offset)-halfAxle));
    return fall-.024f*groove*smooth(10.5f,14.f,z)*smooth(33.f,24.f,z);
}
// Both sides of the ramp meet the same paving plane. Ground level alone
// is up to 26 cm below the top of the built-up apron.
inline V approach(float x,float u){
    const float z=road(x)+u;
    if(x<27.8f){
        V a(19.8f,paving(z,2),z),b=groundAt(27.8f,z)+up(.063f);
        return mix(a,b,(x-19.8f)/8);
    }
    return groundAt(x,z)+up(.063f*smooth(98.8f,96.8f,x));
}
}
