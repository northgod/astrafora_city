#pragma once
// Turn into the service lane on the east side of the six wholesale houses.
// Use the same surveyed metres, slopes and camera convention as North Gate.
namespace ostler {
inline bool bare=false;
inline V waterAt{},brothAt{},cupAt{},spokeAt{},coalAt{},rackAt{};
inline bool enabled(){return !bare&&northgate::enabled();}
enum Shift {Breakfast,Woodshop,Forge,DayRest,Watering};
constexpr int shiftTag=-4935,staffTag=-4936,lanternTag=-4937;
constexpr float lane=42.2f,bend=10.f,entry=17.5f,exitWay=138.4f;
constexpr float stallZ(int i){return 78.f+8.4f*i;}
const V wheel{60,0,34},smith{62,0,54},kitchen{57.8f,0,108.2f};
inline bool awake(int kind,float h){
    if(northgate::shut)return false;
    if(h<0)h=8;
    switch(kind){
        case Breakfast:return h>=4.25f&&h<12.5f;
        case Woodshop:return h>=5.75f&&h<16.5f;
        case Forge:return h>=6.5f&&h<15.75f;
        case DayRest:return h>=4.5f&&h<17.25f;
        case Watering:return (h>=5.1f&&h<9.55f)||(h>=11.7f&&h<14.4f);
        default:return false;
    }
}
inline Pose state(const Mesh::Hand& h,float hour,bool people){
    Pose p{h.hub,{},side(),up(),along()};
    if(h.door==lanternTag){
        p.hidden=!awake(Breakfast,hour);
        p.lamp=int(h.initial);p.light=h.hub-up(p.hidden?35.f:0.f);
    }else p.hidden=!awake(int(h.initial),hour)||(h.door==staffTag&&!people);
    return p;
}
inline bool lot(V p){
    V q=northgate::local(p);
    return enabled()&&q.x>49&&q.x<84&&q.z>16&&q.z<132;
}
inline V yard(float x,float z,float y=0){return northgate::floor(x,z)+up(y);}
inline V table(V d){return yard(kitchen.x,kitchen.z)+northgate::X*d.x+northgate::Z*d.z+up(d.y);}
inline V course(float dist,float off=0){
    float a=lane-bend,arc=pi*bend*.5f,run=exitWay-entry-2*bend;
    float r=bend-off;
    if(dist<0)return {a+dist,0,entry+off};
    if(dist<arc){
        float t=dist/bend;
        return {a+sinf(t)*r,0,entry+bend-cosf(t)*r};
    }
    dist-=arc;
    if(dist<=run)return {lane-off,0,entry+bend+dist};
    dist-=run;
    if(dist<arc){
        float t=dist/bend;
        return {a+cosf(t)*r,0,exitWay-bend+sinf(t)*r};
    }
    return {a-(dist-arc),0,exitWay-off};
}
constexpr float endRun=pi*bend+(exitWay-entry-2*bend);
// Cut service surfaces out of the original hillslope. No flat yard hovering
// over the cobbles, and no second, nearly coplanar surface under the feet.
inline bool pave(Mesh& m,V a,V b,V c,Paint soil){
    using namespace northgate;
    if(!enabled())return false;
    V p=local(a),q=local(b),r=local(c);
    auto out=[](V v){return (v.x<17.5f?1:0)|(v.x>79?2:0)|(v.z<13?4:0)|(v.z>142.4f?8:0);};
    if(out(p)&out(q)&out(r))return false;
    V bed=up(.024f);
    m.triangle(a-bed,b-bed,c-bed,Paint(0x736252,Stone));
    Poly all;all.add(a);all.add(b);all.add(c);
    auto rest=[&](Poly v){if(v.n>=3)lay(m,v,soil,0);};
    auto paveStrip=[&](Poly band,float left,float right,bool apron,bool sand){
        rest(band.cut(point({left,0,0}),X));
        rest(band.cut(point({right,0,0}),-X));
        if(band.n<3)return;
        auto slabAt=[&](float x,unsigned tint){
            band.cut(point({x,0,0}),X).emit(m,Paint(tint,Street));
        };
        if(!apron)slabAt(37.75f,0xaa9379);
        slabAt(38.03f,0x736052);
        slabAt(46.4f,0xb69f84);
        slabAt(46.72f,0x836e5e);
        if(sand){
            slabAt(49,0xbfa686);
            band.emit(m,Paint(0xb7916a,PackedEarth));
        }else band.emit(m,Paint(0xb1987b,Street));
    };
    auto part=[&](float z){return all.cut(point({0,0,z}),Z);};
    rest(part(13.4f));
    paveStrip(part(22.f),17.5f,48,true,false);
    paveStrip(part(66.f),29.4f,74,false,false);
    paveStrip(part(73.f),30,53,false,false);
    paveStrip(part(99.5f),30,72,false,true);
    paveStrip(part(119.8f),30,69,false,false);
    paveStrip(part(134.35f),32,48,false,false);
    paveStrip(part(142.4f),17.5f,47,true,false);
    rest(all);
    return true;
}
}
