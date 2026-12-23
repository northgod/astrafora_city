#pragma once
// In city::, after field.hpp. x runs towards the school, z runs uphill.
// Heights are absolute. Keep this in step with tools/ignis/measure.py.
namespace ignis {
inline const V axis=-unit(flat(S::stairTop-S::ignis)),across=rightOf(-axis),datum=flat(S::ignis);
inline V world(V p){return datum+across*p.x+up(p.y)+axis*p.z;}
inline V local(V w){V d=w-datum;return {dot(d,across),d.y,dot(d,axis)};}
constexpr float hallY=20.8f,roomY=24.4f,bay=3.6f,firstBay=26.8f;
constexpr float bedroom(int i){return firstBay+bay*(4.5f+i);}
constexpr float hinge(int i){return bedroom(i)-.7f;}
namespace dining=loom::dining;
constexpr float columns[]={dining::centre-dining::pitch,dining::centre,dining::centre+dining::pitch};
constexpr float rows[]={dining::rear,dining::front};
// Atlas order is fixed. Offsets and sight sizes are in metres. Keep the
// moulding strength independent of picture size, like a cut-down timber rail.
enum class FrameTrim { Wood, Inlay, Stars };
struct HallPicture {
    int pierBay;
    float offset,height,width,rail;
    FrameTrim trim;
    constexpr float z()const{return dining::firstWindow+pierBay*dining::bayStep+offset;}
    constexpr float halfWidth()const{return .5f*width+(trim==FrameTrim::Stars?.228f:.214f)*rail;}
};
inline constexpr HallPicture hallPictures[]={
    // At the serving end, align the wheat with the basket of bread.
    {1,-.77f,4.36f,1.24f,.56f,FrameTrim::Inlay}, // baker
    {1, .86f,4.08f, .74f,.36f,FrameTrim::Wood},  // mill
    // Unhung bays 2 and 5 leave open plaster either side of these two solos.
    {3,-.07f,4.80f,1.91f,.81f,FrameTrim::Inlay}, // lilies
    // The stargazer looks up towards the smaller instrument at her left.
    {6,-.96f,4.88f, .87f,.41f,FrameTrim::Wood},  // armillary
    {4, .15f,4.19f,1.15f,.46f,FrameTrim::Wood},  // canal
    {6, .72f,4.18f,1.22f,.57f,FrameTrim::Stars}  // evening star
};
constexpr float seatStep=.65f, tableLength=16*seatStep;
constexpr int seatKey(int table,int place,float sign){return (place*17+table*13+(sign<0?9:0))%33;}
constexpr float seatOffset(int k){return .828f+.008f*(k%11)+(k%7==0?.219f:0);}
constexpr float seatZ(float row,int j){return row+(j-7.5f)*seatStep;}
// The first evening of chapter 5 is a separate set dressing, chosen before meshing.
inline bool welcome=false;
// Chapter 16 is a separate dressing. The everyday bench remains free.
inline bool expedition=false;
constexpr int diningService=-7;
// Four sets of cut flowers share the two stoneware jugs. A still export
// represents the autumn dinner. Live takes follow the same calendar as the sky.
constexpr int mantelBoughs(int season){return -8-season;}
constexpr bool isMantel(int group){return group<=mantelBoughs(0)&&group>=mantelBoughs(3);}
constexpr bool mealTime(double h){
    return (h>=6&&h<9)||(h>=11.5f&&h<14)||(h>=17.5f&&h<20.5f);
}
constexpr bool diningNow(double h,bool party){
    return party ? h>=17.5f&&h<20.5f : mealTime(h);
}
struct Wing {float x,z;};
constexpr Wing wing(int i){return {loom::waterworks::axisX(i),loom::waterworks::gableZ(i)};}
constexpr Wing wings[]={wing(0),wing(1),wing(2),wing(3),wing(4)};
static_assert(std::size(wings)==loom::waterworks::wingCount);
// Reserve just the actual intersecting background plots. Do not perturb
// the procedural RNG of the next lot, nor the addresses on the high street.
inline bool reserved(V base,V u,V v){
    V p=local(base);
    if(fabsf(p.x)>85||p.z< -40||p.z>110)return false;
    for(auto b:wings){
        V d=flat(base-world({b.x,0,b.z+32}));
        bool apart=false;
        for(V n:{across,axis,unit(u),unit(v)})
            apart|=fabsf(dot(d,n))>=fabsf(dot(u,n))+fabsf(dot(v,n))+7*fabsf(dot(n,across))+32*fabsf(dot(n,axis));
        if(!apart)return true;
    }
    return false;
}
// The same surveyed stones are used by the old long-distance camera and
// the new walker. Restrict the latter to the tested centre of the street.
constexpr int entrance=2,studio=3,commonDoor=4,officeEntry=5,officeExit=6,terraceDoor=7,doorCount=8;
inline float open[doorCount]{};
#include "terrace_plan.hpp"
inline const V spring{-5.15f,0,-8.42f};
#include "arrival_plan.hpp"
#include "wash_plan.hpp"
inline const V down=unit(flat(S::stairFoot-S::stairTop)),rail=rightOf(down);
inline const V post=mix(S::stairTop,S::stairFoot,15.5f/30)+rail*4.49f+up(1.2825f);
inline bool encounter=false;
constexpr int observer=-2;
constexpr float gateWidth=1.899f;
inline bool gateClear(V p,float a,float span=gateWidth){
    float t=pi*.5f*a;
    V d(-cosf(t),0,sinf(t)),r(fabsf(p.x)-span,0,p.z-12);
    return len(r-d*std::clamp(dot(r,d),0.f,span))>.316f;
}
#include "common_plan.hpp"
#include "office_plan.hpp"
#include "kitchen_plan.hpp"
#include "practice_plan.hpp"
inline bool approach(V p){
    float u=fabsf(p.x),z=p.z;
    if(u>=6.76f&&z> -22.4f&&z<8.35f)return arrival::underCover(p);
    if(z>=10.24f)return u<1.405f&&gateClear(p,open[entrance]);
    if(z>8.35f)return u<1.403f;
    if(z> -22.4f){
        if(u>6.76f||len(flat(p-spring))<2.313f)return false;
        if(u>4.51f&&z>5.4f)return false;
        if(u>5.24f&&z> -4.85f&&z<.87f)return false;
        if(u>4.76f&&z< -14.19f&&z> -19.76f)return false;
        return true;
    }
    V w=world(p);
    if(nearLine(w,S::ignis,S::stairTop)<3.25f)return true;
    if(nearLine(w,S::stairTop,S::stairFoot)<3.84f)return true;
    return nearLine(w,S::stairFoot,S::lane)<1.2f||nearLine(w,S::lane,S::shop)<1.2f||
           nearLine(w,S::shop,S::bakery)<1.2f;
}
inline float floorY(V p){
    if(p.x>=22&&p.x<=39&&p.z<=-22&&p.z>=-34)return washFloor(p.z);
    if(p.x< -21.88f&&p.x>=-40&&p.z>=-29&&p.z<=16)return hallY+matHeight(p);
    if(p.z<11.79f&&fabsf(p.x)<2.12f&&p.z>8.1f){
        float stair=hallY-.812f*sat((11.68f-p.z)/3.08f);
        return fmaxf(stair,terrain.floor(world(p)));
    }
    if(p.z<=8.35f&&fabsf(p.x)<21.6f){
        float x=fabsf(p.x),h=routeFloor(world(p));
        if(x>=arrival::lawnEdge&&x<=arrival::lawnBack&&fabsf(p.z-arrival::shortcut(x))<.55f)
            return h+arrival::grassHeight(x,p.z);
        return h+.022f*smooth(arrival::roseRadius*1.109f,arrival::roseRadius,len(flat(p)-arrival::meetingPoint));
    }
    if(p.z< -26)return routeFloor(world(p));
    int i=loom::waterworks::nearestWing(p.x);
    V q=loom::waterworks::drawing(p,i);
    if(baths::footprint(q))return baths::floorAt(q);
    if(i!=loom::waterworks::east&&fabsf(q.x-55)<1.53f&&q.z>=17.6f&&q.z<53.65f)
        return hallY+loom::waterworks::stairRise(q.z);
    return p.x>53.6f?hallY+loom::waterworks::stairRise(p.z):hallY;
}
inline bool clearOfLeaf(V p,int i,float a){
    float t=a*pi*.5f;
    V rel(p.x-56.4f,0,p.z-hinge(i)),dir(-sinf(t),0,cosf(t));
    return len(rel-dir*std::clamp(dot(rel,dir),0.f,.985f))>.235f;
}
// Coordinates below are clearances for the eye centre including a shoulder margin.
inline bool inside(V p){
    int wingId=loom::waterworks::nearestWing(p.x);
    V q=loom::waterworks::drawing(p,wingId);
    if(baths::footprint(q))return (wingId==loom::waterworks::east||loom::waterworks::level(p.y)>0)&&baths::walk(q);
    if(wingId!=loom::waterworks::east&&baths::approachBay(p,q,wingId))return true;
    if(p.x>=22&&p.x<=39&&p.z< -18.22f&&p.z>=-34)return scullery(p);
    float x=p.x,z=p.z;
    if(fabsf(x)<21.6f&&fabsf(x)>=6.76f&&z> -22.4f&&z<8.35f)return approach(p);
    if(x>5.31f&&x<15.68f&&z>14.98f&&z<18.53f)return inOffice(p);
    if(x< -5.95f&&x> -22.97f&&z>14.87f&&z<24.02f)return inCommon(p);
    if(x< -5.15f&&x>=-40&&z>=-29&&z<16&&(x< -21.9f||z>=12.62f))
        return westWing(p);
    if(z< -26||(z<12.61f&&fabsf(x)<7))return approach(p);
    if(z<14.4f&&fabsf(x)<2.34f&&!gateClear(p,open[entrance]))return false;
    if(z<13.54f&&fabsf(fabsf(x)-3.231f)<.68f)return false;
    if(x< -4.05f&&z>12&&z<13.55f)return false;
    auto box=[=](float l,float r,float a,float b){return x>=l&&x<=r&&z>=a&&z<=b;};
    if(z>26.65f&&x>53.6f){
        if(box(53.98f,56.06f,26.65f,52.43f)){
            for(int i=0;i<2;i++)if(!clearOfLeaf(p,i,open[i]))return false;
            return true;
        }
        for(int i=0;i<2;i++){
            float c=bedroom(i);
            if(!clearOfLeaf(p,i,open[i]))continue;
            if(box(56,56.86f,c-.41f,c+.02f))return true;
            if(!box(56.77f,61.59f,c-1.47f,c+1.47f))continue;
            if(z<c-.25f&&(x>59.13f||x<58.94f))return false;
            if(x<57.34f&&z>c+.34f)return false;
            if(i==0)return !(x>60.52f||box(58.15f,60.45f,c+.44f,c+2));
            return !(x>60.68f||box(57.46f,58.7f,c+.34f,c+2)||box(58.56f,60.64f,c+.86f,c+2));
        }
        return false;
    }
    if(box(54.07f,55.93f,18.5f,26.8f)||box(5,54.9f,18.53f,20.47f))return true;
    if(box(-5.2f,6,12.61f,23.36f))return arrival::inHall(p);
    if(box(5,39.4f,12.56f,14.98f)||box(29.85f,32.15f,11.17f,12.9f))return true;
    if(box(39.26f,40.58f,dining::doorZ-.85f,dining::doorZ+.85f)||box(40.47f,42.6f,-3.6f,4.6f))
        return terrace::clear(p,open[terraceDoor]);
    if(!box(22.67f,39.26f,-18.23f,11.44f))return false;
    if(x>dining::slabX-.32f&&fabsf(z-dining::fireZ)<dining::slabHalf+.32f)return false;
    for(float u:columns)for(float w:rows)
        if(fabsf(x-u)<1.54f&&fabsf(z-w)<5.5f)return false;
    return true;
}
inline V glide(V eye,V delta){
    V p=local(eye);
    int n=1+int(len(delta)/.045f);
    V a=side(dot(delta,across)/n),b=along(dot(delta,axis)/n);
    for(int j=0;j<n;j++){
        if(inside(p+a))p+=a;
        if(inside(p+b))p+=b;
    }
    p.y=floorY(p)+1.6f;
    return world(p);
}
#include "ignis_set.hpp"
#include "ignis_cat.hpp"
#include "terrace_cat.hpp"
}
