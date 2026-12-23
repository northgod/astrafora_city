#pragma once
namespace city::azurite {
inline const ignis::Still stops[]={
    {L"製本工房からの庭",{-.61f,0,-23.77f},{.22f,23.73f,11.93f},57,10.25},
    {L"回廊の洗濯物",{2.91f,0,-10.89f},{-10.17f,19.36f,-6.77f},68,10.25},
    {L"双蛇の旗の下",{1.24f,0,4.89f},{-.4f,18.92f,12.65f},72,10.25},
    {L"蔵書館の閲覧室",{-.55f,0,13.26f},{.55f,18.12f,20.91f},72,14.74},
    {L"天球儀と素描",{.14f,0,17.86f},{0,16.34f,19.49f},48,16.37},
    {L"窓辺の二人席",{1.83f,0,22.49f},{4.67f,16.85f,24.31f},62,16.04},
    {L"工房街からの脇口",{passage,0,18.96f},{-4.12f,17.59f,20.41f},72,15.67},
    {L"工房街へ抜けるアーチ",{passage,0,7.19f},{passage,18.37f,15.3f},68,10.25},
    {L"夕刻の閲覧室",{-4.91f,0,21.27f},{.8f,17.21f,19.65f},64,18.48},
    {L"帰り道の庭",{.87f,0,-18.51f},{-.84f,20.07f,11.78f},68,18.66},
    {L"庭の掲示板",{-3.19f,0,-19.25f},{-4.61f,15.94f,-17.14f},54,10.25},
    {L"月と花の図譜",{2.43f,0,22.82f},{3.94f,16.43f,24.14f},38,17.28}
};
constexpr int visits=int(std::size(stops));
inline auto view(int id,float sec=0){
    if(id<0||id>=visits||!std::isfinite(sec)||sec<0||sec>3600)
        throw std::runtime_error("Invalid Azurite stop or elapsed time");
    auto& v=stops[id];
    auto a=bakery::shot(0,v.hour+sec/3600.);
    a.camera={world(flat(v.eye)+up(walkingY(v.eye)+1.6f)),world(v.look),v.lens};
    a.time+=sec;
    return a;
}
inline void still(int id,int width,int spp,const std::filesystem::path& name,float sec){
    if(width<320||width>3840||width%16||spp<1||spp>256||name.extension()!=L".png"||
       std::filesystem::exists(name))throw std::runtime_error("Azurite needs a new PNG, width multiple of 16, valid spp");
    auto a=view(id,sec);daybook::prepare(a);rain::skyClock=a.observation;
    shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,name.wstring());
}
inline void check(Mesh& m){
    int errors=0,rays=0;
    float hit=0;
    auto sample=[&](V p){
        p.y=walkingY(p)+1.6f;V eye=world(p);
        bool floor=!m.clear(eye,eye-up(1.94f),hit)&&fabsf(hit-1.6f)<.145f;
        bool head=m.clear(eye-up(1.38f),eye+up(.32f),hit);
        if(!floor||!head||!inside(p)){
            if(errors<12)printf("Obstruction x %.2f z %.2f eye %.2f floor %d clear %d in %d\n",p.x,p.z,p.y,int(floor),int(head),int(inside(p)));
            ++errors;
        }
        rays++;
    };
    for(int i=0;i<visits;i++)sample(local(view(i).camera.eye));
    // Detect a new neighbour, post or piece of furniture in any walkable
    // part of the site, in addition to testing the two actual routes.
    for(int i=-66;i<=54;i++)for(int j=-281;j<=224;j++){
        V p(.2f*i,0,.2f*j);
        if(inside(p))sample(p);
    }
    auto space=[](float x,float z){return lane::acoustic::Space(world(foot(x,z)+up(1.6f)));};
    auto yard=space(0,-4),under=space(passage,17),window=space(0,24),rug=space(0,17.82f);
    if(under.vault<.5f||rug.indoors<.8f||rug.vault>=window.vault||yard.indoors>.1f)
        throw std::runtime_error("Book court acoustics");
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
    walk({{0,0,-56},{0,0,0},{0,0,17.64f}});
    walk({{-9.57f,0,-8.15f},{9.57f,0,-8.15f}});
    walk({{-3.19f,0,-19.25f},{-2.8f,0,-15.56f},{0,0,-8.15f}});
    for(float s:{-1.f,1.f})walk({{0,0,-8.15f},{s*3.26f,0,-8.15f},{s*3.26f,0,-2.1f}});
    walk({{0,0,8},{passage,0,8},{passage,0,31},{-.9f,0,37},{-.9f,0,44.82f}});
    walk({{passage,0,sideDoor},{-3.05f,0,sideDoor},{-3.05f,0,17},{3.05f,0,17},
          {3.05f,0,21.98f},{0,0,22.96f},{0,0,25.82f}});
    if(inside({0,0,deskZ})||inside({-7.18f,0,17})||inside({3,0,entry}))errors++;
    // The armillary itself is opaque. Its first surface must be at the table.
    if(m.clear(view(4).camera.eye,world({.103f,level+1.19f,deskZ+.036f}),hit)||hit<1.82f)errors++;
    printf("AZURITE %d views, %d clearance samples, %d failures\n",visits,rays,errors);
    if(errors)throw std::runtime_error("Book court access");
}
}
