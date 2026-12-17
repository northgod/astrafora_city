#pragma once
// Same summer morning as the office. The last stop is on the bakery aisle.
constexpr float breakfastTime=20.f;
inline const TeaKey breakfastWalk[]={
    {0,{28.22f,22.4f,-15.82f},{30.85f,22.32f,-21.91f},72},
    {2.1f,{28.22f,22.4f,-18.46f},{28.32f,22.47f,-22.42f},72},
    {4.5f,{28.22f,22.4f,-21.63f},{28.78f,22.22f,-25.27f},76},
    {6.55f,{28.22f,22.4f,-24.38f},{30.66f,21.94f,-26.56f},75},
    {8.36f,{28.48f,22.4f,-26.55f},{30.43f,22.12f,-30.48f},72},
    {10.48f,{29.81f,22.4f,-29.32f},{30.29f,22.15f,-32.68f},65},
    {12.42f,{30.25f,22.4f,-31.22f},{30.32f,21.93f,-32.66f},56},
    {14.24f,{31.88f,22.4f,-31.24f},{32.054f,21.96f,-32.67f},59},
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
inline const Still kitchenViews[]={
    {L"pass",{28.22f,22.4f,-15.82f},{30.85f,22.32f,-21.91f},72,beforeDawn},
    {L"hearth",{28.34f,22.4f,-24.58f},{31.67f,22.26f,-28.53f},75,beforeDawn},
    {L"broth",{30.201f,22.56f,-31.91f},{30.31f,21.917f,-32.759f},57,beforeDawn},
    {L"oats",{32.205f,22.599f,-31.98f},{32.072f,21.846f,-32.7f},55,beforeDawn},
    {L"loaves",{34.22f,22.401f,-27.58f},{35.432f,21.878f,-27.736f},57,beforeDawn},
    {L"prep",{28.89f,22.56f,-28.67f},{27.12f,21.826f,-28.98f},69,6.45},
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
    {L"finish",{31.03f,22.48f,-28.34f},{31.32f,22.02f,-25.79f},77,6.9},
    {L"exchange",{29.78f,22.35f,-24.02f},{31.09f,21.94f,-21.65f},68,6.8},
    {L"workroom",{24.91f,22.57f,-27.21f},{31.5f,22.05f,-29.99f},83,6.7},
    {L"grate",{27.68f,21.18f,-23.92f},{27.509f,20.786f,-24.55f},57,6.9},
    {L"turn",{34.02f,22.46f,-29.91f},{27.21f,21.89f,-25.61f},78,6.6},
    {L"brush",{24.68f,21.53f,-28.66f},{22.58f,21.09f,-27.55f},56,6.83}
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
    walk({{28.22f,0,-18},{28.22f,0,-27.54f},{24,0,-27.54f},{24,0,-31.23f},{30.32f,0,-31.23f},{30.32f,0,-27.6f}});
    walk({{36,0,-29.87f},{34,0,-29.87f},{34,0,-24.02f},{25.85f,0,-24.02f},{25.85f,0,-23.43f}});
    walk({{23.77f,0,-23.48f},{23.77f,0,-27.28f},{26.36f,0,-27.28f},{26.36f,0,-25.64f}});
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
    if(loom::busy(2)!=0||loom::busy(float(beforeDawn))<.99f||loom::busy(23)!=0)bad("heat",prev);
    printf("BREAKFAST 1201 probes, %.3fm, max direction delta %.4f, %d errors\n",distance,turn,errors);
    if(errors||turn>.075f)throw std::runtime_error("Breakfast route");
    printf("BREAKFAST service aisle, reverse, counters, hearth and hours PASS\n");
}
