#pragma once
// One existing address on the school route. z points out over the pavement.
namespace bookshop {
inline bool bare=false;
inline bool enabled(){return !previousTown&&!bare;}
using bookseller::rise;
using bookseller::rear;
constexpr int tag=-4950;
enum Shift { Shut, Trading, Parcel, Sewing, Count };
inline bool visible(int part,float hour){
    if(hour<0)hour=12;
    bool day=bookseller::open(hour);
    switch(part){
        case Shut:return !day;
        case Trading:return day;
        case Parcel:return day&&hour<13;
        case Sewing:return day&&hour>=13;
        default:return false;
    }
}
inline V at(V p){return heroFront[Bindery].pt(p.x,p.y+rise,p.z);}
inline Pose state(const Mesh::Hand& h,float hour){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!visible(int(h.initial),hour);return p;
}
inline const V sewingDesk{2.68f,1.04f,-5.23f};
inline bool inside(V eye){
    const Front& m=heroFront[Bindery];
    V d=eye-m.origin;float z=dot(d,m.f);
    return d.y>0&&d.y<3.1f&&z<0&&z>-rear&&fabsf(dot(d,rightOf(m.f)))<m.width*.48f;
}
}
