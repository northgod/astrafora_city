#pragma once
namespace city::imprint {
inline void check(Mesh& mesh){
    int faults=0,probes=0,actors=0,parts[PartCount]{};
    auto bad=[&](const char* why,V p,float t){
        V d=p-base();
        if(faults++<14)printf("PRESS %s at %.3f %.3f %.3f t=%.3f\n",why,dot(d,X),d.y,dot(d,Z),t);
    };
    auto clear=[&](V p,V q){
        float t=0;if(!mesh.clear(p,q,t))bad("blocked",p,t);
    };
    for(auto& h:mesh.hands)if(h.door==dayTag||h.door==peopleTag){
        int k=int(h.initial);bool staff=h.door==peopleTag;
        if(!h.visibilityOnly||h.first>=h.end||k<0||k>=PartCount)throw std::runtime_error("Press binding");
        if(staff)++actors;else ++parts[k];
        for(int i=0;i<1440;i++){
            bool day=i>=420&&i<1080;
            bool expected[]={!day,day,i>=420&&i<540,i>=780&&i<1080};
            if(state(h,i/60.f,true).hidden==expected[k]||state(h,i/60.f,false).hidden!=(staff||!expected[k]))
                throw std::runtime_error("Press hours");
        }
    }
    if(parts[Boards]!=6||parts[Open]!=7||parts[Delivery]!=1||parts[Bind]!=1||actors!=3)
        throw std::runtime_error("Press schedule");
    // clear() tests rest geometry, including the CLOSED shutters. Select
    // the same visibility as the viewer for this inspection, then restore.
    std::vector<int> shutters;
    for(auto& p:mesh.parts){
        if(p.rig<int(mesh.rigs.size()))continue;
        auto& h=mesh.hands.at(p.rig-mesh.rigs.size());
        if(h.door==dayTag&&int(h.initial)==Boards)shutters.push_back(p.index);
    }
    auto doorway=[&](){
        for(float x:{-7.6f,0.f,7.6f}){
            float t=0;V p=at({x,1.57f,-.36f});
            if(mesh.clear(p,p+Z*.783f,t))bad("unshuttered at night",p,t);
        }
    };
    doorway();
    struct Mask {
        Mesh& mesh;std::vector<std::pair<int,V>> hidden;
        Mask(Mesh& m,const std::vector<int>& faces):mesh(m){
            hidden.reserve(faces.size());
            for(int i:faces){auto& e=mesh.tris.at(i).e;hidden.emplace_back(i,e);e=V();}
        }
        ~Mask(){for(auto& q:hidden)mesh.tris[q.first].e=q.second;}
    };
    {
        Mask daylight(mesh,shutters);
        auto lane=[&](float x,float z,float u,float w){
            for(int i=-3;i<=3;i++){
                V prev{};
                for(int j=0;j<=120;j++){
                    float a=x+(u-x)*j/120+(x==u?i*.255f:0);
                    float b=z+(w-z)*j/120+(z==w?i*.255f:0);
                    V p=approach(a,b);
                    float t=0;
                    if(mesh.clear(p+up(.215f),p-up(.24f),t)||fabsf(.215f-t)>.045f)bad("floor",p,t);
                    clear(p+up(.079f),p+up(2.105f));++probes;
                    if(j)for(float h:{.157f,.834f,1.704f})clear(prev+up(h),p+up(h));
                    prev=p;
                }
            }
        };
        lane(0,-16,0,1.64f);lane(-8.6f,1.622f,8.6f,1.622f);
        for(float x:{-5.806f,3.184f})lane(x,1.625f,x,x<0?3.994f:4.127f);
        lane(-2.478f,1.625f,-2.478f,rearAisle);
        lane(-8.42f,rearAisle,8.42f,rearAisle);
        for(float x:{-7.6f,7.6f})lane(x,-.561f,x,2.89f);
        for(int i=estuary::firstPress;i<estuary::firstBookshop;i++){
            auto c=estuary::take(i).camera;clear(c.eye,c.eye+unit(c.look-c.eye)*.684f);
            // A short ray alone misses a lens buried in a wide brick pier.
            for(V d:{X,Z,up()})for(float s:{-.29f,.29f})clear(c.eye,c.eye+d*s);
        }
    }
    doorway();
    lane::Sounds samples;
    auto sound=[&](V ear,float hour,int beat,int expected){
        auto mixer=std::make_unique<lane::Mixer>(samples);
        lane::Listener q{};q.citySound=true;q.hour=hour;q.camera.eye=at(ear);
        mixer->tick=beat;mixer->printRoom(q);
        int heard=0;
        for(auto& v:mixer->voices)if(v.clip){
            if(v.clip->wave.empty()||len(v.pos-q.camera.eye)>.011f||v.level<=0)
                throw std::runtime_error("Press sound source");
            ++heard;
        }
        if(heard!=expected)throw std::runtime_error("Press sound schedule");
    };
    V type(-.39f,1.112f,3.77f),fold(7.273f,1.102f,4.473f);
    sound(type,8,91,1);sound(type,8,122,1);sound(type,18,122,0);sound({0,1.5f,-2},10,91,0);
    sound(fold,12,178,0);sound(fold,13,178,1);sound(fold,18,178,0);
    printf("PRESS %d floor and clearance probes, %zu views, %d people, 1440 minutes, 7 sounds, %d faults\n",
           probes,std::size(estuary::pressStops),actors,faults);
    fflush(stdout);if(faults)throw std::runtime_error("Printworks access");
}
}
