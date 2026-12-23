#pragma once
// At the end of the paper lane. Local zero is the finished oak floor.
namespace imprint {
inline bool bare=false;
inline bool enabled(){return !bare&&letters::enabled();}
const V X=northgate::Z,Z=-northgate::X;
constexpr float rise=.92f, lip=-2.44f, toe=-9.36f, half=1.62f;
constexpr float rearAisle=7.412f; // midway between the heel of the press and the paper tables
inline V base(){return northgate::floor(-51,142.34f)+up(rise);}
inline V at(V p){return base()+X*p.x+Z*p.z+up(p.y);}
inline V foot(float x){return on(at({x,0,toe}))+up(.025f);}
inline V approach(float x,float z){
    if(z<toe)return on(at({x,0,z}));
    if(z>=lip)return at({x,0,z});
    return mix(mix(foot(-half),foot(half),.5f*(1+x/half)),at({x,0,lip}),(z-toe)/(lip-toe));
}
constexpr int dayTag=-4942,peopleTag=-4943;
enum Shift { Boards, Open, Delivery, Bind, PartCount };
inline bool visible(int shift,float hour){
    if(hour<0)hour=9;
    bool day=hour>=7&&hour<18;
    switch(shift){
        case Boards:return !day;
        case Open:return day;
        case Delivery:return hour>=7&&hour<9;
        case Bind:return hour>=13&&hour<18;
        default:return false;
    }
}
inline Pose state(const Mesh::Hand& h,float hour,bool people){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!visible(int(h.initial),hour)||(h.door==peopleTag&&!people);
    return p;
}
}
