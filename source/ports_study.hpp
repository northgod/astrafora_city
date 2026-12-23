#pragma once
namespace city::ports {
inline void check(const Mesh &mesh){
    int wet=0,steps=0,faults=0;
    if(!ready)throw std::runtime_error("Missing port frames");
    for(int k=0;k<Banks;k++){
        const auto &b=banks[k];float t=0;
        auto fail=[&](const char* test,V p){
            if(faults++<150)printf("PORT %d %s %.3f %.3f %.3f -> %.4f\n",k,test,p.x,p.y,p.z,t);
        };
        auto floatBy=[&](float x,float z){
            V p(x,b.water,z);float h;
            if(island.surface(b.point(p),h)<256||fabsf(h-b.o.y-b.water)>.09f)fail("Water",p);
            if(!mesh.clear(b.point(p+up(.11f)),b.point(p+up(k==East?3.62f:18.8f)),t))fail("Air",p);
            if(!mesh.clear(b.point(p-up(.094f)),b.point(p-up(2.19f)),t))fail("Draft",p);
            V lens=b.point(p-up(1.23f));
            if(riverbed::immersion(lens)<1.11f)fail("Dry",p);
            if(mesh.clear(lens,lens-up(3.57f),t)||t<.96f)fail("Bed",p);
            wet++;
        };
        int extent=k==East?26:46;
        for(int i=-extent*2;i<=extent*2;i++)for(int j=-8;j<=8;j++)
            floatBy(i*.5f,(k==East?-19.f:-32.f)+j*.5f);
        if(k==East)for(int i=0;i<=29;i++)for(int j=-8;j<=8;j++)floatBy(3+j*.5f,-17.f-i);
        auto walk=[&](float x,float z){
            V p(x,ramp(k,x,z),z);
            if(mesh.clear(b.point(p+up(.101f)),b.point(p-up(.263f)),t)||fabsf(t-.101f)>.035f)fail("Wheel",p);
            if(!mesh.clear(b.point(p+up(.072f)),b.point(p+up(2.72f)),t))fail("Cart",p);
            ++steps;
        };
        for(int i=-extent*2+1;i<extent*2;i++)for(float z:{6.8f,7.56f,8.32f,9.04f})walk(i*.5f+.03f,z);
        // Sweep the cart both ways. A solid side wall can be missed by
        // vertical rays alone, if an incorrect turn takes us through a door.
        for(int i=9;i<=(k==East?72:78);i++){
            float z=i*.5f,x=road(k,z);
            for(float s:{-1.46f,-1.f,0.f,1.f,1.46f})walk(x+s,z);
            for(float h:{.42f,1.54f,2.59f}){
                V p(x,ramp(k,x,z)+h,z);
                if(!mesh.clear(b.point(p-side(1.46f)),b.point(p+side(1.46f)),t))fail("Axle",p);
            }
        }
        for(float x:{-16.f,16.f}){
            auto echo=lane::waterside(b.point({x,1.31f,3}));
            if(echo.level<.45f)fail("Hull sound",{x,1.31f,3});
        }
        printf("PORT %d E %.2f N %.2f work apron %.3f m, errors %d\n",k,dot(b.o-S::clock,E),dot(b.o-S::clock,N),b.o.y,faults);
    }
    for(int i=estuary::firstPort;i<estuary::firstLock;i++){
        auto c=estuary::take(i).camera;
        float hit;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.45f,hit)||
           (riverbed::immersion(c.eye)>.03f)!=(i==estuary::firstPort+15)){
            ++faults;printf("PORT obstructed lens %d\n",i);
        }
    }
    fflush(stdout);
    if(faults)throw std::runtime_error("Trade survey: "+std::to_string(faults)+" failures");
    printf("PORT PASS %d water columns, 8 m runs, bed join, %d cart samples, 3 banks, %d lenses\n",
           wet,steps,estuary::firstLock-estuary::firstPort);
}
}
