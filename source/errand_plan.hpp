#pragma once
// A regular breakfast round and a single errand on the autumn shooting day.
// Half-open windows use city minutes. Between stops the carrier is in transit.
// The lid is turned over for serving, with a dry compartment for the cork.
namespace errand {
inline bool bare=false;
inline bool enabled(){return !bare&&ostler::enabled()&&!mills::bare;}
constexpr int propertyTag=-4938;
enum Place { Shop, Kitchen, Cart, Mill, Wharf };
inline V point(Place s,V p){
    switch(s){
        case Shop:return ostler::yard(ostler::wheel.x,ostler::wheel.z)+northgate::X*p.z-northgate::Z*p.x+up(p.y);
        case Kitchen:return ostler::table(p);
        case Cart:return ostler::yard(50.68f,34.512f)+northgate::X*p.x+northgate::Z*p.z+up(p.y);
        case Mill:return mills::at(p.x,p.y,p.z);
        default:return intake::at(p.x,p.y,p.z);
    }
}
enum Piece {
    Ready, Loaded, AtMill, Breakfast, Back, Returned,
    Blank, Packed, OnWagon, AtSacks, Unwrapped, Marked, Answer, Kept,
    Built, Lesson, Count
};
struct Span { int begin,end; bool special; };
constexpr Span slots[]={
    {340,368,false},{372,377,false},{423,431,false},{441,476,false},{555,565,false},{569,742,false},
    {345,362,true},{364,368,true},{372,377,true},{423,431,true},{441,456,true},{456,476,true},
    {555,565,true},{565,992,true},{811,992,true},{1046,1128,true}
};
static_assert(std::size(slots)==Count);
inline bool visible(int k,float hour,bool today){
    if(northgate::shut||hour<0||k<0||k>=Count)return false;
    auto window=slots[k];
    int minute=int(floorf(hour*60+.0001f));
    return (!window.special||today)&&minute>=window.begin&&minute<window.end;
}
inline Pose prop(const Mesh::Hand& h,float hour,bool today){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!visible(int(h.initial),hour,today);
    return p;
}
}
