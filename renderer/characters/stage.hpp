#pragma once
#include "geometry.hpp"
#include <sstream>
#include <string>
namespace scarlet_actor {
inline void requireShot(bool ok){
    if(!ok)throw std::runtime_error("Invalid actor shot or pose index");
}
// Probe the actual static street beneath the low part of the posed soles.
// Preserve the actor's height above its own plane, including running flight.
// The transform is rigid. A slope can still leave one heel clear.
inline void groundActor(Placement& at,const Model& model){
    const float base=city::height(at.x,at.z);
    const float lowest=model.tree[0].low.y+1e-6f;
    float shift=-1e9f;
    int probes=0;
    for(V v:model.p){
        if(v.y>lowest+.035f)continue;
        V q(at.x+at.cosine*v.x+at.sine*v.z,base,at.z+at.cosine*v.z-at.sine*v.x);
        float dist=0;
        if(street->clear(q+up(.12f),q-up(.12f),dist))continue;
        shift=fmaxf(shift,.12f-dist-(v.y-lowest));probes++;
    }
    if(!probes||fabsf(shift)>.095f)throw std::runtime_error("Cannot seat actor on street");
    at.y=base+shift;
    printf("Ground %d probes, offset %.3f mm, flight %.3f mm\n",probes,1000*shift,1000*lowest);
}
inline void run(int argc,wchar_t** argv){
    // One row per camera sample. All references are explicit; no clock advances on a cut.
    namespace fs=std::filesystem;
    if(argc<5||argc>4+capacity)
        throw std::runtime_error("Use --actors shots.txt new-directory actor1.sca [actor2.sca ...]");
    std::ifstream shots{fs::path(argv[2])};
    requireShot(bool(shots));
    std::vector<Asset> assets;
    for(int i=4;i<argc;i++)assets.emplace_back(fs::path(argv[i]));
    const fs::path output(argv[3]);
    if(!fs::create_directory(output))throw std::runtime_error("Choose a new actor capture directory");
    Model models[capacity];
    int sequence=0;
    try{
        std::string line;
        while(std::getline(shots,line)){
            if(line.empty()||line[0]=='#')continue;
            std::istringstream in(line);
            Camera camera{};int width,samples,count;float dusk,time;
            auto& e=camera.eye;auto& l=camera.look;
            requireShot(bool(in>>width>>samples>>dusk>>time>>e.x>>e.y>>e.z>>l.x>>l.y>>l.z>>camera.fov>>count));
            requireShot(width>=320&&width<=6144&&samples>0&&samples<=1024&&dusk>=0&&dusk<=1&&
               time>=0&&time<1e6f&&len(e-l)>.01f&&len(cross(e-l,up()))>.0001f&&len(e)<1e5f&&len(l)<1e5f&&
               camera.fov>1&&camera.fov<140&&count>=0&&count<=capacity);
            Placement set[capacity]{};
            int used=0;
            for(int j=0;j<count;j++){
                int index,frame,ground;V p;float yaw;
                requireShot(bool(in>>index>>frame>>p.x>>p.y>>p.z>>yaw>>ground));
                requireShot(ground==0||ground==1);
                requireShot(index>=0&&index<int(assets.size())&&len(p)<1e5f&&fabsf(yaw)<1e5f);
                int slot=0;
                while(slot<used&&(models[slot].asset!=index||models[slot].frame!=frame))slot++;
                if(slot==used){
                    models[slot].evaluate(assets[index],index,frame,slot);used++;
                }
                const float r=yaw*.0174532925199433f;
                set[j]={slot,p.x,p.y,p.z,cosf(r),sinf(r)};
                if(ground)groundActor(set[j],models[slot]);
                printf("Actor %d pose %d / %zu triangles at %.4f %.4f %.4f yaw %.3f\n",
                      index,frame,models[slot].faces.size(),p.x,set[j].y,p.z,yaw);
            }
            std::string extra;requireShot(!(in>>extra));
            place(set,count);
            wchar_t name[32];swprintf_s(name,L"%04d.png",++sequence);
            shoot(camera,width,width*9/16,samples,dusk,time,(output/name).wstring());
        }
        requireShot(sequence>0&&!shots.bad());
    }catch(...){clear();throw;}
    clear();
}
}
