struct Shot{const wchar_t* name;Camera camera;};
Camera overlook(V p,V offset,V aim,float fov=48){return {p+offset,p+aim,fov};}
Camera front(V a,V b){V f=unit(flat(b-a));return {a+f*21+up(1.32f),a-f*12+up(10),52};}
const V ovenStreet=unit(flat(S::bridgeS-S::bakery)),ovenSide=rightOf(ovenStreet);
const V northFacade=S::northWing-N*21;
Shot shots[]={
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
    {L"船着き場",{{-30,2.83f,-3.64f},{1,7.1f,5},41}},
    {L"商店街",{{-16,7.57f,-76},{0,9,-13},54}} ,
    {L"南門の内側",{world(9,-1612,12),world(0,-1680,17),44}},
    {L"西門と西の外橋",{world(-1990,-12,136),world(-1680,-121,14),43}},
    {L"北門と北の外橋",{world(-480,1816,69),world(-470,1330,20),38}},
    {L"東門と東の外橋",{world(1974,-15,124),world(1645,125,16),43}},
    {L"市庁舎",{world(120,-47,92),S::civic+up(18),46}},
    {L"議会議事堂",{S::council-N*87+up(19),S::council+up(17),45}},
    {L"大聖堂の上空",{S::sanctuary-N*177+E*57+up(72),S::sanctuary+up(39),48}},
    {L"図書館塔裏",{S::bench+E*4+N*6+up(2.47f),S::bench+up(1.02f),47}},
    {L"中央高台から南へ",{world(28,38,401),world(0,-701,0),53}},
    {L"東の工房街",{world(1295,74,15.2f),world(1167,86,15),52}},
    {L"北門通り",{world(-474,1238,18),world(-476,1175,16),56}},
    {L"西門通りの折れ",{world(-825,-113,27),world(-661,-25,30),48}},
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
    {L"宵の橋と灯り",{{-26.6f,2.41f,-6.25f},{1,6.63f,4.12f},41}},
    {L"蜂蜜パンの店",{}},
    {L"ミルの喫茶店",{}},
    {L"生活鍛冶の店",{}},
    {L"商工会の窓口",{}},
    {L"煮込み食堂",{}},
    {L"製本屋",{}},
    {L"薬草店",{}},
    {L"花屋",{}},
    {L"天球儀の工房",{}},
    {L"麦穂と蜂",{}},
    {L"金色の目のミル",{}},
    {L"炎と金床",{}},
    {L"商いの天秤",{}},
    {L"湯気の立つ鉢",{}},
    {L"栞のある本",{}},
    {L"薬瓶と若葉",{}},
    {L"八重の花",{}},
    {L"星の軌道",{}},
    {L"ミルの特等席",{}},
    {L"工房の炉",{}},
    {L"掲示と天秤",{}},
    {L"蜂蜜パンの朝",{}},
    {L"古書の背",{}},
    {L"坂から見た棟飾り",{}},
    {L"通りの連なり",{}},
    {L"軒灯と食堂",{}},
    {L"橋へ向かう夕べ",{}},
    {L"運河の風",{}},{L"商店街の三角旗",{}},{L"蜂蜜パンの縞庇",{}},
    {L"風に揺れる花屋の裾",{}},{L"ミルの店の染め布",{}},{L"橋から見た星章",{}},
    {L"喫茶店の看板",{}},{L"鍛冶場の金具",{}},{L"宵の風",{}},
    {L"内環運河の船着場",{}},{L"舳先のもやい綱",{}},{L"桟橋の吊り灯",{}},
    {L"白猫の看板",{}},{L"喫茶店の二階",{}},{L"河岸の梢",{}},
    {L"樽を積む舟",{}},{L"橋を照らす灯",{}},{L"暮れゆく運河",{}},
    {L"水面の朝霧",{}},{L"橋影の朝",{}},{L"パン屋の朝市",{}},
    {L"色壁と小舟",{}},{L"西の残照",{}},{L"水際の灯",{}},
    {L"樽舟と吊り灯",{}},{L"花の欄干",{}},{L"宵の九軒",{}},
    {L"パン屋前の石畳",{}},{L"喫茶店の軒先",{}},{L"暮れなずむ商店街",{}},
    {L"石橋の朝露",{}},{L"護岸に沿って",{}},{L"運河の窓辺",{}},
    {L"アーチの根元",{}},{L"壁と梁",{}},{L"橋を渡る灯",{}},
    {L"水やりのあと",{}},{L"朝のパン屋",{}},{L"花壇の木陰",{}},
    {L"白猫の看板",{}},{L"蜂蜜色の縁",{}},{L"工房の鉄と火",{}},
    {L"敷居をまたぐ",{}},{L"花屋の店先",{}},{L"灯がともる頃",{}},
    {L"食堂の敷居",{}},{L"白猫の店の取っ手",{}},{L"工房の扉",{}},
    {L"塗り直した窓",{}},{L"剥がれた漆喰",{}},{L"パン屋の二階",{}},
    {L"葺き直した瓦",{}},{L"水路沿いの二軒",{}},{L"食堂の夕支度",{}}
};
constexpr int shotCount=sizeof(shots)/sizeof(Shot);
constexpr int shotPageSize=9;
float tradeDusk(int j){return j==Smith?.7f:j==Kitchen?.83f:j==Orrery?.88f:0.f;}
void shopShots(){
    for(int j=0;j<Trades;j++){
        Front m=heroFront[j];
        if(!m.width)throw std::runtime_error("Missing shop "+std::to_string(j));
        shots[j+63].camera={m.pt(j==Guild?-6.4f:-7.31f,1.65f,j==Guild?7.2f:6.25f),m.pt(j==Guild?-1.04f:-.78f,2.15f,1.21f),38};
        shots[j+72].camera={m.board()-rightOf(m.f)*2.69f+m.f*.98f-up(.335f),m.board(),37};
    }
}
float sceneDusk(int i){
    const float sky[]={.0f,.884f,0.f,0.f,0.f,.0f,.0f,.962f,.898f};
    if(i>=135){constexpr float cue[]={.735f,.42f,.34f,.631f,.631f,.34f,.306f,.662f,.875f};
        static_assert(sizeof(cue)/sizeof(*cue)==shotCount-135);return cue[i-135];}
    if(i>=126){constexpr float cue[]={.28f,.29f,.31f,.26f,.33f,.68f,.26f,.34f,.913f};
        static_assert(sizeof(cue)/sizeof(*cue)==9);return cue[i-126];}
    if(i>=117){constexpr float cue[]={.29f,.16f,.94f,.035f,.34f,.81f,.27f,.34f,.96f};
        static_assert(sizeof(cue)/sizeof(*cue)==9);return cue[i-117];}
    if(i>=108){constexpr float cue[]={.0f,.01f,.29f,.32f,.81f,.96f,.97f,.94f,.96f};
        static_assert(sizeof(cue)/sizeof(*cue)==9);return cue[i-108];}
    if(i>=99){constexpr float time[]={.13f,.0f,.90f,.04f,.37f,.01f,0.f,.80f,.90f};return time[i-99];}
    if(i>=90)return i==98?.92f:i==97?.72f:0;
    return i>=81?sky[i-81]:i>=63?tradeDusk((i-63)%9):i==62?1.f:0;
}
void details(){
    auto stage=[&](int j,int k,V e,V t,float fov){
        auto front=heroFront[k];
        shots[81+j].camera={front.pt(e.x,e.y,e.z),front.pt(t.x,t.y,t.z),fov};
    };
    stage(0,MilkCafe,{.349f,1.558f,4.03f},{1.21f,1.015f,2.42f},32);
    stage(1,Smith,{-1.844f,1.768f,5.43f},{.894f,1.385f,1.187f},34);
    stage(2,Guild,{-2.376f,1.646f,5.316f},{.475f,1.615f,1.298f},33);
    stage(3,Bakery,{-.38f,1.756f,4.81f},{1.23f,1.324f,1.401f},32);
    stage(4,Bindery,{-1.501f,1.486f,3.8f},{.689f,1.409f,.91f},31);
    stage(5,Bakery,{-5.93f,14.84f,5.41f},{1.064f,13.44f,-2.704f},39);
    stage(6,Bakery,{-10.667f,2.688f,6.68f},{6.81f,3.041f,6.33f},49);
    stage(7,Kitchen,{-6.62f,2.272f,4.031f},{-2.91f,2.734f,1.431f},41);
    stage(8,MilkCafe,{-5.67f,1.689f,4.914f},{8.674f,2.475f,5.57f},49);
    V d=unit(flat(S::bridgeS-S::bakery)),x=rightOf(d);
    V line=mix(S::bakery,S::bridgeS,.128f)+up(4.49f);
    V b=heroFlag;
    shots[90].camera={b+V(1.93f,-.25f,-3.24f),b+side(.24f),35};
    shots[91].camera={line-d*2.24f-x*1.8f-up(.39f),line+x*.34f,35};
    stage(11,Bakery,{-3.5f,2.11f,4.65f},{.41f,2.54f,1.74f},30);
    stage(12,Flowers,{-1.68f,2.12f,3.86f},{.26f,2.47f,1.96f},32);
    stage(13,MilkCafe,{-1.31f,1.83f,5.48f},{2.3f,2.5f,1.89f},33);
    shots[95].camera={b+V(2.76f,.24f,2.67f),b+side(.12f),35};
    shots[96].camera=shots[73].camera;
    shots[97].camera=shots[74].camera;
    shots[98].camera={line-d*4.6f+x*.81f-up(1.03f),line+d*6-up(1.32f),43};
    if(previousTown){for(int j=99;j<shotCount;j++)shots[j].camera=shots[90].camera;return;}
    auto p=moored[0],q=quayLamp[0],r=bowLine[0],s=moored[1];
    shots[99].camera={p+V(-8.35f,2.37f,5.72f),p+V(1.22f,1.92f,.55f),38};
    shots[100].camera={r+V(2.47f,.81f,-.96f),r+V(-.19f,.149f,-.369f),32};
    shots[101].camera={q+V(-3.21f,-.26f,.68f),q+V(.17f,.226f,.14f),36};
    Front m=heroFront[MilkCafe];
    shots[102].camera={m.board()-rightOf(m.f)*3.08f+m.f*2.06f-up(.13f),m.board()+up(.223f),36};
    shots[103].camera={cafePane+cafeFace*3.92f+rightOf(cafeFace)*1.14f-up(.36f),cafePane+cafeFace*.26f,38};
    shots[104].camera={treeTop+V(-6.33f,.72f,-6.22f),treeTop+V(1.14f,-1.84f,-1.95f),46};
    shots[105].camera={s+V(7.49f,1.93f,4.53f),s+V(-.26f,1.722f,.12f),39};
    V l(-22,8.21f,bank(-22,1)-1.19f);
    shots[106].camera={l+V(-3.41f,-.26f,-.19f),l+V(.84f,.238f,-.53f),40};
    shots[107].camera={p+V(-7.34f,1.17f,7.31f),p+V(9.44f,3.85f,3.86f),42};
    shots[108].camera={{-13,2.05f,6.67f},{-47,4.62f,-6.25f},47};
    shots[109].camera={p+V(-8.35f,2.57f,6.72f),p+V(2.22f,2.72f,1.05f),39};
    shots[110].camera=shots[87].camera;
    shots[111].camera={{-73,3.43f,10.1f},{-46,6.11f,-6},52};
    shots[112].camera={{-31,2.14f,8.6f},{-51,4.18f,-3.21f},47};
    shots[113].camera={{-57,1.64f,2.5f},{-38,3.54f,-8},50};
    shots[114].camera={{-10.92f,2.21f,-2.79f},{-44,5.23f,-5.4f},51};
    shots[115].camera={{-9.22f,6.25f,6.96f},{-44,7.93f,-4.68f},43};
    shots[116].camera={{-11.42f,2.18f,5.23f},{-41,5.42f,-6.92f},52};
    stage(36,Bakery,{-9.73f,.91f,5.43f},{2.7f,.14f,5.11f},48);
    stage(37,MilkCafe,{-3.61f,1.27f,3.68f},{2.07f,1.54f,.8f},46);
    stage(38,Bakery,{-7.95f,1.38f,5.1f},{7.68f,1.9f,5.53f},53);
    shots[120].camera={{1.92f,5.91f,-11.37f},{.33f,5.92f,4.55f},50};
    shots[121].camera={{-23.02f,1.59f,-6.34f},{-32,2.38f,-10.16f},48};
    shots[122].camera={{-28.23f,4.76f,-4.25f},{-34.27f,4.56f,-8.45f},47};
    shots[123].camera={{-10.28f,1.29f,5.81f},{-4.22f,2.26f,1.57f},50};
    stage(43,Bakery,{2.69f,5.71f,3.82f},{-.4f,5.28f,.5f},45);
    shots[125].camera={{-1.64f,6.02f,11.72f},{-3,6.84f,-3.92f},51};
    stage(45,Flowers,{-1.11f,1.376f,4.742f},{.59f,.32f,2.79f},36);
    stage(46,Bakery,{-3.43f,1.345f,3.64f},{-1.95f,.475f,1.3f},34);
    shots[128].camera={ground(1.8f,16.46f)+up(1.26f),ground(3.77f,19.66f)+up(.385f),37};
    auto blade=[&](int i,int trade,float d,float side,float rise,float fov){
        auto b=heroFront[trade];V center=b.board();
        shots[i-1].camera={center-rightOf(b.f)*d+b.f*side+up(rise),center+up(.08f),fov};
    };
    blade(130,MilkCafe,2.39f,.784f,-.223f,39);
    blade(131,Bakery,2.43f,1.067f,-.32f,35);
    blade(132,Smith,2.53f,1.03f,-.296f,37);
    stage(51,Bakery,{-4.43f,1.37f,3.09f},{-3.11f,.314f,.81f},37);
    stage(52,Flowers,{-3.391f,1.08f,4.72f},{1.51f,1.18f,2.29f},42);
    stage(53,Bakery,{-7.96f,1.563f,4.286f},{-1.09f,1.987f,2.61f},47);
    stage(54,Kitchen,{-4.694f,1.053f,2.98f},{-3.123f,.551f,.578f},34);
    stage(55,MilkCafe,{-3.793f,1.432f,2.165f},{-2.945f,1.074f,.295f},26);
    stage(56,Smith,{-5.16f,1.207f,3.82f},{-2.404f,1.166f,.38f},39);
    auto quay=[](int id,int wharf,V e,V t,float fov){
        auto& h=properties[wharfLots[wharf]];
        Front b{h.p,h.f,h.width};
        shots[id-1].camera={b.pt(e.x,e.y,e.z),b.pt(t.x,t.y,t.z),fov};
    };
    quay(139,1,{-4.55f,5.569f,3.69f},{-2.59f,4.999f,.29f},36);
    quay(140,2,{-3.23f,5.747f,4.18f},{-.674f,4.984f,.29f},41);
    stage(59,Bakery,{3.47f,5.51f,4.283f},{.02f,4.93f,.349f},42);
    auto& roof=properties[shopLots[Bakery]];
    stage(60,Bakery,{8.67f,roof.height+11.3f,2.89f},{1.11f,roof.height+4.89f,-3.29f},45);
    quay(143,2,{-7.95f,5.64f,12.28f},{-3.73f,4.54f,0},47);
    stage(62,Kitchen,{-6.12f,1.566f,4.069f},{-1.45f,1.481f,1.26f},45);
}
constexpr int houseClips=5;
Camera keeperClip(int shot,float t,float& dusk){
    constexpr int takes[]={136,137,140,143,144};
    static_assert(sizeof(takes)/sizeof(*takes)==houseClips);
    int index=takes[shot]-1;
    Camera c=shots[index].camera;
    V f=unit(c.look-c.eye),slide=unit(cross(up(),f));
    constexpr float travel[]={.49f,-.309f,.9f,2.51f,1.15f};
    V delta=(shot==4?f:slide)*travel[shot]*(t-.5f);
    c.eye+=delta;c.look+=delta*(shot==1?.085f:.52f);
    dusk=sceneDusk(index);
    return c;
}
Camera downspout(){
    auto& b=heroFront[Bakery];float u=b.width*-.5f+.176f;
    return {b.pt(u+1.31f,1.02f,2.855f),b.pt(u+.27f,.257f,.992f),33};
}
constexpr int lifeClips=5;
Camera lifeClip(int shot,float t,float& dusk){
    constexpr int takes[]={129,127,130,135,117};
    static_assert(sizeof(takes)/sizeof(*takes)==lifeClips);
    int id=takes[shot]-1;
    Camera c=shots[id].camera;
    V f=unit(c.look-c.eye),slide=unit(cross(up(),f));
    constexpr float travel[]={.95f,.79f,-.44f,1.06f,1.46f};
    float s=t-.5f;
    V delta=(shot==1||shot==2?slide:f)*travel[shot]*s;
    c.eye+=delta;c.look+=delta*(shot==2?.11f:.57f);
    dusk=sceneDusk(id);
    return c;
}
constexpr int finishClips=5;
Camera finishClip(int shot,float t,float& dusk){
    constexpr int takes[]={121,118,123,120,117};
    static_assert(sizeof(takes)/sizeof(*takes)==finishClips);
    int id=takes[shot]-1;
    dusk=sceneDusk(id);
    Camera c=shots[id].camera;
    V shift=unit(c.look-c.eye)*((t-.5f)*(shot==2?.75f:1.62f));
    c.eye+=shift;c.look+=shift*.47f;
    if(shot==4)dusk=.76f+.20f*smooth(0,1,t);
    return c;
}
constexpr int lowlandClips=6;
Camera lowlandClip(int j,float t,float &dusk){
    constexpr int frames[]={110,109,111,113,114,117};
    static_assert(sizeof(frames)/sizeof(*frames)==lowlandClips);
    int index=frames[j]-1;dusk=sceneDusk(index);
    Camera c=shots[index].camera;
    V shift=unit(c.look-c.eye)*((t-.5f)*(j==2?1.42f:2.32f));
    c.eye+=shift;c.look+=shift*.5f;return c;
}
// A water study. Keep the tips of the hull in view on the top-down pass.
constexpr int riverClips=4;
Camera riverClip(int j,float t,float& dusk){
    float u=t-.5f;
    if(j==1){
        dusk=0;
        V p=moored[0];
        return {p+V(3.89f+u*1.4f,4.04f,2.05f),p+V(2.32f+u*.83f,.49f,-.15f),49};
    }
    int index=j==0?99:j==2?105:107;
    dusk=sceneDusk(index);
    Camera c=shots[index].camera;
    V front=unit(c.look-c.eye),slide=unit(cross(up(),front));
    c.eye+=slide*(u*(j==0?1.88f:1.26f))+front*(u*(j==0?1.24f:.89f));
    c.look+=slide*(u*.37f);
    return c;
}
constexpr int tideClips=6;
Camera tideClip(int j,float t,float& dusk){
    const int id[]={99,100,104,102,103,101};
    int index=id[j];
    Camera c=shots[index].camera;
    V d=unit(c.look-c.eye);
    float pan=(t-.5f)*(j==0?1.48f:j==2?.78f:.093f);
    c.eye+=rightOf(d)*pan+d*(t*(j==0?.94f:.095f));
    dusk=sceneDusk(index);return c;
}
constexpr int windClips=5;
Camera breezeClip(int j,float t,float& dusk){
    int view[]={90,91,92,96,98};
    int i=view[j];
    Camera c=shots[i].camera;
    V f=unit(flat(c.look-c.eye)),x=unit(cross(up(),f));
    float along[]={.49f,.55f,.33f,.26f,2.64f},slide[]={.93f,1.26f,1.9f,.91f,.54f};
    float u=t-.5f;
    c.eye+=x*(slide[j]*u)+f*(along[j]*u);
    if(j==1||j==2)c.look+=x*(slide[j]*u*.79f);
    dusk=sceneDusk(i);return c;
}
constexpr int streetClips=9;
Camera parade(int j,float t,float& dusk){
    const int poses[]={86,87,72,81,66,70,65,71,89};
    int i=poses[j];
    Camera c=shots[i].camera;
    dusk=sceneDusk(i);
    float a=t-.5f;
    V f=unit(flat(c.look-c.eye)),r=unit(cross(up(),f));
    float along[]={1.72f,5.6f,.65f,.29f,1.3f,2.1f,2.f,1.66f,6.2f};
    float across[]={4.7f,1.f,1.12f,.82f,3.81f,2.916f,3.6f,1.763f,-.94f};
    c.eye+=f*(a*along[j])+r*(a*across[j])+up(a*(i==81?-.153f:.172f));
    if(i==86)c.eye+=up(-a*1.49f);
    if(i!=72&&i!=81)c.look+=r*(a*across[j]*.38f);
    return c;
}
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
    if(!previousTown){
        int misses=0,grounded=0;
        for(auto& g:island.gates){
            V a=world(g[0],g[1]);
            if(island.waterAt(a)||fabsf(on(a).y-g[4])>.05f)++misses;
        }
        for(auto& s:island.spans){
            V a=world(s[0],s[1]),b=world(s[2],s[3]);
            V p=flat((a+b)*.5f)+up(s[5]);
            if(!island.waterAt(p)||mesh.clear(p+up(.34f),p-up(.2f),d))++misses;
        }
        for(auto& r:routes)if(r.afloat)
            for(float t=0;t<r.length;t+=1.f)if(!island.waterAt(r.point(t)))++grounded;
        printf("Island: %d gate/deck mismatches, %d grounded boat stations\n",misses,grounded);
        ok&=!misses&&!grounded;
    }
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
        if(previousTown&&fabsf(r-S::radius)<11)groundLevel=0;
        if(previousTown&&fabsf(r-S::moat)<60)groundLevel=S::riverLevel;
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
    for(int j=0;j<streetClips;j++)for(int k=0;k<=72;k++){
        float dusk;
        auto c=parade(j,k/72.f,dusk);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.68f,d)){
            printf("Parade %d at %d blocked %.3f\n",j,k,d);ok=false;break;
        }
    }
    for(int j=0;j<windClips;j++)for(int k=0;k<=72;k++){
        float light;auto c=breezeClip(j,k/72.f,light);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.72f,d)){
            printf("Breeze %d at %d blocked %.3f\n",j,k,d);ok=false;break;
        }
    }
    for(int j=0;j<tideClips;j++)for(int k=0;k<=72;k++){
        float light;auto c=tideClip(j,k/72.f,light);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.72f,d)){
            printf("Tide %d at %d blocked %.3f\n",j,k,d);ok=false;break;
        }
    }
    if(!previousTown)for(int j=0;j<houseClips;j++)for(int k=0;k<=72;k++){
        float cue;auto c=keeperClip(j,k/72.f,cue);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.75f,d)){
            printf("House %d at %d blocked %.3f\n",j,k,d);ok=false;break;
        }
    }
    if(!previousTown)for(int j=0;j<lifeClips;j++)for(int k=0;k<=72;k++){
        float cue;auto c=lifeClip(j,k/72.f,cue);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.75f,d)){
            printf("Life %d at %d blocked %.3f\n",j,k,d);ok=false;break;
        }
    }
    if(!previousTown)for(int j=0;j<finishClips;j++)for(int k=0;k<=72;k++){
        float cue;auto c=finishClip(j,k/72.f,cue);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.75f,d)){
            printf("Finish %d at %d blocked %.3f\n",j,k,d);ok=false;break;
        }
    }
    if(!previousTown)for(int j=0;j<lowlandClips;j++)for(int k=0;k<=72;k++){
        float light;auto c=lowlandClip(j,k/72.f,light);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.75f,d)){
            printf("Lowland %d at %d blocked %.3f\n",j,k,d);ok=false;break;
        }
    }
    if(!previousTown){
        // Mode numbers include the material offset. Require one board per
        // address and one individual storefront for each of the nine trades.
        int sources[ContactKinds]{};
        for(const auto& mark:streetContacts){
            ++sources[mark.kind];
            if(!(mark.rx>0&&mark.rz>0&&std::isfinite(dot(mark.p,mark.p))))ok=false;
            if((mark.kind==Doorstep||mark.kind==Drain||mark.kind>=YardSweep)&&fabsf(len(mark.out)-1)>.001f)ok=false;
        }
        Camera drain=downspout();
        if(!mesh.clear(drain.eye,drain.eye+unit(drain.look-drain.eye)*1.32f,d))ok=false;
        if(sources[Drain]!=2*Trades||sources[Doorstep]!=Trades||!sources[FlowerPot]||!sources[FlowerBed])ok=false;
        printf("Contacts: %zu marks, %d pots %d beds %d casks %d doors %d drains\n",streetContacts.size(),
            sources[FlowerPot],sources[FlowerBed],sources[Cask],sources[Doorstep],sources[Drain]);
        int matches=0,featured[Trades]{};
        std::vector<const Tri*> blades;
        for(auto& t:mesh.tris)if(t.mat.mode>=Panel+SignBase&&t.mat.mode<Panel+SignBase+Trades)
            blades.push_back(&t);
        for(const auto& addr:mesh.addresses){
            int count=0;
            for(auto t:blades)if(t->mat.mode==Panel+SignBase+addr.id&&len(t->a-addr.m.board())<.001f
                &&dot(facing(*t),rightOf(addr.m.f))>.999f&&t->a.y-t->f.y*.5f>=addr.m.origin.y+2.19f)++count;
            if(count==1)++matches;
            if(addr.featured&&len(addr.m.origin-heroFront[addr.id].origin)<.001f)++featured[addr.id];
        }
        for(int n:featured)if(n!=1)ok=false;
        if(matches!=mesh.frontCount||mesh.addresses.size()!=mesh.frontCount||!matches)ok=false;
        printf("Market: %d matching signs, %d total\n",matches,mesh.frontCount);
    }
    printf("City audit %s\n",ok?"PASS":"FAIL");return ok;
}
}
