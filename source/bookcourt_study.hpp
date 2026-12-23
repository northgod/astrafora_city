#pragma once
namespace city::bookcourt {
inline void check(Mesh& mesh){
    int probes=0,faults=0,parts[6]{};
    auto bad=[&](const char* why,V p,float hit){
        V q=northgate::local(p);
        if(++faults<=16)printf("BOOKCOURT %s at gate (%.3f %.3f %.3f), t=%.4f\n",why,q.x,q.y,q.z,hit);
    };
    auto clear=[&](V a,V b){float t=0;if(!mesh.clear(a,b,t))bad("blocked",a,t);};
    for(auto& h:mesh.hands)if(h.door==tag){
        int k=int(h.initial);
        if(!h.visibilityOnly||h.first>=h.end||k<0||k>=6)throw std::runtime_error("Book court part");
        ++parts[k];
        for(int j=0;j<1440;j++){
            bool day=j>=(k/2==Foundry?420:480)&&j<(k/2==Library?1200:1020);
            if(state(h,j/60.f).hidden==(day==(k%2==0)))throw std::runtime_error("Book court hours");
        }
    }
    // One open and one shut group per door, plus the embers on the foundry shift.
    for(int k=0;k<6;k++)if(parts[k]!=(k==Foundry*2?2:1))throw std::runtime_error("Book court schedule");
    auto closed=[&](){
        for(int i=0;i<Yard;i++)for(float x:{-.717f,.717f}){
            float t=0;V p=at(i,{x,1.41f,-.573f});
            if(mesh.clear(p,p+axisZ(i),t))bad("door missing",p,t);
        }
    };
    closed();
    struct Mask {
        Mesh& mesh;std::vector<std::pair<int,V>> hidden;
        ~Mask(){for(auto& q:hidden)mesh.tris[q.first].e=q.second;}
    };
    {
        Mask day{mesh,{}};
        for(auto& part:mesh.parts)if(part.rig>=int(mesh.rigs.size())){
            const auto& h=mesh.hands.at(part.rig-mesh.rigs.size());
            if(h.door==tag&&int(h.initial)%2==1){
                auto& e=mesh.tris.at(part.index).e;day.hidden.emplace_back(part.index,e);e=V();
            }
        }
        auto walk=[&](int i,float x,float z,float u,float v,float radius){
            int before=faults;
            int count=1+int((fabsf(x-u)+fabsf(z-v))*9);
            for(int k=-2;k<=2;k++){
                V prev;
                for(int j=0;j<=count;j++){
                    float a=x+(u-x)*j/count+(x==u?k*radius*.5f:0);
                    float b=z+(v-z)*j/count+(z==v?k*radius*.5f:0);
                    V p=i==Yard?northgate::floor(a,b):approach(i,a,b);
                    float hit=0;
                    if(mesh.clear(p+up(.21f),p-up(.28f),hit)||fabsf(hit-.21f)>.057f)bad("floor",p,hit);
                    clear(p+up(.083f),p+up(2.026f));++probes;
                    if(j)for(float y:{.112f,.883f,1.764f})clear(prev+up(y),p+up(y));
                    prev=p;
                }
            }
            if(before!=faults)printf("BOOKCOURT route %d (%.2f %.2f) to (%.2f %.2f) faults %d\n",i,x,z,u,v,faults-before);
        };
        // Pass the existing low wall of the letter court on the printer's side.
        walk(Yard,-36,142,-39.75f,142,.46f);
        walk(Yard,-39.75f,142,-39.75f,151.5f,.46f);
        walk(Yard,-39.75f,151.5f,-46.68f,151.5f,.46f);
        walk(Yard,-46.68f,151.5f,-46.68f,161,.46f);
        walk(Yard,-46.68f,161,-82.5f,161,.46f);
        walk(Yard,-82.5f,161,-82.5f,135.5f,.46f);
        walk(Yard,-82.5f,154.5f,-84.6f,154.5f,.46f);
        walk(Yard,-95.8f,135.5f,-76.5f,135.5f,.46f);
        for(int i=0;i<Yard;i++){
            if(i!=Library)walk(Yard,sites[i].x,135.5f,sites[i].x,134.4f,.46f);
            walk(i,0,toe,0,i==Library?4.44f:6.392f,.64f);
        }
        for(float t:{-1.f,1.f}){
            walk(Library,0,2.29f,3.549f*t,2.29f,.421f);
            walk(Library,3.549f*t,2.29f,3.549f*t,9.918f,.383f);
            walk(Library,0,9.918f,8.613f*t,9.918f,.41f);
            walk(Library,5.342f*t,9.918f,5.342f*t,4.269f,.379f);
        }
        walk(InkMill,-4.329f,2.675f,4.329f,2.675f,.42f);
        walk(Foundry,-4.323f,2.18f,4.351f,2.18f,.411f);
        walk(Foundry,0,6.188f,-2.62f,6.188f,.416f);
        for(int i=estuary::firstBookcourt;i<estuary::firstCare;i++){
            auto c=estuary::take(i).camera;
            clear(c.eye,c.eye+unit(c.look-c.eye)*.494f);
            for(V d:{side(),up(),along()})for(float s:{-.154f,.154f})clear(c.eye,c.eye+d*s);
        }
    }
    closed();
    lane::Sounds samples;
    for(int i=0;i<2;i++)for(int j=0;j<4;j++){
        auto mixer=std::make_unique<lane::Mixer>(samples);
        lane::Listener q{};q.citySound=j!=3;q.hour=j==1?17:10;
        q.camera.eye=at(j==2?Library:i,i==0?V(3.26f,1.066f,4.42f):V(3.052f,1.152f,4.231f));
        mixer->tick=i==0?178:91;mixer->bookCourt(q);
        int heard=0;
        for(auto& v:mixer->voices)if(v.clip){
            if(v.clip->wave.empty()||len(v.pos-q.camera.eye)>.015f||v.level<=0)throw std::runtime_error("Book court sound");
            ++heard;
        }
        if(heard!=int(j==0))throw std::runtime_error("Book court sound schedule");
    }
    printf("BOOKCOURT %d floor and clearance probes, %zu views, 1440 minutes, 8 sounds, %d faults\n",
           probes,std::size(estuary::courtBookStops),faults);
    if(faults)throw std::runtime_error("Book court geometry");
}
}
