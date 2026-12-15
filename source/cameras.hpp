struct Shot{const wchar_t* name;Camera camera;};
Camera overlook(V p,V offset,V aim,float fov=48){return {p+offset,p+aim,fov};}
Camera front(V a,V b){V f=unit(flat(b-a));return {a+f*21+up(1.32f),a-f*12+up(10),52};}
const V ovenStreet=unit(flat(S::bridgeS-S::bakery)),ovenSide=rightOf(ovenStreet);
const V northFacade=S::northWing-N*21;
const Shot shots[]={
    {L"全景・南の空", {world(295,-3370,2120),world(0,-377,18),42}},
    {L"イグニス寮",front(S::ignis,S::stairTop)},
    {L"黒猫の石段",{S::stairTop+up(1.63f),S::lane+up(6),56}},
    {L"学園坂", {S::slopeMid+up(1.87f),S::slopeBend+up(10.32f),48}},
    {L"学園正門",{S::gate-N*38+up(.49f),S::gate+up(11),51}},
    {L"中庭と北棟",{S::quad-N*24+up(2.77f),S::northWing+E*22+up(39),56}},
    {L"図書館塔",{S::library-N*42+E*18+up(3.5f),S::library+up(20),68}},
    {L"公開演習場",{S::arena+E*47-N*52+up(34),S::arena+up(4),47}},
    {L"白い時計塔",{world(223,-356,186),S::clock+up(79),40}},
    {L"アズライト寮",front(S::azurite,S::books)},
    {L"クロノス寮",front(S::chronos,S::workshop)},
    {L"製本工房と庭園",{S::park+up(1.71f),S::books+up(6),52}},
    {L"工房通り",{S::atelier+up(1.83f),S::radialMid+up(4),51}},
    {L"南の外橋",{S::outBridge+up(4),S::south+up(15),36}},
    {L"河岸の朝市",{S::market+up(1.75f),S::station+up(13),58}},
    {L"門外の市",{S::fair+up(1.68f),S::outBridge+up(7),54}},
    {L"本校と高台",{world(-450,-734,327),world(-124,-230,54),43}},
    {L"西南の実技校",{S::annex+E*210-N*312+up(126),S::annex+up(22),46}},
    {L"東から見る運河",{{33,3.97f,-5.51f},{-2,8.27f,4.6f},43}},
    {L"石橋",{V(0,6.53f,0),S::fountain+up(7.34f),49}},
    {L"待ち合わせ",{S::fountain+up(1.52f),V(0,6.54f,0),36}},
    {L"噴水",{V(-.7f,9.49f,51.6f),S::basin+up(3.31f),46}},
    {L"パン屋",{S::bakery+V(-3.45f,1.6f,-4.72f),S::bakery+V(-5.02f,1.95f,3.57f),51}},
    {L"坂下",{S::approach+up(1.58f),V(-8,8,47),52}},
    {L"運河上空",{{-42,54,-66},{4,6,8},47}},
    {L"船着き場",{{-30,3.19f,-8.05f},{1,7.1f,5},41}},
    {L"商店街",{{-16,7.57f,-76},{0,9,-13},54}} ,
    {L"南門の内側",{world(9,-1612,12),world(0,-1680,17),44}},
    {L"西門と西の外橋",{world(-1950,110,105),world(-1680,0,22),43}},
    {L"北門と北の外橋",{world(0,1850,15),world(0,1680,20),38}},
    {L"東門と東の外橋",{world(1890,-80,74),world(1680,0,21),43}},
    {L"市庁舎",{world(120,-47,92),S::civic+up(18),46}},
    {L"議会議事堂",{S::council-N*87+up(19),S::council+up(17),45}},
    {L"大聖堂の上空",{S::sanctuary-N*177+E*57+up(72),S::sanctuary+up(39),48}},
    {L"図書館塔裏",{S::bench+E*4+N*6+up(2.47f),S::bench+up(1.02f),47}},
    {L"中央高台から南へ",{world(28,38,401),world(0,-701,0),53}},
    {L"東の工房街",{world(1295,0,13.2f),world(1170,0,18),52}},
    {L"北の回廊",{world(3,1384,13.76f),world(0,1280,17),56}},
    {L"西の並木通り",{world(-800,0,18),world(-682,0,30),48}},
    {L"水面から見上げる橋",{{-40,1.54f,5.03f},{-2,6.11f,0},36}},
    {L"外周の川と城門",{world(-89,-1771,4),world(0,-1699,17),45}},
    {L"西南の街道",{world(-1452,-2088,46),S::annex+up(86),36}},
    {L"実技校の丘",{S::annex-N*108+E*8+up(3.5f),S::annex+up(41),56}},
    {L"学園地下への入口",{S::under-N*15+up(2.39f),S::under+up(2.92f),48}},
    {L"南の水路と商業区",{world(352,-1740,332),world(62,-1012,15),48}},
    {L"木漏れ日の並木",{{-1.8f,10.08f,71.3f},{-6,14,99},46}},
    {L"橋詰の花壇",{{2.72f,6.62f,15.38f},{4.6f,6.64f,19.75f},37}},
    {L"桟橋とツタ",{{-14,2.39f,-5.3f},{-4.1f,5.5f,1.9f},41}},
    {L"街路樹を見上げる",{{2.05f,9.56f,55.0f},{7.9f,14.68f,40.8f},43}},
    {L"噴水の花",{{-6.1f,9.27f,54.75f},{-11.2f,8.80f,54.55f},33}},
    {L"ベンチ横の木立",{S::bench+E*8+N*4+up(2.13f),S::bench-E*5+N*9+up(3.25f),47}},
    {L"西の通りと時計塔",{world(-698,1,24),world(-520,2,47),44}},
    {L"石橋の欄干",{{-1.95f,6.64f,-10.28f},{-4.22f,6.49f,-6.71f},37}},
    {L"内環運河の夕映え",{{-26.4f,2.67f,-6.37f},{1,7.14f,5},44}},
    {L"水の星・透かし欄干",{{-1.7f,5.98f,2.35f},{-3.88f,5.58f,3.1f},31}},
    {L"舟からの見上げ",{{-13,2.31f,-3.7f},{-3,4.55f,1},37}},
    {L"橋灯と石の回廊",{{-2.03f,5.94f,-6.55f},{-3.8f,5.84f,-2.87f},36}},
    {L"運河の中景",{{-37,3.6f,-4},{-2,6,2},34}},
    {L"運河の遠景",{{-72,5,-3},{0,7,5},32}},
    {L"パン屋の出窓",{S::bakery+ovenSide*1.3f-ovenStreet*3.8f+up(4.13f),S::bakery+ovenSide*7.3f+up(5.13f),36}},
    {L"軒先の鉄細工",{S::bakery+ovenSide*4.09f-ovenStreet*.55f+up(4.11f),S::bakery+ovenSide*7.14f+ovenStreet*1.44f+up(4.65f),30}},
    {L"北棟・薔薇窓",{northFacade-N*7-E*34+up(7.4f),northFacade-E*30.24f+up(7.83f),36}},
    {L"宵の橋と灯り",{{-26.6f,2.41f,-6.25f},{1,6.63f,4.12f},41}}
};
constexpr int shotCount=sizeof(shots)/sizeof(Shot);
constexpr int shotPageSize=9;
constexpr int movieCount=6;
Camera reel(int i,float t,float& dusk){
    dusk=i==0?.71f:(i>=3?.94f:.017f);
    const int id[]={0,1,4,16,8,25};
    Camera c=shots[id[i]].camera;
    V x=unit(cross(up(),c.look-c.eye));
    float travel[]={430,6,4,132,130,8};
    c.eye+=x*((t-.5f)*travel[i])+unit(c.look-c.eye)*((t-.5f)*travel[i]*.42f);
    return c;
}
// One continuous camera motion per shot. Angles and distances are specified in world space.
constexpr int gardenCount=4;
Camera garden(int shot,float t,float& dusk){
    const int pose[]={3,47,23,26};
    Camera c=shots[pose[shot]-1].camera;
    V forward=unit(flat(c.look-c.eye)),right=unit(cross(up(),forward));
    float a=t-.5f;
    dusk=0;
    if(shot==0){
        c.eye+=forward*(a*3.8f)+right*(a*1.6f)-up(a*.44f);
        c.look+=up(2.6f);c.fov=54-3*t;
    }else if(shot==1){
        c.eye+=right*(.73f*a)+forward*(a*.54f)+up(.26f*a);
        c.look+=right*(-a*1.1f)+up(.22f*a);c.fov=36;
    }else if(shot==2){
        c.eye+=forward*(2.32f*a)+right*(a*.47f);c.look+=up(.51f*t);
    }else{
        c.eye+=right*(6.48f*a-.69f)+forward*(4.33f*a)+up(.58f*a);
        c.look+=up(.28f*a);dusk=1;
    }
    return c;
}
constexpr int detailShots=5;
Camera ornaments(int shot,float t,float& dusk){
    // Travelling close-up, then cross the LOD range on an unbroken boat shot.
    const int pose[]={55,56,60,62,63};
    Camera c=shots[pose[shot]-1].camera;
    float a=t-.5f;
    dusk=0;
    if(shot==0){
        c.eye+=along(a*1.32f)-side(a*.47f)-up(a*.26f);
        c.look+=along(a*.44f)+up(a*.052f);
        c.fov=34;
    }else if(shot==1){
        c.eye=V(-12.8f-24.2f*t,2.4f+t*1.08f,-5.42f-2.28f*t);
        c.look=V(-3,4.58f+1.7f*t,1.f+1.04f*t);
        c.fov=36;
    }else if(shot==2){
        c.eye+=ovenStreet*(a*3.91f)+ovenSide*(1.08f*a)+up(.82f*a);
        c.look+=ovenStreet*(a*2.76f)-up(.43f*a);
    }else if(shot==3){
        c.eye+=E*(a*5.67f)-N*(a*1.41f)+up(1.04f*a);
        c.look+=E*(a*.85f)+up(.26f*a);
        c.fov=38;
    }else{
        dusk=.96f;
        c.eye+=V(a*5.6f,a*.68f,-a*5.78f);
        c.look+=V(0,.31f*a,1.78f*a);
    }
    return c;
}
Camera cruise(float t){return track(0,routes[0].length*t);}
bool validate(const Block& mesh){
    bool ok=true;float d=0;
    V centre=(S::bridgeS+S::bridgeN)/2;
    for(float x:{-.65f,.65f}){
        V a=centre+side(x)+up(1.5f),b=S::fountain+up(1.52f);
        bool visible=mesh.clear(a,b,d)&&mesh.clear(b,a,d);
        printf("Meeting sightline %+.2f: %s %.2fm\n",x,visible?"clear":"blocked",d);ok&=visible;
    }
    for(int k=0;k<routeCount;k++){
        auto &path=routes[k];int blocked=0,floorGaps=0;
        auto report=[&](const char* mode,V p,float t,float h){
            if(blocked+floorGaps<26)printf("%d %s at %.1f m (%.2f %.2f %.2f) h%.2f\n",k+1,mode,t,p.x,p.y,p.z,h);
        };
        int samples=int(ceilf(path.length/.56f));
        for(int i=0;i<samples;i++){
            float t=path.length*i/samples;
            V p=eyeAt(k,t)-up(1.56f),q=eyeAt(k,path.length*(i+1)/samples)-up(1.56f);
            if(mesh.clear(p+up(.17f),p-up(.21f),d)){report("floor",p,t,0);floorGaps++;}
            for(float h:{.19f,.81f,1.52f,1.77f}){
                if(!mesh.clear(p+up(h),q+up(h),d)){report("blocked",p,t,h);blocked++;break;}
            }
            for(int dir:{1,-1}){
                Camera c=track(k,t,dir);
                if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*1.55f,d)){report("camera",p,t,1.56f);blocked++;}
            }
        }
        printf("Route %d: %.2fm %d stations, %d blocks, %d missing floors\n",k+1,path.length,samples,blocked,floorGaps);
        ok&=blocked==0&&floorGaps==0;
    }
    for(int i=0;i<shotCount;i++){
        auto a=shots[i].camera;
        float r=radiusOf(a.eye),groundLevel=terrain.floor(a.eye);
        if(fabsf(r-S::radius)<11)groundLevel=0;
        if(fabsf(r-S::moat)<60)groundLevel=S::riverLevel;
        if(a.eye.y<groundLevel+.32f){printf("Camera %d ground clearance %.2f\n",i+1,a.eye.y-groundLevel);ok=false;}
        if(!mesh.clear(a.eye,a.eye+unit(a.look-a.eye)*1.32f,d)){
            printf("Camera %d blocked %.3f\n",i+1,d);ok=false;
        }
    }
    for(int i=0;i<gardenCount;++i)for(int j=0;j<=72;++j){
        float dusk;
        Camera a=garden(i,j/72.f,dusk);
        if(!mesh.clear(a.eye,a.eye+unit(a.look-a.eye)*.75f,d)){
            printf("Garden %d at %d blocked %.3f\n",i+1,j,d);ok=false;break;
        }
    }
    for(int i=0;i<detailShots;++i)for(int j=0;j<=96;++j){
        float dusk;
        Camera a=ornaments(i,j/96.f,dusk);
        if(!mesh.clear(a.eye,a.eye+unit(a.look-a.eye)*.85f,d)){
            printf("Ornaments %d at %d blocked %.3f\n",i,j,d);ok=false;break;
        }
    }
    printf("City audit %s\n",ok?"PASS":"FAIL");return ok;
}
}
