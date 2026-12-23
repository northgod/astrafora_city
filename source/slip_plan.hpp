#pragma once
// The entrance to the eastern basin. All heights refer to the loft floor.
// +X pulls the carriage up from the basin, +Z follows the quay away from it.
namespace slip {
inline bool bare=false;
const V offset(-53,0,34);
inline V point(V p){return sail::point(offset+p);}
inline V local(V p){return sail::local(p)-offset;}
constexpr float water=-3.376f,slope=.184f,rail=1.24f;
inline float run(float x){return slope*fminf(0,x);}
inline V track(float x,float z=0,float h=0){return {x,run(x)+h,z};}
inline float bed(float x,float z){
    float bank=smooth(-25,0,x),lee=smooth(4,10,fabsf(z));
    float y=water-3.46f+bank*(.34f+.29f*lee)+.056f*sinf(.7f*x+z*.83f)+.033f*cosf(2.3f*z-.18f*x);
    float w=smooth(-1.f,8.f,x);
    return y+w*(sail::bed(x+offset.x,z+offset.z)-y);
}
inline bool wetBox(V p){
    // Keep the run from the two sails to the boatyard submerged all the
    // way around the corner, overlapping the last four metres of the loft.
    bool feeder=p.x<=12.04f&&p.z>=-43.51f&&p.z< -24.48f;
    return !bare&&p.x>=-42&&p.z>=-43.51f&&p.z<17.99f&&(p.x<0||feeder);
}
inline float immersion(V eye){
    V p=local(eye);
    if(!wetBox(p)||p.y<bed(p.x,p.z)-.07f)return 0.f;
    float h;
    return island.surface(eye,h)>=256&&eye.y<h?h-eye.y:0.f;
}
inline V knocking(){return point({7.52f,1.17f,10.84f});}
inline bool work(double hour){return (hour>=8.1&&hour<11.93)||(hour>=13.4&&hour<17.32);}
}
