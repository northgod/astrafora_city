#pragma once
// Three separate thresholds on the slope behind the print shop.
// In each frame +z is indoors and y=0 is the finished floor.
namespace bookcourt {
inline bool bare=false;
inline bool enabled(){return !bare&&imprint::enabled();}
enum Address {InkMill, Foundry, Library, Yard};
struct Site {float x,z,rise,half,depth,opens,closes;};
constexpr Site sites[]={{-95.8f,128,.61f,6.9f,10.4f,8,17},
                        {-76.5f,128,.61f,6.9f,10.4f,7,17},
                        {-91,154.5f,.79f,9.6f,11.8f,8,20}};
inline V axisX(int i){return i==Library?northgate::Z:-northgate::X;}
inline V axisZ(int i){return i==Library?-northgate::X:-northgate::Z;}
inline V at(int i,V p){
    if(i==Yard)return northgate::camera(p);
    auto s=sites[i];
    return northgate::floor(s.x,s.z)+up(p.y+s.rise)+axisX(i)*p.x+axisZ(i)*p.z;
}
inline V local(int i,V p){
    V d=p-at(i,{});
    return {dot(d,axisX(i)),d.y,dot(d,axisZ(i))};
}
constexpr float lip=-1.5f,toe=-6.4f,edge=1.68f;
inline V approach(int i,float x,float z){
    if(z>=lip)return at(i,{x,0,z});
    if(z<toe)return on(at(i,{x,0,z}));
    auto foot=[&](float u){return on(at(i,{u,0,toe}))+up(.023f);};
    return mix(mix(foot(-edge),foot(edge),.5f*(1+x/edge)),at(i,{x,0,lip}),(z-toe)/(lip-toe));
}
constexpr int tag=-4951;
inline bool open(int i,float hour){
    if(hour<0)hour=12;
    return hour>=sites[i].opens&&hour<sites[i].closes;
}
inline bool visible(int k,float hour){return open(k/2,hour)==(k%2==0);}
inline Pose state(const Mesh::Hand& h,float hour){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!visible(int(h.initial),hour);
    return p;
}
}
