#pragma once
namespace city::eastlock {
inline auto shot(float t){
    auto a=bakery::town(3,astro::fullDate,8.32);
    if(t<3){
        float u=t/3;a.time=4.75f+9.25f*u;
        a.camera={point({-31+7*u,11.9f-3*u,-15+3*u}),point({-6+6*u,3.11f,2.71f}),50};
    }else if(t<6){
        float u=(t-3)/3;a.time=17.7f+6.28f*u;
        a.camera={point({-2.68f-1.76f*u,4.28f,-4.18f}),point({-17.39f,1.391f,0}),53};
    }else if(t<8){
        float u=(t-6)*.5f;a.time=24+4.15f*u;
        a.camera={point({29.23f-1.44f*u,2.21f-.42f*u,.14f}),point({21.41f,.889f,4.86f}),51};
    }else if(t<12){
        // Keep both the bow and the graduated staff in frame for the drop.
        const auto& lens=estuary::levelView;
        a.time=28.15f+(t-8)*1.9375f;
        a.camera={point(lens.eye),point(lens.look),lens.lens};
    }else{
        float u=(t-12)*.25f;a.time=36+15.95f*u;
        a.camera={point({30+1.34f*u,2.75f,-3.77f}),point({14.6f,2.21f,1.29f}),52};
    }
    return a;
}
inline void film(int width,int samples,const std::wstring& pipe){
    auto a=shot(0);daybook::prepare(a);rain::skyClock=a.observation;
    intake::renderToPipe(width,samples,pipe,sail::seconds,shot);
}
inline void check(const Mesh& mesh,const wchar_t* record){
    int poses=0,lenses=0,steps=0;
    auto verify=[](bool ok,const char* why){if(!ok)throw std::runtime_error(why);};
    std::vector<const Mesh::Hand*> leaves;
    for(auto& h:mesh.hands)if(active(h.door)){
        ++poses;
        if(h.door==innerDoor||h.door==outerDoor)leaves.push_back(&h);
    }
    verify(leaves.size()==4&&poses>=30,"Missing lock geometry");
    for(float hour:{8.f,11.f,14.f})for(int i=0;i<=2880;i++){
        ++steps;
        float t=i/24.f;
        State s=sample(t,hour);
        verify(!(s.inGate>0&&s.outGate>0)&&s.sea<=s.level+.0001f&&s.level<=cityLevel+.0001f,"Interlock");
        if(s.inGate>0)verify(fabsf(s.level-cityLevel)<.0001f,"Inner head");
        if(s.outGate>0)verify(fabsf(s.level-s.sea)<.0001f,"Outer head");
        if(s.lift>0)verify(s.inGate+s.outGate==0&&s.velocity==0,"Unsafe transfer");
        verify(fabsf(s.level-s.surface({s.boat,0,0}))<.001f,"Boat waterline");
        for(auto& h:mesh.hands)if(h.door==basin||h.door==tide){
            auto pose=motion(h,s);V p=local(h.hub);
            float target=h.door==basin?s.level:s.sea;
            if(p.x<=40)verify(fabsf(pose.point(h.hub).y-target)<.001f,"Wrong surface elevation");
            if(p.x>40)verify(fabsf(pose.point(point({end,datum,p.z})).y-datum)<.001f,"Tidal seam");
        }
        for(auto h:leaves){
            const V hub=local(h->hub);
            const V tip=local(motion(*h,s).point(h->hub-X*mitre-Z*(h->initial*half)));
            float opening=h->door==innerDoor?s.inGate:s.outGate;
            if(opening==0)verify(fabsf(tip.z)<.001f&&fabsf(tip.x-hub.x+mitre)<.001f,"Misaligned mitre");
            if(opening==1)verify(fabsf(tip.z-hub.z)<.001f,"Open leaf");
            V lever=local(motion(*h,s).point(h->hub+(X*mitre+Z*(h->initial*half))*.557f));
            float rack=h->door==innerDoor?inlet:outlet;
            verify(fabsf(lever.x-rack)>1.06f,"Lever hits rack");
            for(int k=0;k<=16;k++){
                V p=mix(hub,tip,k/16.f);
                verify(fabsf(p.z)>2.32f||fabsf(p.x-s.boat)>7.34f,"Gate touched cargo boat");
            }
        }
    }
    for(int i=estuary::firstLock;i<estuary::firstInn;i++){
        auto a=estuary::take(i);auto c=a.camera;live=sample(a.time,float(estuary::stop(i).hour));
        float hit;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.45f,hit)||
           (riverbed::immersion(c.eye)>.03f)!=(i==estuary::firstLock+10)){
            printf("LOCK obstructed lens %d\n",i);fflush(stdout);
            throw std::runtime_error("Lock lens");
        }
        ++lenses;
    }
    for(float z:{-2.53f,2.53f})for(float x=-34;x<36;x+=.5f){
        float hit;
        verify(mesh.clear(point({x,-3.87f,z}),point({x,-1.24f,z}),hit)||
            fabsf(fabsf(x-seam(z))-heel)<.54f,"Channel obstruction");
    }
    for(int i=0;i<sail::seconds*24;i++){
        auto a=shot(i/24.f);float hit;auto c=a.camera;
        verify(mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.46f,hit),"Obstructed lock film");
    }
    auto before=estuary::take(estuary::firstLock+12),after=estuary::take(estuary::firstLock+13);
    auto high=sample(before.time,8.32f),low=sample(after.time,8.32f);
    verify(len(before.camera.eye-after.camera.eye)<.001f&&len(before.camera.look-after.camera.look)<.001f&&
           high.level-low.level>.69f&&high.boat==0&&low.boat==0,"Fixed gauge comparison");
    for(auto& h:mesh.hands)if(h.door==barge){
        float drop=motion(h,high).point(h.hub).y-motion(h,low).point(h.hub).y;
        verify(fabsf(drop-(high.level-low.level))<.031f,"Boat lift");
        printf("LOCK CHECK level %.3f m, bow datum %.3f m, %d film lenses\n",high.level-low.level,drop,sail::seconds*24);
    }
    sail::previewSound(record,shot,{0,3,6,8,12,sail::seconds},"LOCK");
    printf("LOCK PASS %d poses, %d steps, %d lenses, 3 heads, 2 directions\n",poses,steps,lenses);fflush(stdout);
}
}
