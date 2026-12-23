#pragma once
namespace city::bookshop {
inline void check(Mesh& mesh){
    int faults=0,probes=0,parts[Count]{};
    const Front& shop=heroFront[Bindery];
    if(fabsf(shop.width-9.94f)>.01f)throw std::runtime_error("Bookshop address");
    auto bad=[&](const char* cause,V p,float t){
        V q=p-at({});
        if(faults++<16)printf("BOOKSHOP %s %.3f %.3f %.3f at %.3f\n",cause,dot(q,rightOf(shop.f)),q.y,dot(q,shop.f),t);
    };
    auto clear=[&](V p,V q){float t=0;if(!mesh.clear(p,q,t))bad("blocked",p,t);};
    for(auto& h:mesh.hands)if(h.door==tag){
        int k=int(h.initial);
        if(!h.visibilityOnly||h.first>=h.end||k<0||k>=Count)throw std::runtime_error("Bookshop frame");
        ++parts[k];
        for(int j=0;j<1440;j++){
            bool day=j>=480&&j<1080,expected[]={!day,day,day&&j<780,day&&j>=780};
            if(state(h,j/60.f).hidden==expected[k])throw std::runtime_error("Bookshop hours");
        }
    }
    for(int i:parts)if(i!=1)throw std::runtime_error("Bookshop shift");
    auto closed=[&](){
        for(float x:{-3.26f,-1.155f,.87f,2.895f}){
            float t=0;auto p=at({x,1.46f,.494f});
            if(mesh.clear(p,p-shop.f,t))bad("shutter",p,t);
        }
    };
    closed();
    // Test the rest BVH with only the closed gate masked. Stock, door leaf,
    // tables and both arrangements of the sewing desk remain solid here.
    struct Mask {
        Mesh& mesh;std::vector<std::pair<int,V>> hidden;
        ~Mask(){for(auto& q:hidden)mesh.tris[q.first].e=q.second;}
    };
    {
        Mask day{mesh,{}};
        for(auto& part:mesh.parts)if(part.rig>=int(mesh.rigs.size())){
            const auto& h=mesh.hands.at(part.rig-mesh.rigs.size());
            if(h.door==tag&&int(h.initial)==Shut){
                auto& e=mesh.tris.at(part.index).e;day.hidden.emplace_back(part.index,e);e=V();
            }
        }
        auto walk=[&](float x,float z,float a,float b,float radius){
            for(int i=-2;i<=2;i++){
                V prev;
                for(int j=0;j<=72;j++){
                    float u=x+(a-x)*j/72+(x==a?i*radius*.5f:0),v=z+(b-z)*j/72+(z==b?i*radius*.5f:0);
                    V p=at({u,0,v});
                    float t=0;
                    if(mesh.clear(p+up(.192f),p-up(.211f),t)||fabsf(t-.192f)>.032f)bad("floor",p,t);
                    clear(p+up(.072f),p+up(2.018f));++probes;
                    if(j)for(float y:{.14f,.905f,1.744f})clear(prev+up(y),p+up(y));
                    prev=p;
                }
            }
        };
        walk(-3.26f,.644f,-3.26f,-6.41f,.53f); // entry to used books
        walk(-3.26f,-1.46f,1.26f,-1.46f,.465f);
        walk(1.027f,-1.46f,1.027f,-4.208f,.432f);
        walk(-3.26f,-4.208f,3.8f,-4.208f,.386f);
        walk(-.21f,-4.208f,-.21f,-6.39f,.461f);
        walk(-3.26f,-6.39f,3.8f,-6.39f,.436f);
        for(int i=estuary::firstBookshop;i<estuary::firstBookcourt;i++){
            auto c=estuary::take(i).camera;
            clear(c.eye,c.eye+unit(c.look-c.eye)*.493f);
            for(V d:{shop.f,rightOf(shop.f),up()})for(float s:{-.165f,.165f})clear(c.eye,c.eye+d*s);
        }
    }
    closed();
    lane::Sounds samples;
    auto listen=[&](V ear,float hour,bool expected){
        auto mixer=std::make_unique<lane::Mixer>(samples);
        lane::Listener q{};q.citySound=true;q.hour=hour;q.camera.eye=at(ear);
        mixer->tick=178;mixer->bookRoom(q);
        int heard=0;
        for(auto& v:mixer->voices)if(v.clip){
            if(v.clip->wave.empty()||len(v.pos-q.camera.eye)>.015f||v.level<=0)throw std::runtime_error("Bookshop sound");
            ++heard;
        }
        if(heard!=int(expected))throw std::runtime_error("Bookshop sound schedule");
    };
    listen({1.53f,1.09f,-5.19f},10,true);listen(sewingDesk,13,true);listen(sewingDesk,18,false);
    listen({2.68f,1.54f,.1f},14,false);listen({2.68f,4.54f,-5.23f},14,false);
    printf("BOOKSHOP %d floor and clearance probes, %zu views, 1440 minutes, 5 sounds, %d faults\n",
        probes,std::size(estuary::bookshopStops),faults);
    fflush(stdout);if(faults)throw std::runtime_error("Bookshop access");
}
}
