struct Shot{const wchar_t* name;Camera camera;};
Camera overlook(V p,V offset,V aim,float fov=48){return {p+offset,p+aim,fov};}
Camera front(V a,V b){V f=unit(flat(b-a));return {a+f*21+up(1.32f),a-f*12+up(10),52};}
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
    {L"南の水路と商業区",{world(352,-1740,332),world(62,-1012,15),48}}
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
    printf("City audit %s\n",ok?"PASS":"FAIL");return ok;
}
}
