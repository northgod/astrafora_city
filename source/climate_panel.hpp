#pragma once
namespace climatePanel {
struct Place {const wchar_t* name;int launch,stop;};
constexpr int craftStart=88;
constexpr int relayStart=101;
constexpr int diveStart=120;
constexpr int loftStart=132,slipStart=144,portStart=156,lockStart=177,innStart=191;
constexpr int fairStart=208,tradeStart=223,northStart=235;
constexpr int errandStart=270;
constexpr int letterStart=280;
constexpr int pressStart=292;
constexpr int bookshopStart=305;
constexpr int courtBooksStart=318;
constexpr int careStart=331;
constexpr int districtStart=350;
constexpr int bowerStart=395;
constexpr int roomsStart=403,detailsStart=448;
constexpr int homesStart=458;
constexpr Place places[]={
    {L"通学路と運河",0,0},{L"星の広場の昼市",43,45},{L"時計塔の北面",43,55},
    {L"織工町・糸巻きの家",44,homesStart},{L"北東河岸・集合住宅",44,homesStart+7},
    {L"織工町・迎えに行く道",44,homesStart+19},
    {L"高台の貴族邸",44,homesStart+13},{L"吹き抜けの小演奏会",44,homesStart+14},
    {L"市庁舎の玄関",43,8},{L"イグニス寮の中庭",40,0},
    {L"アズライト寮",41,0},{L"クロノス寮",42,0},{L"商店街",16,0},
    {L"エルネ川と全市　北が上",44,0},{L"南からの鳥瞰",44,1},{L"東港と水路",44,7},
    {L"西取水口と管理橋",44,13},{L"水門の足もと",44,14},{L"西の沈砂池と砂さらい舟",44,16},
    {L"西門橋の夕まずめ・水面で魚が跳ねる",45,0},
    {L"水草の際のイトヨ",46,0},{L"銀色の群れ・ブリーク",46,1},
    {L"沈砂池・流木の陰のオオナマズ",46,2},
    {L"一日一度の狩り・水面から",46,3},{L"一日一度の狩り・水中から",46,4},
    {L"管理人の釣り場",44,25},{L"流れに揺れる浮き",44,27},{L"番小屋の朝",44,31},
    {L"北門・エルネの橋から",44,northStart},{L"北門前・穀倉道",44,northStart+2},
    {L"小さな物語・浮くかどうか",44,errandStart},{L"西の釣り場・二つの浮き",44,errandStart+8},
    {L"北門の坂・燕の便り所",44,letterStart},{L"代書屋・町内の掲示板",44,letterStart+5},
    {L"代書屋・最後の一通",44,letterStart+10},
    {L"北門・折羽印書所",44,pressStart},{L"書物の製造所・手引き印刷機",44,pressStart+4},
    {L"書物の製造所・糸綴じと装丁",44,pressStart+8},
    {L"通学路・製本屋兼書店",44,bookshopStart},{L"書店・古書と新刊",44,bookshopStart+2},
    {L"書店・星図を綴じる",44,bookshopStart+5},
    {L"北門・本の庭",44,courtBooksStart},{L"練墨工房",44,courtBooksStart+2},
    {L"活字鋳造所",44,courtBooksStart+4},{L"市民図書館",44,courtBooksStart+6},
    {L"図書館・地図の卓",44,courtBooksStart+7},{L"夜の閲覧室",44,courtBooksStart+11},
    {L"学園坂・門外の二軒",44,careStart},{L"孤児園・糸星の家",44,careStart+1},
    {L"昼休みの魔法教室",44,careStart+2},{L"坂の診療所",44,careStart+5},
    {L"治癒魔法班と看護師",44,careStart+6},{L"診療所の夜番",44,careStart+9},
    {L"石橋消防詰所",44,careStart+10},{L"消防・二台の車",44,careStart+11},
    {L"全市・地区の診療所",44,districtStart},{L"全市・消防詰所",44,districtStart+25},
    {L"全市・地区の孤児園",44,districtStart+40},
    {L"地区の診療所・施術室",44,roomsStart},{L"地区の消防・車庫",44,roomsStart+25},
    {L"五つの孤児園・団らん",44,roomsStart+40},{L"五つの孤児園・遊び",44,detailsStart},
    {L"織工町・三つ目の橋",44,detailsStart+4},{L"河岸の消防・出動口",44,detailsStart+8},
    {L"学園坂・木端の東屋",44,bowerStart},{L"卓の上の小さな街",44,bowerStart+1},
    {L"木端の街・橋が架かる午後",44,bowerStart+2},{L"片付けのあとの東屋",44,bowerStart+4},
    {L"問屋裏・車大工と装蹄場",44,northStart+16},{L"問屋裏・六馬房の厩舎",44,northStart+21},
    {L"問屋裏・水を飲む栗毛",44,northStart+22},{L"御者の朝食堂・夜明け",44,northStart+24},
    {L"北門・見張り廊から",44,northStart+5},{L"問屋街・荷を分ける朝",44,northStart+6},
    {L"問屋街・蜂蜜問屋",44,northStart+8},{L"問屋街・夕方の帰り道",44,northStart+11},
    {L"北西大卸市場・八つの岸",44,tradeStart},{L"大卸市場・川面から",44,tradeStart+1},
    {L"大卸市場・食料の岸",44,tradeStart+2},{L"大卸市場・工房の荷",44,tradeStart+4},
    {L"大卸市場・取引所",44,tradeStart+5},{L"大卸市場・荷車溜まり",44,tradeStart+7},
    {L"大卸市場・北門街道",44,tradeStart+8},{L"大卸市場・夕べ",44,tradeStart+11},
    {L"北西・麦穂の市",44,fairStart},{L"北西・食料舟の到着",44,fairStart+1},
    {L"北西・木場と市場の俯瞰",44,fairStart+2},{L"麦穂の市・天秤と帳面",44,fairStart+4},
    {L"麦穂の市・屋根の下へ",44,fairStart+5},{L"麦穂の市・北門への荷車",44,fairStart+8},
    {L"麦穂の市・店じまい",44,fairStart+13},
    {L"南東・月舟亭と補給商",44,innStart},{L"月舟亭・船乗りの食堂",44,innStart+2},
    {L"月舟亭・川筋をたどる三人",44,innStart+3},{L"月舟亭・二階の客室",44,innStart+5},
    {L"補給商・碇の看板",44,innStart+6},{L"補給商・河岸の受け渡し所",44,innStart+8},
    {L"南東・荷蔵から宿場へ",44,innStart+12},
    {L"東閘門・水の階段",44,lockStart},{L"東閘門・東港からの舟",44,lockStart+1},
    {L"東閘門・干潮の外扉",44,lockStart+4},{L"東閘門・満潮の外扉",44,lockStart+5},
    {L"東閘門・水位番の鐘楼",44,lockStart+8},{L"東閘門・夜番の灯",44,lockStart+9},
    {L"東閘門・荷舟が下がるまで",44,lockStart+12},
    {L"東港・工房の荷積み岸",44,portStart},{L"東港・修理場と荷蔵の俯瞰",44,portStart+3},
    {L"北西の木場・筏の荷下ろし",44,portStart+6},{L"北西・木口の選別印",44,portStart+8},
    {L"南東の外河岸・川船",44,portStart+10},{L"南東・夕暮れの積み出し",44,portStart+14},
    {L"東港・舟修理場",44,slipStart},{L"外板を外した舟",44,slipStart+2},
    {L"舟大工の道具台",44,slipStart+5},{L"水中の引き揚げ桟",44,slipStart+7},
    {L"東港・夕暮れの船台",44,slipStart+8},{L"帆舟の染め印",44,slipStart+11},
    {L"東港へ・帆布仕立て場",44,loftStart},{L"帆布の裁ち場",44,loftStart+2},
    {L"東港水中・係留鎖と桟橋",44,loftStart+5},{L"仕立て場の宵",44,loftStart+10},
    {L"石段の水草",44,39},{L"草陰の小魚",44,40},{L"流れの際に潜む魚",44,41},
    {L"三工房の小広場",44,craftStart},{L"三工房を結ぶ敷石",44,craftStart+1},
    {L"中継機の大工房と荷舟",44,relayStart},{L"大工房の組立場",44,relayStart+1},
    {L"水中から見上げる鱒",44,diveStart},{L"沈砂池の砂さらい跡・管理人の観測",44,diveStart+7},
    {L"水車からの戻り水・管理人の試し釣り",44,diveStart+11}
};
constexpr int choices[]={0,5,30,100,1000};
inline int parse(const wchar_t* s){
    if(!s||!*s)return -1;
    int n=0;
    for(;*s;s++){
        if(*s<L'0'||*s>L'9')return -1;
        n=n*10+(*s-L'0');
        if(n>1000)return -1;
    }
    return n;
}
struct Sluice {const wchar_t* label;int percent;};
constexpr Sluice gates[]={{L"全開　100%",100},{L"半開　50%",50},{L"閉じる　0%",0}};
struct Settings {int years=5,place=0,flow=100;bool test=false,accepted=false;};
inline INT_PTR CALLBACK respond(HWND win,UINT msg,WPARAM wp,LPARAM lp){
    auto opt=reinterpret_cast<Settings*>(GetWindowLongPtrW(win,DWLP_USER));
    if(msg==WM_INITDIALOG){
        opt=reinterpret_cast<Settings*>(lp);
        SetWindowLongPtrW(win,DWLP_USER,lp);
        for(const auto& p:places)SendDlgItemMessageW(win,702,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(p.name));
        SendDlgItemMessageW(win,702,CB_SETCURSEL,opt->place,0);
        for(int i=0;i<int(std::size(gates));i++){
            SendDlgItemMessageW(win,704,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(gates[i].label));
            if(gates[i].percent==opt->flow)SendDlgItemMessageW(win,704,CB_SETCURSEL,i,0);
        }
        SetDlgItemInt(win,701,opt->years,FALSE);
        SendDlgItemMessageW(win,701,EM_SETSEL,0,-1);
        SetFocus(GetDlgItem(win,701));
        return FALSE;
    }
    if(msg==WM_CLOSE){EndDialog(win,IDCANCEL);return TRUE;}
    if(msg!=WM_COMMAND||!opt)return FALSE;
    int id=LOWORD(wp);
    if(id==IDCANCEL){EndDialog(win,IDCANCEL);return TRUE;}
    if(id>=710&&id<=714){
        SetDlgItemInt(win,701,choices[id-710],FALSE);
        SetFocus(GetDlgItem(win,701));
        SendDlgItemMessageW(win,701,EM_SETSEL,0,-1);
        return TRUE;
    }
    if(id==IDOK||(id==701&&HIWORD(wp)==EN_CHANGE)){
        wchar_t value[16]{};
        int n=GetWindowTextLengthW(GetDlgItem(win,701));
        GetDlgItemTextW(win,701,value,16);
        int y=n>4?-1:parse(value);
        EnableWindow(GetDlgItem(win,IDOK),y>=0);
        SetDlgItemTextW(win,703,y<0?L"0〜1000 の半角数字を入力してください。":
            y==0?L"気象による変化を加える前の街です。":
            y<=5?L"雨と乾燥を日ごとに追った街です。":
            L"5年分の気象を繰り返し、長期の風化を推定します。");
        if(id==IDOK&&y>=0){
            int place=int(SendDlgItemMessageW(win,702,CB_GETCURSEL,0,0));
            if(place<0||place>=int(std::size(places)))return TRUE;
            int sluice=int(SendDlgItemMessageW(win,704,CB_GETCURSEL,0,0));
            if(sluice<0||sluice>=int(std::size(gates)))return TRUE;
            opt->flow=gates[sluice].percent;
            opt->years=y;opt->place=place;opt->accepted=true;
            if(!opt->test)EndDialog(win,IDOK);
        }
        return TRUE;
    }
    return FALSE;
}
inline bool ask(Settings& opt){
    SetProcessDPIAware();
    auto value=DialogBoxParamW(GetModuleHandleW(nullptr),MAKEINTRESOURCEW(700),nullptr,respond,reinterpret_cast<LPARAM>(&opt));
    if(value==-1)throw std::runtime_error("City weather dialog unavailable");
    return value==IDOK&&opt.accepted;
}
inline void check(){
    Settings opt;opt.test=true;
    HWND w=CreateDialogParamW(GetModuleHandleW(nullptr),MAKEINTRESOURCEW(700),nullptr,respond,reinterpret_cast<LPARAM>(&opt));
    if(!w)throw std::runtime_error("City panel unavailable");
    bool ok=SendDlgItemMessageW(w,702,CB_GETCOUNT,0,0)==std::size(places);
    auto apply=[&](){opt.accepted=false;SendMessageW(w,WM_COMMAND,IDOK,0);};
    apply();ok=ok&&opt.accepted&&opt.years==5&&opt.flow==100;
    for(int i=0;i<5;i++){
        SendMessageW(w,WM_COMMAND,710+i,0);apply();
        ok=ok&&opt.accepted&&opt.years==choices[i];
    }
    for(auto invalid:{L"",L"1001",L"-3",L"10000",L"0.5",L"5abc"}){
        SetDlgItemTextW(w,701,invalid);apply();ok=ok&&!opt.accepted;
    }
    SetDlgItemTextW(w,701,L"37");
    SendDlgItemMessageW(w,702,CB_SETCURSEL,2,0);apply();
    ok=ok&&opt.accepted&&opt.place==2&&opt.years==37;
    for(int i=0;i<7;i++){
        int j=int(std::size(places))-7+i;
        SendDlgItemMessageW(w,702,CB_SETCURSEL,j,0);apply();
        int expected=i<2?craftStart+i:i<4?relayStart+i-2:diveStart+(i==6?11:i==5?7:0);
        ok=ok&&opt.accepted&&opt.place==j&&places[j].launch==44&&places[j].stop==expected;
    }
    ok=ok&&SendDlgItemMessageW(w,704,CB_GETCOUNT,0,0)==3;
    for(int i=0;i<3;i++){
        SendDlgItemMessageW(w,704,CB_SETCURSEL,i,0);apply();
        ok=ok&&opt.accepted&&opt.flow==100-50*i&&places[opt.place].stop==diveStart+11&&opt.years==37;
    }
    DestroyWindow(w);
    if(!ok)throw std::runtime_error("Launch options test failed");
    printf("PANEL PASS default, 5 presets, 37 years, place, 3 mill flows, 6 invalid entries\n");
}
}
