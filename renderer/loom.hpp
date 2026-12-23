#pragma once
// All 64 surface codes are occupied. IgnisSilk has a 6-bit index spread
// across the high two bits of three fixed-point values. Each remaining
// 22-bit payload holds a tint channel or an explicit pair of 11-bit UVs.
// Values are exact multiples of 2^-24. No increase to Tri, even off campus.
namespace loom {
enum Finish : int {
    Standard = 0, Mantel, TealRug, RoseRug, Volume, Folio, Logbook, Notice, Sketch, Door,
    Oak, Walnut, Lime, Damask, Wool, Boards, Limestone, Hide, Brickwork, TileRoof, Relief, Balcony, Azurite, Chronos, Pantry, Broth,
    HallCycle, Homeward, Fortis, Windrose, FieldMap, Clover, End
};
constexpr int Count=End-Standard;
enum Medium:int { Ripple=Count, Cumulus, Nebula, Lunar, Lace, Cirrus,
    MarketOak, MarketSett, MarketSalt, MarketGrit, MarketScuff, MarketDrop,
    Trowel, Kiln, Bead, Streak, Drip, Mend, Crack, Soot, LaceEdge,
    Moss, Keelwood, Ashlar, ScaleRoof, Alloy, Amber, Well, Fire, Orbit,
    Herbal, Passage, Cinder, Locks, Phases, Dial, Total };
constexpr float hearthZ=-32.68f, frontGully=-24.55f, backGully=-30.65f;
constexpr float benchW=4.28f,benchD=1.36f;
constexpr float stockBase=.52f,stockDepth=.76f,stockRadius=.44f,stockFill=.60f;
constexpr float stockSurface=20.8f+stockBase+stockFill;
// Section through the shared stair bay. Student entrances are on two
// different landings. The closed works room has no student entrance.
namespace waterworks {
// Campus metres, shared by the geometry, camera, CUDA and acoustic paths.
// Wing origins mark the downhill gable. The fixture drawings use E's axes.
constexpr int wingCount=5,east=4;
HD constexpr float axisX(int i){return i==0?-57.f:i==1?-26.f:i==2?0.f:i==3?30.f:55.f;}
HD constexpr float gableZ(int i){return i==0?-16.f:i==4?-10.4f:i==2?25.f:24.f;}
HD constexpr float hand(int i){return i<2?-1.f:1.f;}
HD V place(V q,int i){
    if(i==east)return q;
    return {axisX(i)+hand(i)*(q.x-55.f),q.y,q.z+(gableZ(i)-gableZ(east))};
}
HD V drawing(V p,int i){
    if(i==east)return p;
    return {55.f+hand(i)*(p.x-axisX(i)),p.y,p.z-(gableZ(i)-gableZ(east))};
}
HD int nearestWing(float x){return x< -41?0:x< -13?1:x<15?2:x<43?3:east;}
constexpr float left=56.4f,right=62.f,start=17.6f,end=26.8f;
constexpr float works=9.f,bath=20.8f,basins=24.4f;
constexpr float base(int tier){return tier==0?works:tier==1?bath:basins;}
constexpr float fall=3.6f,water=bath+.453f,spoutX=59.2f,spoutZ=26.039f;
constexpr float stairFoot=20.1f,tread=.27f,landing=stairFoot+20*tread;
// Run the walking plane through tread centres. The timber nosing projects
// a little ahead of the riser; interpolating at its back edge clips the toes.
HD float stairRise(float z){return fall*sat((z-stairFoot+.5f*tread)/(20*tread));}
constexpr float dropX=58.706f,dropZ=25.128f;
constexpr float pipeZ=21.283f,soilX=56.66f,soilZ=17.952f,greyZ=22.826f;
// Two opposing pairs. Keep the piers, drains, spray and sound in the same bay.
constexpr int showers=4,shelves=16,poolSeats=4;
constexpr float span=1.32f,firstPier=20.56f,centre=59.2f;
HD float pillar(int sideIndex){return centre+(sideIndex?1.29f:-1.29f);}
HD float roseX(int i){return centre+(i<2?-1.92f:1.92f);}
HD float roseZ(int i){return firstPier+span*(.5f+(i&1));}
constexpr float roseHeight=2.13f,rinseSeconds=18.f;
struct DrawOff{
    int owner=east;
    unsigned open=0;
    float pulled[showers]{};
    unsigned at(float t)const{
        unsigned active=0;
        for(int i=0;i<showers;i++)
            if((open&(1u<<i))&&t>=pulled[i]&&t-pulled[i]<rinseSeconds)active|=1u<<i;
        return active;
    }
    bool toggle(int i,float t){
        open=at(t)^(1u<<i);pulled[i]=t;
        return (open&(1u<<i))!=0;
    }
};
extern DrawOff rinse;
HD int level(float y){return y<20.65f?0:y<24.25f?1:2;}
HD float floorAtHeight(float y){return y<20.65f?works:y<24.25f?bath:basins;}
HD bool inDrawing(V p){
    return p.x>left-.01f&&p.x<right-.014f&&p.z>start&&p.z<end&&
        ((p.y>works-.06f&&p.y<works+fall)||(p.y>bath-.06f&&p.y<27.94f));
}
HD int bayWing(V p){
    if(p.z<12.f||p.z>62.21f||p.y>27.94f)return -1;
    int i=nearestWing(p.x);
    if(i!=east&&p.y<bath-.06f)return -1; // the sealed antiquity belongs to E only
    return inDrawing(drawing(p,i))?i:-1;
}
HD bool insideBay(V p){return bayWing(p)>=0;}
HD bool newHall(V p){
    if(p.y<20.72f||p.y>24.31f||p.z<11.95f||p.z>55.25f)return false;
    if(p.x< -39.55f&&p.x> -55.68f&&p.z>12.36f&&p.z<15.45f)return true;
    if(p.x> -27.5f&&p.x< -24.5f&&p.z>15.8f&&p.z<54.62f)return true;
    if(p.x>28.5f&&p.x<31.5f&&p.z>20.8f&&p.z<54.62f)return true;
    return (p.x> -3.73f&&p.x< -1.28f&&p.z>23.68f&&p.z<28.55f)||
           (p.x> -3.73f&&p.x<1.5f&&p.z>=26.42f&&p.z<29.22f)||
           (fabsf(p.x)<1.5f&&p.z>=29.22f);
}
HD bool newStair(V p){
    if(p.y<20.72f||p.y>28.1f||p.z<12||p.z>89)return false;
    int i=nearestWing(p.x);
    if(i==east||fabsf(p.x-axisX(i))>1.56f)return false;
    float z=p.z-gableZ(i);
    return z>=28&&z<64&&(z<37.2f||p.y>24.26f);
}
HD float flow(float h){
    return smooth(5.05f,5.5f,h)*smooth(9.2f,8.7f,h)+smooth(15.3f,16.f,h)*smooth(22.6f,22.2f,h);
}
}
// The roof mesh, lanterns, wind-driven streaks and the walking test use
// the same local coordinates. The two arcades share one reflected plan.
namespace arcade {
HD float shortcut(float x){return -13.80f+.48f*(x-6.76f);}
constexpr float first=-22.f,pitch=5.4f,inner=18.25f,outer=21.48f;
constexpr int bays=6;
constexpr float lane=(inner+outer)*.5f,soffit=25.49f,lanternY=24.139f;
constexpr float halfRoof=2.08f,overhang=.41f,top=soffit+.469f;
HD bool covered(V q){
    return fabsf(fabsf(q.x)-lane)<=halfRoof&&q.z>first-overhang&&q.z<first+bays*pitch+overhang;
}
}
// Both writing tables share the same fittings. The flower and candle
// positions drive the builder and their stains, in local lodge metres.
namespace writing {
constexpr float top=24.4f+.768f+.047f;
HD V centre(bool red){return red?V(61.147f,top,46.6f+.535f):V(59.24f,top,43.f+1.293f);}
HD V candle(bool red){return centre(red)+(red?V(0,0,-.48f):V(.463f,0,0));}
HD V flowers(bool red){return centre(red)+(red?V(.189f,0,-.266f):V(.614f,0,.192f));}
}
// Local metres shared by the lodge builder, walk volumes, sound and CUDA.
// The hatch axes are fixed in the masonry, independent of the movable tables.
namespace dining {
constexpr float centre=31.f, pitch=5.25f, rear=-10.5f, front=2.3f, crossZ=(rear+front)*.5f;
constexpr float bayStep=4.25f, firstWindow=-19.875f;
// Four open chandeliers. Keep the supports and the cleaning paths together.
constexpr float wheelY=20.8f+4.814f, wheelR=1.46f, cupReach=.236f;
constexpr float wheelStart=firstWindow+.5f*bayStep,wheelStep=2.f*bayStep;
constexpr float cupY=wheelY+.161f+.067f, wallLightY=20.8f+3.82f, wallLightR=.162f;
constexpr int terraceBay=5, fireBay=7;
constexpr float doorZ=firstWindow+terraceBay*bayStep, doorX=40.092f, leaf=1.166f;
constexpr float fireZ=firstWindow+fireBay*bayStep, slabX=39.396f, slabHalf=1.421f;
constexpr float grateX=slabX+.152f, flameX=slabX+.496f;
constexpr float passI=25.85f, passII=centre, passIII=36.56f, returnX=23.2f;
constexpr float doorLampOffset=2.66f;
HD float tableAxis(float x){return centre+pitch*fminf(1.f,fmaxf(-1.f,roundf((x-centre)/pitch)));}
HD float tableRow(float z){return z<crossZ?rear:front;}
// One former student's seat, on the last exposed board near the two books.
constexpr float writingX=centre-pitch+.438f, writingZ=front+4.37f;
constexpr float trestleTop=20.8f+.795f+.119f*.5f;
// Store positions once. The near-camera material uses the same dimensions
// as the builder for the shadow of the pots and of the turned paper corners.
constexpr float ledgeY=20.8f+1.1325f;
struct Planter {int bay;float x,z,size;int glaze;bool flower;};
constexpr int planterCount=5;
HD Planter planter(int i){
    if(i==0)return {2,39.62f,.91f,.85f,2,false};
    if(i==1)return {2,39.62f,.592f,.54f,1,false};
    if(i==2)return {6,39.62f,-.087f,1,0,true};
    if(i==3)return {6,39.647f,.277f,.72f,1,false};
    return {6,39.599f,-.399f,.52f,2,true};
}
constexpr float noticeX=25.31f,noticeY=20.8f+1.58f;
struct Slip {float offset,width,angle;int page;};
HD Slip slip(int i){
    if(i==0)return {-.673f,.321f,.071f,2};
    if(i==1)return {-.215f,.29f,-.043f,1};
    return {.247f,.256f,.113f,3};
}
}
HD float toGully(float z){return fminf(fabsf(z-frontGully),fabsf(z-backGully));}
// Fire, rising steam, window glow and sound follow one service clock.
HD float busy(float h){
    return smooth(3.75f,4.23f,h)*smooth(8.74f,8.0f,h)
         + smooth(10.15f,11.07f,h)*smooth(13.58f,12.72f,h)
         + smooth(16.05f,17.36f,h)*smooth(20.12f,19.22f,h);
}
// Keep the footprint on the flour board aligned with the baked roll
// while using a single analytic contact ellipse instead of a shadow mesh.
HD V bunAt(int j){
    return V(35.05f+.401f*(j%3)+.027f*sinf(j*11.f),21.806f,-28.156f+.426f*int(j/3)+.025f*cosf(j*7.11f));
}
HD int court(int style){return style==0?Standard:style==1?Azurite:Chronos;}
HD float density(int k){
    if(k==Clover)return .47f;
    return k==Wool?2.4f:k==Hide?2.1f:k==Lime||k==Boards?.36f:k==Brickwork?.72f:.98f;
}
// UV finishes use a six-bit tag. Reserve the upper four values for the
// separate river sheet. Medium and swatch IDs are sampler indices only.
constexpr int fishFirst=60,fishCount=4;
HD bool scales(int id){return id>=fishFirst&&id<fishFirst+fishCount;}
static_assert(Count<=fishFirst && fishFirst+fishCount==64 && Total-Count==36);
HD int index(V p){return int(p.x*4)+4*int(p.y*4)+16*int(p.z*4);}
HD V decode(V p){
    p=p*4;
    return V(p.x-int(p.x),p.y-int(p.y),p.z-int(p.z));
}
HD Paint encode(int k,V a){
    V code(float(k&3),float((k>>2)&3),float(k>>4));
    return Paint((code+lo(hi(a,V(0)),V(1-1.f/4194304)))*.25f,IgnisSilk);
}
HD bool mapped(int k){return k<Oak||(k>=Relief&&k<=FieldMap);}
HD int response(int k){
    if(k==Clover)return Leaf;
    if(k==HallCycle||k==Homeward||k==Fortis||k==FieldMap)return Plain;
    if(k==Windrose)return Stone;
    if(k==Relief)return Gilt;
    if(k==Door||k==Oak||k==Walnut||k==Boards)return Wood;
    if(k==Lime)return Wall;
    if(k==Limestone)return Stone;
    if(k==Brickwork)return Brick;
    if(k==TileRoof)return Shingle;
    return Fabric;
}
HD float pack(float u,float v){
    return float(int(.5f+2047*sat(u))+2048*int(.5f+2047*sat(v)))/4194304;
}
HD V unpack(float c){int i=int(c*4194304);return V(float(i&2047),float(i>>11),0)*(1.f/2047);}
HD V project(int k,V p,V n){
    if(k==Clover)return V(.93f*p.x+.367f*p.z,.93f*p.z-.367f*p.x,0)*density(k);
    bool horizontal=fabsf(n.y)>fmaxf(fabsf(n.x),fabsf(n.z));
    float u=horizontal||fabsf(n.x)<fabsf(n.z)?p.x:p.z;
    float v=horizontal?p.z:-p.y;
    if(k==Oak||k==Walnut){
        if(!horizontal&&k==Walnut)return V(v*.661f,u*1.18f,0);
        return V(u*.715f,v*1.21f,0);
    }
    if(k==Boards)return V(p.x*.252f,(p.z-16.07f+.1635f)/(8*.327f),0);
    if(k==TileRoof)return V(p.z*.39f,-p.y*.69f,0);
    float scale=k==Lime?.345f:k==Wool?2.4f:k==Hide?2.1f:k==Damask?.97f:
                k==Brickwork?.694f:.93f;
    return V(u*scale,v*scale,0);
}
}
