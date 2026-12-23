#pragma once
namespace city::wholesale {
inline void check(const Mesh& mesh){
    int faults=0,calls=0,wet=0;
    auto fail=[&](const char* why,V p,float hit){
        if(faults++<55)printf("WHOLESALE %s %.2f %.2f %.2f hit %.4f\n",why,p.x,p.y,p.z,hit);
    };
    auto path=[&](float u,float z,float height){
        V f=foot(u,z),p=point(f);float t=0;
        if(mesh.clear(p+up(.115f),p-up(.186f),t)||fabsf(.115f-t)>.046f)fail("Floor",f,t);
        if(!mesh.clear(p+up(.095f),p+up(height),t))fail("Headroom",f,t);
        calls++;
    };
    for(float u:{53.f,185.f}){
        for(float z=7;z<(u<100?156:163);z+=.25f){
            for(float dx:{-3.6f,-2.15f,-.6f,.6f,2.15f,3.6f})path(u+dx,z,3.52f);
            for(float h:{.4f,1.8f,3.45f}){
                float t=0;
                if(!mesh.clear(point(foot(u-3.62f,z))+up(h),point(foot(u+3.62f,z))+up(h),t))
                    fail("Axle",foot(u,z),t);
            }
        }
    }
    for(float z:{8.f,48.f,113.f})for(float u=3;u<209;u+=.5f)
        for(float d:{-3.33f,-1.4f,0.f,1.4f,3.33f})path(u,z+d,3.4f);
    for(int i=0;i<8;i++)for(float z=8;z<50;z+=.5f)
        for(float dx:{-1.45f,0.f,1.45f})path(berth(i)+dx,z,3.32f);
    for(float z=48;z<116;z+=.5f)for(float dx:{-1.5f,0.f,1.5f})path(106+dx,z,3.32f);
    for(float u=.5f;u<212;u+=.75f)for(float z=-34;z<=-22;z+=1){
        float t=0;
        V p(u,northfair::frame().water,z);
        if(!mesh.clear(point(p+up(.086f)),point(p+up(16)),t)||
           !mesh.clear(point(p-up(.136f)),point(p-up(2.22f)),t)||
           mesh.clear(point(p-up(2.23f)),point(p-up(5.2f)),t)||
           ports::immersion(point(p-up(1.27f)))<1.105f)fail("Channel",p,t);
        wet++;
    }
    for(int i=estuary::firstTrade;i<estuary::firstNorthGate;i++){
        auto c=estuary::take(i).camera;float t=0;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.409f,t)||riverbed::immersion(c.eye)>.01f)
            fail("Lens",V(float(i),0,0),t);
    }
    unsigned tags=0;int crew=0;
    for(auto& h:mesh.hands)if(h.door==porter)++crew;
    for(auto& h:mesh.hands)if(h.door==signal){
        int id=int(h.initial);
        if(id<0||id>25||(tags&(1u<<id))||h.end<=h.first)throw std::runtime_error("Trade group");
        tags|=1u<<id;
        for(int i=0;i<288;i++){
            bool hidden=state(h,i/12.f).hidden;
            if(hidden==bool(shifts[dense][i]&(1u<<id)))throw std::runtime_error("Trade time");
        }
    }
    if(tags!=0x3ffffffu||crew!=23||mask(23)!=0||(mask(7.f)&255u)!=255u||
       (mask(7.12f)&255u)!=(dense?255u:238u))throw std::runtime_error("Trade shifts");
    printf("WHOLESALE %d floor and head probes, %d river columns, %d lenses, %d faults\n",calls,wet,estuary::firstNorthGate-estuary::firstTrade,faults);
    fflush(stdout);
    if(faults)throw std::runtime_error("Wholesale passage");
    printf("WHOLESALE PASS 26 timed groups at 288 times\n");
}
}
