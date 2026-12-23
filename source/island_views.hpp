#pragma once
namespace city::estuary {
// Coordinates read as east, elevation and north. North stays up on the first plate.
inline ignis::Still inlet(const wchar_t* name,V eye,V look,float fov,double hour){
    auto point=[](V p){return V(dot(p-S::clock,E),p.y,dot(p-S::clock,N));};
    return {name,point(eye),point(look),fov,hour};
}
inline const ignis::Still stops[]={
    {L"エルネ川の中洲　北を上に",{0,4620,-375},{0,0,-50},48,10.27},
    {L"南の橋から見た丘と市壁",{473,1780,-3290},{-80,13,-256},51,9.18},
    {L"北西の分かれ瀬と木場",{-2820,920,2030},{-1180,12,831},48,15.32},
    {L"西門通りの折れと舟路",{-1784,604,-516},{-755,35,-44},47,9.44},
    {L"市庁舎を囲む古い丘",{343,582,-702},{13,56,39},50,15.51},
    {L"南門から朝市と石橋へ",{-343,595,-1897},{-8,3,-1180},52,9.27},
    {L"織工町に残る川筋",{391,545,1580},{764,8,675},50,15.85},
    {L"東港の水路と葦原",{2125,653,-1220},{1290,12,-363},52,10.27},
    {L"南東の合流点",{2935,955,-1940},{1490,17,-747},53,16.09},
    {L"実技校の丘から街へ",{-2430,367,-2203},{-435,62,-649},44,8.82},
    {L"暮れゆくアストラ川",{-624,128,-1226},{-211,20,-840},37,17.45},
    {L"北門と北の穀倉道",{-479,106,1818},{-470,18,1330},45,9.15},
    {L"東港の折れ桟橋",{1441,47,-213},{1393,3,-262},46,15.61},
    inlet(L"西取水口　四つの堰",intake::at(26,4.16f,-10),intake::at(0,3.61f,1),46,8.65),
    inlet(L"水門の足もと",intake::at(6.12f,1.33f,4.32f),intake::at(.23f,1.42f,8.22f),51,9.62),
    inlet(L"夕暮れの管理橋",intake::at(20,2.31f,7),intake::at(0,3.61f,0),44,17.28),
    inlet(L"砂さらいの舟",intake::pool(1,3.47f,12),intake::pool(-28,4.7f,36),44,9.18),
    inlet(L"かつての水際",intake::pool(-39,1.51f,24),intake::pool(-30,2.64f,36),46,15.48),
    inlet(L"西の沈砂池",intake::pool(54,48,-35),intake::pool(-29,3,24),44,9.52),
    inlet(L"エルネ川から市壁へ",intake::at(-104,88,-89),intake::at(128,1,0),40,15.37),
    inlet(L"巻き上げ機のそば",intake::at(.96f,6.05f,-.78f),intake::at(-.44f,5.58f,7.35f),55,8.96),
    inlet(L"砂さらい舟と荷揚げ機",intake::pool(-43,2.98f,16),intake::pool(-23,4.07f,34),43,9.62),
    inlet(L"水門越しの残照",intake::at(13.7f,1.58f,-6.3f),intake::at(-.6f,3.15f,-1.64f),48,17.73),
    inlet(L"一日の終わりの荷置き場",intake::pool(-49,4.23f,14),intake::pool(-24,4.81f,35),42,17.58),
    inlet(L"番小屋から水辺へ",intake::at(21,5.49f,1.36f),intake::at(6,4.86f,15.13f),46,9.54),
    inlet(L"管理人の特等席",intake::at(9.58f,2.762f,9.376f),intake::at(12.8f,1.678f,12.44f),46,9.68),
    inlet(L"椅子から見た堰",intake::at(12.33f,2.209f,12.37f),intake::at(7.275f,1.73f,7.34f),52,8.85),
    inlet(L"流れに浮かぶ赤",intake::at(13.95f,.652f,6.674f),intake::at(12.962f,.34f,7.74f),25,9.62),
    inlet(L"桟橋と水門",intake::at(16.51f,2.706f,7.5f),intake::at(10.92f,2.336f,11.56f),44,17.41),
    inlet(L"窓の下の石段",intake::at(6.1f,6.608f,12.136f),intake::at(-.86f,6.39f,19.86f),48,9.62),
    inlet(L"赤屋根の見張り台",intake::at(5.35f,6.427f,14.827f),intake::at(13.31f,1.45f,11.12f),51,8.94),
    inlet(L"番小屋の朝　引継ぎ",intake::at(-.641f,6.29f,19.392f),intake::at(-1.98f,6.119f,22.06f),67,9.22),
    inlet(L"記録机と水位計",intake::at(-2.25f,6.185f,21.89f),intake::at(.56f,5.966f,20.59f),53,8.34),
    inlet(L"夜番の灯",intake::at(.778f,6.225f,19.599f),intake::at(-2.61f,6.187f,21.82f),56,19.14),
    inlet(L"お茶と読みかけの本",intake::at(12.96f,2.559f,10.759f),intake::at(11.661f,1.832f,12.202f),42,9.62),
    inlet(L"釣り糸の先",intake::at(11.592f,.849f,6.375f),intake::at(13.02f,.372f,7.72f),32,8.91),
    inlet(L"桟橋から番小屋を見上げる",intake::at(14.262f,2.638f,10.19f),intake::at(7.996f,3.356f,14.019f),56,10.32),
    inlet(L"番小屋の戸口",intake::at(1.389f,6.162f,15.174f),intake::at(-1.763f,6.041f,19.418f),48,15.42),
    inlet(L"夕涼みの桟橋",intake::at(20.202f,2.612f,6.515f),intake::at(10.079f,2.29f,10.722f),37,17.68),
    inlet(L"石段の水草",intake::at(10.479f,1.569f,9.258f),intake::at(8.568f,.396f,12.422f),43,9.62),
    inlet(L"草陰の小魚",intake::at(9.84f,1.78f,11.043f),intake::at(9.355f,.171f,11.946f),37,9.62),
    inlet(L"流れの際に潜む魚",intake::at(11.35f,1.435f,8.036f),intake::at(11.946f,.122f,8.916f),33,9.62),
    inlet(L"魚籠のそばで",intake::at(14.212f,1.551f,8.918f),intake::at(13.917f,.247f,10.444f),41,9.62),
    inlet(L"浮きと淀み",intake::at(12.16f,4.27f,11.104f),intake::at(11.391f,0,9.387f),52,9.62),
    inlet(L"水際の花",intake::at(8.436f,.79f,11.31f),intake::at(8.513f,.352f,12.577f),37,9.62),
    inlet(L"夏草の夕影",intake::at(11.69f,2.781f,8.33f),intake::at(8.474f,.36f,11.969f),42,17.61),
    inlet(L"流れの際の鱒",intake::at(11.876f,1.04f,8.07f),intake::at(12.092f,.044f,8.899f),25,9.62),
    inlet(L"草陰のローチ",intake::at(9.22f,.704f,11.316f),intake::at(9.25f,.172f,11.91f),36,9.62),
    inlet(L"杭のそばのパーチ",intake::at(14.6f,.74f,9.955f),intake::at(14.63f,.12f,10.39f),31,9.62),
    inlet(L"砂礫のガジョン",intake::at(12.20f,.765f,9.919f),intake::at(12.245f,.007f,10.49f),27,9.62),
};
// The new stops use metres along the survey from W, altitude, and signed
// metres towards river left. Resolve them only once the island has been read.
inline const ignis::Still cutStops[]={
    {L"沈砂池から古川筋へ",{23,14,-16},{118,4.4f,0},44,8.46},
    {L"池尻橋　流れが束になる",{91,2.18f,5.5f},{117,3.23f,1.8f},47,9.27},
    {L"橋脚を分かれる水",{105.2f,1.19f,-3.24f},{110.7f,.96f,-6.82f},49,9.32},
    {L"水尺と曳き綱の階段",{130,2.4f,1},{153,3.12f,13.3f},46,9.65},
    {L"古川筋の最初の曲がり",{170,6.1f,14.9f},{230,4.5f,0},49,9.84},
    {L"舟大工の板場",{360,2.32f,6.25f},{392,4.7f,-14},44,10.14},
    {L"削りかけの舟と古い船台",{392,2.31f,-8.64f},{398,2.34f,-11.98f},52,10.22},
    {L"西門通りの橋へ",{715,4.3f,-4},{767,5.1f,1},44,15.32},
    {L"橋を渡る荷と水辺の家",{784,6.74f,-9},{752,5.76f,13},45,16.47},
    {L"西門橋の残照",{795,1.85f,3},{759,4,-4},42,17.52},
    {L"干し布の並ぶ川曲がり",{1087,3.12f,-1},{1113,4.71f,13},45,15.44},
    {L"並木と通学運河の入口",{1526,4.45f,-5},{1594,4.3f,2},44,8.35},
    {L"朝の古川筋　西から街へ",{36,396,-414},{439,8,42},48,9.75},
    {L"夕灯りの舟大工小屋",{368,2.05f,1.48f},{391,4,-14},46,17.58}
};
// A bank's local frame is only known once cut::survey has run. A null bank
// means the old weir survey, preserving the original wheel camera numbers.
struct MillStop{
    ignis::Still view;
    const cut::WorkBank* bank;
    MillStop(const wchar_t* title,V from,V to,float lens,double hour,const cut::WorkBank* site=nullptr)
        :view{title,from,to,lens,hour},bank(site){}
};
inline const MillStop millStops[]={
    {L"水車の庭　粉挽きと麦搗き",{12.6f,8.48f,8.73f},{-.6f,4.49f,-1.2f},49,9.72},
    {L"堰の上手で分ける水",{-334,8,45},{-309,2.55f,28},46,8.12},
    {L"市壁の内　沈砂池へ戻る水",{58,53,53},{8,3,0},45,10.2},
    {L"暗渠の出口と小さな引き戸",{-13,7.68f,3.35f},{-6.77f,3.48f,-.14f},51,8.94},
    {L"羽根板が水を離れる所",{5.43f,1.37f,1.43f},{1.38f,1.21f,.03f},48,10.86},
    {L"麦穂の看板と荷揚げ戸口",{17.2f,6.41f,-11.61f},{9.39f,5.97f,-10.17f},52,10.75},
    {L"大麦を搗く三連杵",{4.72f,6.11f,7.76f},{.44f,4.87f,6.41f},48,11.47},
    {L"池尻橋の下手　紙漉きと乾燥棚",{12.33f,4.27f,14.28f},{-2,1.37f,24.64f},51,13.84,&cut::paperBank},
    {L"西門橋の先　染物屋の干し庭",{-15.7f,5.69f,7.27f},{1.74f,2.71f,23.17f},49,15.43,&cut::dyeBank},
    {L"夕暮れの染め河岸",{22.17f,2.12f,10.14f},{4.13f,1.21f,21.48f},48,17.33,&cut::dyeBank},
    {L"沈砂池に合流する仕事水",{48.13f,6.42f,37.9f},{36.39f,3.78f,13},42,16.39},
    {L"麦を運ぶ荷車と水車小屋の灯",{28.14f,6.89f,-11.22f},{6.32f,5.6f,-4.9f},42,17.53},
    {L"三つの染め釜と回収溝",{6.71f,2.97f,20.85f},{-.8f,1.08f,22.95f},51,14.14,&cut::dyeBank},
    {L"古川筋　白紙の並ぶ河岸",{-19.44f,5.52f,8.34f},{-4.16f,2.11f,24.29f},47,10.32,&cut::paperBank},
    {L"漉いた紙の水を絞る",{5.18f,2.14f,30.83f},{1.85f,1.56f,27.1f},52,12.04,&cut::paperBank},
    {L"粉挽き室の木覆いと粉箱",{10.46f,6.55f,-5.41f},{8.25f,5.53f,-6.78f},64,11.04},
    {L"染め河岸から干し布の桟橋へ",{-28.3f,25.1f,-23.67f},{15.18f,1.39f,19.5f},46,15.93,&cut::dyeBank},
    {L"紙漉き場から池尻橋と水車の庭を望む",{112,144,-42},{-74,5,-4},49,9.68,&cut::paperBank},
    {L"手押しポンプから漉き舟へ",{6.96f,2.39f,20.49f},{2.11f,1.09f,24.18f},54,11.25,&cut::paperBank},
    {L"染物屋　すすぎ台から物干しまで",{-13.78f,2.38f,18.43f},{-3.66f,1.18f,22.67f},53,13.26,&cut::dyeBank},
    {L"穀物の荷車が出る朝",{29.72f,11.06f,-21.57f},{11.17f,5.56f,-7.01f},48,9.3},
    {L"紙漉き場の取水桟橋",{-7.6f,-1.09f,4.37f},{2.34f,-.87f,14.12f},53,10.36,&cut::paperBank},
    {L"紙の原料をほぐす打ち槽",{6.24f,2.15f,24.32f},{8.45f,1.07f,26.67f},52,12.92,&cut::paperBank},
    {L"西門を越えた染め河岸",{19.61f,6.37f,4.88f},{-.24f,2.54f,23.34f},51,16.29,&cut::dyeBank}
};
inline const MillStop craftStops[]={
    {L"三工房の小広場　川からの朝日",{1.16f,3.13f,-10.41f},{-.12f,2.93f,1.2f},56,9.26,&cut::craftBank},
    {L"道具を届ける足跡",{.42f,11.88f,-3.86f},{-.08f,.13f,.24f},54,15.22,&cut::craftBank},
    {L"柄を届ける近道",{-4.23f,.858f,-2.79f},{-1.32f,.238f,2.57f},53,8.47,&cut::craftBank},
    {L"木工の店　柄合わせ",{.63f,1.63f,-3.77f},{-5.2f,1.59f,-.52f},51,10.56,&cut::craftBank},
    {L"革細工の店　鞘と鞄",{-.46f,1.72f,-3.65f},{5.27f,1.52f,-1.06f},53,8.78,&cut::craftBank},
    {L"鍛冶の店　炉と研ぎ車",{-2.66f,1.638f,-1.37f},{.42f,1.48f,4.54f},49,9.43,&cut::craftBank},
    {L"舟大工の板場と三軒の工房",{-47.3f,32.3f,-42.46f},{-13.2f,1.82f,-3},47,9.45,&cut::craftBank},
    {L"店じまいの広場",{-1.33f,1.46f,-6.24f},{.682f,1.49f,2.821f},54,17.46,&cut::craftBank},
    {L"木工台のかんな屑",{-2.744f,1.537f,.072f},{-4.78f,1.05f,.688f},44,10.31,&cut::craftBank},
    {L"革の鞘を合わせる",{3.87f,1.385f,-.96f},{4.701f,.992f,-2.38f},47,9.86,&cut::craftBank},
    {L"斜めに減った敷石",{-2.84f,2.31f,-4.36f},{-1.31f,.23f,.37f},51,15.14,&cut::craftBank},
    {L"広場を見下ろす窓",{1.99f,5.73f,-7.25f},{-.23f,.51f,.12f},57,13.27,&cut::craftBank},
    {L"朝の広場を横切る光",{.42f,11.88f,-3.86f},{-.08f,.13f,.24f},54,8.55,&cut::craftBank}
};
inline const ignis::Still relayStops[]={
    {L"中継機の大工房と荷舟",{-9.25f,4.64f,-18.75f},{-.49f,3.83f,17.52f},44,9.35},
    {L"大工房の組立場",{.23f,2.09f,19.48f},{-.46f,2.74f,29.31f},61,9.31},
    {L"八つ目の猫眼石",{3.141f,1.51f,20.973f},{2.831f,1.046f,21.753f},41,9.32},
    {L"岸から続く二筋の轍",{-11.78f,1.201f,11.99f},{-10.34f,.61f,18.92f},52,8.42},
    {L"東港から織工町へ",{-83,62,-53},{0,4,13},44,10.1},
    {L"検品台と出荷口",{1.37f,2.077f,20.31f},{3.147f,1.198f,21.945f},51,10.25},
    {L"中洲から見る工房の灯",{12.73f,1.83f,-14.39f},{-.21f,2.63f,17.14f},47,17.83},
    {L"荷を待つ平底舟",{4.26f,.96f,8.34f},{-9.74f,-.282f,9.36f},55,8.72},
    {L"組立場から出荷口へ",{.24f,2.48f,29.08f},{8.03f,1.904f,20.673f},59,14.1},
    {L"二筋の水と中洲の敷地",{-336,445,-140},{144,0,-127},52,11.4},
    {L"運河の水面から見る三つの屋根",{5.72f,-1.12f,-6.3f},{-.5f,4.21f,17.66f},54,9.25},
    {L"荷車と中洲を結ぶ橋",{56.52f,3.32f,12.72f},{93.78f,1.7f,13.122f},51,9.56},
    {L"組み上がる真鍮の台座",{-9.73f,1.96f,20.35f},{-1.114f,1.364f,24.84f},53,8.19},
    {L"東港に向く二つの大戸",{22.35f,3.78f,-7.93f},{-1.48f,2.23f,16.19f},47,8.67},
    {L"陽射しを受ける検品台",{2.263f,1.526f,21.184f},{2.826f,1.022f,21.758f},39,7.55},
    {L"荷揚げ場の夕暮れ",{-16.92f,1.79f,-12.54f},{-1.9f,2.08f,16.36f},48,17.62},
    {L"夕方の組立場",{-.54f,1.88f,20.94f},{1.72f,2.16f,29.93f},57,17.41},
    {L"舟から見上げる大工房",{-12.73f,-1.17f,-5.56f},{-1.143f,2.82f,17.23f},52,17.67},
    {L"作業場に差す朝日",{-.257f,2.196f,19.922f},{1.81f,1.748f,28.39f},57,8.12}
};
constexpr int firstCut=int(std::size(stops)),firstMill=firstCut+int(std::size(cutStops));
constexpr int firstCraft=firstMill+int(std::size(millStops)),firstRelay=firstCraft+int(std::size(craftStops));
// These coordinates are metres downstream of the sill and towards the
// keeper's bank, including the stretch where the river bends to the south.
inline const ignis::Still diveStops[]={
    {L"水中　鱒の向こうに空",{12.202f,-.444f,8.406f},{12.061f,-.021f,8.929f},62,10.24},
    {L"草の天井　ローチの群れ",{9.32f,-.143f,11.352f},{9.41f,.095f,11.828f},70,10.17},
    {L"石に落ちる影　ガジョン",{12.052f,-.083f,10.12f},{12.225f,-.218f,10.508f},55,10.43},
    {L"魚籠の下　古い杭とパーチ",{14.03f,-.368f,9.836f},{14.07f,.164f,10.391f},60,11.55},
    {L"浅瀬と深みの境",{10.72f,-.404f,8.78f},{12.22f,-.37f,9.86f},61,11.25},
    {L"曲がりの淵　古い石張り",{86.42f,-1.22f,-8.6f},{88.09f,-1.82f,-6.95f},61,11.68},
    {L"沈砂池の入口　堆積の扇",{224,-1.33f,-10.72f},{226.4f,-2.02f,-8.78f},64,13.05},
    {L"砂さらいの跡",{269.78f,-2.29f,50.02f},{271.13f,-3.19f,48.38f},69,12.39},
    {L"砂舟の底から見上げる",{268.31f,-1.62f,51.84f},{271.15f,.57f,53.7f},83,12.39},
    {L"鱒と目が合う深さ",{12.006f,-.144f,8.406f},{12.016f,.017f,8.89f},58,10.24},
    {L"水面を越えて　番小屋の桟橋",{11.35f,1.435f,8.036f},{11.946f,.122f,8.916f},33,9.62},
    {L"水車からの戻り水　池の右岸",{329.08f,-.56f,-16.62f},{327.37f,-.77f,-17.89f},61,12.39}
};
inline const ignis::Still loftStops[]={
    {L"東港へ　帆布仕立て場",{23,1.75f,-7.44f},{2.5f,4.22f,16.71f},55,9.11},
    {L"荷舟から見上げる試し帆",{30.4f,-2.f,1.49f},{19.2f,4.17f,15.11f},61,8.42},
    {L"帆布の裁ち場　大戸から",{1.41f,1.8f,16.74f},{-.19f,1.67f,25.8f},67,10.34},
    {L"最後の一幅と裁ち鋏",{3.92f,1.16f,22.86f},{1.94f,.02f,24.16f},50,11.74},
    {L"仕立て場の下桟橋",{12.36f,-1.24f,6.48f},{-3.16f,-.67f,7.32f},59,8.72},
    {L"東港水中　係留鎖",{12.66f,-5.28f,2.19f},{8.43f,-5.09f,5.64f},53,12.72},
    {L"東港水中　桟橋の下",{8.93f,-4.85f,6.24f},{4.14f,-4.07f,4.09f},61,11.16},
    {L"東港の船溜まりから　夕方",{-33.f,-1.66f,-6.76f},{-5,4.17f,16.93f},49,17.78},
    {L"工房と仕立て場　港への舟路",{-51.7f,34.6f,-49.8f},{14,1,14.3f},48,10.4},
    {L"仕立て場の正面　昼",{.8f,.33f,-8.03f},{0,6.17f,17.71f},49,10.03},
    {L"仕立て場の正面　宵",{.8f,.33f,-8.03f},{0,6.17f,17.71f},49,17.86},
    {L"巻き綱と階段",{-13.56f,-1.18f,4.73f},{-2.4f,-.48f,7.42f},54,15.74}
};
constexpr int firstDive=firstRelay+int(std::size(relayStops)),firstLoft=firstDive+int(std::size(diveStops));
inline const ignis::Still slipStops[]={
    {L"東港の舟修理場　水路から",{-24.8f,2.31f,-20.8f},{.3f,3.63f,.89f},51,9.24},
    {L"仕立て場の角から船台へ",{-7.44f,1.19f,-22.42f},{-3.69f,3.76f,0},54,10.35},
    {L"舟大工　外した板と新しい肋材",{-12.94f,.59f,-4.941f},{-10.27f,.038f,-1.86f},56,9.37},
    {L"斜路の先　手繰り寄せた舟",{-24.79f,-2.11f,7.54f},{-4.21f,2.27f,.22f},54,11.6},
    {L"巻き上げ胴と綱",{5.94f,1.78f,-3.08f},{14.47f,1.91f,0},55,10.51},
    {L"工具台　次の一枚",{10.27f,1.74f,-3.61f},{8.28f,1.02f,-5.79f},59,10.47},
    {L"小屋の内から船溜まりを望む",{9.36f,2.1f,2.83f},{-8.6f,1.17f,-2.15f},57,11.24},
    {L"水中の引き揚げ桟",{-27.61f,-5.47f,-5.42f},{-20.17f,-4.56f,-.44f},60,12.26},
    {L"夕暮れの舟修理場",{-24.94f,1.25f,-22.57f},{-.76f,3.82f,.19f},49,17.91},
    {L"帆と舟の仕事場　東港手前の曲がり角",{-33.13f,34.13f,-59.01f},{20.2f,.77f,-12.9f},48,10.01},
    {L"仕事の終わり　帆を見返す",{-13.2f,.62f,-28.91f},{53.6f,5.2f,-16.61f},44,17.79},
    {L"帆舟の染め印を見上げる",{74.42f,1.79f,-32.f},{72.88f,5.69f,-18.19f},51,9.32}
};
constexpr int firstSlip=firstLoft+int(std::size(loftStops));
constexpr int firstPort=firstSlip+int(std::size(slipStops));
struct PortStop {int bank;ignis::Still view;};
inline const PortStop portStops[]={
    {ports::East,{L"東港　工房の荷を集める岸",{-33,3.9f,-33},{0,4.76f,7},48,9.32}},
    {ports::East,{L"舟修理場から向かいの荷蔵へ",{18,1.8f,-39},{0,4.51f,5},47,10.17}},
    {ports::East,{L"平底舟　最後のひと包み",{-2.91f,1.64f,-11.99f},{-10,-.07f,-4.45f},53,9.18}},
    {ports::East,{L"東港の荷蔵と船台",{-37,57,-108},{7,.46f,-28},51,10.2}},
    {ports::East,{L"荷札と二本線の染め布",{-13.41f,1.129f,.619f},{-18.94f,1.27f,2.38f},50,9.29}},
    {ports::East,{L"東港　夕暮れの荷蔵",{-23,.44f,-34},{1.8f,3.79f,8},48,17.83}},
    {ports::Timber,{L"北西の木場　分かれ瀬から届いた筏",{-47,5.68f,-29},{-15,2.69f,3},49,8.45}},
    {ports::Timber,{L"水際の木場　一本ずつ引き上げる",{-8.58f,1.78f,-9.45f},{-20,-.49f,-3.77f},53,9.36}},
    {ports::Timber,{L"木口の選別印と乾燥棚",{-11.32f,2.71f,11.33f},{-23,2.73f,17.61f},55,10.22}},
    {ports::Timber,{L"北門へ出る車道",{31.11f,46.3f,-69},{-4,1,8},47,9.31}},
    {ports::Sea,{L"南東の外河岸　川船の出立ち",{-52,3.18f,-37},{-7,6.09f,1.78f},47,10.32}},
    {ports::Sea,{L"小舟から川船へ",{37,8.33f,-38},{1,3.97f,-1},52,14.1}},
    {ports::Sea,{L"大きな船倉　同じ荷包み",{-21.6f,3.42f,-13.78f},{-13,-.18f,-6},54,9.26}},
    {ports::Sea,{L"海からの戻り荷　塩の樽",{27.09f,2.57f,13.9f},{32,1.56f,16.4f},50,15.69}},
    {ports::Sea,{L"積み出し岸　帆を畳んだ夕暮れ",{-42,1.73f,-39},{-6.28f,4.77f,1.4f},47,17.82}},
    {ports::East,{L"水中　荷舟の下から",{-11.77f,-5.117f,-8.74f},{-11.89f,-3.74f,-5.03f},62,11.63}},
    {ports::Timber,{L"北門へ　材を積んだ荷車",{-2.94f,2.35f,9.78f},{5,2.71f,16.8f},51,9.23}},
    {ports::Sea,{L"積み替えの前に　天秤の下",{8.42f,2.42f,7.63f},{13.92f,3.22f,14.87f},49,15.31}},
    {ports::Sea,{L"出帆を待つ川船",{-24.83f,-.54f,-28.81f},{-11,4.74f,-3.33f},51,15.54}},
    {ports::East,{L"荷蔵から修理場を望む",{9.1f,2.01f,9.43f},{28.91f,2.23f,-62.3f},48,9.28}},
    {ports::Sea,{L"合流点の朝　二つの船倉",{-3.91f,7.28f,-37.11f},{-1.68f,3.17f,-3.77f},49,9.31}}
};
constexpr int firstLock=firstPort+int(std::size(portStops));
struct LockStop {float time;ignis::Still view;};
inline const ignis::Still levelView={L"東閘門　荷舟が下がるまで",{9.06f,1.47f,-5.16f},{6.36f,.79f,3.85f},52,8.32};
inline const LockStop lockStops[]={
    {21.1f,{L"東閘門　水の階段",{-32,14.6f,-23},{1,3.56f,4.86f},49,8.35}},
    {6.4f,{L"東閘門　東港から来た荷舟",{-27.3f,4.63f,-6.07f},{-14,1.94f,.98f},54,9.4}},
    {20.4f,{L"東閘門　観音開きの内扉",{-.6f,4.18f,-5.08f},{-17.4f,1.38f,-.6f},51,9.04}},
    {29.6f,{L"東閘門　水抜きの渦",{28.f,1.98f,1.28f},{21.87f,-.36f,5.23f},49,8}},
    {35.8f,{L"東閘門　干潮の量水標",{29.4f,1.66f,-2.9f},{19.5f,1.49f,2.88f},48,8}},
    {35.8f,{L"東閘門　満潮の量水標",{29.4f,1.66f,-2.9f},{19.5f,1.49f,2.88f},48,14}},
    {39.2f,{L"東閘門　外扉が開く",{30,3.34f,2.22f},{13.47f,2.01f,0},46,8.42}},
    {50.3f,{L"東閘門　外河岸へ",{30,1.59f,-3.78f},{14,2.68f,1.7f},52,17.03}},
    {32.4f,{L"東閘門　水位番の鐘楼",{-8.38f,6.75f,-7.24f},{0,9.644f,10.55f},53,10.52}},
    {26.8f,{L"東閘門　夜番の灯",{24,8.3f,-11.5f},{0,4.46f,5.43f},51,18.68}},
    {90.5f,{L"東閘門　水中の給水口",{-10.14f,-2.44f,3.19f},{-12.35f,-1.869f,5.36f},57,10.4}},
    {13.1f,{L"東閘門　合流から外へ",{-76,61.3f,-29.39f},{-3,1,0},46,9.93}},
    {23.6f,levelView},
    {35.8f,{L"東閘門　舟首と水尺・水抜き後",levelView.eye,levelView.look,levelView.lens,levelView.hour}}
};
constexpr int firstInn=firstLock+int(std::size(lockStops));
inline const ignis::Still innStops[]={
    {L"南東外河岸　月舟亭と補給商",{8.673f,3.871f,42.652f},{9.43f,6.979f,62},70,18.54},
    {L"南東外河岸　荷蔵を抜ける朝",{3.956f,2.244f,42.064f},{9.687f,5.912f,60.75f},69,8.83},
    {L"月舟亭　船乗りの食堂",haven::inn+V(-.406f,1.652f,1.473f),haven::inn+V(.874f,1.623f,8.711f),62,18.7},
    {L"月舟亭　川筋をたどる三人",haven::inn+V(1.718f,1.636f,4.693f),haven::inn+V(2.663f,1.265f,6.958f),56,18.74},
    {L"月舟亭　樽の並ぶ酒場",haven::inn+V(-5.814f,1.624f,6.623f),haven::inn+V(-2.124f,1.599f,9.787f),57,18.74},
    {L"月舟亭　二階の客室",haven::inn+V(.245f,5.831f,5.824f),haven::inn+V(.027f,5.49f,1.16f),51,8.2},
    {L"南東外河岸　碇の看板",{3.125f,3.39f,44.51f},{-3.977f,6.753f,59.9f},54,10.56},
    {L"補給商　綱と帆布",haven::store+V(-2.853f,1.553f,-5.712f),haven::store+V(2.002f,1.556f,1.664f),57,11.5},
    {L"補給商　河岸の受け渡し所",{-47.887f,2.352f,1.631f},{-52.436f,3.072f,16},45,9.28},
    {L"南東外河岸　船上から見た碇の印",{-62.492f,1.788f,-10.362f},{-46.739f,3.671f,16.7f},45,18.12},
    {L"月舟亭　三日月の帆",{14.038f,3.125f,46.247f},{22.041f,7.719f,62},54,17.51},
    {L"月舟亭　朝餉と階段",haven::inn+V(-2.404f,1.657f,6.637f),haven::inn+V(4.376f,1.611f,3.068f),56,8.28},
    {L"南東外河岸　荷蔵から宿場へ",{-12.044f,68.7f,-11.46f},{-.456f,1.5f,38.1f},57,10.37},
    {L"南東外河岸　舟が眠る頃",{8.673f,3.871f,42.652f},{9.43f,6.979f,62},70,1.5},
    {L"南東外河岸　量り場の向かいで三日月を探す",{-5.797f,2.033f,6.07f},{-.656f,3.437f,17.698f},51,18.31},
    {L"月舟亭　踊り場から三室へ",haven::inn+V(5.157f,5.863f,10.677f),haven::inn+V(-1.072f,5.756f,7.803f),53,9.15},
    {L"南東外河岸　補給商の店じまい",{8.673f,3.871f,42.652f},{9.43f,6.979f,62},70,20.18}
};
constexpr int firstFair=firstInn+int(std::size(innStops));
inline const ignis::Still fairStops[]={
    {L"北西の荷揚げ場　麦穂の市",{-4.07f,4.24f,4.29f},{-4,7.91f,29.4f},54,8.21},
    {L"食料舟　まだ暗い岸へ",{-12.72f,2.17f,-23.8f},{2.73f,3.238f,10.3f},50,5.61},
    {L"木場の隣　荷揚げ場の全景",{64.2f,68.9f,-43.3f},{27,1.46f,25.09f},53,9.16},
    {L"上流から来た林檎の荷",{-2.03f,1.79f,-9.56f},{5.27f,-.67f,-5.08f},47,7.12},
    {L"荷改め　天秤と帳面",{4.37f,3.497f,9.84f},{7.31f,3.007f,14.18f},46,7.35},
    {L"麦穂の市　屋根の下へ",{-4.016f,3.318f,26.419f},{-4.21f,4.116f,37.49f},60,8.74},
    {L"朝の売場　林檎の籠",{-4.98f,3.07f,30.623f},{-7.729f,2.755f,33.166f},49,8.75},
    {L"朝の売場　切り分けたチーズ",{-3.19f,3.554f,36.36f},{.08f,2.744f,37.86f},47,10.24},
    {L"市の脇　北門行きの荷車",{12.19f,3.857f,29.19f},{16.594f,3.006f,40.928f},50,8.92},
    {L"古い街道へ　積み出し口",{45.68f,12.76f,72.24f},{11.76f,1.796f,49.59f},48,9.04},
    {L"水際から　荷揚げと市庭",{-35.78f,17.13f,-15.39f},{-2.08f,4.92f,24.11f},53,8.31},
    {L"麦穂の市　小売の店先",{-14.186f,3.074f,17.828f},{-9.815f,3.425f,23.291f},53,9.8},
    {L"昼前　食料舟の空いた船倉",{-2.03f,1.79f,-9.56f},{5.27f,-.67f,-5.08f},47,11.42},
    {L"閉市　返り籠をまとめる",{-4.016f,3.318f,26.419f},{-4.21f,4.116f,37.49f},60,16.64},
    {L"麦穂の市　夕べの灯",{-4.07f,4.24f,4.29f},{-4,7.91f,29.4f},54,18.47}
};
constexpr int firstTrade=firstFair+int(std::size(fairStops));
inline const ignis::Still tradeStops[]={
    {L"北西大卸市場　船荷の着く朝",{12,84,-117},{106,3,41},54,7.008},
    {L"エルネ川から　八つの荷揚げ場",{204,16,-47},{91,7,11},50,7.008},
    {L"食料の岸　青果と穀物",{92,9,-24},{42,4,8},48,7.008},
    {L"青果の上屋　朝の仕分け",{17,3.49f,13.13f},{13.25f,4.819f,29},53,7.018},
    {L"薪と工房の荷　川の曲がり角",{118,6.112f,-19.7f},{177,5.69f,12.12f},50,7.012},
    {L"取引所　麦穂の高楼",{97.6f,6.1f,42.9f},{106,15,83},56,7.14},
    {L"取引所　裏の荷車溜まり",{106,6.554f,99.21f},{74,5,106},49,7.019},
    {L"朝の車列　食料の積み込み",{58.96f,6.88f,114},{80,5.15f,100.1f},52,7.018},
    {L"食料口と資材口から北門へ",{238,103,239},{102,1.08f,88},53,7.11},
    {L"北門街道　空車の帰り道",{53,6.05f,144.8f},{53,8.53f,91},50,7.18},
    {L"午後の岸　朝と同じ位置から",{12,84,-117},{106,3,41},54,16.62},
    {L"荷の引けた夕暮れ",{204,16,-47},{91,7,11},50,18.37}
};
constexpr int firstNorthGate=firstTrade+int(std::size(tradeStops));
inline const ignis::Still northStops[]={
    {L"北門　エルネの橋から",{14,4.28f,-65},{0,16.38f,0},49,8.53},
    {L"北西大卸市場から北門へ",{-555,186,-286},{-330,1,44},59,9.27},
    {L"北門前　穀倉道との合流",{-84,57,-83},{-6,3,-4},50,10.11},
    {L"荷車道　朝の見上げ",{-3.24f,1.74f,-28},{-.87f,8.21f,0},56,9.23},
    {L"東の人通り　大アーチの脇から",{9.66f,1.69f,-1.09f},{9.2f,3.14f,32.15f},57,8.23},
    {L"見張り廊から問屋街を望む",{3,16.7f,6.68f},{0,1.24f,62},50,8.91},
    {L"問屋街　荷を分ける朝",{-4.96f,2.09f,23.87f},{5.75f,5.11f,59},55,9.16},
    {L"実の印と青果の荷ほどき",{7.14f,1.67f,24.14f},{14.33f,1.66f,29.16f},47,9.17},
    {L"蜂蜜問屋　樽から小瓶へ",{11.05f,1.517f,59.13f},{14.14f,1.587f,61.33f},47,9.11},
    {L"布と紙の通りから北門へ",{7.91f,2.54f,102.74f},{-8.72f,5.04f,71.02f},49,10.32},
    {L"北門の水飼い場",{-6.13f,2.11f,48.91f},{-14.92f,2.82f,30.17f},49,10.03},
    {L"北門問屋街　夕方の帰り道",{-5.66f,2.53f,81.65f},{2.73f,6.58f,19.52f},48,17.69},
    {L"旧道の荷車溜まり",{-69.57f,2.19f,-7.61f},{-34.49f,6.06f,-1.58f},52,9.47},
    {L"北の防壁　川と市と門内の問屋",{-123,163,185},{-35,3,61},51,9.18},
    {L"西の歩廊　水飼い場へ",{-9.72f,1.69f,.25f},{-10.42f,1.871f,35},56,9.17},
    {L"問屋裏　北門から馬車の辻へ",{19,61,-19},{52,2,65},55,8.38},
    {L"朝の裏道　車大工と装蹄場",{38,2.67f,23},{55,3.08f,41},54,8.61},
    {L"車大工　車輪と木の軸",{51.39f,1.964f,33.23f},{61.736f,2.215f,34.23f},54,8.67},
    {L"輪を組む仕事台",{57.491f,2.195f,29.17f},{61.24f,2.01f,30.98f},46,9.13},
    {L"装蹄場　炉と鉄の蹄",{53.14f,2.36f,50.43f},{62.32f,2.151f,53.63f},56,8.32},
    {L"装蹄場　金床の火",{59.94f,2.107f,49.53f},{62.732f,1.775f,51.42f},49,7.52},
    {L"問屋裏　六馬房の厩舎",{49.87f,2.767f,79.19f},{63.16f,2.29f,87.78f},55,8.16},
    {L"水を飲む栗毛",{55.973f,1.561f,87.44f},{59.13f,1.077f,92.096f},44,8.73},
    {L"半扉の向こうの芦毛",{60.83f,1.571f,74.43f},{64.2f,1.836f,75.921f},44,8.87},
    {L"御者の朝食堂　仕込み明け",{53.526f,1.932f,95.932f},{58.41f,3.215f,109.69f},53,5.19},
    {L"一番鍋　仕事前の朝食",{58.658f,2.279f,109.079f},{57.047f,2.047f,114.154f},54,5.47},
    {L"厩を眺める食堂の縁から",{59.231f,2.32f,106.98f},{61.66f,1.612f,91.274f},56,7.93},
    {L"問屋裏　空車の帰り道",{39.7f,2.86f,124.789f},{49.7f,3.56f,96.759f},52,9.02},
    {L"問屋裏　仕事を終えた夕景",{49.87f,2.767f,79.19f},{63.16f,2.29f,87.78f},55,17.86},
    {L"食堂と厩舎の中庭",{30,41,82},{55,1.4f,85},52,9.06},
    {L"朝食を受け取る　蜂蜜と一番鍋",{56.116f,2.183f,111.979f},{57.355f,1.99f,113.88f},53,5.48},
    {L"半扉と水桶　御者の目線",{52.06f,1.827f,85.763f},{60.7f,1.476f,92.631f},50,7.14},
    {L"一番乗りの食堂　北門の空",{50.119f,2.188f,78.768f},{61.77f,2.809f,99.23f},52,5.37},
    {L"問屋裏　閉店後の朝食堂",{53.526f,1.932f,95.932f},{58.41f,3.215f,109.69f},53,19.17},
    {L"よそいたての朝　配膳口の湯気",{54.641f,2.779f,112.264f},{56.613f,2.193f,113.811f},49,5.37}
};
constexpr int firstMews=firstNorthGate+15;
constexpr int firstErrand=firstNorthGate+int(std::size(northStops));
struct ErrandStop {errand::Place place; ignis::Still shot; const wchar_t* line;};
// Eyelines in each prop's own frame, before survey rotation. The repeated
// bench is a match cut. The last two shots share an angling clock.
inline const ErrandStop errandStops[]={
    {errand::Shop,{L"問屋裏の車大工",{.198f,2.144f,.557f},{1.143f,1.66f,1.493f},38,5.95},L"「これ、浮くかどうかだけ、水門さんに聞いてきて」"},
    {errand::Kitchen,{L"御者の朝食堂",{2.015f,2.685f,3.693f},{3.004f,2.109f,5.324f},39,6.10},L"「いつものひとつ。……おや、今日は蓋にもお客さんかい」"},
    {errand::Cart,{L"麦を積んだ荷車",{1.096f,2.504f,-4.379f},{-.138f,1.491f,-1.909f},40,6.25},L"「麦が六袋、朝飯がひとつ。それと、頼まれごとがひとつ」"},
    {errand::Mill,{L"西の製粉場",{21.389f,6.903f,-12.472f},{20.63f,5.642f,-9.684f},38,7.10},L"「麦はここまで。こいつは、もう少し川上だ」"},
    {errand::Wharf,{L"水門番の桟橋",{13.965f,2.46f,11.391f},{14.846f,1.838f,12.51f},37,7.45},L"「青いとこは、残しといてやろう」"},
    {errand::Shop,{L"車大工へ、帰りの便",{.198f,2.144f,.557f},{1.143f,1.66f,1.493f},38,9.32},L"「浮くよ。沈むところは、自分で見においで、だってさ」"},
    {errand::Shop,{L"見習いの仕事台",{.135f,2.482f,.209f},{1.33f,1.78f,1.539f},42,15.61},L"「親方、この切れっ端、あと三本もらっていいですか」"},
    {errand::Wharf,{L"西の取水口",{13.906f,2.783f,14.941f},{12.844f,1.669f,11.353f},54,17.51},L"「おや。椅子までこしらえてきたのかい」"},
    {errand::Wharf,{L"ふたりの夕まずめ",{15.229f,1.593f,11.006f},{13.88f,.23f,8.095f},34,17.68},L"「よそ見したっていいさ。たいてい、そういう時にね……」"},
    {errand::Wharf,{L"見習いの浮き",{14.87f,.55f,9.586f},{14.777f,.223f,8.224f},29,17.68},L"「あっ」"}
};
constexpr int endErrand=firstErrand+int(std::size(errandStops));
constexpr int firstLetter=endErrand;
inline const ignis::Still letterStops[]={
    {L"北門の坂・燕の便り所",{-6.83f,4.11f,-28.73f},{-1.054f,8.719f,0},45,8.14},
    {L"朝の二軒と手押し車",{11.326f,2.866f,-19.436f},{-3.804f,5.296f,-.67f},48,7.78},
    {L"燕の印と小包の窓口",{-8.908f,2.253f,-5.547f},{-8.536f,1.99f,.181f},47,7.51},
    {L"小包を量る天秤",{-7.543f,2.078f,-1.778f},{-8.472f,1.691f,-.013f},40,8.83},
    {L"手紙を預ける真鍮の口",{-3.422f,1.831f,-2.298f},{-2.573f,1.39f,-.733f},44,9.14},
    {L"代書屋の軒下・町内の知らせ",{3.894f,2.015f,-2.138f},{2.847f,1.963f,-.286f},53,10.24},
    {L"代書屋・書きかけの手紙",{6.318f,2.193f,-1.38f},{6.984f,1.688f,-.044f},41,10.24},
    {L"抜け道の奥から",{.213f,1.327f,5.532f},{-.079f,1.78f,-2.6f},56,11.24},
    {L"荷が引いた昼下がり",{11.326f,2.866f,-19.436f},{-3.804f,5.296f,-.67f},48,12.75},
    {L"北門と問屋街・便り所の上空",{16.56f,37.33f,-37.28f},{-10.682f,4.464f,20.58f},52,10.12},
    {L"最後の一通・代書屋の灯り",{8.198f,2.214f,-11.135f},{3.09f,2.663f,-.98f},49,17.86},
    {L"便り所の夜・明日まで",{-.063f,2.374f,-26.37f},{-.861f,8.151f,0},48,19.42}
};
constexpr int firstPress=firstLetter+int(std::size(letterStops));
inline const ignis::Still pressStops[]={
    {L"北門・折羽印書所",{.86f,3.14f,-20.71f},{.05f,6.84f,.15f},50,8.46},
    {L"紙問屋から届いた朝の荷",{-8.96f,1.88f,-9.27f},{-3.916f,1.42f,-1.274f},48,7.76},
    {L"北の窓辺・植字台",{-4.87f,1.81f,2.626f},{-7.777f,1.28f,5.25f},46,10.45},
    {L"活字の箱と校正刷り",{-7.234f,1.856f,3.87f},{-7.88f,1.122f,5.14f},40,10.62},
    {L"木の大ねじ・手引き印刷機",{1.612f,1.58f,.532f},{.09f,1.676f,4.86f},53,10.09},
    {L"版と二つのインク玉",{1.993f,1.831f,1.875f},{.704f,1.189f,3.702f},39,10.26},
    {L"天球儀の図版・紙を干す梁",{-2.72f,1.73f,6.06f},{.921f,2.164f,8.56f},44,11.08},
    {L"折り台・骨べらと折丁",{-.663f,1.878f,7.949f},{.093f,.98f,9.115f},44,12.19},
    {L"綴じ台・紐に糸をかける",{7.746f,2.064f,3.487f},{7.125f,1.28f,4.49f},42,14.06},
    {L"装丁を待つ背と刷り上がった一冊",{9.24f,1.998f,3.79f},{8.847f,1.014f,4.521f},40,15.13},
    {L"町の製本屋へ・折丁の荷",{4.068f,1.767f,-4.25f},{7.29f,1.302f,-1.348f},39,16.23},
    {L"坂の抜け道と印書所の屋根",{27.405f,29.5f,-25.374f},{-1.844f,2.881f,-6.184f},53,9.08},
    {L"折羽印書所・戸を引いた夕べ",{.86f,3.14f,-20.71f},{.05f,6.84f,.15f},50,18.31}
};
constexpr int firstBookshop=firstPress+int(std::size(pressStops));
inline const ignis::Still bookshopStops[]={
    {L"通学路・製本屋兼書店",{5.372f,1.554f,7.494f},{-.364f,1.747f,.378f},48,9.15},
    {L"店先・子どもの目の高さ",{-1.72f,1.098f,2.268f},{-1.11f,.823f,1.015f},37,9.35},
    {L"戸口から・本を選ぶ",{-3.256f,1.475f,-.613f},{-.19f,1.186f,-3.899f},65,10.25},
    {L"古書棚・以前の持ち主",{-2.832f,1.463f,-2.397f},{-4.185f,1.17f,-3.554f},47,11.36},
    {L"製本台・届いた折丁",{.537f,1.933f,-3.805f},{2.245f,1.143f,-5.26f},43,11.48},
    {L"製本台・星図を綴じる",{2.015f,1.548f,-4.104f},{2.753f,1.168f,-5.245f},38,14.38},
    {L"窓辺・通りを眺める",{1.384f,1.34f,-3.242f},{2.021f,1.054f,-.409f},54,15.47},
    {L"本屋・夕方の店内",{3.707f,1.514f,-4.263f},{-.837f,1.22f,-2.372f},56,17.44},
    {L"本屋・戸締まりのあと",{5.372f,1.554f,7.494f},{-.364f,1.747f,.378f},48,19.54},
    {L"新刊・三つの装丁",{1.66f,1.46f,2.224f},{1.884f,1.026f,.898f},36,13.48},
    {L"閉店前・最後の一冊",{-3.183f,1.373f,-.95f},{-.423f,1.14f,-3.579f},61,17.82},
    {L"帰り道・開いた絵本",{-5.948f,1.419f,7.814f},{-.61f,1.584f,.1f},48,17.51},
    {L"窓辺・赤い栞の続き",{3.284f,1.252f,-2.273f},{2.667f,.94f,-.867f},45,16.48}
};
constexpr int firstBookcourt=firstBookshop+int(std::size(bookshopStops));
struct BookStop {int site;ignis::Still shot;};
inline const BookStop courtBookStops[]={
    {bookcourt::Yard,{L"北門・印書所裏の三軒",{-62.258f,29.68f,168.5f},{-85.71f,2.62f,139.17f},62,10.5}},
    {bookcourt::Yard,{L"雫と活字の丸看板",{-81.33f,1.71f,146.19f},{-85.628f,4.69f,126.4f},55,10.24}},
    {bookcourt::InkMill,{L"練墨工房・試し刷り",{1.594f,1.652f,1.931f},{3.483f,1.539f,4.967f},57,10.5}},
    {bookcourt::InkMill,{L"練り台・同じ星を五色で",{3.86f,1.595f,2.372f},{3.209f,1.538f,4.714f},46,10.1}},
    {bookcourt::Foundry,{L"活字鋳造所・炉と作業台",{1.035f,1.693f,1.758f},{-.529f,1.62f,6.799f},66,9.7}},
    {bookcourt::Foundry,{L"手鋳型と高さの見本",{2.081f,1.841f,2.583f},{3.01f,1.101f,4.214f},46,10.48}},
    {bookcourt::Library,{L"市民図書館・開いた本",{-6.82f,1.666f,-21.128f},{0,5.33f,0},49,9.55}},
    {bookcourt::Library,{L"市民図書館・地図を囲む",{0,1.704f,.012f},{0,2.364f,6.373f},65,10.4}},
    {bookcourt::Library,{L"大判の地図と図譜",{-1.257f,1.693f,3.953f},{-.366f,1.008f,5.91f},48,11.32}},
    {bookcourt::Library,{L"窓際の一席",{-5.611f,1.484f,7.042f},{-7.636f,1.134f,8.177f},53,9.36}},
    {bookcourt::Library,{L"夕刻・書架から中庭へ",{-3.629f,1.694f,9.924f},{.523f,1.899f,4.369f},58,18.93}},
    {bookcourt::Library,{L"工房が閉まってから",{2.984f,1.456f,1.349f},{-.631f,1.792f,6.176f},59,19.56}},
    {bookcourt::Yard,{L"閉館後の庭",{-74.296f,1.56f,146.184f},{-91,3.59f,153.892f},57,21.3}},
};
constexpr int firstCare=firstBookcourt+int(std::size(courtBookStops));
inline const BookStop careStops[]={
    {care::Outside,{L"学園坂・門外の二軒",{-155,28,-489},{-160,3.1f,-443},59,11.23}},
    {care::Home,{L"学園支援の孤児園・糸星の家",{-6.02f,1.567f,-21.36f},{0,3.205f,0},52,11.87}},
    {care::Home,{L"昼休みの魔法教室",{1.39f,1.327f,2.545f},{4.694f,1.037f,5.422f},57,12.36}},
    {care::Home,{L"端切れが本の上着になる",{-3.024f,1.42f,3.339f},{-5.494f,1.146f,4.947f},50,14.1}},
    {care::Home,{L"夜の寝台と縫い取り",{.3f,1.282f,10.637f},{-5.518f,1.135f,13.558f},57,18.54}},
    {care::Clinic,{L"坂の診療所・搬入口",{6.47f,1.576f,-20.525f},{.11f,3.434f,.338f},51,13.54}},
    {care::Clinic,{L"担架と治癒魔法班",{.08f,1.598f,.283f},{.069f,1.617f,6.43f},59,14.33}},
    {care::Clinic,{L"当直机・一枚の申し送り",{-4.256f,1.713f,1.454f},{-3.703f,1.17f,3.541f},51,13.79}},
    {care::Clinic,{L"施術台と観察床",{3.634f,1.586f,4.645f},{-.37f,1.342f,7.23f},59,14.37}},
    {care::Clinic,{L"夜番の灯り",{.145f,1.568f,1.152f},{-.346f,1.591f,6.311f},65,2.471}},
    {care::Watch,{L"噴水広場・石橋消防詰所",{-6.122f,1.471f,-21.199f},{-.801f,6.562f,.209f},58,8.65}},
    {care::Watch,{L"水槽車と救助車の出動口",{.737f,1.733f,-7.986f},{0,1.74f,3.318f},56,9.29}},
    {care::Watch,{L"水を託す・槽と導水環",{-.128f,1.529f,.472f},{-3.333f,1.396f,4.538f},50,9.31}},
    {care::Watch,{L"救助の梯子・通行を切り替える綱",{.318f,1.497f,1.248f},{4.643f,1.437f,4.386f},55,9.35}},
    {care::Watch,{L"鐘楼の上から石橋へ",{-6.14f,24.7f,-.732f},{53.f,1.f,-16.f},58,18.36}},
    {care::Home,{L"糸星の家・夕餉の支度",{2.269f,1.34f,8.981f},{5.446f,1.062f,5.298f},59,18.55}},
    {care::Watch,{L"出動前の打ち合わせ",{-4.692f,1.547f,3.175f},{-7.441f,1.196f,3.471f},59,9.05}},
    {care::Watch,{L"消防詰所と街路",{-13.1f,62.f,-18.1f},{16.f,0,-14.f},67,11.77}},
    {care::Watch,{L"噴水へ抜ける車道",{14.438f,.958f,-5.525f},{30.893f,-.453f,-8.868f},60,9.77}},
};
constexpr int firstDistrict=firstCare+int(std::size(careStops));
constexpr int count=firstDistrict+welfare::n;
inline const ignis::Still& districtView(int k){
    struct Stops {
        std::wstring names[welfare::n];
        ignis::Still views[welfare::n];
        Stops(){
            const wchar_t* regions[]={L"高台・北西旧市街",L"西河岸・南門",L"南東低地",L"北東河岸",L"織工町の島"};
            const wchar_t* roles[]={L"診療所",L"消防詰所",L"孤児園"};
            for(int j=0;j<welfare::n;j++){
                auto p=welfare::plots[j];
                names[j]=std::wstring(regions[p.area])+L"　"+roles[p.kind]+L" "+std::to_wstring(p.number);
                views[j]={names[j].c_str(),{j%2?-5.3f:5.3f,p.kind==1?11.f:8.1f,-16.6f},{0,p.kind==1?7.11f:5.04f,.83f},56,p.kind==1?8.48:p.kind==2?16.8:11.05};
                if(j==0)views[j]={names[j].c_str(),{1.34f,3.25f,-15.1f},{0,5.72f,0},62,11.45};
            }
        }
    };
    static const Stops places;
    return places.views[k];
}
constexpr int aboveGate=firstDive+10,outletDive=firstDive+11;
inline const MillStop& workStop(int id){
    return id>=firstCraft?craftStops[id-firstCraft]:millStops[id-firstMill];
}
inline const ignis::Still& stop(int id){
    if(id>=firstDistrict)return districtView(id-firstDistrict);
    if(id>=firstCare)return careStops[id-firstCare].shot;
    if(id>=firstBookcourt)return courtBookStops[id-firstBookcourt].shot;
    if(id>=firstBookshop)return bookshopStops[id-firstBookshop];
    if(id>=firstPress)return pressStops[id-firstPress];
    if(id>=firstLetter)return letterStops[id-firstLetter];
    if(id>=firstErrand)return errandStops[id-firstErrand].shot;
    if(id>=firstNorthGate)return northStops[id-firstNorthGate];
    if(id>=firstTrade)return tradeStops[id-firstTrade];
    if(id>=firstFair)return fairStops[id-firstFair];
    if(id>=firstInn)return innStops[id-firstInn];
    if(id>=firstLock)return lockStops[id-firstLock].view;
    if(id>=firstPort)return portStops[id-firstPort].view;
    if(id>=firstSlip)return slipStops[id-firstSlip];
    if(id>=firstLoft)return loftStops[id-firstLoft];
    if(id>=firstDive)return diveStops[id-firstDive];
    if(id>=firstRelay)return relayStops[id-firstRelay];
    if(id>=firstMill)return workStop(id).view;
    return id<firstCut?stops[id]:cutStops[id-firstCut];
}
inline auto take(int id){
    if(id<0||id>=count)throw std::runtime_error("Unknown island lookout");
    auto& q=stop(id);
    auto a=bakery::town(3,astro::fullDate,q.hour);
    if(id>=firstLock&&id<firstInn)a.time=lockStops[id-firstLock].time;
    if(id>=firstErrand+8&&id<endErrand)a.time=id==firstErrand+8?17.51f:21.98f;
    auto frame=[id](V p){
        if(id>=firstDistrict)return welfare::at(id-firstDistrict,p);
        if(id>=firstCare)return care::at(careStops[id-firstCare].site,p);
        if(id>=firstBookcourt)return bookcourt::at(courtBookStops[id-firstBookcourt].site,p);
        if(id>=firstBookshop)return bookshop::at(p);
        if(id>=firstPress)return imprint::at(p);
        if(id>=firstLetter)return letters::at(p);
        if(id>=firstErrand)return errand::point(errandStops[id-firstErrand].place,p);
        if(id>=firstNorthGate)return northgate::camera(p);
        if(id>=firstTrade)return wholesale::point(p);
        if(id>=firstFair)return northfair::point(p);
        if(id>=firstInn)return haven::point(p);
        if(id>=firstLock)return eastlock::point(p);
        if(id>=firstPort)return ports::banks[portStops[id-firstPort].bank].point(p);
        if(id>=firstSlip)return slip::point(p);
        if(id>=firstLoft)return sail::point(p);
        if(id>=firstDive)return riverbed::worldAt(p);
        if(id>=firstRelay)return relay::point(p);
        if(id>=firstMill){
            auto bank=workStop(id).bank;
            return bank?bank->point(p):mills::at(p.x,p.y,p.z);
        }
        return id<firstCut?world(p.x,p.z,p.y):cut::at(p.x,p.y,p.z);
    };
    a.camera={frame(q.eye),frame(q.look),q.lens};
    return a;
}
inline void checkCourt(const Mesh& mesh){
    using namespace oldChannel::craft;
    auto site=[](V p){return cut::craftBank.point(p);};
    int probes=0;float gap=0,deepest=0;
    // Test the built mesh, not just the plan. The middle of a stride
    // needs both foot support and shoulder room. Exclude the steps.
    auto path=[&](V a,V b,float bow){
        V v=b-a,normal=V(-v.z,0,v.x);
        for(int j=4;j<=36;j++){
            float t=j/40.f;
            V p=mix(a,b,t)+normal*(4*bow*t*(1-t));
            V u=site(p),top=u+up(.25f);
            float h=.012f*p.z;
            if(mesh.clear(top,u-up(.25f),gap)||fabsf(.25f-gap-bed(p.x,p.z,cut::footfall))>.004f)
                throw std::runtime_error("Review craft paving at "+std::to_string(p.x)+", "+std::to_string(p.z));
            deepest=fmaxf(deepest,h+gap-.25f);
            for(float sideOffset:{-.30f,0.f,.30f}){
                V q=p+unit(normal)*sideOffset;
                // Heights are above the local pavement, which pitches to
                // the river. Include the depressed surface in this test.
                V foot=site(q+up(bed(q.x,q.z,cut::footfall)));
                if(!mesh.clear(foot+up(.146f),foot+up(1.84f),gap))
                    throw std::runtime_error("Obstructed craft walk at "+std::to_string(q.x)+", "+std::to_string(q.z)+", h="+std::to_string(.146f+gap));
            }
            probes++;
        }
    };
    path(sill(1),sill(0),-.119f);
    path(sill(1),sill(2),.043f);
    path(sill(0),sill(2),-.117f);
    if(fabsf(deepest-.019f*cut::footfall)>.001f||traffic(-3.75f,2.53f)>.1f)
        throw std::runtime_error("Check court traffic contrast");
    for(int i=firstCraft;i<firstRelay;i++){
        auto c=take(i).camera;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.40f,gap))
            throw std::runtime_error("Blocked craft lens "+std::to_string(i));
    }
    printf("CRAFT %d ground probes, %d clearance rays, %.1f mm maximum dish, %d lenses PASS\n",
           probes,3*probes,1000*deepest,firstRelay-firstCraft);
}
inline void checkRelay(const Mesh& mesh){
    using namespace relay;
    float hit=0;
    int samples=0;
    auto test=[&](V p,V q,const char* name){
        if(!mesh.clear(point(p),point(q),hit))throw std::runtime_error(
            std::string(name)+" at "+std::to_string(p.x)+","+std::to_string(p.y)+","+std::to_string(p.z)+
            " after "+std::to_string(hit));
        ++samples;
    };
    for(float lane:{-1.f,1.f})for(int i=0;i<=100;i++){
        float z=11.1f+i*.282f;
        for(float u:{-.89f,-halfAxle,0.f,halfAxle,.89f}){
            V p(track(lane,z)+u,paving(z,u),z);
            if(mesh.clear(point(p+up(.184f)),point(p-up(.137f)),hit)||fabsf(hit-.184f)>.0035f)
                throw std::runtime_error("Discontinuity at wheel "+std::to_string(p.x)+", "+std::to_string(z)+", hit="+std::to_string(hit));
            test(p+up(.081f),p+up(2.5f),"Cart");
        }
    }
    for(float x:{-.32f,0.f,.32f})for(float h:{.18f,1.f,1.88f})
        test({x,h,13.2f},{x,h,41.5f},"Staff aisle");
    for(float z:{13.f,14.f,15.f})for(float h:{.16f,1.f,1.9f})
        test({-19.7f,h,z},{19.7f,h,z},"Quay");
    for(int i=0;i<154;i++){
        float x=20.5f+i*.5f;
        for(float u:{-.95f,0.f,.95f}){
            V p=approach(x,u);
            test(p+up(.179f),p+up(2.48f),"Bridge path");
            if(mesh.clear(point(p+up(.173f)),point(p-up(.075f)),hit)||fabsf(hit-.173f)>.024f)
                throw std::runtime_error("Bridge approach at "+std::to_string(x)+", "+std::to_string(u)+", hit="+std::to_string(hit));
        }
    }
    // Include the corner between the pier cap and the parapet.
    for(float h:{1.51f,2.8f})test({97.1f,h,18.47f},{95.54f,h,12.8f},"Bridge entrance");
    for(int i=-28;i<=28;i++)for(float z:{-4.f,0.f,4.f}){
        V p=point({float(i),0,z});float y=0;
        if(island.surface(p,y)<256||fabsf(y-relay::floor-waterY)>.025f)throw std::runtime_error("Channel survey");
        test({float(i),waterY+.07f,z},{float(i),waterY+3.7f,z},"Navigation");
    }
    for(int i=firstRelay;i<firstDive;i++){
        auto c=take(i).camera;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.35f,hit))
            throw std::runtime_error("Blocked relay lens "+std::to_string(i));
    }
    printf("RELAY %d rays, two 1.78 m cartways, 8 m channel, %d lenses PASS\n",samples,firstDive-firstRelay);
}
inline void views(int argc,wchar_t** argv){
    int w=_wtoi(argv[2]),s=_wtoi(argv[3]);
    std::filesystem::path dir(argv[4]);
    if(w<320||w>3840||w%16||s<1||s>256||!std::filesystem::create_directory(dir))
        throw std::runtime_error("Use --islandviews width spp new-folder id ...");
    for(int i=5;i<argc;i++){
        int id=_wtoi(argv[i]);
        auto a=take(id);
        auto path=dir/(L"view"+std::to_wstring(id)+L".png");
        if(std::to_wstring(id)!=argv[i]||std::filesystem::exists(path))throw std::runtime_error("Invalid or duplicate view");
        daybook::prepare(a);rain::skyClock=a.observation;
        shoot(a.camera,w,w*9/16,s,a.dusk,a.time,path.wstring());
    }
}
}
