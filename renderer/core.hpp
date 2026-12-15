#pragma once
#include <cmath>
#include <cstdint>
#ifdef __CUDACC__
#define HD __host__ __device__ inline
#else
#define HD inline
#endif
constexpr float pi=3.14159265359f, tau=2*pi;
struct V {
    float x,y,z;
    HD V(float a=0):x(a),y(a),z(a){}
    HD V(float a,float b,float c):x(a),y(b),z(c){}
    HD float operator[](int i)const{return i==0?x:i==1?y:z;}
    HD V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    HD V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    HD V operator-()const{return {-x,-y,-z};}
    HD V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    HD V operator*(float b)const{return {x*b,y*b,z*b};}
    HD V operator/(float b)const{return *this*(1/b);}
    HD void operator+=(V b){*this=*this+b;}
};
HD V operator*(float a,V b){return b*a;}
HD float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
HD V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
HD float len(V a){return sqrtf(dot(a,a));}
HD V unit(V a){return a/fmaxf(len(a),1e-12f);}
HD V lo(V a,V b){return {fminf(a.x,b.x),fminf(a.y,b.y),fminf(a.z,b.z)};}
HD V hi(V a,V b){return {fmaxf(a.x,b.x),fmaxf(a.y,b.y),fmaxf(a.z,b.z)};}
HD V mix(V a,V b,float t){return a+(b-a)*t;}
HD float sat(float t){return fminf(1.f,fmaxf(0.f,t));}
HD float smooth(float a,float b,float x){float t=sat((x-a)/(b-a));return t*t*(3-2*t);}
HD V up(float h=1){return {0,h,0};}
HD V along(float h=1){return {0,0,h};}
HD V side(float h=1){return {h,0,0};}
HD V disk(float a){return {cosf(a),0,sinf(a)};}
HD V tangent(V n){return unit(cross(n,fabsf(n.y)>.9f?side():up()));}
HD V rgb(unsigned c){return V(float((c>>16)&255),float((c>>8)&255),float(c&255))/255.f;}
HD uint32_t scramble(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);}
HD float rnd(uint32_t &s){s=s*1664525u+1013904223u;return (scramble(s)>>8)*5.96046448e-8f;}
enum Surface:int {Plain,Wall,Stone,Wood,Shingle,Street,Metal,Leaf,Glass,Bulb,Stream,Foam,Fabric,Gilt,Brick,Skin,Marble,Town,Botanical};
// Each leaf patch is one parallelogram in the tracer, two triangles in a GLB.
// Its two edges form the UV and tangent frame. Ordinary geometry stays unchanged.
constexpr int Card=64, Tile=320, AtlasWidth=Tile*4;
HD unsigned atlasSample(const unsigned *atlas,int mode,float u,float v){
    const int id=mode-Card;
    const int x=(id%4)*Tile+int(sat(u)*(Tile-1)+.5f);
    const int y=(id/4)*Tile+int(sat(v)*(Tile-1)+.5f);
    return atlas[x+y*AtlasWidth];
}
struct Paint{
    V albedo;int mode;
    HD Paint(V v,int m=Plain):albedo(v),mode(m){}
    HD Paint(unsigned c=0,int m=Plain):albedo(rgb(c)),mode(m){}
    HD Paint operator*(float t)const{return Paint(albedo*t,mode);}
};
struct Tri {V a,e,f;Paint mat;};
struct Node {V low;int start;V high;int count;};
struct Lamp {V p;float power;};
// A master is stored once, in a centred unit box. For a placement, a is
// the centre, e the horizontal direction, f the physical dimensions and
// mat.albedo their reciprocal. The master holds the actual materials.
constexpr int Panel=Card+16, MaxForms=24, BakeSize=512, Cell=8, Grid=BakeSize/Cell;
HD V facing(const Tri& b){return V(-b.e.z,0,b.e.x);}
HD V toLocal(const Tri& b,V p){return V(dot(p,b.e),p.y,dot(p,facing(b)))*b.mat.albedo;}
HD V toWorld(const Tri& b,V p){
    V s=p*b.f;return b.a+b.e*s.x+up(s.y)+facing(b)*s.z;
}
struct Camera {V eye,look;float fov;};
struct Film {V eye,forward,right,vertical,sun;float dusk,time;int w,h,sample,live;};
struct Geo {const Tri *tris;const Node *tree;const Lamp *lights;int lightCount;const unsigned *atlas; V eye; float lens; int quality; V hearth,hearthFacing;};
struct Pattern {
    const Tri *tri;
    const Node *bvh;
    const unsigned *index,*samples;
    int size;
};
enum Detail { Adaptive, Solid, Flat };
#ifndef __CUDACC__
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <cstdio>
#include <utility>
struct Mesh {
    std::vector<Tri> tris;
    std::vector<unsigned> atlas;
    size_t patches=0,placements=0;
    void place(int kind,V p,V normal,V dimensions){
        if(kind<0||kind>=MaxForms||dimensions.x<=0||dimensions.y<=0||dimensions.z<=0)throw std::runtime_error("Invalid trim");
        V u=unit(cross(up(),normal));
        if(dot(u,u)<.99f)throw std::runtime_error("Invalid frame");
        V inv(1/dimensions.x,1/dimensions.y,1/dimensions.z);
        tris.push_back({p,u,dimensions,Paint(inv,Panel+kind)});
        placements++;
    }
    size_t triangleCount()const{return tris.size()+patches-placements;}
    void spray(V ctr,V span,V rise,int tile,V tint=V(1)){
        if(tile<0||tile>=16)throw std::runtime_error("Unknown foliage pattern");
        V n=cross(span,rise);
        if(dot(n,n)<1e-16f)throw std::runtime_error("Degenerate foliage patch");
        tris.push_back({ctr-span-rise,span*2,rise*2,Paint(tint,Card+tile)});
        ++patches;
    }
    std::vector<Node> tree;
    std::vector<Lamp> lamps;
    void triangle(V a,V b,V c,Paint m){
        V e=b-a,f=c-a,n=cross(e,f);
        if(dot(n,n)>1e-16f)tris.push_back({a,e,f,m});
    }
    void quad(V a,V b,V c,V d,Paint m){triangle(a,b,c,m);triangle(a,c,d,m);}
    void box(V center,V x,V y,V z,Paint m){
        V a=center-x-y-z,b=a+2*x,c=b+2*z,d=a+2*z,k=2*y;
        quad(a,b,c,d,m);quad(d+k,c+k,b+k,a+k,m);
        quad(a,a+k,b+k,b,m);quad(b,b+k,c+k,c,m);
        quad(c,c+k,d+k,d,m);quad(d,d+k,a+k,a,m);
    }
    void cuboid(V p,V sz,Paint m){box(p,side(sz.x*.5f),up(sz.y*.5f),along(sz.z*.5f),m);}
    void rod(V a,V b,float r,Paint m,int n=6,float r2=-1){
        if(r2<0)r2=r;V axis=unit(b-a),x=tangent(axis),z=cross(axis,x);
        V u=x;
        for(int i=1;i<=n;i++){
            float angle=tau*i/n;
            V v=i==n?x:x*cosf(angle)+z*sinf(angle);
            quad(a+u*r,a+v*r,b+v*r2,b+u*r2,m);
            if(r>0)triangle(a,a+v*r,a+u*r,m);
            if(r2>0)triangle(b,b+u*r2,b+v*r2,m);
            u=v;
        }
    }
    void beam(V a,V b,float width,float depth,Paint m,V front=along()){
        V d=b-a,v=unit(cross(d,front));
        if(dot(v,v)<.5f)v=tangent(unit(d));
        box((a+b)/2,v*(width/2),d/2,unit(cross(v,d))*(depth/2),m);
    }
    void globe(V p,V size,Paint m,int n=7,int rings=4){
        for(int j=0;j<rings;j++){
            auto at=[&](int i,int t){
                if(t==0)return p-up(size.y);
                if(t==rings)return p+up(size.y);
                float a=pi*(float(t)/rings-.5f);
                return p+size*(disk(tau*(i%n)/n+.19f*(t%2))*cosf(a)+up(sinf(a)));
            };
            for(int i=0;i<n;i++)quad(at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),m);
        }
    }
    void build();
    bool clear(V a,V b,float &distance)const;
};
struct Form:Mesh {
    std::string name;
    int mapSize=BakeSize;
    std::vector<unsigned> index,samples;
    void bake();
};
inline Form forms[MaxForms];
inline int formCount=0,detailMode=Adaptive;
inline bool legacyScene=false,previousTown=false;
void startup(const Mesh& mesh);
void draw(Camera camera,int w,int h,float dusk,float time,int sample,bool live,unsigned* bgra,int quality=detailMode);
void release();
#endif
