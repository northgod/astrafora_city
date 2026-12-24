#pragma once
#include <cmath>
#include "Wind.h"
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
#include "squall.hpp"
// Principal crossing waves. Rendering and floating tackle share these phases;
// the latter follows elevation and the former follows the surface gradient.
namespace rippleField {
HD float primary(V p,float t){return p.x*1.93f+p.z*3.76f-2.094395f*t;}
HD float secondary(V p,float t){return p.z*5.72f-p.x*3.23f+3.141593f*t+.78f*sinf(p.x*.74f+t);}
HD float curl(V p,float t){return p.x*.92f+p.z*.73f-t*2.094395f;}
constexpr float learnerDelay=12.85f;
HD float biteTime(float t){return t-43.f*floorf(t/43.f)-8.32f;}
HD float nibble(float t){
    float s=biteTime(t);
    return .51f*smooth(.25f,.02f,fabsf(s))+.99f*smooth(.39f,.076f,fabsf(s-.81f));
}
}
// West of the city: local x is downstream, z points to the keeper's bank.
// Normalised current strength, not a velocity solve. The stone stair and the
// upstream pair of piles shelter a pocket on the edge of the sluice jet.
namespace riverLife {
HD float shelter(float x,float z){
    float seam=10.46f-.15f*(x-9.f)+.19f*sinf(.98f*x);
    float bank=smooth(seam-1.05f,seam+1.63f,z);
    float stair=smooth(6.2f,9.2f,x)*smooth(10.88f,12.37f,z);
    float lee=smooth(9.95f,10.58f,x)*smooth(16.9f,14.85f,x)*
              smooth(1.64f,.27f,fabsf(z-11.32f));
    return sat(fmaxf(bank*.88f,stair)+lee*.36f);
}
HD float pool(float x,float z,float dist){
    return smooth(4.4f,7.51f,x)*smooth(17.68f,15.2f,x)*smooth(5.15f,7.23f,z)*
           smooth(15.66f,15.25f,z)*smooth(23.f,12.f,dist);
}
// A shallow gravel bar below the middle brace. The bottom feeders hold
// just above its crest. Taper into the deeper channel before the hook.
HD float gravel(float x,float z){
    return smooth(10.21f,11.25f,x)*smooth(14.43f,13.18f,x)*
           smooth(9.27f,10.04f,z)*smooth(11.74f,11.18f,z);
}
constexpr float gravelDepth=.545f;
// 37 m down the mill race, its eight-metre return meets the pond on
// the +L axis. Spread sideways and turn towards +D as the jet slows.
constexpr float outletX=326.f,outletZ=-23.16f;
HD float outfall(float x,float z){
    if(x<314||x>340||z< -43||z>4)return 0;
    float reach=fmaxf(z-outletZ,0.f);
    float axis=x-outletX-.12f*reach;
    float width=3.96f+.135f*reach;
    return smooth(-43,-39,z)*smooth(27.f,4.f,reach)*smooth(width,.36f*width,fabsf(axis));
}
// The survey and the underwater pigment must follow the same dredge lane.
HD float dredgeOffset(float x,float z){
    return z-51.9f-.113f*(x-267)-.135f*sinf(x*1.13f)-.19f*sinf(x*.45f);
}
HD float dredged(float x,float offset){
    return smooth(239,248,x)*smooth(295,284,x)*smooth(4.52f,3.19f,fabsf(offset));
}
// Three sediment stores in metres. Shelter and the shape of the old cut
// determine how much of each store can collect here. Keep the fry bar clear.
HD V siltWeights(float x,float z,float millFlow){
    if(x<4||x>364)return {};
    float pocket=smooth(5,10,x)*smooth(21,15,x)*smooth(4,7,z)*smooth(9.1f,7.9f,z);
    float bend=smooth(38,87,x)*smooth(179,101,x)*smooth(11,2,fabsf(z+6));
    float fan=smooth(200,222,x)*smooth(271,228,x)*smooth(23,4,fabsf(z+16-.38f*(x-206)));
    float pond=smooth(202,254,x)*smooth(364,312,x)*(1-.81f*millFlow*outfall(x,z));
    float lane=dredged(x,dredgeOffset(x,z));
    float ripple=.5f+.3f*sinf(1.26f*z+.71f*x)+.2f*cosf(2.51f*z-.39f*x);
    return {(.71f*pocket+.88f*bend+fan)*(.78f+.22f*ripple),
            lane*(.82f+.18f*ripple),pond*(1-lane)*(.45f+.55f*ripple)};
}
constexpr float riseX=11.42f,riseZ=8.66f;
HD float feeding(float t){return t-31.f*floorf((t+10.f)/31.f)-10.25f;}
}
enum Surface:int {Plain,Wall,Stone,Wood,Shingle,Street,Metal,Leaf,Glass,Bulb,Stream,Foam,Fabric,Gilt,Brick,Skin,Marble,Town,Botanical,Textile,TreeBark,ShortFur,JetWater,
    RegisterPage,CivicBlock,CivicCarving,CivicStep,CivicLapis,RiverBed,RiverRock,RiverFlank,WelsHide,BleakHide,StickleHide,CanalSilt,PackedEarth,Coke,LookingGlass=60,RushMat,LeadLight,IgnisSilk};
