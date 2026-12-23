#pragma once
namespace city::haven {
inline void check(const Mesh& mesh){
    if(!enabled())throw std::runtime_error("Missing sea landing");
    int probes=0,faults=0,lamps=0;
    auto problem=[&](const char* why,V p,float t){
        if(faults++<36)printf("HAVEN %s %.3f %.3f %.3f -> %.4f\n",why,p.x,p.y,p.z,t);
    };
    for(int i=estuary::firstInn;i<estuary::firstFair;i++){
        auto c=estuary::take(i).camera;
        float t=0;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.43f,t)||riverbed::immersion(c.eye)>.01f)
            problem("Camera",V(float(i),0,0),t);
    }
    auto walk=[&](V p,float h=2.07f){
        float t=0;
        if(mesh.clear(point(p+up(.126f)),point(p-up(.264f)),t)||fabsf(.126f-t)>.049f)problem("Foot",p,t);
        if(!mesh.clear(point(p+up(.109f)),point(p+up(h)),t))problem("Head",p,t);
        probes++;
    };
    for(float z=40.1f;z<78.9f;z+=.4f){
        for(float dx:{-1.46f,-.81f,0.f,.81f,1.46f})
            walk({9.4f+dx,approach(9.4f+dx,z),z},2.72f);
        for(float h:{.42f,1.54f,2.59f}){
            V p(9.4f,approach(9.4f,z)+h,z);float t=0;
            if(!mesh.clear(point(p-side(1.46f)),point(p+side(1.46f)),t))problem("Axle",p,t);
        }
    }
    for(float dx:{-1.46f,-.83f,0.f,.83f,1.46f}){
        for(float x=15;x<49;x+=.32f)walk({x,exitGrade(x,55+dx),55+dx},2.72f);
        for(int i=0;i<32;i++){
            float u=pi*i/64.f,r=5.6f+dx,x=15-r*cosf(u),z=49.4f+r*sinf(u);
            walk({x,approach(x,z),z},2.72f);
        }
    }
    // The sign is beyond the turn of the old cart, the flue goes
    // all the way to the hearth and the benches sit on stone.
    for(float z=10.1f;z<19;z+=.25f)for(float dx:{-1.46f,0.f,1.46f}){
        float x=ports::road(ports::Sea,z)+dx;
        walk({x,ports::apron(ports::Sea,z),z},2.72f);
    }
    for(V p:{V(-13.91f,square,55.614f),V(29.71f,square,47.33f)})for(float s:{-1.f,1.f}){
        float t=0;
        V foot=p+side(s*.958f);
        if(mesh.clear(point(foot+up(.044f)),point(foot-up(.092f)),t)||fabsf(t-.044f)>.02f)
            problem("Bench",foot,t);
    }
    for(float y:{4.64f,5.61f,7.54f}){
        float t=0;V p=inn+V(3.688f,y,10.98f);
        if(mesh.clear(point(p),point(p+along(.39f)),t))problem("Flue",p,t);
    }
    for(float x=-56.5f;x<-45;x+=.32f)for(float z:{6.8f,7.56f,8.32f,9.04f})
        walk({x,ports::apron(ports::Sea,z),z},2.72f);
    for(float dx:{-.414f,0.f,.414f}){
        for(int i=0;i<3;i++)walk(inn+V(dx,-.48f+.16f*(i+1),-1.256f+.423f*i));
        for(float z=.275f;z<6.91f;z+=.186f)walk(inn+V(dx,.035f,z));
        // Turn only once both leaves of the entrance are behind us.
        for(float x=0;x<6.74f;x+=.2f)walk(inn+V(x,.035f,1.783f+dx));
        for(float z=1.783f;z<2.4f;z+=.106f)walk(inn+V(6.665f+dx,.035f,z));
        for(float z=9.59f;z<10.41f;z+=.107f)walk(inn+V(6.665f+dx,loft,z));
        for(int j=0;j<22;j++)walk(inn+V(6.665f+dx,loft*(j+1)/22,2.57f+.32f*j));
        for(float x=0;x<6.83f;x+=.18f)walk(inn+V(x,loft,10.368f+dx));
        for(float z=1;z<10.5f;z+=.16f)walk(inn+V(dx,loft+(z>=8.1f&&z<9.54f?.046f:0.f),z));
        for(float z=-4.9f;z<1.366f;z+=.21f)walk(store+V(-2.51f+dx,z<-.06f?-.16f:0.f,z));
        for(float z=-3.83f;z<1.22f;z+=.213f)walk(stage+V(dx,0,z));
    }
    int uses[3]={};
    for(const auto& h:mesh.hands)if(h.door==lampRig){
        int id=int(h.initial),use=int(h.period);
        if(id<0||id>=int(mesh.lamps.size())||use<0||use>2)throw std::runtime_error("Inn lamp channel");
        uses[use]++;lamps++;
        if(switchLamp(h,18.5f).hidden||!switchLamp(h,1.5f).hidden||
           switchLamp(h,20.f).hidden!=(use==Stores)||switchLamp(h,23.f).hidden!=(use!=Tap))
            throw std::runtime_error("Inn light hours");
    }
    if(!uses[Tap]||!uses[Stores]||uses[Guest]!=1)throw std::runtime_error("Inn lights missing");
    printf("HAVEN %d sight lines, %d floor and head checks, %d timed lamps, %d faults\n",
        estuary::firstFair-estuary::firstInn,probes,lamps,faults);fflush(stdout);
    if(faults)throw std::runtime_error("Inn layout");
    lane::Sounds bank;
    for(int id:{0,2,5,7}){
        auto a=estuary::take(estuary::firstInn+id);daybook::prepare(a);rain::skyClock=a.observation;
        for(double hour:{18.7,1.5}){
            auto mix=std::make_unique<lane::Mixer>(bank);
            lane::PCM b{};
            auto q=lane::listener(a.camera,a.observation,true,a.time);
            q.citySound=true;q.hour=hour;
            for(int j=0;j<210;j++)mix->render(q,b);
            if(mix->innSounds!=(id==2&&hour==18.7?2:0))throw std::runtime_error("Inn sound isolation");
        }
    }
    printf("HAVEN PASS 8 listening tests: hearth and crockery only downstairs in service\n");fflush(stdout);
}
}
