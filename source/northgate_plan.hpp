#pragma once
// Gate at E -470 N 1330. The positive axis follows the grain road into town.
// Fair-weather traffic passes straight through. No counters in the archways.
namespace northgate {
#include "north_road.hpp"
inline bool bare=false,shut=false;
inline bool enabled(){return !bare&&wholesale::enabled();}
const V gate=world(-470,1330,10),Z=unit(-E*6-N*155),X=rightOf(Z);
// Surveyed curtain segments run in opposite directions either side of the
// gate. Test the same footprint on raw survey points and raised stonework.
inline bool joinBay(V a,V b){return sq(flat(a-gate))<30*30&&sq(flat(b-gate))<30*30;}
inline V point(V p){return gate+X*p.x+up(p.y)+Z*p.z;}
inline V local(V p){V d=p-gate;return {dot(d,X),d.y,dot(d,Z)};}
inline V floor(float x,float z){return on(point({x,0,z}));}
inline V camera(V p){return floor(p.x,p.z)+up(p.y);}
inline bool replot(V p){
    if(!enabled())return false;
    V q=local(p);
    return fabsf(q.x)<40&&q.z>19&&q.z<147;
}
constexpr int staff=-4933,bushels=-4934;
inline float start(int shop){return 5.8f+.22f*(shop%4);}
inline float finish(int shop){return 14.1f+.61f*(shop%5);}
inline bool serving(int shop,float h){return !shut&&h>=start(shop)&&h<finish(shop);}
inline Pose state(const Mesh::Hand& h,float hour){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!serving(int(h.initial),hour<0?9:hour);
    return p;
}
struct Premises {float sign,z,width,height; int trade;};
constexpr Premises houses[]={
    { 1,32,14,10.45f,0},{ 1,49,16,13.02f,1},{ 1,65,13.8f,10.96f,2},
    { 1,85,16,11.33f,3},{ 1,103,16.35f,14.48f,4},{ 1,123,16.6f,11.24f,5},
    {-1,56,15.5f,12.58f,6},{-1,74,16.3f,10.31f,7},{-1,94,14.72f,13.38f,8},
    {-1,111,16.4f,11.72f,9},{-1,131,15.26f,12.57f,10}
};
constexpr float frontage=15.87f;
inline V shopfront(Premises h){return floor(frontage*h.sign,h.z);}
inline V voicesAt(int group,float hour,float& gain){
    const auto& h=houses[group==0?1:group==1?7:9];
    gain=serving(h.trade,hour)?.73f:0;
    return floor(h.sign*12.6f,h.z)+up(1.54f);
}
// Cut the new paving into the actual terrain triangles. A second plane over
// the hill would float above some stretches and flicker around the bends.
constexpr int roadPoints=int(std::size(highway));
inline V node(int i){return i==roadPoints?point({0,0,155.12f}):world(highway[i][0],highway[i][1]);}
inline V across(int i){
    V d=unit(flat(node(i>0?i:1)-node(i>0?i-1:0)));
    V e=i==roadPoints?d:unit(flat(node(i+1)-node(i)));
    V u=unit(rightOf(d+e));
    return u/dot(u,rightOf(d));
}
struct Patch {
    V a,b,x,y;float pad;
    V lo,hi;
    Patch(int i):a(flat(node(i))),b(flat(node(i+1))),x(across(i)),y(across(i+1)),pad(i+1==roadPoints?17.6f:i+8>=roadPoints?11.83f:9.5f){
        float r=pad*1.14f;
        lo={fminf(a.x,b.x)-r,0,fminf(a.z,b.z)-r};
        hi={fmaxf(a.x,b.x)+r,0,fmaxf(a.z,b.z)+r};
    }
};
struct Poly {
    V v[24];int n=0;
    void add(V p){
        if(n&&sq(p-v[n-1])<1e-10f)return;
        if(n==24)throw std::runtime_error("North road polygon");
        v[n++]=p;
    }
    // Keep the positive half, return the rest. All heights are interpolated
    // on the original face, including the edge at the market apron.
    Poly cut(V origin,V normal){
        Poly yes,no;
        if(n<3)return no;
        V s=v[n-1];float h=dot(s-origin,normal);
        for(int i=0;i<n;i++){
            V p=v[i];float d=dot(p-origin,normal);
            if((h<0)!=(d<0)){V q=mix(s,p,h/(h-d));yes.add(q);no.add(q);}
            (d>=0?yes:no).add(p);h=d;s=p;
        }
        *this=yes;return no;
    }
    void emit(Mesh& m,Paint p)const{
        for(int i=2;i<n;i++){
            V a=v[i-1]-v[0],b=v[i]-v[0];
            if(fabsf(a.x*b.z-b.x*a.z)>.0000003f)m.triangle(v[0],v[i-1],v[i],p);
        }
    }
};
inline const std::vector<Patch>& patches(){
    static const auto r=[](){std::vector<Patch> q;for(int i=0;i<roadPoints;i++)q.emplace_back(i);return q;}();
    return r;
}
inline void lay(Mesh& m,Poly poly,Paint soil,int from){
    if(poly.n<3)return;
    auto& cells=patches();
    for(int i=from;i<roadPoints;i++){
        const auto& r=cells[i];
        int reject=15;
        for(int t=0;t<poly.n;t++){
            V h=poly.v[t];
            reject&=(h.x<r.lo.x?1:0)|(h.z<r.lo.z?2:0)|(h.x>r.hi.x?4:0)|(h.z>r.hi.z?8:0);
        }
        if(reject)continue;
        auto outside=[&](V p,V normal){
            Poly remain=poly.cut(p,normal);
            if(remain.n>=3)lay(m,remain,soil,i+1);
            return poly.n<3;
        };
        auto boundary=[&](float u){return rightOf((r.b+r.y*u)-(r.a+r.x*u));};
        if(outside(r.a,-rightOf(r.x))||outside(r.b,rightOf(r.y))||
           outside(r.a-r.x*r.pad,boundary(-r.pad))||outside(r.a+r.x*r.pad,-boundary(r.pad)))return;
        // Twin pairs of polished ruts and the dark gutter where the walk
        // meets the carriageway. The last widening makes a sorting apron.
        auto band=[&](float u,unsigned tint){
            if(poly.n>=3)poly.cut(r.a+r.x*u,boundary(u)).emit(m,Paint(tint,Street));
        };
        if(r.pad>14)band(-10.65f,0xb59c84);
        band(-6.55f,0xccb59a);band(-6.19f,0x897765);band(-4.13f,0xbba994);
        band(-3.89f,0xaf9c89);band(-2.47f,0xbfab94);band(-2.23f,0xb19d86);
        band(2.23f,0xbba994);band(2.47f,0xb19d86);band(3.89f,0xbfab94);
        band(4.13f,0xaf9c89);band(6.19f,0xbba994);band(6.55f,0x897765);
        if(r.pad>14)band(10.65f,0xccb59a);
        poly.emit(m,Paint(r.pad>14?0xb59c84:0xccb59a,Street));
        return;
    }
    poly.emit(m,soil);
}
inline bool paving(Mesh& m,V a,V b,V c,Paint soil){
    if(!enabled()||sq((a+b+c)/3-world(-875,1280))>555*555)return false;
    // At kilometre coordinates the two sides of a mitre can differ by one
    // float step. Carry the original, uncut stone bed beneath the wearing
    // course, including under the fine joints between different stone bands.
    V center=(a+b+c)/3;
    float reach=sqrtf(fmaxf(sq(center-a),fmaxf(sq(center-b),sq(center-c))));
    for(const auto& r:patches()){
        if(nearLine(center,r.a,r.b)>reach+r.pad*1.14f)continue;
        V bed=up(.024f);
        m.triangle(a-bed,b-bed,c-bed,Paint(0x736252,Stone));
        Poly p;p.add(a);p.add(b);p.add(c);
        lay(m,p,soil,0);return true;
    }
    return false;
}
}
