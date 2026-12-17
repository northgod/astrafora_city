#pragma once
// Same summer morning as the office. The last stop is on the bakery aisle.
constexpr float breakfastTime=20.f;
inline const TeaKey breakfastWalk[]={
    {0,{28.22f,22.4f,-15.82f},{30.85f,22.32f,-21.91f},72},
    {2.1f,{28.22f,22.4f,-18.46f},{28.32f,22.47f,-22.42f},72},
    {4.5f,{28.22f,22.4f,-21.63f},{28.43f,22.44f,-25.27f},76},
    {6.46f,{28.22f,22.4f,-24.29f},{29.49f,22.29f,-28.38f},75},
    {8.84f,{29.71f,22.4f,-26.45f},{30.34f,22.14f,-28.49f},67},
    {10.48f,{30.21f,22.4f,-27.279f},{30.29f,21.94f,-28.36f},59},
    {11.78f,{30.59f,22.4f,-27.251f},{30.729f,21.97f,-28.33f},55},
    {13.58f,{31.96f,22.4f,-27.226f},{32.054f,21.94f,-28.37f},57},
    {14.85f,{32.856f,22.4f,-26.95f},{32.919f,22.06f,-28.43f},65},
    {16.36f,{33.736f,22.4f,-26.61f},{35.67f,21.955f,-27.05f},65},
    {17.94f,{34.201f,22.4f,-26.31f},{35.336f,21.896f,-26.387f},53},
    {20,{34.264f,22.4f,-26.15f},{35.38f,21.932f,-26.286f},49}
};
inline Camera breakfastCamera(float t){return teaCamera(breakfastWalk,t);}
inline const Still kitchenViews[]={
    {L"pass",{28.22f,22.4f,-15.82f},{30.85f,22.32f,-21.91f},72,beforeDawn},
    {L"hearth",{28.34f,22.4f,-24.58f},{31.67f,22.26f,-28.53f},75,beforeDawn},
    {L"broth",{30.201f,22.56f,-27.61f},{30.31f,21.917f,-28.459f},57,beforeDawn},
    {L"oats",{32.205f,22.599f,-27.68f},{32.072f,21.846f,-28.40f},55,beforeDawn},
    {L"loaves",{34.414f,22.401f,-26.23f},{35.432f,21.878f,-26.386f},57,beforeDawn},
    {L"prep",{27.668f,22.56f,-26.48f},{26.419f,21.826f,-26.79f},69,6.45},
    {L"oven",{33.63f,22.4f,-29.21f},{35.62f,22.278f,-32.286f},68,beforeDawn},
    {L"tray",{30.85f,22.661f,-18.941f},{31,21.99f,-20.034f},59,6.25},
    {L"day",{28.34f,22.4f,-24.58f},{31.67f,22.26f,-28.53f},75,7.02},
    {L"dormant",{28.34f,22.4f,-24.58f},{31.67f,22.26f,-28.53f},75,2.00},
    {L"lift",{28.71f,22.4f,-30.2f},{25.322f,22.336f,-33.22f},73,6.7},
    {L"tables",{31.18f,22.4f,-23.85f},{31.17f,22.44f,-17.76f},62,6.25},
    {L"copper",{31.07f,22.342f,-26.31f},{30.973f,22.319f,-28.61f},72,beforeDawn},
    {L"aisle",{28.22f,22.4f,-20.93f},{28.34f,22.51f,-27.41f},68,beforeDawn}
};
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
    if(step({30.32f,22.4f,-26.15f},{30.32f,22.4f,-30.3f}))bad("range",prev);
    for(int i:{1,5,6,8,9,10,11,12,13})if(!inside(kitchenViews[i].eye))bad("camera",kitchenViews[i].eye);
    const V trip[]={{28.22f,22.4f,-17},{28.22f,22.4f,-30.4f},{24.38f,22.4f,-30.4f},{36,22.4f,-30.4f},
        {33.7f,22.4f,-30.4f},{33.7f,22.4f,-24.1f},{28.22f,22.4f,-24.1f}};
    for(int j=1;j<int(std::size(trip));j++)if(!step(trip[j-1],trip[j])||!step(trip[j],trip[j-1]))bad("service",trip[j]);
    if(loom::busy(2)!=0||loom::busy(float(beforeDawn))<.99f||loom::busy(23)!=0)bad("heat",prev);
    printf("BREAKFAST 1201 probes, %.3fm, max direction delta %.4f, %d errors\n",distance,turn,errors);
    if(errors||turn>.075f)throw std::runtime_error("Breakfast route");
    printf("BREAKFAST service aisle, reverse, counters, hearth and hours PASS\n");
}
