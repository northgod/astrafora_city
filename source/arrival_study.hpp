// Included in city::ignis. Each camera can become a walking start.
namespace arrival {
inline const Still threshold{L"獅子の下で",{.27f,22.40f,13.16f},{0,24.02f,23.61f},59,18.48};
inline const Still stops[]={
    threshold,
    {L"イグニス・フォルティス",{.17f,22.4f,17.09f},{0,26.34f,23.67f},27,16.76},
    {L"鍵を受け取る窓口",{-.926f,22.4f,15.169f},{-4.093f,22.223f,17.887f},57,18.48},
    {L"鍵と記名帳",{-2.94f,22.40f,17.249f},{-3.73f,22.064f,17.544f},34,18.48},
    {L"五つの住棟への便り",{-2.58f,22.4f,18.054f},{-4.32f,22.23f,19.106f},44,8.14},
    {L"旅の荷物",{1.05f,22.4f,19.77f},{4.13f,21.728f,22.39f},51,18.48},
    {L"十一時の柱時計",{-1.22f,22.4f,18.369f},{0,23.248f,22.9f},56,23.-4.*halfBeat/3600.},
    {L"雨宿りの回廊",{lane,0,6.012f},{lane,22.74f,-4.956f},67,8.14},
    {L"回廊から噴水へ",{-lane,0,-10.296f},{-5.15f,22.517f,-8.42f},63,16.75},
    {L"掲示板の前",{1.32f,0,-3.78f},{6.27f,21.73f,-1.119f},58,16.75},
    {L"灯りの残る回廊",{-lane,0,-20.35f},{-lane,22.599f,4.18f},64,22.1},
    {L"帰寮",{3.88f,22.4f,14.07f},{-1.21f,23.58f,21},73,18.48},
    {L"噴水のある前庭",{.57f,21.7f,-19.6f},{.4f,28.153f,12.44f},69,16.75},
    {L"夜番の時間",threshold.eye,threshold.look,threshold.lens,23.-4.*halfBeat/3600.},
    {L"星の上で待ち合わせ",{1.23f,0,-16.71f},{-1.22f,22.61f,-4.72f},68,14.12},
    {L"中庭の腰掛け",{3.73f,0,-15.76f},{5.982f,20.76f,-17.01f},52,15.16},
    {L"ベルガの道をたどる",{4.717f,0,-17.02f},{5.97f,20.54f,-17.01f},25,15.16},
    {L"蔦のアーチ",{-lane,0,-7.57f},{-15.8f,22.31f,-10.17f},69,9.08},
    {L"芝生の近道",{14.18f,0,shortcut(14.18f)},{5.31f,20.81f,-13.23f},67,15.16},
    {L"八芒星の石畳",{.46f,0,-11.95f},{.03f,20.f,-8.86f},78,15.16},
    {L"夕暮れの中庭",{-3.46f,0,-16.38f},{-.53f,23.25f,1.39f},65,18.63},
    {L"こぼれる水",{-3.08f,0,-11.52f},{-5.24f,21.39f,-8.35f},57,10.11},
    {L"木漏れ日の回廊",{lane,0,-13.62f},{12.78f,22.11f,-10.72f},66,15.16}
};
constexpr int gardenStart=14;
constexpr int visits=int(std::size(stops));
inline rain::Take view(int id,float sec=0){
    if(id<0||id>=visits||!std::isfinite(sec)||sec<0||sec>3600)
        throw std::runtime_error("Invalid arrival view or elapsed seconds outside 0..3600");
    // On ordinary days the map is pinned up instead of laid out on the seat.
    Still v=stops[id];
    if(id==16&&!expedition){v.eye={4.61f,0,-.985f};v.look={5.909f,21.61f,-.984f};v.lens=36;}
    if(id==15||id==16)v.look.y+=terrain.floor(world({v.look.x,0,v.look.z}))-20.f;
    auto a=take(0,v.hour+sec/3600.);
    if(id==6||id==13)a.time=0;
    a.time+=sec;
    V p=v.eye;
    if(p.y==0)p.y=floorY(p)+1.6f;
    a.camera=fixedOut(p,v.look,v.lens);
    return a;
}
inline void still(int id,int width,int spp,const std::filesystem::path& name,float sec){
    if(width<320||width>3840||width%16||spp<1||spp>256||name.extension()!=L".png"||
        std::filesystem::exists(name))throw std::runtime_error("Arrival needs an unused PNG, width multiple of 16, valid spp");
    // A high wide shot is deliberately not a walking bookmark.
    auto a=view(id==visits?gardenStart:id,sec);
    if(id==visits)a.camera=fixedOut({6.63f,31.34f,-25.96f},{-.73f,20.89f,-5.66f},68);
    daybook::prepare(a);rain::skyClock=a.observation;
    open[entrance]=0;setPortal(0);
    shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,name.wstring());
}
inline void check(Mesh& m){
    auto expect=[](bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);};
    int errors=0,rays=0,paint=0,swings=0;
    for(auto& h:m.hands)if(h.door==bob)swings++;
    for(auto& tri:m.tris)if(tri.mat.mode==IgnisSilk&&loom::index(tri.mat.albedo)==loom::Fortis)paint++;
    expect(paint==2&&swings==1,"Portrait or pendulum missing");
    int rose=0,map=0,grass=0;
    for(auto& t:m.tris)if(t.mat.mode==IgnisSilk){
        int id=loom::index(t.mat.albedo);
        rose+=id==loom::Windrose;grass+=id==loom::Clover;
        if(id==loom::FieldMap){
            map++;
            V p=local(t.a);
            expect(expedition?fabsf(p.z+17)<.36f:fabsf(p.z+.984f)<.47f,"Wrong map location");
        }
    }
    expect(rose==448&&map==(expedition?72:2)&&grass>0,"Incomplete courtyard");
    printf("COURT %s, rose %d map %d clover %d faces\n",expedition?"journey":"ordinary",rose,map,grass);
    for(float s:{-1.f,1.f})for(int j=0;j<bays;j++){
        V p(s*lane,22.f,gap(j));
        float clearance=0;
        expect(covered(p)&&!covered({s*(inner-.7f),p.y,p.z})&&
               !m.clear(world(p),world(p)+up(5.f),clearance)&&clearance>1.6f,"Arcade canopy");
    }
    for(int i=0;i<=240;i++){
        auto motion=pendulum(i*halfBeat/120.f);
        V p=local(motion.point(world(pivot-up(drop))));
        expect(fabsf(len(p-pivot)-drop)<.001f&&p.y-.221f>21.32f&&fabsf(p.x)+.221f<.46f,"Pendulum travel");
    }
    float hit;
    for(int i=0;i<visits;i++){
        auto c=view(i).camera;
        V p=local(c.eye);
        if(!inside(p)){printf("Bad arrival stop %d\n",i);errors++;}
        if(i<2||i==11||i==13)expect(m.clear(c.eye,world({0,26.84f,23.712f}),hit),"Hidden eyes");
        if(i==0||i==13)for(float s:{-1.f,1.f})
            expect(m.clear(c.eye,world({s*3.583f,25.51f,22.969f}),hit),"Hidden lion");
    }
    auto test=[&](V a,V b){
        int n=int(ceilf(len(b-a)/.135f));
        V direction=unit(b-a),sideward=cross(direction,up());
        for(int j=0;j<=n;j++)for(float s:{0.f,-.225f,.225f}){
            V p=mix(a,b,float(j)/n)+sideward*s;p.y=floorY(p)+1.6f;
            V eye=world(p);
            bool floor=!m.clear(eye,eye-up(1.95f),hit)&&fabsf(hit-1.6f)<.153f;
            bool head=m.clear(eye-up(1.34f),eye+up(.32f),hit);
            if(!floor||!head||!inside(p)){
                if(errors<8)printf("Arrival x %.2f z %.2f y %.2f floor %d head %d inside %d\n",p.x,p.z,p.y,int(floor),int(head),int(inside(p)));
                errors++;
            }
            rays++;
        }
        V goal=local(glide(world(a),world(b)-world(a)));
        if(len(flat(goal-b))>.004f)errors++;
    };
    for(float s:{-1.f,1.f}){
        V route[]={{0,0,3.48f},{s*lane,0,3.48f},{s*lane,0,-20.43f},{0,0,-20.43f}};
        for(int j=1;j<4;j++){test(route[j-1],route[j]);test(route[j],route[j-1]);}
        V in(s*6.66f,0,shortcut(6.66f)),out(s*lane,0,shortcut(lane));
        test(in,out);test(out,in);
    }
    for(float x:{-1.35f,-.45f,.45f,1.35f})test({x,0,-16.1f},{x,0,7.2f});
    test({0,0,13.28f},{0,0,21.813f});
    test({0,0,17.28f},{-2.82f,0,17.28f});
    test({0,0,19.5f},{4.846f,0,19.5f});
    test({0,0,15.018f},{-2.84f,0,15.018f});
    expect(!inside({0,22.4f,22.88f})&&!inside({-3.75f,22.4f,17.27f})&&
           !inside({4.28f,22.4f,21.8f}),"Reception furniture");
    printf("ARRIVAL %d views, %d samples, %d errors, portrait %d triangles, pendulum 241 poses\n",visits,rays,errors,paint);
    expect(!errors,"Arrival clearance");
    lane::Sounds bank;lane::Mixer mixdown(bank);
    auto frame=view(6);
    lane::Listener ear{};
    ear.camera=frame.camera;ear.citySound=true;ear.day=frame.observation.day;
    lane::PCM samples;int peak=0;
    for(int j=0;j<2120;j++){
        ear.hour=frame.observation.hour+j/360000.;
        mixdown.render(ear,samples);
        for(auto s:samples)peak=std::max(peak,abs(int(s)));
    }
    expect(mixdown.tolls==terrace::strikes&&peak>100&&peak<32700,"Entrance bell");
    ear.hour=22.99;mixdown.render(ear,samples);
    ear.hour=23.002;mixdown.render(ear,samples);
    expect(mixdown.tolls==terrace::strikes,"Toll after a jump");
    printf("ARRIVAL 11 strokes peak %d, no retrigger on seek\n",peak);
}
}
