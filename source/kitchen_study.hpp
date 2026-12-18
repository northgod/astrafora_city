#pragma once
// Same summer morning as the office. The last stop is on the bakery aisle.
constexpr float breakfastTime=20.f;
inline TeaKey breakfastWalk[]={
    {0,{28.22f,22.4f,-15.82f},{30.85f,22.32f,-21.91f},72},
    {2.1f,{28.22f,22.4f,-18.46f},{28.32f,22.47f,-22.42f},72},
    {4.5f,{28.22f,22.4f,-21.63f},{28.78f,22.22f,-25.27f},76},
    {6.55f,{27.72f,22.4f,-24.6f},{29.18f,21.79f,-27.13f},75},
    {8.2f,{26.18f,22.4f,-26.39f},{28.24f,21.87f,-27.64f},73},
    {9.55f,{25.96f,22.4f,-28.75f},{29.52f,22.03f,-29.7f},72},
    {10.92f,{27.95f,22.4f,-30.13f},{30.32f,22.12f,-32.68f},65},
    {12.72f,{30.25f,22.4f,-31.24f},{30.32f,21.96f,-32.66f},56},
    {14.24f,{31.88f,22.4f,-31.24f},{32.054f,21.99f,-32.67f},59},
    {15.6f,{33.21f,22.4f,-30.95f},{35.45f,22.01f,-32.09f},72},
    {16.96f,{33.97f,22.4f,-29.78f},{35.69f,22.19f,-29.09f},71},
    {18.6f,{34.18f,22.4f,-28.02f},{35.55f,21.94f,-27.91f},56},
    {20,{34.264f,22.4f,-27.50f},{35.38f,21.932f,-27.636f},49}
};
inline Camera breakfastCamera(float t){
    Camera cam=teaCamera(breakfastWalk,t);
    cam.eye.y=floorY(local(cam.eye))+1.6f;
    return cam;
}
inline Still kitchenViews[]={
    {L"pass",{28.22f,22.4f,-15.82f},{30.85f,22.32f,-21.91f},72,beforeDawn},
    {L"hearth",{28.34f,22.4f,-24.58f},{31.67f,22.26f,-28.53f},75,beforeDawn},
    {L"broth",{30.201f,22.56f,-31.91f},{30.31f,21.917f,-32.759f},57,beforeDawn},
    {L"oats",{32.205f,22.599f,-31.98f},{32.072f,21.846f,-32.7f},55,beforeDawn},
    {L"loaves",{34.22f,22.401f,-27.58f},{35.432f,21.878f,-27.736f},57,beforeDawn},
    {L"prep",{28.46f,22.67f,-25.03f},{29.19f,21.78f,-26.89f},64,beforeDawn},
    {L"oven",{33.63f,22.4f,-29.21f},{35.62f,22.278f,-32.286f},68,beforeDawn},
    {L"tray",{30.85f,22.48f,-20.24f},{31,21.89f,-22.054f},63,6.25},
    {L"day",{28.34f,22.4f,-24.58f},{31.67f,22.26f,-28.53f},75,7.02},
    {L"dormant",{28.34f,22.4f,-24.58f},{31.67f,22.26f,-28.53f},75,2.00},
    {L"lift",{28.99f,22.4f,-30.2f},{25.322f,22.336f,-33.22f},73,6.7},
    {L"tables",{31.18f,22.4f,-23.85f},{31.17f,22.44f,-17.76f},62,6.25},
    {L"copper",{31.07f,22.342f,-30.61f},{30.973f,22.319f,-32.91f},72,beforeDawn},
    {L"aisle",{28.22f,22.4f,-20.93f},{28.34f,22.51f,-27.41f},68,beforeDawn},
    {L"drain",{29.26f,21.27f,-29.77f},{30.598f,20.784f,-30.71f},57,7.25},
    {L"sink",{24.59f,22.43f,-30.75f},{22.72f,21.79f,-28.59f},76,7.1},
    {L"return",{23.89f,22.38f,-26.04f},{23.38f,21.94f,-23.12f},78,7.6},
    {L"finish",{31.03f,22.55f,-30.10f},{30.64f,21.91f,-27.47f},77,6.9},
    {L"exchange",{29.78f,22.35f,-24.02f},{31.09f,21.94f,-21.65f},68,6.8},
    {L"workroom",{24.91f,22.57f,-27.21f},{31.5f,22.05f,-29.99f},83,6.7},
    {L"grate",{27.68f,21.18f,-23.92f},{27.509f,20.786f,-24.55f},57,6.9},
    {L"turn",{34.02f,22.46f,-29.91f},{27.21f,21.89f,-25.61f},78,6.6},
    {L"brush",{24.68f,21.53f,-28.66f},{22.58f,21.09f,-27.55f},56,6.83},
    {L"chop",{25.33f,22.82f,-29.54f},{30.22f,21.83f,-27.39f},71,beforeDawn},
    {L"reset",{25.33f,22.82f,-29.54f},{30.22f,21.83f,-27.39f},71,5.6},
    {L"serve",{25.33f,22.82f,-29.54f},{30.22f,21.83f,-27.39f},71,6.9},
    {L"tap",{30.03f,21.87f,-31.21f},{30.21f,21.59f,-32.23f},59,7.15},
    {L"line",{33.99f,22.59f,-25.26f},{29.12f,21.97f,-28.55f},79,6.7},
    {L"bench",{26.22f,24.65f,-31.32f},{29.82f,21.34f,-27.78f},85,5.6},
    {L"joint",{26.94f,21.79f,-27.69f},{28.57f,21.56f,-27.64f},59,5.6}
};
inline void selectBenchCameras(){
    if(layout==BenchLayout::Apart){
        kitchenViews[14].eye.z=-30.13f;
        kitchenViews[5].look.z=-26.12f;
    }
    if(layout!=BenchLayout::Row)return;
    kitchenViews[29].eye={24.11f,21.88f,-27.28f};
    kitchenViews[29].look={25.44f,21.56f,-28.03f};
    kitchenViews[5].look={28.34f,21.8f,-28.f};
    kitchenViews[19].eye.x=24.02f;
    kitchenViews[22].eye.x=24.04f;
    // Clear the arch before swinging around the bread end of the banquet run.
    breakfastWalk[2].eye.x=28.03f;
    breakfastWalk[3]={6.20f,{29.1f,22.4f,-24.45f},{30.74f,21.87f,-27.82f},75};
    breakfastWalk[4]={8.24f,{32.88f,22.4f,-25.55f},{31.87f,21.9f,-28.16f},73};
    breakfastWalk[5]={9.55f,{34.17f,22.4f,-27.97f},{31.1f,21.98f,-29.96f},72};
    breakfastWalk[6]={10.92f,{32.91f,22.4f,-30.44f},{30.32f,22.12f,-32.68f},65};
}
inline Camera kitchenStill(int i){
    const auto& a=kitchenViews[i];return fixedOut(a.eye,a.look,a.lens);
}
inline void breakfastFilm(int w,int spp,const std::filesystem::path& dir,bool film){
    avenue::output(w,spp,dir);
    if(!film){
        std::ofstream route;
        route.exceptions(std::ios::failbit|std::ios::badbit);
        route.open(dir/"route.js",std::ios::binary);
        route<<"window.kitchenWalk=[";
        for(int i=0;i<=int(breakfastTime*10);i++){
            Camera c=breakfastCamera(i*.1f);V p=local(c.eye),v=unit(flat(local(c.look)-p));
            route<<(i?",\n":"")<<"["<<p.x<<","<<p.z<<","<<v.x<<","<<v.z<<"]";
        }
        route<<"];\n";
    }
    for(int i=0;i<(film?int(breakfastTime*24):int(std::size(kitchenViews)));i++){
        float t=film?i/24.f:0;
        auto a=take(t,film?beforeDawn:kitchenViews[i].hour);
        a.camera=film?breakfastCamera(t):kitchenStill(i);
        if(!film||!i)daybook::prepare(a);
        rain::skyClock=a.observation;
        std::wstring name=film?std::to_wstring(i):std::wstring(kitchenViews[i].name);
        if(!film)a.write(dir/(name+L".rain"));
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(name+L".png")).wstring());
    }
}
inline void kitchenBudget(const std::filesystem::path& dir){
    constexpr int w=960,h=540;
    avenue::output(w,4,dir);
    auto t=take(0,beforeDawn);
    daybook::prepare(t);
    const Camera views[]={kitchenStill(2),kitchenStill(4),kitchenStill(5),kitchenStill(12),
        kitchenStill(1),kitchenStill(0),fixedOut({28.22f,22.4f,-4.f},{30.5f,22.4f,-22},64),
        fixedOut({31,22.4f,10.79f},{31,22.4f,-22},64),
        fixedOut({-9.21f,92.59f,-111.21f},{0,23.55f,28.2f},58),kitchenStill(2)};
    for(int pass=0;pass<2;pass++){
        loom::clothBudget(pass!=0,true);
        size_t high=0,low=0;
        for(int i=0;i<int(std::size(views));i++){
            auto p=dir/(std::wstring(pass?L"full_":L"auto_")+std::to_wstring(i)+L".png");
            shoot(views[i],w,h,4,t.dusk,t.time,p.wstring());
            auto bytes=loom::kitchenReport(i);
            if(i==0)high=bytes;
            if(i==8)low=bytes;
            if(i==9&&bytes!=high)throw std::runtime_error("Kitchen restore");
        }
        if(!low||(pass?low!=high:low*16>high))throw std::runtime_error("Kitchen residency");
    }
    loom::clothBudget(false,true);
    std::vector<unsigned> pixels(w*h);
    for(int view:{2,4,1,0}){
        auto lens=kitchenStill(view);
        std::vector<double> ms;
        for(int i=-4;i<21;i++){
            auto start=steady_clock::now();
            draw(lens,w,h,t.dusk,t.time+(i+4)/24.f,0,true,pixels.data());
            if(i>=0)ms.push_back(millis(start));
        }
        std::sort(ms.begin(),ms.end());
        printf("KITCHEN PREVIEW %d median %.3f p95 %.3f ms\n",view,ms[10],ms[19]);
    }
    printf("KITCHEN residency and restore PASS\n");
}
inline void checkKitchen(const Mesh& mesh){
    int errors=0;
    auto bad=[&](const char* what,V p){
        if(errors++<10)printf("BREAKFAST %s %.4f %.4f %.4f\n",what,p.x,p.y,p.z);
    };
    float distance=0,turn=0;
    V prev{},direction{};
    auto step=[](V a,V b){return len(flat(local(glide(world(a),world(b)-world(a)))-b))<.004f;};
    for(int i=0;i<=int(breakfastTime*60);++i){
        auto cam=breakfastCamera(i/60.f);V p=local(cam.eye),v=unit(cam.look-cam.eye);
        if(!inside(p)||fabsf(p.y-floorY(p)-1.6f)>.002f)bad("eye",p);
        if(i){
            if(len(p-prev)>.043f||!step(prev,p)||!step(p,prev))bad("step",p);
            distance+=len(p-prev);turn=fmaxf(turn,len(direction-v));
        }
        prev=p;direction=v;
        float hit=0;
        if(mesh.clear(cam.eye,cam.eye-up(2),hit)||fabsf(hit-1.6f)>.075f)bad("floor",p);
        if(!mesh.clear(cam.eye-up(1.1f),cam.eye+up(.24f),hit))bad("head",p);
    }
    for(float x:passX)if(step({x,22.4f,-18.5f},{x,22.4f,-23.89f}))bad("hatch",{x,22.4f,-22.f});
    if(step({30.32f,22.4f,-24.5f},{30.32f,22.4f,-28.3f}))bad("finish",prev);
    if(step({30.32f,22.4f,-30.4f},{30.32f,22.4f,-33.f}))bad("range",prev);
    for(int i=0;i<int(std::size(kitchenViews));i++)
        if(i!=2&&i!=3&&!inside(kitchenViews[i].eye))bad("camera",kitchenViews[i].eye);
    auto walk=[&](std::initializer_list<V> route){
        V a=*route.begin();
        for(V b:route){
            if(!step(a,b)||!step(b,a))bad("service",b);
            for(int i=0;i<=40;i++){
                V p=mix(a,b,i/40.f);
                p.y=floorY(p)+1.6f;
                float t;
                if(!inside(p)||!mesh.clear(world(p)-up(1.21f),world(p)+up(.24f),t))bad("aisle",p);
            }
            a=b;
        }
    };
    if(layout==BenchLayout::Row){
        walk({{28.22f,0,-18},{28.22f,0,-26.89f},{24,0,-26.89f},{24,0,-31.23f},{30.32f,0,-31.23f},{30.32f,0,-29.45f}});
        walk({{30.32f,0,-29.45f},{34,0,-29.45f},{34,0,-26.81f},{27.88f,0,-26.81f},{27.88f,0,-24.42f},{36.56f,0,-24.42f}});
    }else{
        walk({{28.22f,0,-18},{28.22f,0,-25.01f},{26.52f,0,-25.01f},{26.52f,0,-27.54f},{24,0,-27.54f},{24,0,-31.23f},{30.32f,0,-31.23f},{30.32f,0,-30.22f}});
        walk({{30.32f,0,-30.22f},{26.7f,0,-30.22f},{26.7f,0,-25.06f},{31,0,-25.06f},{36.56f,0,-24.42f}});
        if(layout==BenchLayout::Apart)walk({{27.5f,0,-27.65f},{33.34f,0,-27.65f}});
    }
    walk({{36,0,-29.87f},{34,0,-29.87f},{34,0,-24.02f},{25.85f,0,-24.02f},{25.85f,0,-23.43f}});
    walk({{23.77f,0,-23.48f},{23.77f,0,-26.92f},{26.21f,0,-26.92f},{26.21f,0,-25.64f}});
    for(float g:{loom::frontGully,loom::backGully})for(float s:{-1.f,1.f}){
        float last=washFloor(g);
        for(int j=1;j<=23;j++){
            float z=g+s*(troughHalf+.1f*j);
            // Uninterrupted strip between the finishing bench and the oven.
            V a(33.60f,22.4f,z);
            float t=0;
            if(washFloor(z)<=last||mesh.clear(world(a),world(a)-up(2),t)||fabsf(a.y-t-washFloor(z))>.002f)bad("fall",a);
            last=washFloor(z);
        }
    }
    printf("SCULLERY delivery, stove, hatch, return and 92 floor probes checked\n");
    for(int i=0;i<2;i++)for(int station=-1;station<=1;station++){
        V c=benchCentre(i);
        float x=c.x+station*1.31f;
        V p(x,22.4f,c.z+1.21f*(i?-1.f:1.f));
        if(!inside(p)||step(p,{x,22.4f,c.z}))bad("bench",p);
    }
    if(tablePhase(beforeDawn)!=chopping||tablePhase(5.6f)!=cleared||tablePhase(6.9f)!=plating||
       tablePhase(2)!=cleared||tablePhase(10)!=chopping||tablePhase(12)!=plating||
       tablePhase(16)!=chopping||tablePhase(18)!=plating||tablePhase(21)!=cleared)bad("shift",prev);
    printf("BENCHES 2 x 4.28 x 1.36 m / six positions / 3 shifts / %.1f L to liquid surface per pot\n",pi*loom::stockRadius*loom::stockRadius*loom::stockFill*1000);
    if(loom::busy(2)!=0||loom::busy(float(beforeDawn))<.99f||loom::busy(23)!=0)bad("heat",prev);
    printf("BREAKFAST 1201 probes, %.3fm, max direction delta %.4f, %d errors\n",distance,turn,errors);
    if(errors||turn>.075f)throw std::runtime_error("Breakfast route");
    printf("BREAKFAST service aisle, reverse, counters, hearth and hours PASS\n");
}
