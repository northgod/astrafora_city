#pragma once
// On the sea quay, +x points to the salt shed, +z up the cart road.
// Heights use the existing landing floor (1.7368 m above the bridge datum).
namespace haven {
inline bool bare=false;
inline bool enabled(){return ports::ready&&!ports::bare&&!bare;}
const V inn{22,1.96f,62},store{-3,1.64f,60},stage{-52,1.05f,17};
constexpr float square=1.48f,loft=4.28f,front=54,back=79;
const V fire{3.67f,.335f,11.83f},service{-2.45f,1.18f,8.53f};
inline const ports::Frame &bank(){return ports::banks[ports::Sea];}
inline V point(V p){return bank().point(p);}
inline V guest(V p){return point(inn+p);}
inline V cabin(V p){return bank().local(p)-inn;}
inline bool inside(V p){return fabsf(p.x)<7.64f&&p.z>.15f&&p.z<12.46f&&p.y>0&&p.y<4.08f;}
inline float approach(float x,float z){
    float toe=ports::ramp(ports::Sea,std::clamp(x,-15.f,15.f),40);
    float slope=sat((z-40)/(front-40));
    float shoulder=smooth(11,15,fabsf(x))*sat((z-40)/6);
    return toe+(square-toe)*(slope+shoulder*(1-slope));
}
inline float exitGrade(float x,float z){
    // The old high road passes the salt warehouse at an angle.
    if(x<=36)return square;
    float ground=on(point({x,0,z})).y-bank().o.y;
    return square+(ground+.036f-square)*smooth(36,49,x);
}
constexpr int lampRig=-4828;
enum Service {Tap,Guest,Stores};
inline bool open(int use,float h){
    if(h<0)return true;
    if(use==Tap)return h>=5.5f&&h<23.5f;
    if(use==Stores)return h>=5&&h<19;
    return h>=17.5f&&h<22.5f;
}
inline Pose switchLamp(const Mesh::Hand& h,float hour){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!open(int(h.period),hour);
    p.lamp=int(h.initial);
    p.light=h.hub-up(p.hidden?35.f:0.f);
    return p;
}
}
