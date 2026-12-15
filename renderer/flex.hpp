#pragma once
// Bend along material length, not vertical height. A hanging shoot and an
// upright stem have the same boundary conditions. The root angle is zero.
namespace flex {
inline float weight(float u){u=sat(u);return u*u*(1.5f-.5f*u);}
inline float phaseAt(float time){
    float cycle=time*(float(WindHz)/WindFrames);
    return tau*(cycle-floorf(cycle));
}
inline Pose rotated(V p,V displacement,V axis,float angle){
    float s=sinf(angle),c=cosf(angle);
    auto rotate=[&](V a){return a*c+cross(axis,a)*s+axis*(dot(a,axis)*(1-c));};
    return {p,displacement,rotate(side()),rotate(up()),rotate(along())};
}
// Advance by the original arc length. Each ring is shared by the segments
// on its sides. A common displacement across a ring keeps the joins closed.
inline Pose span(V p,V displacement,V rest,V bent){
    V slope=(bent-rest)/dot(rest,rest);
    return {p,displacement,side()+slope*rest.x,up()+slope*rest.y,along()+slope*rest.z};
}
inline Mechanism track(float seconds){
    float t=seconds*WindHz;
    t-=floorf(t/WindFrames)*WindFrames;
    int k=int(t)%WindFrames;
    return interpolate(mechanics[k],mechanics[(k+1)%WindFrames],t-floorf(t));
}
} // namespace flex
