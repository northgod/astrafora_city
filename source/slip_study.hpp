#pragma once
namespace city::slip {
inline auto shot(float t){
    auto a=bakery::town(3,astro::fullDate,9.42);
    a.time=23.7f+t;
    if(t<4){
        float u=t/4;
        a.camera={point({81.48f-10.1f*u,1.07f+.36f*u,-32.31f}),
                  point({74.3f-4.14f*u,5.28f,-18.29f}),49};
    }else if(t<8){
        float u=(t-4)/4;
        a.camera={point({-17.3f-9.44f*u,1.14f+.977f*u,-24.97f+7.35f*u}),
                  point({-.615f,3.827f,.73f}),51};
    }else if(t<12){
        float u=(t-8)/4;
        a.camera={point({-14.68f+4.9f*u,.091f+.834f*u,-5.11f}),
                  point({-10.39f+2.33f*u,.076f+.472f*u,-1.75f}),58};
    }else{
        float u=(t-12)/4;
        a.camera={point({10.21f-2.21f*u,1.666f+.362f*u,-3.682f-.75f*u}),
                  point({8.01f+.341f*u,1.234f,-5.77f}),57};
    }
    return a;
}
inline void film(int width,int samples,const std::wstring& pipe){
    auto a=shot(0);daybook::prepare(a);rain::skyClock=a.observation;
    intake::renderToPipe(width,samples,pipe,sail::seconds,shot);
}
inline void check(const Mesh& mesh,const wchar_t* record){
    int rays=0,feet=0;float hit=0;
    auto clear=[&](V p,V q,const char* name){
        ++rays;
        if(!mesh.clear(point(p),point(q),hit))throw std::runtime_error(
            std::string(name)+" at "+std::to_string(p.x)+","+std::to_string(p.z)+" hit="+std::to_string(hit));
    };
    auto stand=[&](V p,float height=2.12f){
        ++rays;
        if(mesh.clear(point(p+up(.115f)),point(p-up(.11f)),hit)||fabsf(hit-.115f)>.018f)
            {printf("SLIP footing %.3f %.3f hit=%.5f\n",p.x,p.z,hit);feet++;}
        clear(p+up(.08f),p+up(height),"Headroom");
    };
    // A launch can pass the submerged end of both rails at any heading
    // within this strip. Continue the existing central lane into the basin.
    auto waterColumn=[&](float x,float z){
        float h=0;
        if(island.surface(point({x,0,z}),h)<256||fabsf(h-sail::datum-water)>.045f)
            throw std::runtime_error("Dry berth "+std::to_string(x)+","+std::to_string(z));
        clear({x,water+.07f,z},{x,water+3.66f,z},"Mast");
        clear({x,water-.08f,z},{x,water-2.19f,z},"Keel");
        V lens=point({x,water-1.31f,z});
        if(riverbed::immersion(lens)<1.22f||mesh.clear(lens,lens-up(2.63f),hit)||hit<.88f)
            throw std::runtime_error("Break in submerged lane "+std::to_string(x)+","+std::to_string(z));
    };
    for(int i=-80;i<=28;i++)for(int j=-8;j<=8;j++)waterColumn(.5f*i,-34+.5f*j);
    for(int i=-76;i<=28;i++)for(int j=-8;j<=8;j++)waterColumn(-36+.5f*j,.5f*i);
    for(int i=-51;i<=30;i++)for(float s:{-1.f,1.f}){
        V p=track(i*.5f,s*rail,.166f);
        ++rays;
        // Test from just above the irons, below the carriage axle.
        if(mesh.clear(point(p+up(.033f)),point(p-up(.045f)),hit)||fabsf(hit-.033f)>.013f)
            throw std::runtime_error("Rail "+std::to_string(i*.5f)+" hit="+std::to_string(hit));
    }
    for(float z:{-20.5f,-19.5f,-18.5f})for(int j=0;j<36;j++)
        stand({2.f+j*.5f,sail::path(2.f+j*.5f+offset.x,z+offset.z),z});
    for(float z:{-3.92f,-3.53f,-3.17f})for(int i=0;i<=26;i++)stand({.75f+.5f*i,0,z});
    // The full depth of the old rope store is solid. The back wall and
    // the eaves must have their own clear service passage.
    for(float x:{24.63f,25.29f})for(float y:{.34f,1.79f,4.84f,5.38f})
        clear({x,y,-9.87f},{x,y,1.7f},"Rope store");
    for(int k=0;k<9;k++){
        V v=track(-22.66f+.5f*k,-1.83f,-1.46f);
        if(immersion(point(v))<=.3f)throw std::runtime_error("Dry ways");
    }
    int jibs=0,squares=0;
    for(const Stitch& r:mesh.seams){
        jibs+=r.tile==LoftJib;squares+=r.tile==LoftSquare;
    }
    if(jibs!=1248||squares!=1248)throw std::runtime_error("Unprinted sheet");
    for(int tile:{LoftJib,LoftSquare}){
        if(loftPrint(tile,.49f,.43f).z<.99f||loftPrint(tile,.5f,.84f).z>0)
            throw std::runtime_error("Ink on running stripes");
    }
    auto lens=[&](Camera c,bool wet,int idx){
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.383f,hit)||(riverbed::immersion(c.eye)>.01f)!=wet)
            throw std::runtime_error("Sight line "+std::to_string(idx));
    };
    for(int k=estuary::firstSlip;k<estuary::firstPort;k++)
        lens(estuary::take(k).camera,k==estuary::firstSlip+7,k);
    for(int k=0;k<sail::seconds*24;k++)lens(shot(k/24.f).camera,false,k);
    if(feet)throw std::runtime_error("Footing discontinuities "+std::to_string(feet));
    printf("SLIP PASS %d rays: 8 m fairways, 2 ways, cart and bench, service clearance, %d printed faces, %d lenses, %d frames\n",
           rays,jibs+squares,estuary::firstPort-estuary::firstSlip,sail::seconds*24);fflush(stdout);
    auto a=shot(13);daybook::prepare(a);rain::skyClock=a.observation;
    {
        lane::Sounds bank;
        for(double hour:{9.44,12.56,18.2}){
            auto mix=std::make_unique<lane::Mixer>(bank);
            lane::PCM b{};
            auto q=lane::listener(a.camera,a.observation,true,a.time);
            q.citySound=true;q.hour=hour;
            for(int j=0;j<301;j++)mix->render(q,b);
            printf("SLIP bench %.2f, %d knocks\n",hour,mix->yardKnocks);
            if(mix->yardKnocks!=(hour==9.44?3:0))throw std::runtime_error("Shipwright hours");
        }
    }
    sail::previewSound(record,shot,{0,4,8,12,sail::seconds},"SLIP");
}
}
