#pragma once
namespace city::chronos {
inline const ignis::Still stops[]={
    {L"工房街から月の庭へ",{-.94f,0,-18.33f},{1.51f,17.35f,9.74f},65,10.25},
    {L"掲示板の傍らのチェロ",{-2.72f,0,-13.61f},{-4.38f,10.13f,-10.79f},58,10.25},
    {L"庭の天球儀",{1.38f,0,-12.29f},{4.61f,10.99f,-8.34f},61,14.23},
    {L"三日月の黒猫",{-.88f,0,-6.23f},{.04f,18.87f,9.43f},42,10.25},
    {L"共同工房の開き戸",{.36f,0,11.63f},{.12f,11.87f,17.72f},78,14.23},
    {L"図面から組み上がる輪",{3.89f,0,14.69f},{3.39f,11.48f,16.14f},62,16.37},
    {L"挽物の作業台",{-3.17f,0,14.68f},{-3.28f,11.65f,16.11f},57,14.23},
    {L"荷車を迎える通り口",{9.5f,0,18.73f},{5.67f,12.1f,20.41f},66,14.23},
    {L"夕暮れの月窓",{.62f,0,-15.22f},{.38f,16.21f,9.7f},66,18.63},
    {L"片付け前の作業台",{-1.03f,0,18.96f},{3.26f,11.82f,15.81f},64,18.68},
    {L"搬入坂から回廊へ",{9.34f,0,-4.81f},{9.63f,14.13f,11.94f},65,10.25},
    {L"夏の展示庭",{-3.24f,0,-16.87f},{2.41f,16.76f,9.74f},67,15.26},
    {L"夏至の月窓",{.22f,0,-15.88f},{.35f,16.98f,9.53f},68,16.39},
    {L"夏の放課後",{2.61f,0,-14.44f},{-.17f,16.82f,9.56f},71,13.86}
};
constexpr int visits=int(std::size(stops));
inline auto view(int id,float sec=0){
    if(id<0||id>visits+1||!std::isfinite(sec)||sec<0||sec>3600)
        throw std::runtime_error("Invalid Chronos stop or elapsed time");
    // Two stills share the morning light with the first courtyard.
    auto& v=stops[id<visits?id:0];
    auto a=bakery::town(3,id>=11&&id<visits?astro::year*.25:astro::fullDate,v.hour+sec/3600.);
    a.camera={world(flat(v.eye)+up(walkingY(v.eye)+1.6f)),world(v.look),v.lens};
    if(id==visits)a.camera=ignis::arrival::view(12).camera;
    if(id==visits+1)a.camera=azurite::view(0).camera;
    a.time+=sec;
    return a;
}
inline void still(int id,int width,int spp,const std::filesystem::path& name,float sec){
    if(width<320||width>3840||width%16||spp<1||spp>256||name.extension()!=L".png"||
       std::filesystem::exists(name))throw std::runtime_error("Chronos needs a new PNG, width multiple of 16, valid spp");
    auto a=view(id,sec);daybook::prepare(a);rain::skyClock=a.observation;
    shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,name.wstring());
}
inline void check(Mesh& m){
    int errors=0,rays=0;
    float hit=0;
    auto sample=[&](V p){
        p.y=walkingY(p)+1.6f;V eye=world(p);
        bool floor=!m.clear(eye,eye-up(1.94f),hit)&&fabsf(hit-1.6f)<.145f;
        float depth=hit;
        bool head=m.clear(eye-up(1.38f),eye+up(.32f),hit);
        if(!floor||!head||!inside(p)){
            if(errors<24)printf("Obstruction x %.2f z %.2f eye %.2f depth %.2f floor %d clear %d in %d\n",p.x,p.z,p.y,depth,int(floor),int(head),int(inside(p)));
            ++errors;
        }
        rays++;
    };
    for(int i=0;i<visits;i++)sample(local(view(i).camera.eye));
    // Detect a new neighbour, post or piece of furniture in any walkable
    // part of the site, in addition to testing the two actual routes.
    for(int i=-48;i<=56;i++)for(int j=-260;j<=117;j++){
        V p(.2f*i,0,.2f*j);
        if(inside(p))sample(p);
    }
    auto space=[](float x,float z){return lane::acoustic::Space(world(foot(x,z)+up(1.6f)));};
    auto yard=space(0,-4),under=space(passage,17),shop=space(0,16);
    if(under.vault<.5f||shop.indoors<.8f||shop.vault>=under.vault||yard.indoors>.1f)
        throw std::runtime_error("Chronos acoustics");
    auto walk=[&](std::initializer_list<V> points){
        auto a=*points.begin();
        for(auto it=points.begin()+1;it!=points.end();++it){
            V b=*it,normal=unit(cross(b-a,up()));
            int n=int(ceilf(len(b-a)/.117f));
            for(int j=0;j<=n;j++)for(float s:{0.f,-.224f,.224f})sample(mix(a,b,j/float(n))+normal*s);
            if(len(flat(local(glide(world(a),vec(b-a)))-b))>.005f||
               len(flat(local(glide(world(b),vec(a-b)))-a))>.005f){
                printf("Blocked (%.2f,%.2f) to (%.2f,%.2f)\n",a.x,a.z,b.x,b.z);errors++;
            }
            a=b;
        }
    };
    walk({{0,0,-51.53f},{0,0,22.13f}});
    walk({{-9.11f,0,-5.21f},{passage,0,-5.21f},{passage,0,22.93f}});
    walk({{passage,0,delivery},{0,0,delivery},{-5.47f,0,delivery}});
    walk({{0,0,8.61f},{passage,0,8.61f}});
    for(float s:{-1.f,1.f}){
        walk({{0,0,14.51f},{s*5.47f,0,14.51f}});
        walk({{0,0,17.68f},{s*5.47f,0,17.68f}});
    }
    if(inside({3.31f,0,16.1f})||inside({3.92f,0,-8.64f})||inside({4,0,entry}))errors++;
    for(int id:{5,6}){
        V end=world(id==5?V(3.582f,level+1.312f,16.21f):V(-2.88f,level+1.361f,16.21f));
        if(m.clear(view(id).camera.eye,end,hit)||hit<1.13f)errors++;
    }
    printf("CHRONOS %d views, %d clearance samples, %d failures\n",visits,rays,errors);
    if(errors)throw std::runtime_error("Moon court access");
}
}
