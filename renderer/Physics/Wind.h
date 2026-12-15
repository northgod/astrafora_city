#pragma once
constexpr int WindX=11,WindY=8,WindHz=24,WindFrames=6*WindHz,WindKinds=4;
constexpr int WindCount=WindKinds*WindFrames*WindX*WindY;
struct WindSample {float x,y,z;};
struct Mechanism {float board,light,heave,sway,roll,pitch,yaw;};
inline Mechanism interpolate(Mechanism a,Mechanism b,float t){
    auto mix=[t](float x,float y){return x+(y-x)*t;};
    return {mix(a.board,b.board),mix(a.light,b.light),mix(a.heave,b.heave),mix(a.sway,b.sway),
            mix(a.roll,b.roll),mix(a.pitch,b.pitch),mix(a.yaw,b.yaw)};
}
void simulateWind(WindSample *out,Mechanism *hardwareTrack);