HD bool visitorSkin(int mode){return mode>=WelsHide&&mode<=StickleHide;}
static_assert(IgnisSilk<64);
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
// Thin clear glass. Red 31 selects the existing two-pane camera ray.
// Only these sheets pass sunlight between the solid glazing bars.
constexpr unsigned clearSash=0x1f95af;
struct Tri {V a,e,f;Paint mat;};
struct BedHeight {int face;float a,e,f;};
#include "loom.hpp"
#include "swatches.hpp"
#include "bakehouse.hpp"
#include "upkeep.hpp"
struct Node {V low;int start;V high;int count;};
struct Lamp {V p;float power;};
// A master is stored once, in a centred unit box. For a placement, a is
// the centre, e the horizontal direction, f the physical dimensions and
// mat.albedo their reciprocal. The master holds the actual materials.
constexpr int Panel=Card+16, MaxForms=24, BakeSize=512, Cell=8, Grid=BakeSize/Cell;
// Plant placements refer to a handful of shared, curved botanical meshes.
// The five original sprays remain untouched for the static model and distance.
enum TreeKind {Linden, Maple, Oak, Willow, TreeForms};
constexpr int PlantCode=256, FlowerForms=4, PlantForms=FlowerForms+TreeForms;
constexpr int RoomFirst=MaxForms+PlantForms, RoomForms=10, BakeRoom=RoomForms;
constexpr int ParlourRoom=BakeRoom+1, HingeRoom=ParlourRoom+1, CatalogCount=RoomFirst+HingeRoom+1;
constexpr int SupperRoom=4, Tea=31, Wick=32;
extern bool windowLife;
struct Plant {
    Tri frame;
    V tint;
    float diameter;
    int first, count;
    int rig=-1;
};
struct LeafFace {
    V n,nu,nv,uv,du,dv;
};
HD int plantIndex(int mode){return (mode-PlantCode)/32;}
HD bool plantRoot(int mode){return ((mode-PlantCode)&16)!=0;}
HD V plantExtent(const Plant& p){
    V x=p.frame.e;
    // Includes the certified local travel of the moving tips.
    return (hi(x,-x)*p.frame.f.x+up(p.frame.f.y)+hi(V(-x.z,0,x.x),V(x.z,0,-x.x))*p.frame.f.z)*.54f;
}
// One immutable copy per moving primitive. All poses map from rest coordinates.
struct MovingPart {V a,e,f;int index,rig;};
// One immutable binding per face of a shared plant, indexed by its attribute ID.
struct FlexFace {V a,e,f;uint16_t root,u,v,form;int index;};
extern bool flexibleWind;
struct Pose {
    V pivot,offset,x,y,z;
    int lamp=-1;
    V light;
    bool hidden=false; // visibility-only props collapse to each triangle's own origin
    HD V vector(V d)const{return x*d.x+y*d.y+z*d.z;}
    HD V point(V p)const{return pivot+offset+vector(p-pivot);}
    HD V unrotate(V d)const{return V(dot(x,d),dot(y,d),dot(z,d));}
    HD V unpose(V p)const{return pivot+unrotate(p-pivot-offset);}
};
// A hinged panel rotates about its horizontal axis. Its e.y holds sin(angle).
HD V panelX(const Tri& b){return V(b.e.x,0,b.e.z);}
HD V panelY(const Tri& b){return V(-b.e.z*b.e.y,sqrtf(fmaxf(0.f,1-b.e.y*b.e.y)),b.e.x*b.e.y);}
HD V facing(const Tri& b){
    float c=sqrtf(fmaxf(0.f,1-b.e.y*b.e.y));
    return V(-b.e.z*c,-b.e.y,b.e.x*c);
}
HD V toLocal(const Tri& b,V p){return V(dot(p,panelX(b)),dot(p,panelY(b)),dot(p,facing(b)))*b.mat.albedo;}
HD V toWorld(const Tri& b,V p){
    V s=p*b.f;return b.a+panelX(b)*s.x+panelY(b)*s.y+facing(b)*s.z;
}
// The surface atlas is shared by all painted boards, printed banners and canvas.
// Real frames keep their metal materials. Cloth facets carry a negative face ID.
constexpr int InkBase=32, InkTile=384, InkSide=InkTile*4, InkLevels=6;
constexpr int RoyalBlue=9, Madder=10, Verdigris=11, Duck=12, Valance=13, Streamer=14, White=15;
constexpr int IgnisCourt=16; // separate mip chain, never an ink-atlas cell
// One existing ink cell, shared by the two cuts. Plain swatches use the
// untouched white corner. These IDs are thread UV layouts, not tile offsets.
constexpr int LoftJib=-1,LoftSquare=-2;
HD bool loftSheet(int id){return id==LoftJib||id==LoftSquare;}
HD V loftPrint(int id,float u,float v){
    bool jib=id==LoftJib;
    // Flatten the tapered bolt before printing. A circle in raw UV space
    // would be squeezed at the head. UVs follow the fibres through each gust.
    float x=jib?9.43f*u*(.22f+.78f*v)-2.61f:8.19f*u*(.81f+.19f*v)-3.66f;
    float y=(jib?8.024f:6.078f)*v+.25f*sinf(pi*u)*v-(jib?3.85f:2.59f);
    float inv=jib?1.f/4.47f:1.f/3.98f;
    x*=inv;y*=inv;
    return {sat(.5f+x),sat(.5f+y),smooth(.369f,.325f,sqrtf(x*x+y*y))};
}
HD int inkCount(){
    int sum=0;
    for(int level=0;level<InkLevels;level++){int n=InkSide>>level;sum+=n*n;}
    return sum;
}
HD V unpackInk(unsigned short c){
    return V((c>>11)*(1.f/31),((c>>5)&63)*(1.f/63),(c&31)*(1.f/31));
}
enum Drape { Standard, Bunting, Canopy, Fringe };
struct Thread {
    V rest,axis;
    float u,v,reach,phase,alongWind;
    int kind;
    int8_t left,right,top,bottom;
};
struct Stitch { int a,b,c,tile,tri; };
// Jolt returns a cyclic displacement field for each family in metres.
// All members of a seam share the same point in the field, including
// adjoining stripes with separate UVs. Phase shifts propagate down the street.
HD V fromWind(WindSample v){return V(v.x,v.y,v.z);}
HD V waveAt(const WindSample* frame,const Thread& a){
    float u=sat(a.alongWind)*(WindX-1),v=sat(a.v)*(WindY-1);
    int x=int(u),y=int(v);
    const WindSample* p=frame+y*WindX+x;
    int i=x==WindX-1?0:1,j=y==WindY-1?0:WindX;
    return mix(mix(fromWind(p[0]),fromWind(p[i]),u-x),mix(fromWind(p[j]),fromWind(p[j+i]),u-x),v-y);
}
HD V windPoint(const Thread& a,float sec,const WindSample* track){
    if(a.reach==0)return a.rest;
    constexpr int stride=WindX*WindY;
    float tick=(sec-a.phase)*WindHz;
    tick-=floorf(tick/WindFrames)*WindFrames;
    int i=int(tick)%WindFrames,j=(i+1)%WindFrames;
    auto start=track+stride*WindFrames*a.kind;
    V d=mix(waveAt(start+i*stride,a),waveAt(start+j*stride,a),tick-floorf(tick));
    V across=unit(cross(up(),a.axis));
    return a.rest+(across*d.x+up(d.y)+a.axis*d.z)*a.reach;
}
HD V clothAt(const Thread& a,float sec,const WindSample* track,const squall::Flow& flow){
    if(flow.mode==squall::Repeat)return windPoint(a,sec,track);
    if(a.reach==0)return a.rest;
    float drag=a.kind==Canopy?.32f:a.kind==Standard?.17f:.045f;
    float force=flow.power(a.rest,sec,drag);
    return mix(a.rest,windPoint(a,flow.clock(sec),track),.035f+.965f*force);
}
#ifndef __CUDACC__
inline Mechanism mechanics[WindFrames];
inline WindSample winds[WindCount],envelope[WindKinds*WindX*WindY];
inline void setupWind(){
    simulateWind(winds,mechanics);
    constexpr int stride=WindX*WindY;
    for(int j=0;j<WindCount;j++){
        auto &b=envelope[(j/(stride*WindFrames))*stride+j%stride];auto w=winds[j];
        b.x=fmaxf(b.x,fabsf(w.x));b.y=fmaxf(b.y,fabsf(w.y));b.z=fmaxf(b.z,fabsf(w.z));
    }
}
inline V motionMargin(const Thread& a){
    V reach=waveAt(envelope+a.kind*WindX*WindY,a)*a.reach;
    auto magnitude=[](V v){return V(fabsf(v.x),fabsf(v.y),fabsf(v.z));};
    return magnitude(unit(cross(up(),a.axis)))*reach.x+up(reach.y)+magnitude(a.axis)*reach.z;
}
#endif
struct Camera {V eye,look;float fov;};
// The static prefix never moves. A bounded tail holds selected subtrees.
struct StageLayout {
    int fixedTris=0,fixedNodes=0,roomTris=0,roomNodes=0,leaves=0;
};
// Present only on interactive preview draws. A capture, offline study or
// reference render has no deadline and always resolves everything in full.
struct FocusFrame {
    V ahead{};
    float textureMs=2,weatherMs=4;
    int waiting=0,promoted=0,forecastSteps=0;
    bool predicting=false,weatherPending=false,reused=false,travelling=false;
};
// Balanced preview integrates this many views of a stationary camera.
// The next frame measures the fixed ray. Later frames reuse the difference.
constexpr int ViewSamples=16;
// Time in seconds from the first surface break. Directions are horizontal
// world vectors. Both the mixer and the tracer sample the same event.
namespace feedingRun {
struct Strike {
    V p,forward,current;
    float age,power;
    unsigned seed;
};
constexpr int visible=4;
struct Frame {int count=0; Strike events[visible]{};};
}
namespace lockWater {
    constexpr float inlet=-12.f,outlet=22.65f,half=5.95f,start=-42.f,end=60.f;
}
struct Film {V eye,forward,right,vertical,sun;float dusk,time;int w,h,sample,live,finish,weathered,upkeep,materialLight,garden,windows,settledDust;
    int showerWing=-1;unsigned showerMask=0;float showerAge[4]{};
    float immersion=0;
    feedingRun::Frame strikes;
    V lockOrigin{},lockAxis{},lockRun{};
    V yardWater{},yardAxis{},yardSteam{},yardHeat{};
};
struct Geo {const Tri *tris;const Node *tree;const Lamp *lights;int lightCount;const unsigned *atlas; V eye; float lens; int quality; V hearth,hearthFacing;
    const unsigned short* ink; const Thread *threads; const Stitch *seams; const V *normals;
    float gardenScale,crownScale; int lampShadows;};
