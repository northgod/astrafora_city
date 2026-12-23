#pragma once
// A single, continuous walk. A short box filter softens corners while keeping
// the camera between the jambs. No jumps, even on the landing or at handover.
namespace city::ignis {
inline const V path[]={
    {59.72f,0,42.8f},{55,0,42.8f},{55,0,19.5f},{0,0,19.5f},
    {0,0,13.8f},{31,0,13.8f},{31,0,9.46f},{37.53f,0,9.46f},
    {38.48f,0,8.16f},{38.48f,0,1.5f},{42,0,1.5f}};
inline float distance(){
    float d=0;for(int i=1;i<int(std::size(path));i++)d+=len(path[i]-path[i-1]);
    return d;
}
constexpr float start=4.4f,pace=1.62f;
inline float duration(){return start+distance()/pace+4.f;}
inline V alongPath(float d){
    for(int i=1;i<int(std::size(path));i++){
        float l=len(path[i]-path[i-1]);
        if(d<=l)return mix(path[i-1],path[i],sat(d/l));
        d-=l;
    }
    return path[std::size(path)-1];
}
inline V eyeAt(float d){
    float half=std::clamp(fminf(d,distance()-d),0.f,.35f);
    V a=(alongPath(d-half)+alongPath(d)*2+alongPath(d+half))*.25f;
    a.y=floorY(a)+1.6f;return a;
}
inline Camera tour(float seconds){
    float d=(seconds-start)*pace;
    V a=eyeAt(d),v=unit(eyeAt(d+1.88f)-eyeAt(d-.66f));
    if(d<1){
        float t=pi*smooth(.57f,4.24f,seconds);
        v={cosf(t),.055f-.127f*sinf(t),sinf(t)};
    }else if(d>distance()-1.2f){
        v=unit(mix(side(),V(.17f,.374f,-1.f),smooth(distance()-1,distance()+4,d)));
    }else{
        // A glance into the hall when the first tables come into view.
        float g=smooth(119.3f,124.58f,d)*(1-smooth(130.f,135.f,d));
        v=unit(v-along(.65f*g)+up(.145f*g));
    }
    return {world(a),world(a+v),68};
}
inline float opening(float seconds){
    return smooth(start+.46f,start+1.46f,seconds)*(1-smooth(start+4.78f,start+5.98f,seconds));
}
inline float terraceApproach(float t){
    float remaining=distance()-(t-start)*pace;
    return smooth(6.f,3.55f,remaining);
}
inline rain::Take take(float seconds,double hour=18.48){
    auto a=bakery::shot(0,hour+seconds/3600.);
    a.camera=tour(seconds);a.time+=seconds;
    return a;
}
// In the test process the CPU BVH initially holds all movable triangles
// at rest. Its extended bounds cover the same range of motion as the GPU.
inline void poseTerrace(Mesh& mesh,float opening,float seconds=-1){
    open[terraceDoor]=opening;
    terrace::Gait gait(seconds);
    for(const auto& part:mesh.parts){
        if(part.rig<int(mesh.rigs.size()))continue;
        const auto& h=mesh.hands.at(part.rig-mesh.rigs.size());
        if(h.door!=terraceDoor&&(h.door>terrace::firstPart||h.door<=terrace::firstPart-terrace::count))continue;
        auto pose=h.door==terraceDoor?h.at(0,opening):gait.part[terrace::firstPart-h.door];
        auto& tri=mesh.tris.at(part.index);
        tri.a=pose.point(part.a);
        tri.e=pose.hidden?V():pose.vector(part.e);
        tri.f=pose.hidden?V():pose.vector(part.f);
    }
}
inline void checkWalk(Mesh& mesh){
    auto require=[](bool ok,const char* what){if(!ok)throw std::runtime_error(what);};
    float e=0;
    for(int step=0;step<=int(duration()*60);step++){
        float t=step/60.f;open[0]=opening(t);
        open[terraceDoor]=terraceApproach(t);
        auto c=tour(t);V p=local(c.eye);
        if(!inside(p))printf("blocked at %.3f s: %.4f %.4f %.4f\n",t,p.x,p.y,p.z);
        require(inside(p),"Path blocked");
        e=fmaxf(e,fabsf(p.y-floorY(p)-1.6f));
        require(len(c.look-c.eye)>.96f,"Look direction");
    }
    require(e<.001f,"Eye height");
    for(int i=0;i<2;i++){
        V c=world({55,26,bedroom(i)-.2f});
        require(local(glide(c,across*4)).x<56.42f,"Closed door");
        open[i]=1;
        V a=glide(c,across*4);
        require(local(a).x>58.98f&&len(glide(a,-across*4)-c)<.003f,"Door return");
        require(local(glide(a,across*6)).x<61.6f,"Furniture clearance");
    }
    open[terraceDoor]=1;
    for(int s:{1,-1}){
        V eye=world(eyeAt(s==1?0:distance()));
        for(int j=1;j<int(std::size(path));j++){
            int i=s>0?j:int(std::size(path))-j-1;
            eye=glide(eye,world(path[i])-world(path[i-s]));
            require(len(flat(local(eye))-path[i])<.007f,"Out and back");
        }
    }
    open[0]=open[1]=open[terraceDoor]=0;
    require(!inside({31,22.4f,-10.5f})&&!inside({43.1f,22.4f,1.5f}),"Furniture or rail");
    // The terrace is fully open when the walk reaches the threshold.
    poseTerrace(mesh,1);
    int probes=0;
    for(float d=0;d<distance();d+=.125f){
        V p=eyeAt(d),a=world(p);
        if(p.x>56.17f&&p.x<56.63f&&p.z>41)continue;
        float hit=0;
        bool floor=!mesh.clear(a,a-up(2.15f),hit)&&fabsf(hit-1.60f)<.236f;
        bool head=mesh.clear(a-up(1.13f),a+up(.224f),hit);
        if(!floor||!head)printf("Obstruction: d %.2f at %.2f %.2f %.2f floor %d clear %d\n",d,p.x,p.y,p.z,int(floor),int(head));
        require(floor&&head,"Walk intersects rendered mesh");
        ++probes;
    }
    poseTerrace(mesh,0);
    printf("IGNIS: %d rendered floor and headroom probes\n",probes);
    printf("IGNIS: %d rooms, 2 furnished, %d places, %.2f m in %.2f s, height error %.6f m, return OK\n",
           int(std::size(wings))*4*26,int(std::size(columns)*std::size(rows))*32,distance(),duration(),e);
}
struct Still {const wchar_t* name;V eye,look;float lens;double hour;};
inline const Still views[]={
    {L"alvina",{57.04f,26,42.8f},{60.55f,25.66f,43},68,7.35},
    {L"leticia",{57.04f,26,46.4f},{60.55f,25.66f,46.6f},68,7.35},
    {L"window",{61.63f,26,43},{62.63f,26.095f,42.895f},36,7.35},
    {L"hallway",{54.961f,26,38.438f},{55.318f,25.942f,47.632f},64,21.5},
    {L"stairs",{55,26,27.9f},{55,22.84f,19.41f},68,18.48},
    {L"gallery",{51.3f,22.4f,19.285f},{36,22.56f,19.89f},66,17.5},
    {L"reception",{3.88f,22.4f,13.52f},{-1.21f,23.58f,21},73,18.48},
    {L"supper",{31,22.48f,10.79f},{31.6f,23.987f,-6.71f},74,18.48},
    {L"hearth",{35.66f,22.48f,8.25f},{dining::flameX,23.05f,dining::fireZ},66,19.42},
    {L"balcony",{42,22.4f,1.458f},{42.17f,22.77f,.458f},67,18.55},
    {L"courtyard",{.57f,21.7f,-19.6f},{.4f,28.153f,12.44f},69,16.75},
    {L"ignis",{-9.21f,92.59f,-111.21f},{0,23.55f,28.2f},58,8.11},
    {L"trunk",{59.3f,25.906f,46.636f},{58.08f,25.12f,47.51f},58,18.5},
    {L"desk",{58.347f,25.848f,42.879f},{59.97f,25.571f,44.557f},71,7.35},
    {L"pair",{55.203f,26,44.727f},{56.4f,25.937f,46.34f},78,21.5},
    {L"lights",{60.09f,25.78f,43.12f},{56.4f,25.65f,42.88f},71,21.32}
};
#include "departure.hpp"
#include "practice_study.hpp"
#include "common_study.hpp"
#include "textile_study.hpp"
#include "office_study.hpp"
#include "kitchen_study.hpp"
#include "refectory_study.hpp"
#include "interior_study.hpp"
#include "terrace_study.hpp"
#include "arrival_study.hpp"
#include "wash_study.hpp"
// Render the same shot at the mixer's native 10 ms cadence. One stream
// across every doorway preserves the tails. No footsteps on a camera dolly.
inline void soundTrack(const std::filesystem::path& name,bool school=false,int fixedGate=-1,bool rehearsal=false,bool lounge=false,bool duty=false,bool kitchen=false,bool balcony=false){
    if(std::filesystem::exists(name))throw std::runtime_error("Use a new WAV path");
    lane::Sounds bank;lane::Mixer m(bank);
    if(!m.prepareHeadphones())throw std::runtime_error("HRTF unavailable");
    auto scene=take(0,(kitchen||duty)?beforeDawn:(rehearsal||lounge)?17.85:school?7.35:18.48);
    float total=fixedGate>=0?12.f:kitchen?breakfastTime:duty?dutyTime:lounge?commonTime:rehearsal?practiceTime():school?morningTime():duration();
    // Same microphone and event phases. No hinge cue on a stationary door.
    if(fixedGate>=0)m.lastGate=float(fixedGate);
    if(balcony){scene=terrace::shot(0);total=terrace::duration;}
    daybook::prepare(scene);
    int count=int(ceilf(total*100));
    int bytes=count*lane::block*4;
    std::ofstream out(name,std::ios::binary);
    out.exceptions(std::ios::badbit|std::ios::failbit);
    auto u=[&](unsigned n,int size=4){out.write(reinterpret_cast<const char*>(&n),size);};
    out<<"RIFF";u(36+bytes);out<<"WAVEfmt ";u(16);u(1,2);u(2,2);
    u(lane::rate);u(lane::rate*4);u(4,2);u(16,2);out<<"data";u(bytes);
    int peak=0;
    for(int i=0;i<count;i++){
        float seconds=i*.01f;
        auto q=lane::listener(balcony?terrace::camera(seconds):kitchen?breakfastCamera(seconds):duty?dutyCamera(seconds):lounge?commonCamera(seconds):rehearsal?practiceCamera(seconds):school?morning(seconds):tour(seconds),scene.observation,true,scene.time+seconds);
        q.hour+=seconds/3600.;q.citySound=q.headphones=true;
        q.dormDoor=(kitchen||lounge||duty)?0:opening(seconds);
        if(balcony){
            q.dormDoor=0;
            q.terraceDoor=terrace::openingAt(seconds);q.meeting=seconds;
        }else if(!(kitchen||lounge||duty||school||rehearsal)&&fixedGate<0)
            q.terraceDoor=terraceApproach(seconds);
        if(duty){q.officeFront=dutyOpening(officeEntry,seconds);q.officeRear=dutyOpening(officeExit,seconds);}
        if(lounge)q.commonLeaf=commonOpening(seconds);
        if(school)q.gate=gateAt(seconds);
        if(rehearsal)q.practiceDoor=studioOpening(seconds);
        if(fixedGate>=0){
            q.camera=fixedOut({.36f,22.4f,16.63f},{0,22.137f,11.31f},63);
            q.dormDoor=0;
            q.gate=float(fixedGate);
        }
        lane::PCM samples;
        m.render(q,samples);
        for(int j=0;j<lane::block;j++){
            float t=seconds+j/float(lane::rate);
            float edge=smooth(0,.22f,t)*(1-smooth(total-.4f,total,t));
            for(int k:{j*2,j*2+1}){
                samples[k]=short(std::lround(samples[k]*edge));
                peak=std::max(peak,abs(int(samples[k])));
            }
        }
        out.write(reinterpret_cast<const char*>(samples.data()),sizeof(samples));
    }
    out.close();
    if(peak<120||peak>32700)throw std::runtime_error("Check dorm recording level");
    if(balcony){
        if(m.calls!=1||m.tolls!=terrace::strikes)throw std::runtime_error("Terrace cue count");
        printf("TERRACE one call and %d chimes\n",m.tolls);
    }
    printf("IGNIS 48 kHz HRTF: %d blocks, peak %.5f\n",count,peak/32768.f);
}
inline void film(int w,int spp,const std::filesystem::path& dir,bool quick,int fps){
    avenue::output(w,spp,dir);
    int n=quick?int(std::size(views)):int(ceilf(duration()*fps));
    for(int i=0;i<n;i++){
        float t=quick?0.f:i/float(fps);
        auto a=take(t,quick?views[i].hour:18.48);
        if(quick)a.camera={world(views[i].eye),world(views[i].look),views[i].lens};
        if(quick||i==0)daybook::prepare(a);
        rain::skyClock=a.observation;
        open[0]=quick?(i+1==n?1.f:0.f):opening(t);
        open[terraceDoor]=quick?0.f:terraceApproach(t);
        open[1]=quick&&i+2==n?1.f:0.f;
        if(quick)refreshDoors();
        std::wstring name=quick?views[i].name:std::to_wstring(i);
        if(quick&&i+2<n)a.write(dir/(name+L".rain"));
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(name+L".png")).wstring());
    }
}
}