struct Pattern {
    const Tri *tri;
    const Node *bvh;
    const unsigned *index,*samples;
    int size;
};
enum Detail { Adaptive, Solid, Flat };
#ifndef __CUDACC__
#include <vector>
#include <memory>
#include <cstring>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <cstdio>
#include <utility>
constexpr int LimbSteps=4;
enum Movement {Blade, ChainLight, Keel, Branches, Hawser, Limb, MovementCount};
struct Rig {
    Movement type;
    V root,axis;
    float phase,gain;
    int parent=-1, lamp=-1;
    V start,end;
    float slack=0;
    int tree=-1;
    float compliance=0,lag=0;
};
constexpr int RopeCount=12;
inline V ropeAt(V p,V q,float h,float t){return mix(p,q,t)-up(h*4*t*(1-t));}
inline float arcLength(V p,V q,float sag){
    V prev=p;float total=0;
    for(int j=1;j<=RopeCount;j++){
        V next=ropeAt(p,q,sag,j/float(RopeCount));total+=len(next-prev);prev=next;
    }
    return total;
}
inline V turn(V a,V axis,float angle){
    float c=cosf(angle);
    return a*c+cross(axis,a)*sinf(angle)+axis*(dot(a,axis)*(1-c));
}

struct Mesh {
    std::vector<Tri> tris;
    struct Span {size_t first,end;int id;};
    // Source spans precede BVH sorting. A page root lives in the short
    // directory at the head of the tree, its descendants in a single run.
    struct Page {int root,first,end,beginNode,endNode;};
    std::vector<Span> roomSpans;
    std::vector<Page> roomPages;
    bool splitRooms=false;
    // The room generator is owned by the scene, not by the CUDA renderer.
    // Permutation and preorder leaf counts contain no vertex positions.
    struct RoomIndex {
        std::vector<uint32_t> order;
        std::vector<uint16_t> leaves;
        // The viewer reads its own embedded index in place. Build-time
        // vectors only exist in the catalogue compiler.
        Node bounds{};
        uint32_t faces=0,nodes=0;
        const unsigned char* packed=nullptr;
        size_t faceCount()const{return packed?faces:order.size();}
        size_t nodeCount()const{return packed?nodes:leaves.size();}
        uint32_t rank(int i)const{
            if(!packed)return order[i];
            uint32_t value;std::memcpy(&value,packed+4*i,4);return value;
        }
        uint16_t leaf(int i)const{
            if(!packed)return leaves.at(i);
            if(unsigned(i)>=nodes)throw std::runtime_error("Missing BVH record");
            uint16_t value;std::memcpy(&value,packed+4*faces+2*i,2);return value;
        }
    };
    std::vector<RoomIndex> roomIndex;
    bool fromCatalogue()const{return !roomIndex.empty()&&roomIndex.front().packed;}
    void (*emitRoom)(const Mesh&,int,std::vector<Tri>&)=nullptr;
    // One recent exact intersection mesh per layer. Interleaved rays
    // through the sash and furniture must not evict each other.
    mutable std::shared_ptr<const Mesh> lastRoom[3];
    int roomKey=-1;
    void rebuildRoom(int k,Mesh& out)const;
    void checkRoomIndex(bool verify);
    size_t indexBytes()const;
    std::vector<Span> frontage;
    std::vector<Span> trunks;
    std::vector<Span> goods;
    std::vector<bake::Face> shopFaces;
    void assignLot(size_t start,int id){
        if(start>=tris.size()||(!frontage.empty()&&frontage.back().end>start))
            throw std::runtime_error("House spans must be non-empty and disjoint");
        frontage.push_back({start,tris.size(),id});
    }
    std::vector<Rig> rigs;
    std::vector<MovingPart> parts;
    std::vector<int> bedFaces; // survey order -> BVH order, for infrequent waterway edits
    // Keep the clock separate from the wind rigs. The eight hand poses
    // follow the wind poses in the same GPU buffer.
    struct Hand {
        size_t first,end;
        V hub,normal;
        float initial,period,depth;
        int door=-1;
        bool visibilityOnly=false;
        // Small gestures stay near their own triangles. Do not enclose
        // the whole figure in the swept sphere of a clock hand.
        float travel=0;
        int colony=-1;
        Pose at(float hour,float aperture=0)const{
            if(door>=0){
                float a=aperture*pi*.5f;
                return {hub,V(),turn(side(),normal,a),turn(up(),normal,a),turn(along(),normal,a)};
            }
            if(hour<0)return {V(),V(),side(),up(),along()};
            float angle=tau*fmodf(hour,period)/period-initial;
            return {hub,normal*depth,turn(side(),normal,angle),turn(up(),normal,angle),turn(along(),normal,angle)};
        }
    };
    std::vector<Hand> hands;
    int animateFrom(size_t begin,Rig rig){
        int id=int(rigs.size());
        if(begin>=tris.size())throw std::runtime_error("Empty rig");
        rigs.push_back(rig);
        for(size_t i=begin;i<tris.size();++i){
            auto &a=tris[i];
            if(a.mat.mode<0)throw std::runtime_error("Overlapping cloth and rigid motion");
            parts.push_back({a.a,a.e,a.f,int(i),id});
        }
        return id;
    }
    void poseAt(float time,Pose* poses,bool flexible=true,const squall::Flow& flow=squall::loop)const;
    void auditPoses()const;
    std::vector<unsigned> atlas;
    std::vector<Plant> plants;
    void bed(int count,V center,V span,float azimuth,int tile,uint32_t key){
        // Registration uses only local randomness. Planting cannot change
        // the random stream used for houses, neighbours or camera locations.
        V tones[]={rgb(0xe83a59),rgb(0xfc896c),rgb(0xffbe45),rgb(0xfff6df),
                   rgb(0xa787ef),rgb(0xee679a),V(0),rgb(0xc3a0ef)};
        int kind=tile==14?3:int(scramble(key)%3);
        V axis=disk(azimuth);
        Tri frame{center,axis,span,Paint(V(1/span.x,1/span.y,1/span.z),Panel+MaxForms+kind)};
        plants.push_back({frame,tones[tile-8],fmaxf(span.x,span.z),int(tris.size())-count,count});
    }
    std::vector<Thread> threads;
    std::vector<Stitch> seams;
    void stitch(int a,int b,int c,int tile,V shade){
        V p=windPoint(threads[a],0,winds),q=windPoint(threads[b],0,winds),r=windPoint(threads[c],0,winds);
        if(len(cross(q-p,r-p))<1e-8f)return;
        seams.push_back({a,b,c,tile,int(tris.size())});
        tris.push_back({p,q-p,r-p,Paint(shade,-int(seams.size()))});
    }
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
    void build(bool decorate=false);
    bool clear(V a,V b,float &distance)const;
};
struct Form:Mesh {
    std::string name;
    int mapSize=BakeSize;
    std::vector<unsigned> index,samples;
    void bake();
};
inline std::vector<unsigned short> inks;
inline Form forms[MaxForms];
inline int formCount=0,detailMode=Adaptive;
inline bool legacyScene=false,previousTown=false;
void startup(const Mesh& mesh);
void draw(Camera camera,int w,int h,float dusk,float time,int sample,bool live,unsigned* bgra,int quality=detailMode,FocusFrame* focus=nullptr);
void release();
#endif
