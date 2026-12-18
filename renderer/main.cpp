#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <array>
#include "core.hpp"
#include "ink.hpp"
#include "project.hpp"

using Microsoft::WRL::ComPtr;
using namespace std::chrono;
#include "playback.hpp"
#include "twilight.hpp"
extern "C" void bindHearth(V,V);
extern "C" void bindLodge(V,V,V,V);
#include "loom_io.hpp"
extern "C" bool swatchSlot(int);
extern "C" void swatchMode(bool);
extern "C" size_t swatchBytes();
extern "C" void swatchProof(unsigned*,int);
extern "C" void refreshDoors();
extern "C" void setPortal(float a);
extern "C" void upload(const Tri*,int,const Node*,int,const Lamp*,int,const unsigned*,const MovingPart*,int);
extern "C" void sendForm(int,const Tri*,int,const Node*,int,const unsigned*,const unsigned*,int,int);
extern "C" void bindCloth(const Thread *,int,const Stitch *,int,const unsigned short *,const WindSample *);
extern "C" void bindStreet(const MovingPart *,int,int);
bool flexibleWind=true,windowLife=true;
static const Mesh *street=nullptr;
static std::vector<Pose> streetPoses;
extern "C" const Pose *evaluateStreet(float t,float hour){
    street->poseAt(t,streetPoses.data(),flexibleWind,squall::current);
    for(size_t j=0;j<street->hands.size();j++){
        const auto& h=street->hands[j];
        auto &pose=streetPoses[street->rigs.size()+j];
        // Keep the actor out of normal takes, including shadows. Its rest
        // position is under the stair, within the same conservative BVH bound.
        if(h.door==city::ignis::observer)
            pose={h.hub,up(city::ignis::encounter?0:-5.f),side(),up(),along()};
        else if(h.door==city::ignis::libraryCopy)
            pose={h.hub,up(city::ignis::borrowed?0:-4.f),side(),up(),along()};
        else if(h.visibilityOnly){
            pose={V(),V(),side(),up(),along()};
            pose.hidden=city::ignis::tablePhase(hour)!=h.door;
        }else pose=h.at(hour,h.door<0?0:city::ignis::open[h.door]);
    }
    return streetPoses.data();
}
#include "bouquet.hpp"
#include "rooms.hpp"
extern "C" void setCafeDoor(int lot,float aperture);
void startup(const Mesh& mesh){
    upload(mesh.tris.data(),int(mesh.tris.size()),mesh.tree.data(),int(mesh.tree.size()),mesh.lamps.data(),int(mesh.lamps.size()),mesh.atlas.data(),mesh.parts.data(),int(mesh.parts.size()));
    garden::upload(mesh);
    if(!previousTown)rooms::prepare(false);
    if(!previousTown){bindLodge(city::ignis::datum,city::ignis::across,city::ignis::benchCentre(0),city::ignis::benchCentre(1));loom::uploadSheets(mesh);}
    if(!previousTown){
        city::honeyShop.address=city::shopLots[city::Bakery];
        bake::bind(city::honeyShop,mesh.shopFaces.data(),int(mesh.shopFaces.size()));
    }
    bindUpkeep(city::properties.data(),int(city::properties.size()));
    setCafeDoor(previousTown?-1:city::shopLots[city::MilkCafe],0);
    bindContacts(city::streetContacts.data(),int(city::streetContacts.size()));
    bindCloth(mesh.threads.data(),int(mesh.threads.size()),mesh.seams.data(),int(mesh.seams.size()),inks.data(),winds);
    street=&mesh;streetPoses.resize(mesh.rigs.size()+mesh.hands.size());
    bindStreet(mesh.parts.data(),int(mesh.parts.size()),int(streetPoses.size()));
    std::vector<int> boats;
    for(int i=0;i<int(mesh.rigs.size());i++)if(mesh.rigs[i].type==Keel)boats.push_back(i);
    setWaterSources(city::S::clock,city::S::radius,city::S::waterWidth*.5f,boats.data(),int(boats.size()));
    waterSettings(2,-1);
    if(!previousTown){
        auto &forge=city::heroFront[city::Smith];bindHearth(forge.pt(0,1.66f,1.333f),forge.f);
    }
    for(int i=0;i<formCount;++i){
        auto &m=forms[i];
        sendForm(i,m.tris.data(),int(m.tris.size()),m.tree.data(),int(m.tree.size()),m.index.data(),m.samples.data(),int(m.samples.size()),m.mapSize);
    }
}
static void expect(HRESULT r){if(FAILED(r))throw std::runtime_error("WIC error "+std::to_string(unsigned(r)));}
static void encodePNG(IWICImagingFactory* fac,IStream* stream,int w,int h,const unsigned* image){
    ComPtr<IWICBitmapEncoder> enc;expect(fac->CreateEncoder(GUID_ContainerFormatPng,nullptr,&enc));
    expect(enc->Initialize(stream,WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;expect(enc->CreateNewFrame(&frame,nullptr));
    expect(frame->Initialize(nullptr));expect(frame->SetSize(w,h));
    WICPixelFormatGUID fmt=GUID_WICPixelFormat32bppBGRA;expect(frame->SetPixelFormat(&fmt));
    if(!IsEqualGUID(fmt,GUID_WICPixelFormat32bppBGRA))throw std::runtime_error("BGRA encoding unavailable");
    expect(frame->WritePixels(h,w*4,w*h*4,(BYTE*)image));expect(frame->Commit());expect(enc->Commit());
}
void png(const std::wstring& path,int w,int h,const unsigned* image){
    if(std::filesystem::exists(path))throw std::runtime_error("Output already exists. Select a new filename.");
    ComPtr<IWICImagingFactory> fac;
    expect(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&fac)));
    ComPtr<IWICStream> stream;expect(fac->CreateStream(&stream));
    expect(stream->InitializeFromFilename(path.c_str(),GENERIC_WRITE));
    encodePNG(fac.Get(),stream.Get(),w,h,image);
}
#include "export.hpp"
void shoot(Camera c,int w,int h,int samples,float dusk,float time,const std::wstring& path){
    std::vector<unsigned> img(w*h);
    auto start=steady_clock::now();
    for(int j=0;j<samples;j++)draw(c,w,h,dusk,time,j,false,j==samples-1?img.data():nullptr);
    png(path,w,h,img.data());
    printf("PNG %dx%d, %d spp, %.2fs\n",w,h,samples,duration<float>(steady_clock::now()-start).count());fflush(stdout);
}
#include "study.hpp"
#include "aging.hpp"
#include "house_study.hpp"
bool materialLight=true;
bool treeDetail=true,gardenDetail=true,lampShadows=true;
Camera flowerStudy(bool lamp){
    auto b=city::heroFront[lamp?city::Bakery:city::Flowers];
    if(lamp)return {b.pt(-3.29f,1.72f,3.31f),b.pt(-1.94f,1.13f,.93f),40};
    return {b.pt(-.74f,1.235f,3.612f),b.pt(-.18f,.93f,2.46f),29};
}
// Controls isolate the plant change in daylight and the shadow change
// after sundown. Keep all camera, simulation, exposure and sampling keys fixed.
void plantPlates(int width,int spp,const std::filesystem::path& folder){
    if(width<320||width>3840||width%16||spp<1||spp>256)
        throw std::runtime_error("Use a multiple of 16 from 320 to 3840, 1 to 256 spp");
    if(!std::filesystem::create_directory(folder))throw std::runtime_error("Choose a new plant directory");
    waterSettings(2,-1);
    treeDetail=false;
    auto expose=[&](Camera c,const std::wstring& label,float hour,bool old,bool shadow){
        gardenDetail=!old;lampShadows=shadow;
        auto file=folder/(label+(old?L"_card":shadow?L"_lamp":L"_model")+L".png");
        shoot(c,width,width*9/16,spp,hour,0,file.wstring());
    };
    for(int id:{127,64,134,140,118}){
        auto c=city::shots[id-1].camera;
        for(bool dusk:{false,true}){
            std::wstring label=std::to_wstring(id)+(dusk?L"_night":L"_day");
            float key=lightingKeys[dusk?3:1];
            expose(c,label,key,true,false);
            expose(c,label,key,false,false);
            if(dusk)expose(c,label,key,false,true);
        }
    }
    auto b=city::heroFront[city::Flowers];
    Camera close=flowerStudy(false);
    expose(flowerStudy(true),L"eaves",.96f,true,false);
    expose(flowerStudy(true),L"eaves",.96f,false,false);
    expose(flowerStudy(true),L"eaves",.96f,false,true);
    for(bool old:{true,false})expose(close,L"macro",.30f,old,false);
    for(int j=0;j<5;j++){
        float dist=2.f+4.5f*j;
        Camera c{b.pt(.48f-dist,1.45f,2.65f+.13f*dist),b.pt(.48f,1.f,2.46f),40};
        for(bool old:{true,false})expose(c,L"walk_"+std::to_wstring(j),.30f,old,false);
    }
}
// A continuous approach, with an eased stop at the viewer's close-up preset.
// Distance is exponential to give the changeover as much time as the close-up.
void plantWalk(int frames,int width,int spp,const std::filesystem::path& folder){
    if(frames<2||frames>1200||width<320||width>3840||width%16||spp<1||spp>256)
        throw std::runtime_error("Use 2-1200 frames, a multiple of 16 from 320 to 3840 and 1-256 spp");
    if(!std::filesystem::create_directory(folder))throw std::runtime_error("Choose a new plant walk directory");
    waterSettings(2,-1);
    auto b=city::heroFront[city::Flowers];
    Camera end=flowerStudy(false);
    for(int i=0;i<frames;i++){
        float s=1.f-smooth(0.f,1.f,i/float(frames-1));
        float pull=(expf(2.62f*s)-1.f)/(expf(2.62f)-1.f);
        Camera c{b.pt(-.74f-22.f*pull,1.235f+.46f*s,3.612f+3.67f*pull),
                 b.pt(-.18f+.6f*s,.93f+.11f*s,2.46f),end.fov+14.f*s};
        shoot(c,width,width*9/16,spp,.30f,i/24.f,(folder/(std::to_wstring(i)+L".png")).wstring());
    }
}
// One pose, four lights. Each exposure starts at sample 0, including the
// v013 control, so neither wind nor the preview history can bias the pair.
void materialPlates(int width,int spp,const std::filesystem::path& folder){
    if(width<320||width>3840||width%16||spp<1||spp>256)
        throw std::runtime_error("Use a multiple of 16 from 320 to 3840, 1 to 256 spp");
    if(!std::filesystem::create_directory(folder))throw std::runtime_error("Choose a new material directory");
    waterSettings(2,-1);
    for(int id:{136,118,144,137,127,143})for(int i=0;i<4;i++){
        for(bool relight:{false,true}){
            materialLight=relight;
            gardenDetail=false;lampShadows=false;treeDetail=false;
            auto name=std::to_wstring(id)+L"_"+std::to_wstring(i)+(relight?L"_v014.png":L"_v013.png");
            shoot(city::shots[id-1].camera,width,width*9/16,spp,lightingKeys[i],0,(folder/name).wstring());
        }
    }
}
#include "avenue.hpp"
#include "window_study.hpp"
#include "weather.hpp"
#include "rain_study.hpp"
#include "drift_study.hpp"
#include "eaves_study.hpp"
#include "clearing_study.hpp"
#include "sunbreak_study.hpp"
#include "night_study.hpp"
#include "observatory.hpp"
#include "day_study.hpp"
#include "watch_study.hpp"
#include "bakery_study.hpp"
#include "footway.hpp"
#include "visit.hpp"
#include "sound_study.hpp"
#include "spatial_study.hpp"
#include "echo_study.hpp"
#include "audio_device.hpp"
#include "gust_study.hpp"
#include "ignis_study.hpp"
#include "folio.hpp"
#include "market_study.hpp"
#include "guild_study.hpp"
struct Editor{
    Preview preview;
    Replay replay;
    HWND window=nullptr;
    int w=0,h=0,index=0,samples=0;
    float yaw=0,pitch=0,dusk=0,clock=0;
    Camera cam{};
    float walk=0;bool following=false,locked=false,map=false;
    int route=0,dir=1;
    bool breeze=true;
    bool dragging=false,dirty=true,hud=true,quit=false,photo=false,refresh=true;
    POINT mouse{};
    std::vector<unsigned> bitmap;
    std::wstring status;
    int treeView=-1,nextTree=0,windView=-1,windowView=-1;
    int rainView=-1,fallenView=-1,dripView=-1,skyView=-1,sunView=-1,nightView=-1;
    int observationView=-1,dayView=-1,daySpeed=0;
    int bakeView=-1,nextGust=0;
    void windLens(){
        int k=nextGust;
        nextGust=(k+1)%gust::views;
        stroll=-1;
        auto t=gust::shot(k,rain::windMode);
        restore(t);tempo=3;breeze=true;
        index=gust::cameras[k];
        samples=preview.phase=0;
    }
    void cycleWind(){
        rain::setWind((rain::windMode+1)%4);
        dirty=true;samples=preview.phase=0;
    }
    std::unique_ptr<lane::Device> sound;
    bool listen=false,shopAudition=false,headphones=false;
    void toggleHeadphones(){
        headphones=!headphones;listen=refresh=true;
        status=headphones?L"ヘッドホン　立体音響":L"通常ステレオ";
    }
    void toggleShopSounds(){
        shopAudition=!shopAudition;listen=refresh=true;
        status=shopAudition?L"店先の試聴　入":L"店先の試聴　切";
    }
    float stroll=-1;
    int listeningPost=-1,nextPost=0;
    bool directOnly=false;
    float lastOpening=0;
    bool roomWalk=false,wantsDoor=false;
    float leafPhase=0;
    unsigned arrival=0;
    bool dorm=false,startDorm=false;
    bool requested[city::ignis::doorCount]{};
    bool goingOut=false,practising=false,lounging=false,onDuty=false,inKitchen=false;
    bool gilded=true;
    int craftShot=-1;
    void enterCraft(){
        craftShot=(craftShot+1)%craft::count;
        restore(craft::shot(craftShot));status=craft::views[craftShot].title;refresh=true;
    }
    void switchCraft(){
        gilded=!gilded;loom::useGuild(gilded);
        dirty=refresh=true;status=gilded?L"窓辺と外装の筆致あり":L"窓辺と外装の筆致なし";
    }
    bool streetPigment=true;
    int shopShot=-1;
    void enterMarket(int step){
        shopShot=(shopShot+step+pavement::count)%pavement::count;
        restore(pavement::shot(shopShot));status=pavement::views[shopShot].title;refresh=true;
    }
    void switchPigment(){
        streetPigment=!streetPigment;loom::useStreetPigments(streetPigment);
        dirty=refresh=true;status=streetPigment?L"商店街の筆致あり":L"商店街の筆致なし";
    }
    bool extraPaint=true;
    bool paintedAir=true;
    void enterPlate(int view){
        static const wchar_t* title[]={L"水の銀糸",L"灯影",L"石橋の空",L"夕雲",L"星の川",L"月の海",
            L"アズライトの双蛇",L"クロノスの月と猫",L"イグニスの獅子",L"丸卓の帳面"};
        restore(folio::photo(view));breeze=false;status=title[view];refresh=true;
    }
    void enterInsert(int view){
        static const wchar_t* title[]={L"前庭の寮旗",L"玄関の盾",L"緑の廊下",L"暖炉の緋布",
            L"稽古の伝言",L"紋章入りの帳面",L"星の扉",L"前庭の掲示"};
        restore(city::ignis::swatchTake(view,0));
        breeze=true;status=title[view];refresh=true;
    }
    int kitchenStop=0;
    void enterKitchen(int view){
        using namespace city::ignis;
        const int stops[]={0,1,12,8,9,14,15,16,17,23,24,25,26};
        kitchenStop=view;
        int k=stops[view];
        auto a=city::ignis::take(0,kitchenViews[k].hour);
        a.camera=view?kitchenStill(k):breakfastCamera(0);
        sound.reset();restore(a);
        dorm=inKitchen=true;listeningPost=-1;stroll=view?-1.f:0.f;
        refreshDoors();if(!listen)headphones=true;
        listen=breeze=true;daySpeed=3;
        status=L"厨房　Ctrl+D 朝食　Ctrl+F5 仕込み　F6 寸胴と注ぎ口　F7 朝　F8 深夜　F9〜11 排水溝・流し・返却　Ctrl+F12 作業台";
        if(view>=8&&view<=11){
            const wchar_t* stage[]={L"配膳口へ",L"04:21 仕込み",L"05:36 片付けのあと",L"06:54 盛り付け"};
            status=std::wstring(stage[view-8])+L"　Ctrl+F12 次の場面";
        }
        refresh=true;
    }
    void enterDuty(int view){
        using namespace city::ignis;
        const int stops[]={0,0,2,3,9};
        int k=stops[view];
        auto a=city::ignis::take(0,dutyViews[k].hour);
        a.camera=view?dutyStill(k):dutyCamera(0);
        sound.reset();restore(a);
        dorm=onDuty=true;listeningPost=-1;stroll=view?-1.f:0.f;
        refreshDoors();if(!listen)headphones=true;
        listen=breeze=true;daySpeed=3;
        status=view?L"寮母室　Space 扉　Ctrl+F2 夜番　Ctrl+F3 朝　Ctrl+F4 窓":L"夜明け前、寮母室から住棟へ";
        refresh=true;
    }
    void enterLounge(int view){
        using namespace city::ignis;
        sound.reset();
        const int stops[]={0,0,2,6,14};
        auto a=city::ignis::take(0,commonViews[stops[view]].hour);
        a.camera=view?seatView(stops[view]):commonCamera(0);
        restore(a);
        dorm=lounging=true;listeningPost=-1;
        stroll=view?-1.f:0.f;
        refreshDoors();
        if(!listen)headphones=true;
        listen=breeze=true;daySpeed=3;
        status=view?L"談話室　Space 扉　Ctrl+8 夕方　9 四人の卓　0 夜":L"緑の廊下から談話室へ";
        refresh=true;
    }
    void enterPractice(int view){
        using namespace city::ignis;
        sound.reset();
        const int shots[]={0,0,7,6,22};
        auto a=city::ignis::take(0,view==1?9.35:17.85);
        a.camera=view?practiceLens(shots[view]):practiceCamera(0);
        restore(a);
        dorm=true;listeningPost=-1;practising=true;
        borrowed=view!=1;refreshDoors();
        stroll=view?-1.f:0.f;
        if(!listen)headphones=true;
        listen=breeze=true;daySpeed=3;
        status=view?L"訓練場　Ctrl+2 分岐　3 鏡　4 扉　5 本":L"アルの部屋から夕方の稽古へ";
        refresh=true;
    }
    int onLaunch=0;
    void depart(int mode){
        using namespace city::ignis;
        sound.reset();
        auto a=city::ignis::take(0,7.35);
        if(mode==2)a.camera=fixedOut({0,22.4f,15.6f},{0,22.44f,11},64);
        if(mode==3)a.camera=gaze();
        restore(a);
        dorm=true;listeningPost=-1;goingOut=mode==1;
        encounter=mode==3;
        setPortal(0);
        stroll=goingOut?0.f:-1.f;
        if(!listen)headphones=true;
        listen=breeze=true;daySpeed=3;
        status=goingOut?L"アルの部屋から朝の石段へ":encounter?L"第4話　目が合う一瞬":L"獅子の玄関　Space で開閉";
        refresh=true;
    }
    void enterDorm(bool manual,bool leticia=false){
        sound.reset();
        auto a=city::ignis::take(0,manual?7.35:18.48);
        if(manual){
            auto v=city::ignis::views[leticia?1:0];
            a.camera={city::ignis::world(v.eye),city::ignis::world(v.look),v.lens};
        }
        restore(a);
        dorm=true;listeningPost=-1;stroll=manual?-1.f:0.f;
        if(!listen)headphones=true;
        listen=breeze=true;daySpeed=3;
        status=manual?(leticia?L"イグニス寮　レティシアの部屋":L"イグニス寮　アルヴィナの部屋"):L"第5話　歓迎会へ";
        refresh=true;
    }
    void dormDoor(){
        using namespace city::ignis;
        V p=local(cam.eye);
        if((fabsf(p.x-officeX)<2.26f&&fabsf(p.z-officeZ)<1.03f)||
            (fabsf(p.x-staffX)<1.63f&&fabsf(p.z-staffZ)<2.24f)){
            int j=p.x<9?officeEntry:officeExit;
            requested[j]=!requested[j];
            status=j==officeEntry?L"寮母室　広間の戸":L"寮母室　住棟側の戸";
            refresh=true;return;
        }
        if(fabsf(p.x-commonX)<2.36f&&fabsf(p.z-commonZ)<2.85f){
            requested[commonDoor]=!requested[commonDoor];
            status=requested[commonDoor]?L"談話室を開く":L"談話室を閉じる";refresh=true;
            return;
        }
        if(fabsf(p.x-practiceX)<2.98f&&p.z>8.6f&&p.z<15.6f){
            requested[studio]=!requested[studio];
            status=requested[studio]?L"訓練場の扉を開く":L"訓練場の扉を閉じる";refresh=true;
            return;
        }
        if(fabsf(p.x)<2.99f&&p.z>8.74f&&p.z<16.8f){
            requested[entrance]=!requested[entrance];
            status=requested[entrance]?L"玄関を開く":L"玄関を閉じる";refresh=true;
            return;
        }
        for(int j=0;j<2;j++){
            float gap=len(city::flat(p-V(56.4f,0,bedroom(j)-.2f)));
            if(gap>2.35f)continue;
            requested[j]=!requested[j];
            status=requested[j]?L"扉を開く":L"扉を閉じる";refresh=true;
            return;
        }
        status=L"玄関・個室・訓練場・談話室・寮母室の扉の近くで Space";refresh=true;
    }
    void advanceDorm(float dt){
        using namespace city::ignis;
        for(int j=0;j<doorCount;j++){
            float &a=city::ignis::open[j];
            float target=requested[j]?1.f:0.f;
            if(stroll>=0)target=inKitchen?0.f:onDuty?dutyOpening(j,stroll):lounging?(j==commonDoor?commonOpening(stroll):0.f):
                j==entrance?(goingOut?gateAt(stroll):0.f):
                j==studio?(practising?studioOpening(stroll):0.f):(j?0:opening(stroll));
            if(a==target)continue;
            float speed=j==entrance?.95f:1.36f;
            float step=stroll<0?std::clamp(target-a,-dt*speed,dt*speed):target-a;
            float next=a+step;
            if(stroll<0&&!(j==entrance?gateClear(local(cam.eye),next):
                j==studio?hallClear(local(cam.eye),next):j==commonDoor?commonClear(local(cam.eye),next):
                (j==officeEntry||j==officeExit)?officeClear(local(cam.eye),j,next):clearOfLeaf(local(cam.eye),j,next))){
                status=L"扉から一歩離れてください";refresh=true;continue;
            }
            a=next;dirty=true;preview.phase=0;
            if(j==entrance)setPortal(a);else refreshDoors();
            if(stroll>=0)requested[j]=a>.2f;
        }
    }
    void handOver(){
        if(listeningPost!=rooms::visitID||roomWalk)return;
        roomWalk=true;
        wantsDoor=lastOpening>.5f;leafPhase=wantsDoor?1.f:0.f;
        arrival=0;stroll=-1;
    }
    void beginParlour(bool manual){
        sound.reset();
        restore(lane::echo::visit(0));
        if(!listen)headphones=true;
        listen=breeze=true;daySpeed=3;arrival=0;
        roomWalk=manual;leafPhase=0;wantsDoor=false;
        listeningPost=rooms::visitID;stroll=manual?-1.f:0.f;
        if(manual){
            auto c=rooms::cafe();
            V p=c.world(V(-3.113f,1.57f,-1.908f));
            setLens({p,p+c.inward,61});
        }
        status=manual?L"白猫喫茶　Spaceで扉を開く":L"白猫喫茶の朝";
    }
    void useDoor(){
        if(!rooms::canSwing(rooms::cafe().local(cam.eye))){
            status=L"扉の正面で一歩離れてください";
        }else{
            wantsDoor=!wantsDoor;
            if(wantsDoor&&leafPhase<.09f)++arrival;
            status=wantsDoor?L"白猫喫茶　開扉":L"白猫喫茶　閉扉";
        }
        refresh=true;
    }
    void switchAcoustics(){
        directOnly=!directOnly;listen=refresh=true;
        status=directOnly?L"遮蔽・反射　切":L"遮蔽・反射　入";
    }
    void startEcho(bool repeat){
        if(repeat&&listeningPost==rooms::visitID){beginParlour(false);return;}
        if(!repeat||listeningPost<0){
            listeningPost=nextPost;nextPost=(nextPost+1)%3;
        }
        sound.reset();
        if(!listen)headphones=true;
        restore(lane::echo::shot(listeningPost,0));
        stroll=0;listen=breeze=true;daySpeed=3;
        status=lane::echo::names[listeningPost];
    }
    void startWalk(){
        sound.reset();
        listeningPost=-1;restore(footway::walk(0));
        stroll=0;listen=breeze=true;daySpeed=3;
        status=L"蜂蜜パンの通学路";
    }
    void walkTo(float seconds){
        const bool demo=listeningPost>=0;
        float length=float(listeningPost==rooms::visitID?rooms::visitSeconds:demo?lane::echo::seconds:footway::seconds);
        stroll=std::min(seconds,length);
        auto t=demo?lane::echo::shot(listeningPost,stroll):footway::walk(stroll);
        setLens(t.camera);clock=t.time;rain::skyClock=t.observation;
        if(stroll>=length&&listeningPost==rooms::visitID){
            handOver();status=L"白猫喫茶　窓辺から自由に移動できます";refresh=true;
        }else if(stroll>=length){stroll=-1;breeze=false;status=demo?L"試聴終了　Ctrl+L でもう一度":L"石橋へ";}
    }
    void hear(){
        if(!listen){sound.reset();return;}
        auto q=lane::listener(cam,rain::skyClock,cycling(),clock);
        if(stroll>=0&&listeningPost>=0){
            q=lane::echo::pose(listeningPost,stroll,directOnly);
            q.camera=cam;
        }else q.shopAudition=shopAudition;
        if(roomWalk){
            q.manualDoor=lastOpening;q.entry=arrival;q.shopAudition=true;
        }
        if(dorm){
            q.gate=city::ignis::open[city::ignis::entrance];
            q.practiceDoor=city::ignis::open[city::ignis::studio];
            q.commonLeaf=city::ignis::open[city::ignis::commonDoor];
            q.officeFront=city::ignis::open[city::ignis::officeEntry];
            q.officeRear=city::ignis::open[city::ignis::officeExit];
        }
        if(dorm)q.dormDoor=city::ignis::open[city::ignis::local(cam.eye).z<44.8f?0:1];
        q.headphones=headphones;q.citySound=true;q.bypass=directOnly;
        if(!cycling())q.hour=dusk>.8f?22:dusk>.48f?17:8;
        if(sound){
            if(sound->post(q)){
                if(headphones&&sound->missingSpatial()){
                    headphones=false;refresh=true;
                    status=L"Steam Audio 未接続　通常ステレオで再生";
                }
                return;
            }
        }else{
            sound=std::make_unique<lane::Device>();
            if(sound->start(window,q))return;
        }
        sound.reset();listen=shopAudition=false;refresh=true;status=L"音声出力を開けません";
    }
    static constexpr double dayRates[]={.2,.5,1./12,1./3600};
    bool cycling()const{return rain::active&&rain::skyClock.cycle&&rain::night>0;}
    bool fastSky=true;
    double skyRate()const{return cycling()?dayRates[daySpeed]:fastSky?1./12:1./3600;}
    bool observing()const{return rain::active&&rain::night&&rain::skyClock.era&&(cycling()||dusk>.84f);}
    // Fade in real seconds even when Y has paused both the sky and weather.
    // A take stores the actual fractional exposure, not the desired endpoint.
    int sightTarget=-1;
    void tickSight(float dt){
        if(sightTarget<0)return;
        if(!observing()){sightTarget=-1;return;}
        auto& phase=rain::skyClock.guide;
        phase=sat(phase+dt*(sightTarget?1.f/.85f:-1.f/.60f));
        if(phase==sightTarget)sightTarget=-1;
        preview.phase=0;samples=0;dirty=true;
    }
    void pointDay(int i){
        preset(45);dayView=i;setLens(watch::lens(i));dusk=1;
    }
    void endDay(){
        if(!rain::skyClock.cycle)return;
        auto& t=rain::skyClock;
        t.day=t.seasonalDay();t.cycle=t.living=t.hold=t.bakery=false;dusk=1;
        dayView=-1;preview.phase=0;
    }
    void pointSky(int i){
        preset(45);observationView=i;setLens(observatory::lens(i));dusk=1;
    }
    bool slow=false;
    int tempo=1;
    float minute=25;
    std::filesystem::path favourite;
    rain::Take initial{};
    bool recalled=false;
    static constexpr float rates[]={1.f/60,1.f,4.f,0};
    void setLens(Camera c){
        cam=c;V d=unit(c.look-c.eye);yaw=atan2f(d.x,d.z);pitch=asinf(d.y);
    }
    void rainStudy(int i){
        preset(45);rainView=i;setLens(rain::look(i));
    }
    void windfallStudy(int i){
        preset(45);fallenView=i;setLens(autumn::shot(i));
    }
    void dripStudy(int i){
        preset(45);dripView=i;setLens(eaves::lens(i));
    }
    void skyStudy(int i){
        preset(45);skyView=i;setLens(clearing::lens(i));dusk=clearing::light(i);
    }
    void nightStudy(int i){
        preset(45);nightView=i;setLens(vigil::lens(i));dusk=1;
    }
    void sunStudy(int i){
        preset(45);sunView=i;setLens(sunbreak::lens(i));dusk=sunbreak::light(i);
    }
    void restore(const rain::Take& take){
        preset(45);take.start();slow=false;sightTarget=-1;
        rain::fixedMinute=minute=take.minute;clock=take.time;dusk=take.dusk;
        setLens(take.camera);breeze=false;tempo=1;
        if(take.observation.cycle)tempo=3;
    }
    rain::Take take()const{return {rain::model.seed,rain::model.vapour,minute,clock,dusk,cam,rain::model.leaves,rain::detailed,rain::clearing,rain::painted,rain::model.solar,rain::night,rain::cloudLight,rain::skyClock,rain::windMode};}
    void bookmark(bool write){
        wchar_t exe[4096];GetModuleFileNameW(nullptr,exe,4096);
        auto dir=std::filesystem::path(exe).parent_path()/L"Weather";
        try{
            if(write){
                std::filesystem::create_directories(dir);
                SYSTEMTIME t{};GetLocalTime(&t);wchar_t name[96];
                swprintf_s(name,L"Sky_%04d%02d%02d_%02d%02d%02d_%03d_%06u.rain",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds,rain::model.seed);
                take().write(dir/name);favourite.clear();status=L"Weather に記録";
            }else{
                std::vector<std::filesystem::path> files;
                if(std::filesystem::exists(dir))for(auto& f:std::filesystem::directory_iterator(dir))
                    if(f.is_regular_file()&&f.path().extension()==L".rain")files.push_back(f.path());
                if(files.empty()){status=L"記録なし";return;}
                std::sort(files.rbegin(),files.rend());
                auto it=std::find(files.begin(),files.end(),favourite);
                favourite=it==files.end()||++it==files.end()?files.front():*it;
                restore(rain::Take::read(favourite));status=favourite.stem().wstring();
            }
        }catch(const std::exception&){status=write?L"記録できませんでした":L"記録を読めませんでした";}
    }
    bool rainKey(WPARAM key){
        if(previousTown)return false;
        auto& stars=rain::skyClock;
        if(key=='T'){
            bakeView=(bakeView+1)%bakery::count;
            restore(bakery::shot(bakeView,bakery::cues[bakeView]));
            status=bakery::names[bakeView];daySpeed=0;
        }else if(cycling()&&stars.living&&key==VK_DELETE){
            stars.bakery=!stars.bakery;
            status=stars.bakery?L"パン屋の一日":L"店頭固定 v029";
        }else if((key>=VK_F1&&key<=VK_F6)||key==VK_F10||key==VK_F11){
            int i=key==VK_F11?watch::infirmary:key==VK_F10?6:int(key-VK_F1);
            if(!cycling())restore(bakery::town(i,astro::autumn,17.5));
            pointDay(i);
        }else if(cycling()&&key==VK_F12){
            stars.hold=stars.living&&!stars.hold;stars.living=true;
            tempo=3;rain::uploadedMinute=-1;
        }else if(key==VK_F7){
            if(cycling())endDay();
            else{
                auto t=bakery::town(0,astro::autumn,17.5);
                if(observing()){
                    t=take();t.observation.bakery=t.observation.living=t.observation.cycle=t.observation.fine=true;
                }
                t.camera=cam;restore(t);
            }
        }else if(cycling()&&(key==VK_RIGHT||key==VK_LEFT)){
            stars.advance(key==VK_RIGHT?24:-24);breeze=false;
        }else if(cycling()&&(key==VK_F8||key==VK_F9)){
            const auto sky=astro::orbit(stars);
            V d=key==VK_F8?sky.moon.vector():sky.sun.vector();
            breeze=following=false;
            if(d.y<=0){status=L"地平線の下";refresh=true;return true;}
            dayView=observationView=nightView=-1;
            setLens({cam.eye,cam.eye+d*1000,16});
        }else if(key==VK_HOME){
            int next=(observationView+1)%observatory::views;
            if(!observing()){
                restore(observatory::take(0,0,0));tempo=3;
            }
            pointSky(next);
        }else if(observing()&&(key==VK_NEXT||key==VK_PRIOR)){
            stars.day=((stars.season()+(key==VK_NEXT?1:3))%4)*astro::year/4;
            breeze=false;
        }else if(observing()&&key==VK_END){
            stars.day=stars.season()*astro::year/4;stars.hour=22;breeze=false;
        }else if(observing()&&(key==VK_OEM_PERIOD||key==VK_OEM_COMMA)){
            stars.advance(key==VK_OEM_PERIOD?1:-1);breeze=false;
        }else if(observing()&&key==VK_INSERT){
            if(!stars.fine)stars.guide=1-stars.guide;
            else sightTarget=sightTarget<0?int(stars.guide<.5f):1-sightTarget;
        }
        else if(observing()&&key==VK_BACK){stars.era=3-stars.era;breeze=false;}
        else if(observing()&&key==VK_SPACE){
            if(cycling())daySpeed=(daySpeed+1)%4;else fastSky=!fastSky;
        }
        else if(key==VK_RETURN){
            bool begin=!rain::active||!rain::clearing||(!rain::night&&nightView<0);
            nightStudy((nightView+1)%vigil::count);
            if(begin)rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,rain::detailed,true,true,true,1,3);
        }else if(key==VK_TAB&&rain::active&&rain::night&&(cycling()||dusk>.84f)){
            rain::cloudLight=(rain::cloudLight+2)%3;
            rain::uploadedMinute=-1;
        }else if(key=='Y'){
            endDay();dusk=1;
            rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,rain::detailed,true,
                         rain::painted,rain::model.solar,dusk,(rain::night+3)%4,rain::cloudLight,rain::skyClock);
        }else if(key=='R'){
            if(!rain::active)rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,rain::detailed,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
            else {rain::active=false;slow=false;}
        }else if(key=='7'){
            sunStudy((sunView+1)%sunbreak::count);
            if(!rain::active||!rain::clearing)
                rain::enable(rain::model.seed,rain::model.vapour,true,true,true,true,true,dusk);
        }else if(key=='8'||key=='9'){
            bool art=key=='8'?!rain::painted:rain::painted;
            bool dry=key=='9'?!rain::model.solar:rain::model.solar;
            rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,rain::detailed,true,art,dry,dusk,rain::night,rain::cloudLight,rain::skyClock);
        }else if(key=='0'&&rain::active){
            auto advance=[&](const auto& times){
                float next=times[0];
                for(float t:times)if(t>minute+.001f){next=t;break;}
                clock=minute=next;breeze=following=slow=false;
            };
            if(nightView>=0||(rain::night&&dusk>.84f))advance(vigil::cues);
            else advance(sunbreak::times[sunView>=4]);
        }else if(key=='4'){
            if(!rain::active)rain::enable(rain::model.seed,rain::model.vapour,true,true,true);
            skyStudy((skyView+1)%clearing::count);
        }else if(key=='5'){
            rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,rain::detailed,!rain::active||!rain::clearing);
        }else if(key=='6'&&rain::active){
            float next=clearing::minutes[0];
            for(float t:clearing::minutes)if(t>minute+.001f){next=t;break;}
            clock=minute=next;breeze=following=slow=false;
        }else if(key=='1'){
            if(!rain::active)rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,true,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
            dripStudy((dripView+1)%eaves::count);
        }else if(key=='2'){
            rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,!rain::active||!rain::detailed,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
        }else if(key=='3'&&rain::active){
            slow=!slow;
        }else if(key=='Z'){
            if(!rain::active)rain::enable(rain::model.seed,rain::model.vapour,true,rain::detailed,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
            windfallStudy((fallenView+1)%autumn::count);
        }else if(key=='H'){
            rain::enable(rain::model.seed,rain::model.vapour,!rain::active||!rain::model.leaves,rain::detailed,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
        }else if(key=='C'){
            if(!rain::active)rain::enable(rain::model.seed,rain::model.vapour,rain::model.leaves,rain::detailed,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
            rainStudy((rainView+1)%rain::views);
        }else if(key=='M')bookmark(false);
        else if(!rain::active)return false;
        else if(key=='P')bookmark(true);
        else if(key=='X')rain::enable(1+scramble(rain::model.seed+341u)%999999,rain::model.vapour,rain::model.leaves,rain::detailed,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
        else if(key=='U'){
            int m=rain::model.vapour;
            rain::enable(rain::model.seed,m==100?130:m==130?160:m==160?0:m==0?70:100,rain::model.leaves,rain::detailed,rain::clearing,rain::painted,rain::model.solar,dusk,rain::night,rain::cloudLight,rain::skyClock);
        }else if(key==VK_UP||key==VK_DOWN){if(rain::seasonal())return true;slow=false;tempo=(tempo+(key==VK_UP?1:3))%4;}
        else if(key==VK_RIGHT||key==VK_LEFT){
            minute=std::clamp(minute+(key==VK_RIGHT?5.f:-5.f),0.f,rain::duration);
            breeze=following=false;
        }else return false;
        if(key!='M'&&key!='P'&&key!='T'&&key!=VK_DELETE)status.clear();
        dirty=true;samples=0;preview.phase=0;
        rain::fixedMinute=rain::active?minute:-1;
        return true;
    }
    std::wstring skyText()const{
        if(observing()){
            const auto& t=rain::skyClock;
            int m=int(t.hour*60);
            wchar_t line[384];
            if(cycling()){
                const auto a=astro::orbit(t);
                const wchar_t* speeds[]={L"12分/秒",L"30分/秒",L"5分/秒",L"実時間"};
                const wchar_t* seasons[]={L"春",L"夏",L"秋",L"冬"};
                if(t.living){
                    auto air=watch::here(cam.eye);
                    swprintf_s(line,L"  %s  暦日 %.2f  %02d:%02d   %s   太陽 %+.1f°   月齢 %.1f   %s   %s   %d fps",
                        seasons[t.season()],t.day,m/60,m%60,t.hold?L"気象固定":L"連続気象",
                        observatory::degrees(asinf(a.sun.y)),a.age,speeds[daySpeed],breeze?L"再生":L"停止",int(preview.fps+.5f));
                    if(!t.hold){
                        wchar_t report[112];
                        swprintf_s(report,L"   雨 %.1f mm/h   空 %u   水蒸気 %d%%",air.b,rain::model.seed,rain::model.vapour);
                        return std::wstring(line)+report;
                    }
                }else{
                    swprintf_s(line,L"  %s  暦日 %.2f   %02d:%02d    太陽 %+.1f°    月 %+.1f°  月齢 %.1f   照明率 %.0f%%   %s   %s   %s   %s   %d fps",
                        seasons[t.season()],t.day,m/60,m%60,observatory::degrees(asinf(a.sun.y)),
                        observatory::degrees(asinf(a.moon.y)),a.age,100*a.lit,
                        t.guide?L"星見":L"肉眼",t.era==1?L"現在":L"旧星図",speeds[daySpeed],
                        breeze?L"再生":L"停止",int(preview.fps+.5f));
                }
                return line;
            }
            swprintf_s(line,L"  %s   %02d:%02d   %s   %s   %s   %s   気象 %.2f分   水蒸気 %d%%   %s%s   %d fps    %s",
                observatory::signs[t.season()],m/60,m%60,t.era==1?L"現在":L"旧星図の復元",
                t.guide?L"星見":L"肉眼",fastSky?L"星 5分/秒":L"星 実時間",breeze?L"再生":L"停止",
                minute,rain::model.vapour,vigil::modes[rain::night],vigil::cloudNames[rain::cloudLight],int(preview.fps+.5f),status.c_str());
            return line;
        }
        const wchar_t* speeds[]={L"実時間",L"1分/秒",L"4分/秒",L"空固定"};
        wchar_t label[192];auto local=rain::skyCell(rain::model.view.air.data(),cam.eye);
        swprintf_s(label,L"  空 %06u   水蒸気 %d%%    %.2f 分    %.1f mm/h    %s    %s   %d fps   %s  ",
             rain::model.seed,rain::model.vapour,minute,local.b,slow?L"気象固定・1/5倍":speeds[tempo],breeze?L"再生":L"停止",int(preview.fps+.5f),status.c_str());
        if(dusk>.84f&&(nightView>=0||rain::night)){
            std::wstring title=vigil::modes[rain::night];
            if(rain::night)title+=vigil::cloudNames[rain::cloudLight];
            return title+label;
        }
        return std::wstring(rain::painted?L"  積雲の空":rain::clearing?L"  雲と陽射し":L"  従来の空")+std::wstring(rain::model.solar?L"  日照乾燥":L"  雲量乾燥")+std::wstring(rain::detailed?L"  雫あり":L"  雫なし")+(rain::model.leaves?std::wstring(L"  落ち葉あり"):std::wstring(L"  落ち葉なし"))+label;
    }
    void leaveRoom(){
        if(dorm){
            for(int j=0;j<city::ignis::doorCount;j++){requested[j]=false;city::ignis::open[j]=0;}
            city::ignis::encounter=city::ignis::borrowed=false;goingOut=practising=lounging=onDuty=inKitchen=false;
            setPortal(0);dorm=false;stroll=-1;
        }
        if(listeningPost==rooms::visitID){stroll=-1;listeningPost=-1;}
        roomWalk=wantsDoor=false;leafPhase=0;
    }
    void preset(int id){
        leaveRoom();
        dayView=observationView=nightView=sunView=skyView=dripView=fallenView=rainView=windowView=windView=treeView=-1;nextTree=0;locked=false;following=false;index=id;cam=city::shots[id].camera;V f=unit(cam.look-cam.eye);
        yaw=atan2f(f.x,f.z);pitch=asinf(f.y);dirty=true;status.clear();
    }
    void travel(float t,bool moving){
        leaveRoom();
        dayView=observationView=nightView=sunView=skyView=dripView=fallenView=rainView=windowView=windView=treeView=-1;nextTree=0;
        locked=true;following=moving;
        const auto &path=city::routes[route];
        walk=std::clamp(t,0.f,path.length);
        cam=city::track(route,walk,dir);
        V f=unit(cam.look-cam.eye);pitch=asinf(f.y);yaw=atan2f(f.x,f.z);
        status=std::to_wstring(int(walk))+L" / "+std::to_wstring(int(path.length))+L" m";
        dirty=true;
    }
    void chart(HDC dc,int x,int y,int size){
        using namespace city;
        RECT r{x,y,x+size,y+size};
        auto brush=CreateSolidBrush(RGB(24,38,48));FillRect(dc,&r,brush);DeleteObject(brush);
        float s=size/4650.f;
        int mx=x+size/2,my=y+size/2;
        auto pos=[&](V p){V v=p-S::clock;
            return POINT{mx+LONG(roundf(dot(v,E)*s)),my-LONG(roundf(dot(v,N)*s))};};
        auto circle=[&](int radius,COLORREF color,int width){
            auto pen=CreatePen(PS_SOLID,width,color);auto old=SelectObject(dc,pen);
            auto fill=SelectObject(dc,GetStockObject(HOLLOW_BRUSH));
            int d=int(radius*s);Ellipse(dc,mx-d,my-d,mx+d,my+d);
            SelectObject(dc,fill);SelectObject(dc,old);DeleteObject(pen);
        };
        circle(1780,RGB(42,107,139),6);circle(1680,RGB(171,157,124),1);
        circle(945,RGB(55,128,157),3);circle(400,RGB(96,109,115),1);
        for(int k=-1;k<routeCount;k++){
            auto pen=CreatePen(PS_SOLID,k<0?1:2,k<0?RGB(95,126,140):k==route?RGB(255,203,88):RGB(151,161,158));
            auto old=SelectObject(dc,pen);
            if(k<0){
                for(int i=0;i<16;i++){auto a=pos(flat(S::clock)+radial(tau*i/16)*1680);MoveToEx(dc,mx,my,nullptr);LineTo(dc,a.x,a.y);}
            }else{
                int which=(route+1+k)%routeCount;
                if(which==route||k==route){SelectObject(dc,old);DeleteObject(pen);pen=CreatePen(PS_SOLID,2,which==route?RGB(255,203,88):RGB(151,161,158));SelectObject(dc,pen);}
                bool first=true;
                for(V p:routes[which].path){auto a=pos(p);if(first)MoveToEx(dc,a.x,a.y,nullptr);else LineTo(dc,a.x,a.y);first=false;}
            }
            SelectObject(dc,old);DeleteObject(pen);
        }
        auto p=pos(cam.eye);p.x=std::clamp(p.x,LONG(x+6),LONG(x+size-6));p.y=std::clamp(p.y,LONG(y+6),LONG(y+size-6));
        V v=unit(flat(cam.look-cam.eye));auto pen=CreatePen(PS_SOLID,3,RGB(255,119,80));auto old=SelectObject(dc,pen);
        MoveToEx(dc,p.x,p.y,nullptr);LineTo(dc,p.x+int(13*dot(v,E)),p.y-int(13*dot(v,N)));
        Ellipse(dc,p.x-4,p.y-4,p.x+5,p.y+5);SelectObject(dc,old);DeleteObject(pen);
        TextOutW(dc,x+6,y+3,L"N ↑",3);
    }
    void paint(){
        if(bitmap.empty()||!window||IsIconic(window))return;
        RECT r{};GetClientRect(window,&r);HDC dc=GetDC(window);
        BITMAPINFO info{};auto& bi=info.bmiHeader;bi.biSize=sizeof(bi);
        bi.biWidth=w;bi.biHeight=-h;bi.biPlanes=1;bi.biBitCount=32;bi.biCompression=BI_RGB;
        int width=std::min(int(r.right),int(r.bottom)*w/h),height=width*h/w,left=(r.right-width)/2,top=(r.bottom-height)/2;
        SetStretchBltMode(dc,COLORONCOLOR);
        StretchDIBits(dc,left,top,width,height,0,0,w,h,bitmap.data(),&info,DIB_RGB_COLORS,SRCCOPY);
        if(hud){
            SetBkColor(dc,RGB(28,31,39));SetTextColor(dc,RGB(255,237,190));
            HFONT font=CreateFontW(-17,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Yu Gothic UI");
            auto old=SelectObject(dc,font);
            std::wstring title=L"  ASTRAFORA    /    "+(dayView>=0?std::wstring(dayView==watch::infirmary?L"医務室の夜番":daybook::names[dayView]):observationView>=0?std::wstring(observatory::names[observationView]):nightView>=0?std::wstring(vigil::names[nightView]):sunView>=0?std::wstring(sunbreak::names[sunView]):skyView>=0?std::wstring(clearing::names[skyView]):dripView>=0?std::wstring(eaves::names[dripView]):fallenView>=0?std::wstring(autumn::names[fallenView]):rainView>=0?std::wstring(rain::names[rainView]):windowView>=0?std::wstring(windows::names[windowView]):windView>=0?std::wstring(avenue::windNames[windView]):treeView>=0?std::wstring(avenue::names[treeView]):locked?std::wstring(L"ROUTE"):std::wstring(1,wchar_t('A'+index/9))+std::to_wstring(index%9+1)+L"   "+city::shots[index].name)+
                std::wstring(cycling()?L"    太陽と月":lightingName(dusk))+(detailMode==Adaptive?L"   距離連動":detailMode==Solid?L"   全立体":L"   薄型")+L"    FOV "+std::to_wstring(int(cam.fov))+L"°    "+status+L"  ";
            if(!previousTown){
                wchar_t wind[96];
                swprintf_s(wind,L"  Ctrl+G %s %d   Ctrl+R 雨の街   ",gust::names[rain::windMode],
                    int(100*rain::windField().power(cam.eye,clock)+.5f));
                title=std::wstring(headphones?L"  Ctrl+H 立体音響   ":L"  Ctrl+H ステレオ   ")+wind+(listen?L"Ctrl+M 音あり":L"Ctrl+M 消音")+(shopAudition?L"   Ctrl+B 店先試聴中":L"   Ctrl+B 店先試聴")+L"   Ctrl+T 音の散歩   "+title;
                title=std::wstring(directOnly?L"Ctrl+O 遮蔽なし   ":L"Ctrl+O 街の響き   ")+L"Ctrl+J 試聴   "+title;
                if(dorm)title=std::wstring(stroll>=0?(inKitchen?L"朝食の仕込み　WASD 自由移動　":onDuty?L"寮母室から住棟へ　WASD 自由移動　":lounging?L"談話室へ　WASD で自由移動　":practising?L"夕方の稽古へ　WASD で自由移動　":goingOut?L"通学の朝　WASD で自由移動　":L"イグニス寮　歓迎会へ　WASD で自由移動　"):L"イグニス寮　Space 扉　Ctrl+Y 寮母室　Ctrl+6 談話室　Ctrl+1 稽古　Ctrl+E 朝　Ctrl+P 玄関　Ctrl+Q 黒猫　Ctrl+F 夕　")+title;
                else if(roomWalk)title=std::wstring(L"白猫喫茶   WASD 移動   左ドラッグ 視線   Space 扉   Home 屋外   ")+title;
                else if(listeningPost>=0&&stroll>=0)title=std::wstring(lane::echo::names[listeningPost])+L"   Ctrl+L 再試聴   "+title;
            }
            if(!previousTown)title+=windowLife?L"  窓辺・室内":L"  窓辺・従来";
            if(!previousTown)title+=flexibleWind?L"  風・しなり":L"  風・一体";
            title+=profileNames[preview.profile];
            title+=preview.classic?L"  旧水面":L"  運河";
            title+=detailedMaterials?(materialLight?L"  材質光 v014":L"  材質光 v013"):L"  質感なし";
            title+=treeDetail?L"  街路樹・自動":L"  街路樹・平面";
            title+=gardenDetail?L"  花壇・自動":L"  花壇・平面";
            title+=lampShadows?L"  灯影あり":L"  灯影なし";
            title+=livedIn?L"  年月":L"  年月なし";
            title+=showUpkeep?L"  手入れ":L"  手入れなし";
            title+=L"  "+std::to_wstring(w)+L" px";
            title+=breeze||following?L"  "+std::to_wstring(int(preview.fps+.5f))+L" fps":L"  停止中";
            TextOutW(dc,left+12,top+12,title.c_str(),int(title.size()));
            std::wstring chosen=rain::active?skyText():(route==12?std::wstring(L"  B"):std::wstring(L"  F")+std::to_wstring(route+1))+L"   "+city::routes[route].title+(dir<0?L"   逆方向  ":L"  ");
            TextOutW(dc,left+12,top+39,chosen.c_str(),int(chosen.size()));
            if(map&&width>=620&&height>=360)chart(dc,left+width-216,top+12,204);
            const bool stargazing=rain::active&&dusk>.84f&&(nightView>=0||rain::night);
            const std::wstring keys=cycling()?
                L"  Y 再生/停止    Shift ＋ F1〜6 視点   T パン屋   F10 時計   F11 医務室   F12 気象   Space 速度   , . 時刻   ← → 日付   C 石畳   P 記録    H 表示  ":observing()?
                L"  Y 再生/停止   Shift ＋  Home 視点   PgUp/Dn 四季   , . 時刻   End 22時   Ins 星見   Backspace 古今   Space 速度   P 記録   M 呼出    H 表示  ":stargazing?
                L"  Y 再生/停止    Shift+Enter 視点    Shift+Y 星空    Shift+Tab 雲の光    Shift+0 見どころ    Shift+P 記録    Shift+M 呼出    P 撮影    H 表示  ":
                rain::active?L"  Y 停止/再生   Shift+Enter 星空   0 先頭   Shift＋  1 軒先   2 雫   3 スロー   Z 落ち葉   H 切替   ← → 5分   ↑ ↓ 速度   C 視点   X 別の空   U 水蒸気   P 記録   M 呼出   R 雨切替     P 撮影   T 光   H 表示  ":std::wstring(breeze?L"  Y 停止  ":L"  Y 再生  , . コマ  ")+L"Shift+1 軒先   Shift+Z 落ち葉   Shift+R 雨   Shift+J 窓辺   Shift+I 室内   Shift+F しなり   Shift+N 風景   Shift+V 梢   Shift+B 街路樹   Shift+G 花   Shift+K 軒灯   Shift+O 花壇   Shift+L 灯影   PgUp 店先   PgDn 建物   / 材質光   Tab 視点   Enter 水辺   Z 画質   F11 水路   Space 進行   WASD・QE 飛行   T 時間帯   M 地図   P 撮影   H 表示   Esc 終了  ";
            TextOutW(dc,left+12,top+height-34,keys.c_str(),int(keys.size()));
            SelectObject(dc,old);DeleteObject(font);
        }
        ReleaseDC(window,dc);
    }
    void save(){
        wchar_t exe[4096];GetModuleFileNameW(nullptr,exe,4096);
        auto folder=std::filesystem::path(exe).parent_path()/L"Pictures";
        std::filesystem::create_directories(folder);
        SYSTEMTIME now{};GetLocalTime(&now);wchar_t name[80];
        swprintf_s(name,L"Astrafora_%04d%02d%02d_%02d%02d%02d_%03d.png",now.wYear,now.wMonth,now.wDay,now.wHour,now.wMinute,now.wSecond,now.wMilliseconds);
        status=L"撮影中";paint();
        waterSettings(preview.classic?0:2,-1);
        preview.phase=0;
        shoot(cam,1920,1080,12,dusk,clock,(folder/name).wstring());
        if(rain::active){
            auto path=folder/name;path.replace_extension(L".rain");
            try{take().write(path);}catch(const std::exception&){status=L"画像のみ保存";dirty=true;return;}
        }
        status=L"Pictures に保存";dirty=true;
    }
    void leafStudy(int which,int variant=0){
        auto f=avenue::portrait(which,variant);
        preset(45);treeView=which;cam=f.camera;dusk=f.light;
        nextTree=variant?0:(which+1)%avenue::views;
        V d=unit(cam.look-cam.eye);yaw=atan2f(d.x,d.z);pitch=asinf(d.y);
    }
    void windStudy(int i){
        auto f=avenue::inWind(i);
        preset(i==3||i==4?126:45);windView=i;cam=f.camera;dusk=f.light;
        V d=unit(cam.look-cam.eye);yaw=atan2f(d.x,d.z);pitch=asinf(d.y);
    }
    void windowStudy(int i){
        auto f=windows::look(i);
        preset(143);windowView=i;cam=f.camera;dusk=f.light;
        V d=unit(cam.look-cam.eye);yaw=atan2f(d.x,d.z);pitch=asinf(d.y);
    }
    bool plantKey(WPARAM key){
        if(key=='I'&&!previousTown)windowLife=!windowLife;
        else if(key=='J'&&!previousTown)windowStudy((windowView+1)%windows::count);
        else if(key=='F'&&!previousTown)flexibleWind=!flexibleWind;
        else if(key=='N'&&!previousTown)windStudy((windView+1)%avenue::windViews);
        else if(key=='B')treeDetail=!treeDetail;
        else if(key=='V'&&!previousTown)leafStudy(nextTree);
        else if(key=='O')gardenDetail=!gardenDetail;
        else if(key=='L')lampShadows=!lampShadows;
        else if((key=='G'||key=='K')&&!previousTown){
            bool lamp=key=='K';preset(lamp?63:126);
            cam=flowerStudy(lamp);
            V f=unit(cam.look-cam.eye);yaw=atan2f(f.x,f.z);pitch=asinf(f.y);
            dusk=lightingKeys[lamp?3:1];
        }else return false;
        dirty=true;samples=0;preview.phase=0;status.clear();return true;
    }
    LRESULT event(HWND win,UINT msg,WPARAM wp,LPARAM lp){
        if(msg==WM_CLOSE){quit=true;return 0;}
        if(msg==WM_PAINT){PAINTSTRUCT a{};BeginPaint(win,&a);EndPaint(win,&a);refresh=true;return 0;}
        if(msg==WM_LBUTTONDOWN){stroll=-1;dragging=true;SetCapture(win);GetCursorPos(&mouse);}
        if(msg==WM_LBUTTONUP||msg==WM_CAPTURECHANGED){dragging=false;if(msg==WM_LBUTTONUP)ReleaseCapture();}
        if(msg==WM_MOUSEMOVE&&dragging){
            POINT p;GetCursorPos(&p);yaw+=(p.x-mouse.x)*.0027f;pitch-=(p.y-mouse.y)*.0027f;
            pitch=std::clamp(pitch,-1.52f,1.52f);mouse=p;dirty=true;
            if(rain::active)cam.look=cam.eye+V(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch));
        }
        if(msg==WM_MOUSEWHEEL){stroll=-1;cam.fov=std::clamp(cam.fov-GET_WHEEL_DELTA_WPARAM(wp)*.025f,16.f,95.f);dirty=true;}
        if(msg==WM_KEYDOWN&&!(lp&0x40000000)){
            if(wp==VK_ESCAPE)quit=true;
            if(!previousTown&&(GetKeyState(VK_CONTROL)&0x8000)){
                if(wp=='M'){
                    extraPaint=!extraPaint;swatchMode(extraPaint);
                    status=extraPaint?L"近景の素材あり":L"近景の素材なし";
                    dirty=refresh=true;samples=0;return 0;
                }
                if(wp=='D'||(!(GetKeyState(VK_SHIFT)&0x8000)&&wp>=VK_F5&&wp<=VK_F12)){
                    int view=wp=='D'?0:1+int(wp-VK_F5);
                    if(inKitchen&&view==8&&kitchenStop>=8&&kitchenStop<11)view=kitchenStop+1;
                    if(inKitchen&&view==2&&kitchenStop==2)view=12;
                    enterKitchen(view);return 0;
                }
                if(wp=='Y'||(!(GetKeyState(VK_SHIFT)&0x8000)&&wp>=VK_F1&&wp<=VK_F4)){
                    enterDuty(wp=='Y'?0:1+int(wp-VK_F1));return 0;
                }
                if((GetKeyState(VK_SHIFT)&0x8000)&&wp=='V'){enterCraft();return 0;}
                if((GetKeyState(VK_SHIFT)&0x8000)&&wp=='C'){switchCraft();return 0;}
                if((GetKeyState(VK_SHIFT)&0x8000)&&wp==VK_F11){enterMarket(1);return 0;}
                if((GetKeyState(VK_SHIFT)&0x8000)&&wp==VK_F12){switchPigment();return 0;}
                if((GetKeyState(VK_SHIFT)&0x8000)&&wp>=VK_F1&&wp<=VK_F10){
                    enterPlate(int(wp-VK_F1));return 0;
                }
                if((GetKeyState(VK_SHIFT)&0x8000)&&wp=='0'){
                    paintedAir=!paintedAir;loom::clothBudget(false,paintedAir);
                    status=paintedAir?L"空と水の筆致あり":L"空と水の筆致なし";dirty=refresh=true;return 0;
                }
                if((GetKeyState(VK_SHIFT)&0x8000)&&wp>='1'&&wp<='8'){enterInsert(int(wp-'1'));return 0;}
                if((wp>='6'&&wp<='9')||wp=='0'){enterLounge(wp=='0'?4:int(wp-'6'));return 0;}
                if(wp>='1'&&wp<='5'){enterPractice(int(wp-'1'));return 0;}
                if(wp=='E'||wp=='P'||wp=='Q'){depart(wp=='E'?1:wp=='P'?2:3);return 0;}
                if(wp=='F'||wp=='U'||wp=='N'){enterDorm(wp!='F',wp=='N');return 0;}
                if(wp=='I'||wp=='K'){beginParlour(wp=='K');return 0;}
                if(wp=='H'){toggleHeadphones();return 0;}
                if(wp=='O'){switchAcoustics();return 0;}
                if(wp=='J'||wp=='L'){startEcho(wp=='L');return 0;}
                if(wp=='B'){toggleShopSounds();return 0;}
                if(wp=='M'){listen=!listen;if(!listen){shopAudition=false;if(listeningPost>=0)stroll=-1;}refresh=true;return 0;}
                if(wp=='T'){startWalk();return 0;}
                if(wp=='G'){cycleWind();return 0;}
                if(wp=='R'){windLens();return 0;}
            }
            if(dorm&&wp==VK_SPACE){if(!(lp&(1L<<30))){stroll=-1;dormDoor();}return 0;}
            if(roomWalk&&wp==VK_SPACE){useDoor();return 0;}
            if(wp!='H'&&wp!='Y'&&wp!='P'&&wp!='Z'&&wp!=VK_CONTROL&&wp!=VK_SHIFT)stroll=-1;
            if((GetKeyState(VK_SHIFT)&0x8000)&&(rainKey(wp)||plantKey(wp)))return 0;
            if(wp>='1'&&wp<='9'){
                preset((index/9)*9+int(wp-'1'));
                if(index>=63)dusk=city::sceneDusk(index);
                else if(index>=54)dusk=index==62?1.f:0.f;
            }
            if(wp==VK_TAB){preset((index+9)%city::shotCount);if(index>=108)dusk=city::sceneDusk(index);}
            if(wp==VK_HOME)preset(0);
            if(wp=='V')preset(45);
            if(wp=='J'){preset(54);dusk=0;}
            if(wp=='C'){preset(99);dusk=city::sceneDusk(index);}
            if(wp==VK_RETURN){preset(116);dusk=city::sceneDusk(index);}
            if(wp==VK_INSERT){preset(117);dusk=city::sceneDusk(index);}
            if(wp==VK_PRIOR){preset(126);dusk=city::sceneDusk(index);}
            if(wp==VK_NEXT){preset(135);dusk=city::sceneDusk(index);}
            if(wp==VK_OEM_2||wp==VK_DIVIDE){materialLight=!materialLight;dirty=true;samples=0;preview.phase=0;status.clear();}
            if(wp==VK_OEM_MINUS||wp==VK_SUBTRACT){showUpkeep=!showUpkeep;dirty=true;samples=0;status.clear();}
            if(wp==VK_DELETE){livedIn=!livedIn;dirty=true;samples=0;status.clear();}
            if(wp==VK_BACK){detailedMaterials=!detailedMaterials;dirty=true;samples=0;status.clear();}
            if(wp=='I'){
                preset(99);cam=city::riverClip(1,.5f,dusk);V f=unit(cam.look-cam.eye);
                yaw=atan2f(f.x,f.z);pitch=asinf(f.y);status=L"  船べり";
            }
            if(wp=='Z'){
                preview.choose(preview.profile==Balanced?Economical:preview.profile==Economical?Fidelity:Balanced);
                dirty=true;samples=0;
            }
            if(wp=='X'){preview.classic=!preview.classic;preview.phase=0;dirty=true;samples=0;}
            if(wp=='Y'){breeze=!breeze;dirty=true;samples=0;status.clear();}
            if(wp==VK_OEM_COMMA||wp==VK_OEM_PERIOD||wp=='0'){
                breeze=false;following=false;dirty=true;samples=0;
                if(wp=='0')slow=false;
                const int hz=WindHz*(slow?5:1);
                int frame=wp=='0'?0:std::max(0,int(std::lround(clock*hz))+(wp==VK_OEM_PERIOD?1:-1));
                if(rain::active){
                    minute=wp=='0'?0.f:std::clamp(minute+(frame/float(hz)-clock)*(slow?0:rates[tempo]),0.f,rain::duration);
                    if(observing()){
                        if(wp=='0')rain::skyClock.hour=22;
                        else rain::skyClock.advance((frame/float(hz)-clock)*skyRate());
                    }
                    rain::fixedMinute=minute;
                }
                clock=frame/float(hz);
                status=L"  "+std::to_wstring(frame)+L" f    , .  コマ送り    0  先頭";
            }
            if(wp=='N'){preset(90);dusk=0;}
            if(wp=='U'){preset(81);dusk=0;}
            if(wp=='K'||wp=='L'){preset(wp=='K'?63:72);dusk=0;}
            if(wp=='O'){detailMode=detailMode==Adaptive?Solid:Adaptive;dirty=true;}
            if(wp=='M'){map=!map;refresh=true;}
            if(wp=='R'||wp=='G'){
                route=(route+(wp=='R'?1:city::routeCount-1))%city::routeCount;dir=1;travel(0,false);
            }
            if(wp=='B'){route=12;dir=1;travel(0,false);}
            if(wp==VK_END){dir=-1;travel(city::routes[route].length,false);}
            if(wp>=VK_F1&&wp<=VK_F12){route=int(wp-VK_F1);dir=1;travel(0,false);}
            if(wp=='F'){dir=-dir;travel(locked?walk:(dir<0?city::routes[route].length:0),following);}
            if(wp==VK_RIGHT||wp==VK_LEFT)travel((locked?walk:0)+(wp==VK_RIGHT?50:-50),false);
            if(wp==VK_SPACE){
                bool restart=!locked||(dir>0?walk>=city::routes[route].length:walk<=0);
                travel(restart?(dir<0?city::routes[route].length:0):walk,!following);
            }
            if(wp=='H'){hud=!hud;refresh=true;}
            if(wp=='T'){endDay();dusk=nextLight(dusk,(GetKeyState(VK_SHIFT)&0x8000)!=0);dirty=true;}
            if(wp=='P')photo=true;
        }
        return DefWindowProcW(win,msg,wp,lp);
    }
    static LRESULT CALLBACK proc(HWND win,UINT msg,WPARAM wp,LPARAM lp){
        if(msg==WM_NCCREATE)SetWindowLongPtrW(win,GWLP_USERDATA,(LONG_PTR)((CREATESTRUCT*)lp)->lpCreateParams);
        auto app=(Editor*)GetWindowLongPtrW(win,GWLP_USERDATA);
        return app?app->event(win,msg,wp,lp):DefWindowProcW(win,msg,wp,lp);
    }
    void run(bool test){
        const bool measuring=replay.count>0;
        breeze=!test||measuring;
        preset(test?0:45);
        if(!test){
            if(onLaunch>=23)enterKitchen(onLaunch-23);else if(onLaunch>=18)enterDuty(onLaunch-18);else if(onLaunch==17)enterCraft();else if(onLaunch==16)enterMarket(1);else if(onLaunch==15)enterPlate(1);else if(onLaunch==14)enterInsert(0);else if(onLaunch>=9)enterLounge(onLaunch-9);else if(onLaunch>=4)enterPractice(onLaunch-4);else if(onLaunch)depart(onLaunch);else if(startDorm)enterDorm(false);
            else if(recalled)restore(initial);
            else if(!previousTown){
                restore(bakery::town(0,astro::autumn,17.5));pointDay(0);breeze=true;
            }
            else dusk=city::sceneDusk(index);
        }
        SetProcessDPIAware();
        WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
        wc.lpszClassName=L"ScarletFilmViewer";wc.lpfnWndProc=proc;wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);
        if(!RegisterClassW(&wc))throw std::runtime_error("Window class failed");
        window=CreateWindowW(wc.lpszClassName,L"学園都市アストラフォラ    |    Scarlet Renderer",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1296,762,nullptr,nullptr,wc.hInstance,this);
        if(!window)throw std::runtime_error("Window failed");
        if(!test)ShowWindow(window,SW_SHOW);
        auto prev=steady_clock::now();auto last=prev;
        MSG msg{};int step=0;
        while(!quit){
            while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
            if(quit)break;
            auto now=steady_clock::now();float dt=std::min(.14f,duration<float>(now-prev).count());prev=now;
            auto key=[&](int code){return GetForegroundWindow()==window&&(GetAsyncKeyState(code)&0x8000)?1.f:0.f;};
            V f(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch));
            V v=f*(key('W')-key('S'))+unit(cross(up(),f))*(key('D')-key('A'))+up(key('E')-key('Q'));
            if(dorm)v.y=0;
            if(dorm&&stroll>=0&&len(v)>.01f)requested[0]=city::ignis::open[0]>.2f;
            if(len(v)>.01f||dragging){stroll=-1;following=false;locked=false;status.clear();}
            if(listeningPost==rooms::visitID&&stroll<0&&!roomWalk)handOver();
            if(roomWalk){
                v.y=0;
                float next=std::clamp(leafPhase+(wantsDoor?1.44f:-1.1f)*dt,0.f,1.f);
                auto here=rooms::cafe().local(cam.eye);
                if(rooms::navigable(here,smooth(0,1,next)))leafPhase=next;
            }
            if(following){
                if(!IsIconic(window)){
                    float limit=city::routes[route].length;
                    walk+=dir*dt*(city::routes[route].boatRadius>0?(key(VK_SHIFT)?130.f:15.f):(key(VK_SHIFT)?49.f:4.8f));
                    travel(walk,dir>0?walk<limit:walk>0);
                    f=unit(cam.look-cam.eye);
                }
            }
            if(len(v)>.01f){
                float speed=(key(VK_SHIFT)?58.f:5.f)*(1+sat((cam.eye.y-80.f)/800.f)*14);
                if(dorm)cam.eye=city::ignis::glide(cam.eye,unit(v)*dt*(key(VK_SHIFT)?3.5f:1.57f));
                else if(roomWalk){
                    float rate=key(VK_SHIFT)?.57f:1.408f;
                    cam.eye=rooms::glide(cam.eye,unit(v)*(dt*rate),smooth(0,1,leafPhase));
                }else cam.eye+=unit(v)*(dt*speed);
                dirty=true;
            }
            if(!rain::active||len(v)>.01f||dragging||following)cam.look=cam.eye+f;
            if(photo){photo=false;save();}
            bool animate=breeze&&!IsIconic(window)&&(measuring||(cycling()&&stroll<0)||GetForegroundWindow()==window);
            if(dirty){last=now;preview.phase=0;}
            if(!measuring&&!IsIconic(window))tickSight(dt);
            if(animate)clock+=slow?.2f*dt:dt;
            if(rain::active&&!measuring){
                if(animate&&observing())rain::skyClock.advance(dt*skyRate()*(slow?.2:1));
                if(animate&&!slow)minute=std::min(rain::duration,minute+dt*rates[tempo]);
                rain::fixedMinute=minute;
            }
            if(stroll>=0&&animate&&!measuring){
                if(dorm){
                    stroll+=dt;setLens(inKitchen?city::ignis::breakfastCamera(stroll):onDuty?city::ignis::dutyCamera(stroll):lounging?city::ignis::commonCamera(stroll):practising?city::ignis::practiceCamera(stroll):goingOut?city::ignis::morning(stroll):city::ignis::tour(stroll));dirty=true;last=now;
                    requested[0]=city::ignis::open[0]>.2f;
                    if(stroll>=(inKitchen?city::ignis::breakfastTime:onDuty?city::ignis::dutyTime:lounging?city::ignis::commonTime:practising?city::ignis::practiceTime():goingOut?city::ignis::morningTime():city::ignis::duration())){
                        stroll=-1;status=inKitchen?L"焼きたてのパン　Ctrl+D もう一度":onDuty?L"住棟へ　Ctrl+Y もう一度":lounging?L"四人の卓　Space で扉を操作":practising?L"更衣室　Ctrl+3 で鏡前へ":goingOut?L"石段下　道なりに蜂蜜パンの店へ":L"バルコニー　自由に移動できます";refresh=true;
                    }
                }else if(listeningPost<0)walkTo(stroll+dt);
                else if(sound)walkTo(sound->seconds());
            }
            if(dorm)advanceDorm(dt);
            bool moving=duration<float>(now-last).count()<.14f;
            if(measuring){
                if(!replay.frame){
                    preview.choose(preview.profile);
                    if(replay.treeViews){
                        if(replay.diurnal){
                            auto t=daybook::shot(0,astro::autumn,replay.watching?2.65:22);
                            t.observation.cycle=replay.watching||replay.fine();
                            t.observation.living=replay.watching&&replay.fine();
                            if(replay.baking){
                                int id=replay.moving()?4:replay.id();
                                t=bakery::shot(id,bakery::cues[id]);
                                t.observation.bakery=replay.fine();
                            }
                            daybook::prepare(t);
                        }else if(replay.astronomy)observatory::beginBench(replay.fine());
                        else if(replay.clouds)vigil::start(3,replay.fine()?2:0);
                        else if(replay.stars)vigil::start(replay.fine()?3:0,0);
                        else if(replay.sunbreaks)sunbreak::start(replay.moving()?0:replay.id(),replay.fine()?2:0);
                        else if(replay.clearingSky)clearing::start(replay.fine());
                        else if(replay.dripping)eaves::start(replay.fine());
                        else if(replay.autumn)autumn::start(replay.fine());
                        else if(replay.rainy){rain::enable();rain::active=replay.fine();}
                        else if(replay.windows)windowLife=replay.fine();
                        else if(replay.sway)flexibleWind=replay.fine();
                        else treeDetail=replay.fine();
                        if(replay.moving()){preset(45);dusk=replay.stars?1.f:replay.sunbreaks?sunbreak::light(0):replay.clearingSky?clearing::light(0):replay.dripping||replay.autumn||replay.windows||replay.rainy?.84f:.31f;}
                        else if(replay.baking){preset(45);setLens(bakery::lens(replay.id()));dusk=1;}
                        else if(replay.diurnal)pointDay(replay.id());
                        else if(replay.astronomy)pointSky(replay.id());
                        else if(replay.stars)nightStudy(replay.id());
                        else if(replay.sunbreaks)sunStudy(replay.id());
                        else if(replay.clearingSky)skyStudy(replay.id());
                        else if(replay.dripping){dripStudy(replay.id());dusk=eaves::light(dripView);}
                        else if(replay.autumn){windfallStudy(replay.id());dusk=autumn::light(fallenView);}
                        else if(replay.rainy){rainStudy(replay.id());dusk=rain::light(rainView);}
                        else if(replay.windows)windowStudy(replay.id());
                        else if(replay.sway)windStudy(replay.id());
                        else leafStudy(replay.id());
                    }else{preset(replay.id()-1);dusk=city::sceneDusk(index);}
                }
                clock=replay.frame/float(WindHz);
                if(replay.baking)rain::skyClock.hour=bakery::cues[replay.moving()?4:replay.id()]+clock*.015;
                else if(replay.diurnal)rain::skyClock.hour=(replay.watching?2.65:22)+clock*.2;
                if(replay.astronomy)rain::skyClock.hour=22+clock/12.;
                if(replay.watching){minute=rain::fixedMinute=84;clock+=84;}
                else if(replay.stars){minute=rain::fixedMinute=clock=vigil::first+clock;}
                else if(replay.sunbreaks){minute=rain::fixedMinute=clock=sunbreak::first+clock;}
                else if(replay.clearingSky){minute=rain::fixedMinute=clock=clearing::startMinute+clock;}
                else if(replay.dripping||replay.autumn||replay.rainy){minute=rain::fixedMinute=clock=25+clock;}
                moving=replay.moving();
                if(!replay.treeViews)cam=replay.camera(clock);
                else if(moving){
                    float u=replay.frame/float(Replay::warmup+replay.count-1);
                    cam=replay.baking?rain::glide(u):replay.stars?vigil::glide(u):(replay.clearingSky||replay.sunbreaks)?clearing::glide(u):replay.dripping||replay.autumn||replay.rainy?rain::glide(u):replay.windows?windows::pass(u):avenue::trail(u);
                }
            }
            if(!previousTown&&!measuring){
                float door=roomWalk?smooth(0,1,leafPhase):(listen&&sound)?sound->door():0;
                if(door!=lastOpening){
                    setCafeDoor(city::shopLots[city::MilkCafe],door);
                    dirty=true;preview.phase=0;lastOpening=door;
                }
            }
            bool live=moving||animate;
            int width=preview.resolution(moving,animate);
            auto startDraw=steady_clock::now();
            if(dirty||w!=width||animate||(!live&&samples<20)){
                if(live||dirty||w!=width)samples=0;
                w=width;h=w*9/16;bitmap.resize(w*h);
                preview.drawPreview(cam,w,h,dusk,clock,moving,animate,bitmap.data(),samples,cycling());
                dirty=false;refresh=true;
            }
            double rendered=millis(startDraw);
            if(!test&&!measuring&&(sound||listen))hear();
            auto beforePaint=steady_clock::now();
            if(refresh){paint();refresh=false;}
            double painted=millis(beforePaint);
            if(animate||moving){
                preview.regulate(millis(now),moving);
                preview.pace(millis(now),moving);
                double period=millis(now);
                preview.count(period);
                if(measuring){
                    if(replay.record(preview,w,rendered,painted,period))quit=true;
                    continue;
                }
            }
            if(test){
                if(++step==1){SendMessageW(window,WM_KEYDOWN,'T',0);SendMessageW(window,WM_KEYDOWN,'4',0);}
                if(step==2)last=now-seconds(1);
                if(step==4){
                    if(!dusk||index!=3||w!=1344||samples<2)throw std::runtime_error("Window test failed");
                    SendMessageW(window,WM_KEYDOWN,'X',0);
                    SendMessageW(window,WM_KEYDOWN,'I',0);
                    if(index!=99||cam.fov!=49)throw std::runtime_error("Gunwale camera");
                    preset(3); // Return to A4 before checking the next page.
                    if(!preview.classic)throw std::runtime_error("Water switch");
                    SendMessageW(window,WM_KEYDOWN,'X',0);
                    for(int i=0;i<3;i++){
                        SendMessageW(window,WM_KEYDOWN,'Z',0);
                        if(preview.profile!=Profile(i==0?Economical:i==1?Fidelity:Balanced))throw std::runtime_error("Quality switch");
                    }
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);if(index!=12)throw std::runtime_error("Tab");
                    SendMessageW(window,WM_KEYDOWN,'V',0);
                    if(index!=45)throw std::runtime_error("Grove page");
                    SendMessageW(window,WM_KEYDOWN,'9',0);
                    if(index!=53)throw std::runtime_error("Canal view");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=62)throw std::runtime_error("Bridge view");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=71)throw std::runtime_error("Shops");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=80)throw std::runtime_error("Signs");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=89)throw std::runtime_error("Details");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=98)throw std::runtime_error("Wind page");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=107)throw std::runtime_error("Canal page");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=116)throw std::runtime_error("Twilight page");
                    SendMessageW(window,WM_KEYDOWN,'1',0);
                    if(index!=108||dusk!=0)throw std::runtime_error("Morning mist");
                    SendMessageW(window,WM_KEYDOWN,VK_RETURN,0);
                    if(index!=116||lightingKey(dusk)!=3)throw std::runtime_error("Canal twilight");
                    for(int i=0;i<4;i++){
                        SendMessageW(window,WM_KEYDOWN,'T',0);
                        if(lightingKey(dusk)!=i)throw std::runtime_error("Lighting cycle");
                    }
                    SendMessageW(window,WM_KEYDOWN,'C',0);
                    if(index!=99)throw std::runtime_error("Canal shortcut");
                    SendMessageW(window,WM_KEYDOWN,VK_OEM_PERIOD,0);
                    if(breeze||fabsf(clock-1.f/WindHz)>1e-6f)throw std::runtime_error("Frame step");
                    SendMessageW(window,WM_KEYDOWN,VK_OEM_COMMA,0);
                    if(clock!=0)throw std::runtime_error("Frame back");
                    SendMessageW(window,WM_KEYDOWN,VK_OEM_PERIOD,0);SendMessageW(window,WM_KEYDOWN,'0',0);
                    if(clock!=0)throw std::runtime_error("Frame reset");
                    SendMessageW(window,WM_KEYDOWN,'9',0);
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    SendMessageW(window,WM_KEYDOWN,'Y',0);
                    if(!breeze)throw std::runtime_error("Breeze on");
                    SendMessageW(window,WM_KEYDOWN,'Y',0);
                    if(breeze)throw std::runtime_error("Breeze pause");
                    if(index!=125)throw std::runtime_error("Materials page");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=134)throw std::runtime_error("Patina page");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=143)throw std::runtime_error("Home page");
                    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
                    if(index!=8)throw std::runtime_error("Page wrap");
                    SendMessageW(window,WM_KEYDOWN,VK_INSERT,0);
                    if(index!=117)throw std::runtime_error("Materials shortcut");
                    SendMessageW(window,WM_KEYDOWN,VK_NEXT,0);
                    if(index!=135)throw std::runtime_error("Home shortcut");
                    preview.phase=ViewSamples;dirty=false;samples=4;
                    if(!plantKey('I')||windowLife||!dirty||preview.phase||samples)throw std::runtime_error("Window control");
                    plantKey('I');
                    for(int i=0;i<windows::count;i++)if(!plantKey('J')||windowView!=i||!windowLife||!std::isfinite(cam.eye.y))
                        throw std::runtime_error("Window cameras");
                    if(!plantKey('F')||flexibleWind||!dirty||preview.phase||samples)throw std::runtime_error("Wind control");
                    plantKey('F');
                    for(int i=0;i<avenue::windViews;i++)if(!plantKey('N')||windView!=i||!flexibleWind||!std::isfinite(cam.eye.y))
                        throw std::runtime_error("Wind cameras");
                    leafStudy(Willow,1);
                    if(!plantKey('B')||treeDetail||!dirty||preview.phase||samples)throw std::runtime_error("Tree control");
                    plantKey('B');
                    for(int i=0;i<avenue::views;i++){
                        if(!plantKey('V')||treeView!=i||!treeDetail||!std::isfinite(cam.eye.y))
                            throw std::runtime_error("Tree study shortcut");
                    }
                    preview.phase=ViewSamples;dirty=false;samples=4;
                    if(!plantKey('O')||gardenDetail||!dirty||preview.phase||samples)throw std::runtime_error("Plant control");
                    plantKey('O');plantKey('L');
                    if(!gardenDetail||lampShadows)throw std::runtime_error("Shadow control");
                    plantKey('L');plantKey('G');
                    if(!lampShadows||index!=126||dusk!=lightingKeys[1])throw std::runtime_error("Flower study");
                    plantKey('K');
                    if(index!=63||dusk!=lightingKeys[3])throw std::runtime_error("Lamp study");
                    preset(135);
                    preview.phase=ViewSamples;dirty=false;samples=4;
                    SendMessageW(window,WM_KEYDOWN,VK_OEM_2,0);
                    if(materialLight||!dirty||preview.phase||samples)throw std::runtime_error("Material light switch");
                    SendMessageW(window,WM_KEYDOWN,VK_DIVIDE,0);
                    if(!materialLight)throw std::runtime_error("Material light restore");
                    SendMessageW(window,WM_KEYDOWN,VK_OEM_MINUS,0);
                    if(showUpkeep)throw std::runtime_error("Home switch");
                    SendMessageW(window,WM_KEYDOWN,VK_SUBTRACT,0);
                    if(!showUpkeep)throw std::runtime_error("Home restore");
                    SendMessageW(window,WM_KEYDOWN,VK_PRIOR,0);
                    if(index!=126)throw std::runtime_error("Patina shortcut");
                    SendMessageW(window,WM_KEYDOWN,VK_DELETE,0);
                    if(livedIn)throw std::runtime_error("Patina switch");
                    SendMessageW(window,WM_KEYDOWN,VK_DELETE,0);
                    if(!livedIn)throw std::runtime_error("Patina restore");
                    bool state=detailedMaterials;
                    SendMessageW(window,WM_KEYDOWN,VK_BACK,0);
                    if(detailedMaterials==state)throw std::runtime_error("Finish switch");
                    SendMessageW(window,WM_KEYDOWN,VK_BACK,0);
                    SendMessageW(window,WM_KEYDOWN,'K',0);SendMessageW(window,WM_KEYDOWN,'3',0);
                    if(index!=65||dusk==0)throw std::runtime_error("Forge");
                    SendMessageW(window,WM_KEYDOWN,'L',0);SendMessageW(window,WM_KEYDOWN,'2',0);
                    if(index!=73||dusk!=0)throw std::runtime_error("Cafe sign");
                    SendMessageW(window,WM_KEYDOWN,'J',0);
                    SendMessageW(window,WM_KEYDOWN,'O',0);
                    if(index!=54||detailMode!=Solid)throw std::runtime_error("Ornament controls");
                    SendMessageW(window,WM_KEYDOWN,'O',0);
                    for(int i=0;i<city::routeCount;i++){
                        SendMessageW(window,WM_KEYDOWN,'R',0);SendMessageW(window,WM_KEYDOWN,VK_RIGHT,0);
                        if(walk!=50||!locked)throw std::runtime_error("route");
                        SendMessageW(window,WM_KEYDOWN,'F',0);if(dir!=-1)throw std::runtime_error("reverse");
                    }
                    SendMessageW(window,WM_KEYDOWN,VK_SPACE,0);
                }
                if(step==6){
                    if(!following||walk>=50||walk<=0)throw std::runtime_error("autotravel");
                    if(!previousTown){
                        rainKey('R');rainKey(VK_RIGHT);rainKey(VK_UP);
                        if(!rain::active||breeze||minute!=30||tempo!=2)throw std::runtime_error("Weather controls");
                        rainKey(VK_LEFT);rainKey(VK_DOWN);float saved=clock;
                        for(int i=0;i<rain::views;i++)
                            if(!rainKey('C')||rainView!=i||clock!=saved||minute!=25||!std::isfinite(cam.eye.x))
                                throw std::runtime_error("Rain camera changed time");
                        auto t=take();rainKey('X');rainKey('U');
                        if(rain::model.seed==t.seed||rain::model.vapour!=130)throw std::runtime_error("Weather edit");
                        restore(t);
                        if(breeze||minute!=25||rain::model.seed!=t.seed||rain::model.vapour!=100)throw std::runtime_error("Weather restore");
                        rainKey('H');if(!rain::model.leaves)throw std::runtime_error("Windfall on");
                        for(int j=0;j<autumn::count;j++)
                            if(!rainKey('Z')||fallenView!=j||minute!=25||clock!=saved)throw std::runtime_error("Windfall view");
                        auto fall=take();rainKey('H');
                        if(rain::model.leaves)throw std::runtime_error("Windfall off");
                        restore(fall);if(!rain::model.leaves)throw std::runtime_error("Windfall take");
                        printf("Windfall controls PASS\n");
                        rainKey('2');rainKey('3');
                        if(!rain::detailed||!slow)throw std::runtime_error("Slow rain");
                        for(int j=0;j<eaves::count;j++)
                            if(!rainKey('1')||dripView!=j||minute!=25||clock!=saved)throw std::runtime_error("Eaves view");
                        auto drop=take();rainKey('2');
                        if(rain::detailed)throw std::runtime_error("Spray off");
                        restore(drop);
                        if(slow||!rain::detailed||!rain::model.leaves||breeze)throw std::runtime_error("Spray take");
                        printf("Eaves controls PASS\n");
                        rainKey('5');
                        for(int j=0;j<clearing::count;j++)
                            if(!rainKey('4')||skyView!=j||minute!=25||clock!=saved||!rain::clearing)
                                throw std::runtime_error("Sky view");
                        rainKey('6');auto patch=take();rainKey('5');
                        if(rain::clearing||!rain::detailed||!rain::model.leaves||breeze||minute!=clearing::minutes[1])throw std::runtime_error("Sky compare");
                        restore(patch);
                        if(!rain::clearing||!rain::detailed||!rain::model.leaves)throw std::runtime_error("Sky take");
                        printf("Sky controls PASS\n");
                        for(int j=0;j<sunbreak::count;j++)
                            if(!rainKey('7')||sunView!=j||minute!=41||clock!=41)throw std::runtime_error("Sunbreak lens");
                        rainKey('8');rainKey('9');rainKey('0');auto exposed=take();
                        if(!exposed.art||!exposed.dry||minute!=sunbreak::times[1][0]||breeze)
                            throw std::runtime_error("Sunbreak comparison");
                        rainKey('8');if(rain::painted||!rain::model.solar)throw std::runtime_error("Sunbreak volume");
                        rainKey('9');if(rain::model.solar)throw std::runtime_error("Sunbreak drying");
                        restore(exposed);
                        if(!rain::painted||!rain::model.solar||!rain::clearing||!rain::detailed||!rain::model.leaves)
                            throw std::runtime_error("Sunbreak take");
                        printf("Sunbreak controls PASS\n");
                        for(int j=0;j<vigil::count;j++)
                            if(!rainKey(VK_RETURN)||nightView!=j||rain::night!=3||dusk!=1)
                                throw std::runtime_error("Stargazing lens");
                        rainKey('0');auto evening=take();
                        if(minute!=vigil::times[0]||clock!=minute||breeze)throw std::runtime_error("Night cue");
                        for(int q:{1,0,2}){
                            if(!rainKey(VK_TAB)||take().clouds!=q||minute!=evening.minute||nightView!=vigil::count-1)
                                throw std::runtime_error("Cloud lighting switch");
                        }
                        rainKey(VK_TAB);
                        if(!rainKey('2')||take().clouds!=1)throw std::runtime_error("Cloud lighting reset");
                        restore(evening);
                        if(take().clouds!=2)throw std::runtime_error("Cloud lighting recall");
                        printf("Night cloud controls PASS\n");
                        for(int mode:{2,1,0,3}){
                            rainKey('Y');if(rain::night!=mode||!rain::model.solar||!rain::painted)
                                throw std::runtime_error("Star modes");
                        }
                        rainKey('8');rainKey('9');
                        if(rain::night!=3||take().art||take().dry)throw std::runtime_error("Star switches");
                        restore(evening);if(take().stars!=3||!take().dry)throw std::runtime_error("Star take");
                        printf("Star controls PASS\n");
                        for(int j=0;j<observatory::views;j++)
                            if(!rainKey(VK_HOME)||observationView!=j||!observing())throw std::runtime_error("Sky views");
                        if(take().observation.guide!=0)throw std::runtime_error("Stars should start unaided");
                        rainKey(VK_NEXT);rainKey(VK_INSERT);tickSight(.32f);
                        float reveal=take().observation.guide;
                        if(reveal<=0||reveal>=1||breeze)throw std::runtime_error("Paused star reveal");
                        rainKey(VK_INSERT);tickSight(.10f);
                        if(take().observation.guide>=reveal)throw std::runtime_error("Reverse reveal");
                        tickSight(.6f);
                        if(take().observation.guide!=0)throw std::runtime_error("Guide did not clear");
                        rainKey(VK_INSERT);tickSight(.9f);rainKey(VK_BACK);rainKey(VK_OEM_PERIOD);
                        auto glass=take();
                        if(glass.observation.season()!=1||glass.observation.hour!=23||glass.observation.era!=2||
                           glass.observation.guide!=1||breeze)throw std::runtime_error("Observation controls");
                        rainKey(VK_SPACE);rainKey(VK_TAB);rainKey('2');
                        if(fastSky||take().observation.hour!=23||take().observation.era!=2)
                            throw std::runtime_error("Sky independent clocks");
                        rainKey(VK_PRIOR);rainKey(VK_END);
                        if(rain::skyClock.season()!=0||rain::skyClock.hour!=22)throw std::runtime_error("Season controls");
                        restore(glass);if(take().observation.hour!=23||take().observation.guide!=1||breeze)throw std::runtime_error("Restore sky");
                        restore(evening);if(observing())throw std::runtime_error("Frozen sky");
                        auto first=daybook::shot(0,astro::autumn,23.75);restore(first);
                        rainKey(VK_F1);rainKey(VK_OEM_PERIOD);rainKey(VK_RIGHT);
                        if(!cycling()||!observing()||rain::skyClock.hour!=.75||rain::skyClock.day!=astro::autumn+2)
                            throw std::runtime_error("Day rollover");
                        rainKey(VK_LEFT);rainKey(VK_F6);rainKey(VK_SPACE);
                        if(dayView!=5||skyRate()!=.5||rain::skyClock.day!=astro::autumn+1)throw std::runtime_error("Day lens");
                        rainKey(VK_F10);if(dayView!=6)throw std::runtime_error("Clock lens");
                        rainKey(VK_F8);if(cam.fov!=16)throw std::runtime_error("Moon aiming");
                        rainKey(VK_F7);if(!observing()||cycling())throw std::runtime_error("Legacy clock");
                        rainKey(VK_F7);if(!cycling()||breeze)throw std::runtime_error("Return to day");
                        rainKey(VK_F11);if(!rain::seasonal()||dayView!=watch::infirmary)throw std::runtime_error("Watch lens");
                        rainKey(VK_F12);if(rain::seasonal()||!take().observation.hold)throw std::runtime_error("Weather hold");
                        rainKey(VK_F12);if(!rain::seasonal())throw std::runtime_error("Weather release");
                        rainKey('T');if(breeze||bakeView!=0||!take().observation.bakery)throw std::runtime_error("Bakery study");
                        rainKey('T');rainKey(VK_DELETE);
                        if(take().observation.bakery||bakeView!=1||rain::skyClock.hour!=bakery::cues[1])
                            throw std::runtime_error("Bakery comparison");
                        rainKey(VK_DELETE);if(!take().observation.bakery)throw std::runtime_error("Bakery restore");
                        if(listen||sound||shopAudition||headphones)throw std::runtime_error("Expected muted viewer");
                        toggleHeadphones();
                        if(!listen||!headphones||shopAudition)throw std::runtime_error("Spatial controls");
                        toggleShopSounds();
                        if(!listen||!shopAudition)throw std::runtime_error("Shop audition off");
                        startWalk();walkTo(12);
                        if(!listen||sound||!breeze||!cycling()||daySpeed!=3||
                           len(cam.eye-footway::walk(12).camera.eye)>.001f)throw std::runtime_error("Walk controls");
                        walkTo(24);
                        if(stroll>=0||breeze||!shopAudition)throw std::runtime_error("Walk end");
                        toggleShopSounds();
                        if(!listen||shopAudition)throw std::runtime_error("Shop audition on");
                        if(!headphones)throw std::runtime_error("Lost headphone selection");
                        toggleHeadphones();
                        if(headphones||!listen)throw std::runtime_error("Stereo controls");
                        listen=false;startEcho(false);walkTo(5.5f);
                        if(!listen||!headphones||listeningPost!=0||stroll<0)throw std::runtime_error("Cafe study");
                        switchAcoustics();startEcho(true);
                        if(!directOnly||listeningPost!=0||stroll!=0)throw std::runtime_error("Replay study");
                        switchAcoustics();startEcho(false);startEcho(false);walkTo(12);
                        if(directOnly||listeningPost!=2||stroll>=0)throw std::runtime_error("Bridge study");
                        headphones=listen=false;listeningPost=-1;daySpeed=0;
                        beginParlour(true);useDoor();
                        if(!roomWalk||!wantsDoor||arrival!=1)throw std::runtime_error("Manual opening");
                        beginParlour(false);walkTo(4.1f);
                        if(listeningPost!=rooms::visitID||roomWalk||stroll<0)throw std::runtime_error("Entrance");
                        walkTo(18);
                        if(!roomWalk||stroll>=0||!rooms::cafe().contains(cam.eye))throw std::runtime_error("Window seat");
                        preset(45);listen=headphones=false;
                        if(roomWalk||listeningPost>=0)throw std::runtime_error("Exit");
                        printf("Listener, headphone, echo and interior controls PASS\n");
                        enterDorm(false);
                        if(!dorm||roomWalk||stroll!=0||!listen||!headphones)throw std::runtime_error("Dorm walk");
                        enterDorm(true,true);
                        if(!dorm||stroll>=0||fabsf(city::ignis::local(cam.eye).z-46.4f)>.001f)throw std::runtime_error("Leticia");
                        enterDorm(true);
                        cam.eye=city::ignis::world({57.48f,26,42.8f});
                        dormDoor();for(int k=0;k<50;k++)advanceDorm(.02f);
                        if(city::ignis::open[0]<.999f)throw std::runtime_error("Manual bedroom door");
                        preset(45);listen=headphones=false;
                        if(dorm||city::ignis::open[0]!=0)throw std::runtime_error("Dorm exit");
                        depart(1);
                        if(!goingOut||!dorm||stroll!=0)throw std::runtime_error("Morning");
                        depart(2);dormDoor();for(int k=0;k<65;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::entrance]<.999f)throw std::runtime_error("Portal open");
                        cam.eye=city::ignis::world({0,22.4f,12});
                        dormDoor();for(int k=0;k<65;k++)advanceDorm(.02f);
                        float stopped=city::ignis::open[city::ignis::entrance];
                        if(stopped>.3f||!city::ignis::gateClear(city::ignis::local(cam.eye),stopped))
                            throw std::runtime_error("Closing on walker");
                        cam.eye=city::ignis::world({0,22.4f,15});
                        for(int k=0;k<65;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::entrance]!=0)throw std::runtime_error("Gate held open");
                        depart(3);
                        if(!city::ignis::encounter||!city::ignis::inside(city::ignis::local(cam.eye)))throw std::runtime_error("Black cat");
                        preset(45);listen=headphones=false;
                        if(dorm||city::ignis::encounter||city::ignis::open[city::ignis::entrance])throw std::runtime_error("Portal exit");
                        enterPractice(0);
                        if(!practising||!dorm||stroll!=0||goingOut)throw std::runtime_error("Practice");
                        enterPractice(1);
                        cam.eye=city::ignis::world({-31,22.4f,14.04f});
                        dormDoor();for(int k=0;k<65;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::studio]<.999f)throw std::runtime_error("Studio open");
                        cam.eye=city::ignis::world({-31,22.4f,12});
                        dormDoor();for(int k=0;k<65;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::studio]<.1f)throw std::runtime_error("Studio collision");
                        cam.eye=city::ignis::world({-31,22.4f,10});
                        for(int k=0;k<65;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::studio]!=0)throw std::runtime_error("Studio shut");
                        enterPractice(2);enterPractice(3);enterPractice(4);
                        if(!city::ignis::borrowed||!city::ignis::inside(city::ignis::local(cam.eye)))
                            throw std::runtime_error("Practice book");
                        preset(45);listen=headphones=false;
                        if(practising||dorm||city::ignis::borrowed)throw std::runtime_error("Studio exit");
                        enterLounge(0);
                        if(!lounging||!dorm||stroll!=0||practising)throw std::runtime_error("Lounge walk");
                        enterLounge(1);
                        dormDoor();for(int k=0;k<60;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::commonDoor]<.999f)throw std::runtime_error("Lounge open");
                        cam.eye=city::ignis::world({city::ignis::commonX,22.4f,city::ignis::commonZ});
                        dormDoor();for(int k=0;k<60;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::commonDoor]<.1f)throw std::runtime_error("Lounge collision");
                        cam.eye=city::ignis::world({city::ignis::commonX,22.4f,18.52f});
                        for(int k=0;k<60;k++)advanceDorm(.02f);
                        if(city::ignis::open[city::ignis::commonDoor]!=0)throw std::runtime_error("Lounge shut");
                        for(int k=2;k<=4;k++){
                            enterLounge(k);
                            if(!city::ignis::inside(city::ignis::local(cam.eye)))throw std::runtime_error("Lounge view");
                        }
                        preset(45);listen=headphones=false;
                        if(lounging||dorm)throw std::runtime_error("Lounge exit");
                        enterKitchen(0);
                        if(!inKitchen||!dorm||stroll!=0)throw std::runtime_error("Kitchen walk");
                        for(int i=1;i<=12;i++){
                            enterKitchen(i);
                            if(!city::ignis::inside(city::ignis::local(cam.eye)))throw std::runtime_error("Kitchen stop");
                        }
                        enterDuty(0);
                        if(inKitchen)throw std::runtime_error("Kitchen leave");
                        printf("IGNIS kitchen and twelve viewpoints PASS\n");
                        if(!onDuty||!dorm||stroll!=0)throw std::runtime_error("Duty route");
                        for(int i=1;i<=4;i++){
                            enterDuty(i);
                            if(!city::ignis::inside(city::ignis::local(cam.eye)))throw std::runtime_error("Duty stop");
                        }
                        for(int j:{city::ignis::officeEntry,city::ignis::officeExit}){
                            using namespace city::ignis;
                            V p=officePivot(j)+officeDir(j,0)*.62f;
                            cam.eye=world(p-officeDir(j,1)*1.12f+up(1.6f));
                            dormDoor();for(int k=0;k<60;k++)advanceDorm(.02f);
                            if(city::ignis::open[j]<.999f)throw std::runtime_error("Office door shut");
                            cam.eye=world(p+up(1.6f));
                            dormDoor();for(int k=0;k<60;k++)advanceDorm(.02f);
                            if(city::ignis::open[j]<.1f||!officeClear(p,j,city::ignis::open[j]))throw std::runtime_error("Office leaf collision");
                            cam.eye=world(p-officeDir(j,1)*1.12f+up(1.6f));
                            for(int k=0;k<60;k++)advanceDorm(.02f);
                            if(city::ignis::open[j]!=0)throw std::runtime_error("Office leaf held");
                        }
                        preset(45);
                        if(onDuty||dorm)throw std::runtime_error("Office exit");
                        printf("IGNIS two staff doors and four viewpoints PASS\n");
                        for(int k=0;k<8;k++){
                            enterInsert(k);
                            if(dorm||len(cam.eye-city::ignis::world(city::ignis::clothViews[k].eye))>.002f)
                                throw std::runtime_error("Textile insert");
                        }
                        preset(45);
                        printf("IGNIS viewer controls PASS incl. lounge and eight inserts\n");
                        for(int i=0;i<10;i++){
                            enterPlate(i);
                            if(breeze||len(cam.eye-folio::photo(i).camera.eye)>.002f)throw std::runtime_error("Plate viewer");
                        }
                        preset(45);
                        printf("Ten texture viewpoints PASS\n");
                        for(int i=0;i<craft::count;i++){
                            enterCraft();
                            if(breeze||len(cam.eye-craft::lens(i).eye)>.002f)throw std::runtime_error("Craft lens");
                        }
                        switchCraft();if(gilded)throw std::runtime_error("Craft comparison");
                        switchCraft();preset(45);
                        printf("Craft views and toggle PASS\n");
                        for(int i=0;i<pavement::count;i++){
                            enterMarket(1);
                            if(breeze||len(cam.eye-pavement::lens(i).eye)>.002f)throw std::runtime_error("Shop detail lens");
                        }
                        switchPigment();if(streetPigment)throw std::runtime_error("Market comparison");
                        switchPigment();preset(45);
                        printf("Market lenses and comparison PASS\n");
                        for(int i=0;i<gust::views;++i){
                            windLens();
                            if(index!=gust::cameras[i]||!breeze||tempo!=3||!rain::active)throw std::runtime_error("Gust lens");
                        }
                        breeze=false;
                        for(int i=1;i<=4;++i){
                            cycleWind();
                            if(take().wind!=i%4||breeze||!dirty||preview.phase)throw std::runtime_error("Gust mode");
                        }
                        printf("Gust controls PASS\n");
                        restore(evening);printf("Day controls PASS\n");
                        printf("Observation controls PASS\n");
                        rainKey('R');if(rain::active)throw std::runtime_error("Weather bypass");
                        printf("Weather controls PASS\n");
                    }
                    printf("Viewer smoke PASS: windows / P1-P9 / upkeep / O1-O9 / N1-N9 / finish / M1-M9 / lighting / water / quality / gunwale / canal / single frame / wind page / pause / preset 4 / V9 / K3 / L2 / J / O / dusk / progressive / 13 paths / jump / reverse / playback\n");quit=true;
                }
            }else if(!live)MsgWaitForMultipleObjects(0,nullptr,FALSE,samples>=20?120:1,QS_ALLINPUT);
        }
        sound.reset();
        DestroyWindow(window);
    }
};
// Check the rendered copies as well as Jolt's control meshes. Sampling the
// entire cycle proves the conservative leaf bounds for linear interpolation.
static void auditCloth(const Mesh &mesh){
    int pins=0;float motion[WindKinds]{},loopError=0;
    for(auto &v:mesh.threads){
        V extent=motionMargin(v),start=windPoint(v,0,winds);
        if(v.reach==0)++pins;
        for(int k=0;k<WindFrames;k++){
            V p=windPoint(v,k/float(WindHz),winds);
            V d=p-v.rest;
            if(!std::isfinite(len(p))||fabsf(d.x)>extent.x+.00018f||fabsf(d.y)>extent.y+.00018f||fabsf(d.z)>extent.z+.00018f)
                throw std::runtime_error("Cloth escaped bounds");
            if(v.reach==0&&dot(d,d)>0)throw std::runtime_error("Pin drift");
            motion[v.kind]=fmaxf(motion[v.kind],len(p-start));
        }
        loopError=fmaxf(loopError,len(start-windPoint(v,float(WindFrames)/WindHz,winds)));
    }
    for(auto v:motion)if(v<.002f)throw std::runtime_error("No cloth motion");
    if(loopError>.00035f||pins==0)throw std::runtime_error("Wind loop seam");
    for(size_t i=0;i<mesh.seams.size();i++)if(mesh.tris.at(mesh.seams[i].tri).mat.mode!=-1-int(i))
        throw std::runtime_error("Lost cloth face");
    printf("Wind audit PASS: %d pins, travel %.4f %.4f %.4f %.4f m, loop %.7f m\n",pins,motion[0],motion[1],motion[2],motion[3],loopError);
}
#include "preview_check.hpp"
// Each else-if consumes a nesting level on MSVC. Keep the newer
// commands apart from the legacy dispatch and its final usage error.
// Compare the two finishes inside one process, at the same clock, wind and lens.
static void swatchPairs(int width,int spp,const std::filesystem::path& dir,bool bench){
    using namespace city::ignis;
    avenue::output(width,spp,dir);
    const int height=width*9/16;
    auto pair=[&](std::wstring name,rain::Take frame,Camera lens){
        frame.camera=lens;daybook::prepare(frame);rain::skyClock=frame.observation;
        std::vector<unsigned> pixels(width*height);
        for(int pass=0;pass<2;pass++){
            swatchMode(pass!=0);
            if(!bench){
                shoot(lens,width,height,spp,frame.dusk,frame.time,(dir/(name+(pass?L"_new.png":L"_old.png"))).wstring());
            }else{
                std::vector<double> ms;
                for(int i=-5;i<29;i++){
                    auto start=steady_clock::now();
                    draw(lens,width,height,frame.dusk,frame.time+(i+5)/24.f,0,true,pixels.data());
                    if(i>=0)ms.push_back(millis(start));
                }
                std::sort(ms.begin(),ms.end());
                printf("SWATCH %ls %d median %.3f p95 %.3f ms bytes %zu\n",name.c_str(),pass,ms[14],ms[27],swatchBytes());
            }
        }
    };
    for(int i:{29,4,12,14,17,19,5,15,10,0}){
        if(!bench||i==4||i==19||i==29)pair(kitchenViews[i].name,take(0,kitchenViews[i].hour),kitchenStill(i));
    }
    if(!bench){
        for(int i:{6,7})pair(dutyViews[i].name,take(0,dutyViews[i].hour),dutyStill(i));
        pair(L"spices",take(0,7.1),fixedOut({28.027f,22.46f,-32.36f},{28.31f,22.39f,-33.2f},47));
        pair(L"shelf",take(0,8.4),fixedOut({-21.1f,22.34f,18.15f},{-21.97f,22.27f,18.88f},47));
        pair(L"bed",take(0,8),fixedOut({59.59f,26.01f,43.57f},{60.43f,25.03f,41.99f},53));
    }
    auto morning=pavement::shot(0);
    for(int i=0;i<9;i++)if(!bench||!i)pair(L"sign"+std::to_wstring(i),morning,city::shots[72+i].camera);
    auto room=rooms::cafe();
    pair(L"cup",morning,{room.world({-1.59f,1.205f,1.192f}),room.world({-1.66f,1.064f,1.8f}),42});
    pair(L"flower",morning,flowerStudy(false));
    pair(L"street",morning,pavement::lens(11));
    if(!bench){
        pair(L"dusk",pavement::shot(11),pavement::lens(11));
        pair(L"signnight",pavement::shot(11),city::shots[72].camera);
    }
    pair(L"far",morning,fixedOut({-9.21f,92.59f,-111.21f},{0,23.55f,28.2f},58));
    swatchMode(true);
}
static bool runRecentStudies(const std::wstring& mode,int argc,wchar_t** argv){
    if(mode==L"--swatchpairs"&&argc==5&&!previousTown)swatchPairs(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],false);
    else if(mode==L"--swatchbench"&&argc==3&&!previousTown)swatchPairs(960,4,argv[2],true);
    else if(mode==L"--swatchproof"&&argc==3&&!previousTown){
        constexpr int edge=256;std::vector<unsigned> data(edge*edge*120);
        swatchProof(data.data(),edge);
        png(argv[2],12*edge,10*edge,data.data());
    }
    else if((mode==L"--kitchen"||mode==L"--pot"||mode==L"--firstbatch"||mode==L"--cold"||mode==L"--drain"||mode==L"--chop")&&argc==2&&!previousTown){
        Editor viewer;viewer.onLaunch=mode==L"--kitchen"?23:mode==L"--pot"?25:mode==L"--firstbatch"?26:mode==L"--cold"?27:mode==L"--chop"?32:28;viewer.run(false);
    }
    else if((mode==L"--kitchenquick"||mode==L"--kitchenfilm")&&argc==5&&!previousTown)
        city::ignis::breakfastFilm(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--kitchenfilm");
    else if(mode==L"--kitchenbudget"&&argc==3&&!previousTown)city::ignis::kitchenBudget(argv[2]);
    else if(mode==L"--kitchenwav"&&argc==3&&!previousTown)city::ignis::soundTrack(argv[2],false,-1,false,false,false,true);
    else if((mode==L"--duty"||mode==L"--matron"||mode==L"--register"||mode==L"--nightwindow")&&argc==2&&!previousTown){
        Editor viewer;viewer.onLaunch=mode==L"--duty"?18:mode==L"--matron"?20:mode==L"--register"?21:22;viewer.run(false);
    }
    else if((mode==L"--dutyquick"||mode==L"--dutyfilm")&&argc==5&&!previousTown)
        city::ignis::dutyFilm(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--dutyfilm");
    else if(mode==L"--dutywav"&&argc==3&&!previousTown)city::ignis::soundTrack(argv[2],false,-1,false,false,true);
    else if(mode==L"--craft"&&argc==2&&!previousTown){Editor viewer;viewer.onLaunch=17;viewer.run(false);}
    else if((mode==L"--craftbook"||mode==L"--craftpairs")&&argc==5&&!previousTown)
        craft::book(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--craftpairs");
    else if(mode==L"--craftfilm"&&argc==5&&!previousTown)craft::movie(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
    else if(mode==L"--craftcheck"&&argc==3&&!previousTown)craft::check(argv[2]);
    else if(mode==L"--market"&&argc==2&&!previousTown){Editor viewer;viewer.onLaunch=16;viewer.run(false);}
    else if((mode==L"--marketbook"||mode==L"--marketpairs")&&argc==5&&!previousTown)
        pavement::book(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--marketpairs");
    else if(mode==L"--marketfilm"&&argc==5&&!previousTown)pavement::movie(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
    else if(mode==L"--marketcheck"&&argc==3&&!previousTown)pavement::check(argv[2]);
    else if((mode==L"--huebook"||mode==L"--huepairs")&&argc==5&&!previousTown)
        folio::book(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--huepairs");
    else if(mode==L"--huefilm"&&argc==5&&!previousTown)folio::motion(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
    else if(mode==L"--tiercheck"&&argc==5&&!previousTown)folio::compare(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
    else if(mode==L"--huebench"&&argc==2&&!previousTown)folio::bench();
    else return false;
    return true;
}
int wmain(int argc,wchar_t** argv){
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    int ret=0;try{
        if(argc>1){
            std::wstring policy=argv[1];
            if(policy==L"--legacy"||policy==L"--solid"||policy==L"--flat"||policy==L"--v004"){
                legacyScene=policy==L"--legacy";
                previousTown=legacyScene||policy==L"--v004";
                detailMode=policy==L"--solid"?Solid:policy==L"--flat"?Flat:Adaptive;
                --argc;++argv;
            }
        }
        // Audition any of the 120 sheets on a live surface, without
        // changing files, the baked UVs, or the material's light response.
        if(argc>1&&std::wstring(argv[1])==L"--swatch"){
            if(argc<5||previousTown)throw std::runtime_error("--swatch target source --view");
            for(int i=sw::First;i<sw::End;i++){
                std::string name=sw::names[i-sw::First];
                std::wstring key(name.begin(),name.end());
                if(argv[2]==key)sw::target=i;
                if(argv[3]==key)sw::choice=i;
            }
            if(sw::choice<0||!swatchSlot(sw::target))
                throw std::runtime_error("Unknown or unplaced swatch target, or unknown source");
            argc-=3;argv+=3;
        }
        if(argc>1&&std::wstring(argv[1])==L"--benches"){
            using namespace city::ignis;
            if(argc<3||previousTown)throw std::runtime_error("--benches pair|apart|row");
            std::wstring variant=argv[2];
            if(variant==L"apart")layout=BenchLayout::Apart;
            else if(variant==L"row")layout=BenchLayout::Row;
            else if(variant!=L"pair")throw std::runtime_error("--benches pair|apart|row");
            argc-=2;argv+=2;
            selectBenchCameras();
        }
        std::wstring mode=argc>1?argv[1]:L"--view";
        if(sw::target>=0&&(mode==L"--swatchproof"||mode==L"--glb"))
            throw std::runtime_error("Use swatch overrides for rendered views only");
        city::Block cityMesh;cityMesh.staticExport=mode==L"--glb";cityMesh.construct();city::shopShots();city::details();
        city::reportHomes();
        if(!previousTown)lane::acoustic::town.build();
        if(mode==L"--housebook"){listHousebook();return 0;}
        if(mode==L"--kitchencheck"&&argc==2&&!previousTown){cityMesh.build(true);city::ignis::checkKitchen(cityMesh);return 0;}
        if(mode==L"--dutycheck"&&argc==2&&!previousTown){cityMesh.build(true);city::ignis::checkOffice(cityMesh);return 0;}
        if(mode==L"--loungecheck"&&argc==2&&!previousTown){cityMesh.build(true);city::ignis::checkCommon(cityMesh);return 0;}
        if(mode==L"--practicecheck"&&argc==2&&!previousTown){cityMesh.build(true);city::ignis::checkPractice(cityMesh);return 0;}
        if(mode==L"--departurecheck"&&argc==2&&!previousTown){cityMesh.build(true);city::ignis::checkDeparture(cityMesh);return 0;}
        if(mode==L"--ignischeck"&&argc==2&&!previousTown){cityMesh.build(true);city::ignis::checkWalk(cityMesh);return 0;}
        if(mode==L"--visitcheck"&&argc==2&&!previousTown){lane::echo::checkVisit();return 0;}
        if(mode==L"--visitwav"&&argc==3&&!previousTown){lane::echo::record(argv[2],true);return 0;}
        if(mode==L"--echocheck"&&argc==2&&!previousTown){lane::echo::check();lane::Device::silentProbe(true,true);return 0;}
        if(mode==L"--echoes"&&argc==3&&!previousTown){lane::echo::record(argv[2]);return 0;}
        if(mode==L"--headcheck"&&argc==2&&!previousTown){lane::checkSpatial();lane::Device::silentProbe(true);return 0;}
        if(mode==L"--headphones"&&argc==3&&!previousTown){
            cityMesh.build(true);street=&cityMesh;
            lane::headphoneStudy(argv[2]);return 0;
        }
        if(mode==L"--soundcheck"&&argc==2&&!previousTown){lane::check();lane::Device::silentProbe();return 0;}
        if(mode==L"--sound"&&argc==3&&!previousTown){
            cityMesh.build(true);street=&cityMesh;
            lane::record(argv[2]);return 0;
        }
        if(mode==L"--ink"&&argc==3){
            std::vector<unsigned> colors(InkSide*InkSide);
            for(int i=0;i<int(colors.size());++i)colors[i]=inkColor(inks[i]);
            png(argv[2],InkSide,InkSide,colors.data());return 0;
        }
        if(mode==L"--atlas"&&argc==3){
            auto p=atlasBGRA(cityMesh);
            png(argv[2],AtlasWidth,AtlasWidth,p.data());return 0;
        }
        if(mode==L"--addresses"){cityMesh.printAddresses();return 0;}
        if(mode==L"--budget"){
            cityMesh.build();cityMesh.budget();return 0;
        }
        if(mode==L"--check"){
            auditProperties(cityMesh);
            cityMesh.build();auditCloth(cityMesh);cityMesh.auditPoses();cityMesh.budget();
            garden::upload(cityMesh,true);
            if(!previousTown)rooms::prepare(true);
            printf("Windows with curtains: %d\n",cityMesh.casements);
            if(!previousTown&&(!cityMesh.casements||len(city::cafeFace)<.99f))throw std::runtime_error("Missing drapery");
            return city::validate(cityMesh)?0:1;
        }
        if(mode==L"--glb"&&argc==3){exportGLB(cityMesh,argv[2]);return 0;}
        if(mode==L"--doorways"&&argc==3){cityMesh.build();autumn::doorways(cityMesh,argv[2]);return 0;}
        cityMesh.build(true);startup(cityMesh);
        if(runRecentStudies(mode,argc,argv)){release();CoUninitialize();return 0;}
        else if(mode==L"--hues"&&argc==2&&!previousTown){Editor viewer;viewer.onLaunch=15;viewer.run(false);}
        else if((mode==L"--weavequick"||mode==L"--weavefilm")&&argc==5&&!previousTown)
            city::ignis::swatchBook(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--weavefilm");
        else if(mode==L"--weave"&&argc==2&&!previousTown){Editor viewer;viewer.onLaunch=14;viewer.run(false);}
        else if(mode==L"--loungequick"&&argc==5&&!previousTown)
            city::ignis::commonStills(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
        else if((mode==L"--loungefilm"||mode==L"--loungepreview")&&argc==5&&!previousTown)
            city::ignis::filmCommon(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--loungefilm"?24:12);
        else if(mode==L"--loungewav"&&argc==3&&!previousTown)city::ignis::soundTrack(argv[2],false,-1,false,true);
        else if((mode==L"--lounge"||mode==L"--lobbydoor"||mode==L"--loungeview"||mode==L"--promise"||mode==L"--hearth")&&argc==2&&!previousTown){
            Editor viewer;viewer.onLaunch=mode==L"--lounge"?9:mode==L"--lobbydoor"?10:mode==L"--loungeview"?11:mode==L"--promise"?12:13;viewer.run(false);
        }
        else if(mode==L"--practicequick"&&argc==5&&!previousTown)
            city::ignis::practiceStills(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
        else if((mode==L"--practicepreview"||mode==L"--practicefilm")&&argc==5&&!previousTown)
            city::ignis::filmPractice(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--practicepreview"?12:24);
        else if(mode==L"--practicewav"&&argc==3&&!previousTown)city::ignis::soundTrack(argv[2],false,-1,true);
        else if((mode==L"--practice"||mode==L"--junction"||mode==L"--mirror"||mode==L"--reverse"||mode==L"--volume")&&argc==2&&!previousTown){
            Editor viewer;viewer.onLaunch=mode==L"--practice"?4:mode==L"--junction"?5:mode==L"--mirror"?6:mode==L"--reverse"?7:8;viewer.run(false);
        }
        else if((mode==L"--departurefilm"||mode==L"--departurequick"||mode==L"--departurepreview")&&argc==5&&!previousTown)
            city::ignis::filmDeparture(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--departurequick",mode==L"--departurepreview"?12:24);
        else if(mode==L"--porchpair"&&argc==3&&!previousTown){
            std::filesystem::path dir(argv[2]);
            if(!std::filesystem::create_directory(dir))throw std::runtime_error("Use a new sound folder");
            city::ignis::soundTrack(dir/"closed.wav",true,0);
            city::ignis::soundTrack(dir/"open.wav",true,1);
        }
        else if(mode==L"--departurewav"&&argc==3&&!previousTown)city::ignis::soundTrack(argv[2],true);
        else if((mode==L"--ignisfilm"||mode==L"--ignisquick"||mode==L"--ignispreview")&&argc==5&&!previousTown)
            city::ignis::film(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--ignisquick",mode==L"--ignispreview"?12:24);
        else if(mode==L"--igniswav"&&argc==3&&!previousTown)city::ignis::soundTrack(argv[2]);
        else if((mode==L"--morning"||mode==L"--porch"||mode==L"--encounter")&&argc==2&&!previousTown){
            Editor viewer;viewer.onLaunch=mode==L"--morning"?1:mode==L"--porch"?2:3;viewer.run(false);
        }
        else if(mode==L"--ignis"&&argc==2&&!previousTown){Editor viewer;viewer.startDorm=true;viewer.run(false);}
        else if((mode==L"--visitfilm"||mode==L"--visitquick")&&argc==5&&!previousTown)
            lane::echo::tourFilm(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--visitquick");
        else if((mode==L"--echofilm"||mode==L"--echoquick")&&argc==5&&!previousTown)
            lane::echo::film(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--echoquick");
        else if(mode==L"--gustcheck"&&argc==3&&!previousTown)gust::check(argv[2]);
        else if(mode==L"--gustfilm"&&argc==7&&!previousTown)gust::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),_wtoi(argv[5]),argv[6]);
        else if(mode==L"--stability"&&argc==3)stability::run(argv[2]);
        else if((mode==L"--walkfilm"||mode==L"--walkquick")&&argc==5&&!previousTown)footway::film(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--walkquick");
        else if(mode==L"--bakecheck"&&argc==3&&!previousTown)bakery::check(argv[2]);
        else if(mode==L"--bakebench"&&argc==2&&!previousTown)bakery::bench();
        else if(mode==L"--bakefilm"&&argc==5&&!previousTown)bakery::film(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
        else if((mode==L"--bakebook"||mode==L"--bakequick")&&argc==5&&!previousTown)bakery::book(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--bakequick");
        else if((mode==L"--watchbook"||mode==L"--watchquick")&&argc==5&&!previousTown)watch::book(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--watchquick");
        else if(mode==L"--watchfilm"&&argc==7&&!previousTown)watch::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),_wtoi(argv[5]),argv[6]);
        else if(mode==L"--watchbench"&&argc==2&&!previousTown)watch::bench();
        else if(mode==L"--watchcheck"&&argc==3&&!previousTown)watch::check(argv[2]);
        else if((mode==L"--daybook"||mode==L"--dayquick")&&argc==5)daybook::book(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--dayquick");
        else if(mode==L"--dayfilm"&&argc==7)daybook::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),_wtoi(argv[5]),argv[6]);
        else if(mode==L"--daycheck"&&argc==3)daybook::check(argv[2]);
        else if((mode==L"--almanac"||mode==L"--astroquick")&&argc==5)observatory::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--astroquick");
        else if(mode==L"--astrocheck"&&argc==3)observatory::check(argv[2]);
        else if(mode==L"--astrobench"&&argc==2)observatory::bench();
        else if((mode==L"--astrofilm"||mode==L"--skywatch")&&argc==6)observatory::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5],mode==L"--skywatch");
        else if(mode==L"--cloudbench"&&argc==2)vigil::bench(true);
        else if((mode==L"--cloudfilm"||mode==L"--hillwatch")&&argc==6)vigil::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5],mode==L"--hillwatch",true);
        else if(mode==L"--starbench"&&argc==2)vigil::bench();
        else if(mode==L"--starcheck"&&argc==3)vigil::check(argv[2]);
        else if((mode==L"--starfilm"||mode==L"--starwatch")&&argc==6)vigil::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5],mode==L"--starwatch");
        else if(mode==L"--starreport"&&argc==2)vigil::report();
        else if((mode==L"--nightclouds"||mode==L"--cloudquick")&&argc==5)vigil::cloudPlates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--cloudquick");
        else if((mode==L"--stars"||mode==L"--starquick")&&argc==5)vigil::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--starquick");
        else if(mode==L"--suncheck"&&argc==3)sunbreak::check(argv[2]);
        else if(mode==L"--sunbench"&&argc==2)sunbreak::bench();
        else if((mode==L"--sunfilm"||mode==L"--drywatch")&&argc==6)sunbreak::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5],mode==L"--drywatch");
        else if(mode==L"--sunreport"&&argc==2)sunbreak::report();
        else if((mode==L"--sunbreaks"||mode==L"--sunquick")&&argc==5)sunbreak::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--sunquick");
        else if(mode==L"--skyreport"&&argc==2)clearing::report();
        else if(mode==L"--skycheck"&&argc==3)clearing::check(argv[2]);
        else if((mode==L"--skyfilm"||mode==L"--cloudwatch")&&argc==6)clearing::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5],mode==L"--cloudwatch");
        else if(mode==L"--skybench"&&argc==2)clearing::bench();
        else if((mode==L"--skies"||mode==L"--skyquick")&&argc==5)clearing::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--skyquick");
        else if(mode==L"--eavereport"&&argc==2)eaves::report();
        else if(mode==L"--eavecheck"&&argc==3)eaves::check(argv[2]);
        else if(mode==L"--eavebench"&&argc==2)eaves::bench();
        else if((mode==L"--eavefilm"||mode==L"--dripwatch")&&argc==6)eaves::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5],mode==L"--dripwatch");
        else if((mode==L"--eaves"||mode==L"--eavequick")&&argc==5)eaves::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--eavequick");
        else if(mode==L"--fallcheck"&&argc==3)autumn::check(argv[2]);
        else if((mode==L"--fallen"||mode==L"--fallquick")&&argc==5)autumn::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--fallquick");
        else if(mode==L"--leafwind"&&argc==6)autumn::sequence(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if(mode==L"--raincheck"&&argc==3)rain::check(argv[2]);
        else if(mode==L"--leafwatch"&&argc==6)autumn::watch(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if(mode==L"--rainshot"&&argc==6)rain::reshoot(argv[2],_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if(mode==L"--rainbench"&&argc==2)rain::bench();
        else if(mode==L"--fallbench"&&argc==2)autumn::bench();
        else if((mode==L"--rain"||mode==L"--rainquick")&&argc==5)rain::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--rainquick");
        else if(mode==L"--shower"&&argc==6)rain::film(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if(mode==L"--trees"&&argc==5)avenue::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
        else if(mode==L"--treewalk"&&argc==6)avenue::reel(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if(mode==L"--sway"&&argc==6)avenue::windTakes(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if((mode==L"--windows"||mode==L"--panes")&&argc==5)windows::plates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4],mode==L"--panes");
        else if(mode==L"--lamplight"&&argc==6)windows::sequence(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if(mode==L"--materials"&&argc==5)materialPlates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
        else if(mode==L"--plantlight"&&argc==5)plantPlates(_wtoi(argv[2]),_wtoi(argv[3]),argv[4]);
        else if(mode==L"--plantwalk"&&argc==6)plantWalk(_wtoi(argv[2]),_wtoi(argv[3]),_wtoi(argv[4]),argv[5]);
        else if((mode==L"--treeplay"||mode==L"--swayplay"||mode==L"--windowplay"||mode==L"--rainplay"||mode==L"--fallplay"||mode==L"--eaveplay"||mode==L"--skyplay"||mode==L"--sunplay"||mode==L"--starplay"||mode==L"--cloudplay"||mode==L"--astroplay"||mode==L"--dayplay"||mode==L"--watchplay"||mode==L"--bakeplay")&&argc==3&&!previousTown){
            Editor viewer;
            viewer.replay.sway=mode==L"--swayplay";
            viewer.replay.windows=mode==L"--windowplay";
            viewer.replay.rainy=mode==L"--rainplay";
            viewer.replay.autumn=mode==L"--fallplay";
            viewer.replay.dripping=mode==L"--eaveplay";
            viewer.replay.clearingSky=mode==L"--skyplay";
            viewer.replay.sunbreaks=mode==L"--sunplay";
            viewer.replay.astronomy=mode==L"--astroplay";
            viewer.replay.baking=mode==L"--bakeplay";
            viewer.replay.watching=viewer.replay.baking||mode==L"--watchplay";
            viewer.replay.diurnal=viewer.replay.watching||mode==L"--dayplay";
            viewer.replay.clouds=mode==L"--cloudplay";
            viewer.replay.stars=viewer.replay.diurnal||viewer.replay.astronomy||viewer.replay.clouds||mode==L"--starplay";
            viewer.replay.treeViews=viewer.replay.baking?bakery::count:viewer.replay.watching?watch::infirmary+1:viewer.replay.diurnal?daybook::views:viewer.replay.astronomy?observatory::views:viewer.replay.clouds?vigil::count:viewer.replay.stars?vigil::starCount:viewer.replay.sunbreaks?sunbreak::count:viewer.replay.clearingSky?clearing::count:viewer.replay.dripping?eaves::count:viewer.replay.autumn?autumn::count:viewer.replay.rainy?rain::views:viewer.replay.windows?windows::count:viewer.replay.sway?avenue::windViews:avenue::views;
            viewer.replay.count=std::clamp(_wtoi(argv[2]),10,240);
            viewer.run(true);
        }
        else if(mode==L"--session"&&argc==5){
            Editor viewer;
            int p=std::clamp(_wtoi(argv[2]),0,3);
            viewer.preview.choose(Profile(p));viewer.preview.classic=!p||_wtoi(argv[3])!=0;
            viewer.replay.count=std::clamp(_wtoi(argv[4]),10,240);
            viewer.run(true);
        }
        else if(mode==L"--windowbench"||mode==L"--treebench"||mode==L"--plantbench"||mode==L"--materialbench"||mode==L"--housebench"||mode==L"--finishbench"||mode==L"--wearbench"){
            bool glazing=mode==L"--windowbench";
            if(glazing&&previousTown)throw std::runtime_error("Use the current city for windows");
            bool plants=mode==L"--plantbench";
            bool trees=mode==L"--treebench";
            bool material=mode==L"--materialbench";
            bool house=mode==L"--housebench";
            bool wear=mode==L"--wearbench";
            const std::vector<int> scenes=glazing?std::vector<int>{0,1,2,3,4,5,6,7,8}:
                trees?std::vector<int>{24,46,49,51,105,3,0,-1}:
                plants?std::vector<int>{127,64,134,140,118,144}:
                material?std::vector<int>{136,118,144,137,127,143}:
                house?std::vector<int>{117,120,125,133,136,137,138,139,140,141,142,143,144}:
                wear?std::vector<int>{117,118,119,120,127,128,129,130,131,132,133,134,135}:
                std::vector<int>{109,111,117,118,119,120,121,122,123,124,125,126};
            constexpr int count=31;
            for(int w:{960,1280}){
                int h=w*9/16;
                std::vector<unsigned> image(w*h);
                for(int id:scenes){
                    double times[2][count];
                    auto view=glazing?windows::look(id):trees&&id<=0?avenue::portrait(id==0?Maple:4,0):
                        avenue::Frame{city::shots[id-1].camera,trees?.35f:plants&&(id==64||id==144)?.96f:city::sceneDusk(id-1)};
                    waterSettings(2,-1);
                    for(int i=-6;i<count;i++)for(int pass=0;pass<2;pass++){
                        int mode=(pass+i+6)%2;
                        if(glazing)windowLife=mode!=0;
                        else if(trees)treeDetail=(mode!=0);
                        else if(plants){gardenDetail=mode!=0;lampShadows=mode!=0;}
                        else if(material)materialLight=mode!=0;else if(house)showUpkeep=mode!=0;else if(wear)livedIn=mode!=0;else detailedMaterials=mode!=0;
                        auto start=steady_clock::now();
                        draw(view.camera,w,h,view.light,
                            (i+6)/24.f+pass*.00001f,0,w==960,image.data());
                        if(i>=0)times[mode][i]=millis(start);
                    }
                    for(auto& a:times)std::sort(a,a+count);
                    printf("%s %d %d %.3f %.3f %.3f %.3f\n",glazing?"PANE":trees?"BRANCH":plants?"PLANT":material?"LIGHT":house?"HOMES":wear?"PATINA":"FINISH",w,id,times[0][15],times[1][15],times[0][29],times[1][29]);
                }
            }
        }
        else if(mode==L"--waterbench"){
            // Rotate the order. Every sample updates the pose and BVH, even
            // when comparing the same frame (10 microseconds apart).
            for(int w:{960,1280,1920}){
                int h=w*9/16;
                std::vector<unsigned> image(w*h);
                for(int id:{100,101,106,108,103})for(int live:{1,0}){
                    if(live&&w!=960)continue;
                    constexpr int n=27;
                    double times[3][n];
                    for(int r=-6;r<n;r++)for(int j=0;j<3;j++){
                        int m=(j+6+r)%3;
                        auto t=steady_clock::now();waterSettings(m,-1);
                        draw(city::shots[id-1].camera,w,h,city::sceneDusk(id-1),
                             (r+6)/24.f+j*.00001f,0,live,image.data());
                        if(r>=0)times[m][r]=millis(t);
                    }
                    for(int i=0;i<3;i++)std::sort(times[i],times[i]+n);
                    printf("WATER %d %d %d %.3f %.3f %.3f\n",w,id,live,times[0][n/2],times[1][n/2],times[2][n/2]);
                }
                fflush(stdout);
            }
        }
        else if(mode==L"--proof"&&argc==3){
            if(!std::filesystem::create_directory(argv[2]))throw std::runtime_error("Choose a new proof directory");
            for(int id:{100,108})for(int profile:{1,2,3}){
                Preview preview;preview.choose(Profile(profile));
                int w=preview.resolution(false,true),h=w*9/16;
                std::vector<unsigned> image(w*h);
                for(int j=0;j<=18;j++){
                    int samples=0;
                    preview.drawPreview(city::shots[id-1].camera,w,h,city::sceneDusk(id-1),
                        j/24.f,false,true,image.data(),samples);
                }
                png((std::filesystem::path(argv[2])/(std::to_wstring(id)+L"_"+std::to_wstring(profile)+L".png")).wstring(),
                    w,h,image.data());
                printf("PROOF %d %d %dx%d\n",id,profile,w,h);
            }
        }
        else if((mode==L"--homes"||mode==L"--fronts")&&argc==5){
            housePlates(std::clamp(_wtoi(argv[2]),320,4096),std::clamp(_wtoi(argv[3]),1,256),argv[4],mode==L"--homes");
        }
        else if((mode==L"--patina"||mode==L"--detail")&&argc==5){
            agingPlates(std::clamp(_wtoi(argv[2]),320,4096),std::clamp(_wtoi(argv[3]),1,256),argv[4],mode==L"--patina");
        }
        else if((mode==L"--surfaces"||mode==L"--finish")&&argc==5){
            finishPlates(std::clamp(_wtoi(argv[2]),320,4096),std::clamp(_wtoi(argv[3]),1,256),argv[4],mode==L"--surfaces");
        }
        else if(mode==L"--airtest"&&argc==5){
            int w=std::clamp(_wtoi(argv[2]),320,1920),spp=std::clamp(_wtoi(argv[3]),1,32);
            if(!std::filesystem::create_directory(argv[4]))throw std::runtime_error("Select a new test directory");
            waterSettings(2,-1);
            for(int i=0;i<96;i++){
                float u=(i%32)/31.f;int j=i/32;
                Camera c=city::shots[j==0?108:116].camera;
                float dusk=j==0?0:j==1?.96f:.73f+.27f*u;
                if(j!=2)c.eye+=unit(c.look-c.eye)*((u-.5f)*1.8f);
                wchar_t name[32];swprintf_s(name,L"%04d.png",i);
                shoot(c,w,w*9/16,spp,dusk,j==2?.75f:i/24.f,(std::filesystem::path(argv[4])/name).wstring());
            }
        }
        else if(mode==L"--weather"&&argc==5){
            int w=std::clamp(_wtoi(argv[2]),320,4096),spp=std::clamp(_wtoi(argv[3]),1,256);
            if(!std::filesystem::create_directory(argv[4]))throw std::runtime_error("Choose a new weather directory");
            waterSettings(2,-1);
            auto shot=[&](int id,int number,float light){
                auto name=(std::filesystem::path(argv[4])/(std::to_wstring(number)+L".png")).wstring();
                shoot(city::shots[id-1].camera,w,w*9/16,spp,light,.75f,name);
            };
            for(int id:{100,108,88,109,110,111,112,113,114,115,116,117})shot(id,id,city::sceneDusk(id-1));
            for(int i=0;i<4;i++)shot(117,120+i,lightingKeys[i]);
            shot(111,124,.96f);
            shot(116,125,.30f);
            shot(115,126,0.f);
            shot(112,127,.96f);
        }
        else if(mode==L"--study"&&argc==6){
            int which=std::clamp(_wtoi(argv[2]),0,2),w=std::clamp(_wtoi(argv[3]),320,3840);
            int spp=std::clamp(_wtoi(argv[4]),1,128);
            if(!std::filesystem::create_directory(argv[5]))throw std::runtime_error("Choose a new study directory");
            waterSettings(which,-1);
            for(int id:{100,101,102,106,107,108,58,103,118}){
                auto name=(std::filesystem::path(argv[5])/(std::to_wstring(id)+L".png")).wstring();
                if(id==118){
                    float dusk=0;auto c=city::riverClip(1,.5f,dusk);
                    shoot(c,w,w*9/16,spp,dusk,.75f,name);
                }else shoot(city::shots[id-1].camera,w,w*9/16,spp,city::sceneDusk(id-1),.75f,name);
            }
        }
        else if(mode==L"--profile"){
            // Include one cloth update per output frame, even in a locked shot.
            std::vector<unsigned> image(1280*720);
            for(int id:{64,65,74,88,90,58,91,92,93,99,100,101,102,103,104,105,106,107,108})for(int mode=0;mode<2;++mode){
                int w=mode?1280:768,count=mode?4:1;
                double times[9];
                for(int r=-2;r<9;r++){
                    auto t=steady_clock::now();
                    for(int i=0;i<count;i++)draw(city::shots[id-1].camera,w,w*9/16,city::sceneDusk(id-1),
                        (r+2)/24.f,i,!mode,i==count-1?image.data():nullptr);
                    if(r>=0)times[r]=duration<double,std::milli>(steady_clock::now()-t).count();
                }
                std::sort(times,times+9);
                printf("CITY %d %s %.3f ms\n",id,mode?"still":"moving",times[4]);
            }
        }
        else if(mode==L"--compare"||mode==L"--windbench"){
            // Swap measurement order after every pair, warm both paths before sampling.
            constexpr int count=13;
            std::vector<unsigned> frames[2];for(auto& pixels:frames)pixels.resize(1280*720);
            std::vector<int> views=mode==L"--compare"?std::vector<int>{64,65,66,67,68,69,70,71,72,73,74,82,87,88,90,27,58,2}:std::vector<int>{91,92,93,94,95,99};
            for(int index:views)for(int kind:{0,1}){
                Camera c=city::shots[index-1].camera;
                int w=kind?1280:768,h=w*9/16,spp=kind?4:1;
                double times[2][count];
                for(int loop=-2;loop<count;loop++)for(int i:{0,1}){
                    int k=i^(loop&1);
                    auto start=steady_clock::now();
                    for(int s=0;s<spp;++s)draw(c,w,h,city::sceneDusk(index-1),mode==L"--windbench"?(loop+3)/24.f:0.f,s,!kind,
                        s==spp-1?frames[k].data():nullptr,k?Adaptive:Solid);
                    if(loop>=0)times[k][loop]=duration<double,std::milli>(steady_clock::now()-start).count();
                }
                for(auto &a:times)std::sort(a,a+count);
                double a=times[0][count/2],b=times[1][count/2],sum=0;
                size_t changed=0;
                for(int j=0;j<w*h;++j){
                    unsigned u=frames[0][j],v=frames[1][j];int peak=0;
                    for(int shift:{0,8,16}){
                        int diff=abs(int((u>>shift)&255)-int((v>>shift)&255));
                        sum+=diff;peak=std::max(peak,diff);
                    }
                    changed+=peak>8;
                }
                printf("PAIR %d %s solid %.3f adaptive %.3f ms saved %.2f%% MAE %.5f over8 %.4f%%\n",index,
                    kind?"still":"moving",a,b,100*(a-b)/a,sum/(3*w*h),100.*changed/(w*h));fflush(stdout);
            }
        }
        else if((mode==L"--cycle"||mode==L"--lockoff")&&argc==5){
            bool smooth=mode==L"--lockoff";
            int w=std::clamp(_wtoi(argv[2]),320,4096),spp=std::clamp(_wtoi(argv[3]),1,256);
            if(!std::filesystem::create_directory(argv[4]))throw std::runtime_error("Choose a new cycle directory");
            for(int i=99;i<108;i++)for(int k=0;k<(smooth?WindFrames:13);k++){
                auto path=std::filesystem::path(argv[4])/(std::to_wstring(i+1)+L"_"+std::to_wstring(k)+L".png");
                shoot(city::shots[i].camera,w,w*9/16,spp,city::sceneDusk(i),smooth?k/float(WindHz):k*.5f,path.wstring());
            }
        }
        else if((mode==L"--shops"||mode==L"--cloth"||mode==L"--tideviews")&&argc==5){
            int w=std::clamp(_wtoi(argv[2]),320,4096),spp=std::clamp(_wtoi(argv[3]),1,256);
            if(!std::filesystem::create_directory(argv[4]))throw std::runtime_error("Choose a new study directory");
            for(int i=mode==L"--tideviews"?99:mode==L"--cloth"?90:63;i<(mode==L"--tideviews"?108:mode==L"--cloth"?99:90);++i)
                shoot(city::shots[i].camera,w,w*9/16,spp,city::sceneDusk(i),0,
                (std::filesystem::path(argv[4])/(std::to_wstring(i+1)+L".png")).wstring());
        }
        else if(mode==L"--stone"&&argc==5){
            int w=std::clamp(_wtoi(argv[2]),320,4096),spp=std::clamp(_wtoi(argv[3]),1,256);
            if(!std::filesystem::create_directory(argv[4]))throw std::runtime_error("Choose a new study directory");
            for(int i:{55,56,57,58,59,60,61,62,63,2,6})shoot(city::shots[i-1].camera,w,w*9/16,spp,i==63?1.f:0.f,0,
                (std::filesystem::path(argv[4])/(std::to_wstring(i)+L".png")).wstring());
        }
        else if(mode==L"--bench"){
            std::vector<unsigned> image(1280*720);
            for(int index:{3,20,26,39,47,49}){
                Camera c=city::shots[index-1].camera;
                float sky=index==26?1.f:0;
                for(int kind=0;kind<2;kind++){
                    int width=kind==0?768:1280,h=width*9/16,spp=kind==0?1:4;
                    double times[11];
                    for(int loop=-2;loop<11;loop++){
                        auto t=steady_clock::now();
                        for(int s=0;s<spp;s++)draw(c,width,h,sky,0,s,kind==0,s==spp-1?image.data():nullptr);
                        if(loop>=0)times[loop]=duration<double,std::milli>(steady_clock::now()-t).count();
                    }
                    std::sort(times,times+11);
                    printf("TIME %d %s %.3f ms\n",index,kind?"still":"moving",times[5]);fflush(stdout);
                }
            }
        }
        else if(mode==L"--grove"&&argc==5){
            int width=std::clamp(_wtoi(argv[2]),320,3840),spp=std::clamp(_wtoi(argv[3]),1,128);
            if(!std::filesystem::create_directory(argv[4]))throw std::runtime_error("Choose a new study directory");
            for(int i:{2,3,20,22,23,24,26,39,40,46,47,48,49,50,51,52,53,54}){
                shoot(city::shots[i-1].camera,width,width*9/16,spp,i==26||i==54?1.f:0.f,0,
                    (std::filesystem::path(argv[4])/(std::to_wstring(i)+L".png")).wstring());
            }
        }
        else if(mode==L"--day"&&argc==5&&!previousTown){
            auto number=[](const wchar_t* s){
                wchar_t *end;double n=std::wcstod(s,&end);
                if(end==s||*end||!std::isfinite(n))throw std::runtime_error("Invalid day argument");
                return n;
            };
            double date=number(argv[2]),hour=number(argv[3]),id=number(argv[4]);
            if(std::abs(date)>=1.e7||hour<0||hour>=24||id<0||id>=watch::count||std::floor(id)!=id)
                throw std::runtime_error("Use day number, hour [0,24), camera 0..9");
            Editor viewer;viewer.initial=bakery::town(int(id),date,hour);viewer.recalled=true;viewer.run(false);
        }
        else if(mode==L"--observe"&&(argc==4||argc==5)&&!previousTown){
            Editor viewer;viewer.initial=observatory::point(argc,argv);viewer.recalled=true;viewer.run(false);
        }
        else if(mode==L"--recall"&&argc==3&&!previousTown){
            Editor viewer;viewer.initial=rain::Take::read(argv[2]);viewer.recalled=true;viewer.run(false);
        }
        else if((mode==L"--sky"||mode==L"--night")&&argc==5&&!previousTown){
            Editor viewer;
            viewer.initial={unsigned(_wtoi(argv[2])),_wtoi(argv[3]),float(_wtof(argv[4])),float(_wtof(argv[4])),sunbreak::light(0),sunbreak::lens(0),true,true,true,true,true};
            if(mode==L"--night"){
                viewer.initial.dusk=1;viewer.initial.camera=vigil::lens(vigil::opening);viewer.initial.stars=3;
            }
            if(!(viewer.initial.minute>=0&&viewer.initial.minute<=rain::duration))throw std::runtime_error("Minute outside 0..120");
            viewer.recalled=true;viewer.run(false);
        }
        else if(mode==L"--view"||mode==L"--smoke"){Editor viewer;viewer.run(mode==L"--smoke");}
        else if(mode==L"--routes"&&argc==3){
            if(!std::filesystem::create_directory(argv[2]))throw std::runtime_error("Choose a new route directory");
            for(int i=0;i<city::routeCount;i++)for(int j=0;j<9;j++){
                shoot(city::track(i,city::routes[i].length*(j+.22f)/9),640,360,2,.04f,0,
                    (std::filesystem::path(argv[2])/(std::to_wstring(i*9+j+1)+L".png")).wstring());
            }
        }
        else if((mode==L"--reel"||mode==L"--garden"||mode==L"--ornaments"||mode==L"--parade"||mode==L"--breeze"||mode==L"--tide"||mode==L"--river"||mode==L"--lowlands"||mode==L"--stones"||mode==L"--traces"||mode==L"--keepers")&&argc==6){
            bool keepers=mode==L"--keepers",traces=mode==L"--traces",stones=mode==L"--stones",lowlands=mode==L"--lowlands",river=mode==L"--river",tide=mode==L"--tide",breeze=mode==L"--breeze";
            bool foliage=mode==L"--garden";
            bool detail=mode==L"--ornaments";
            bool market=mode==L"--parade";
            const int count=keepers?city::houseClips:traces?city::lifeClips:stones?city::finishClips:lowlands?city::lowlandClips:river?city::riverClips:tide?city::tideClips:breeze?city::windClips:market?city::streetClips:detail?city::detailShots:foliage?city::gardenCount:city::movieCount;
            auto path=keepers?city::keeperClip:traces?city::lifeClip:stones?city::finishClip:lowlands?city::lowlandClip:river?city::riverClip:tide?city::tideClip:breeze?city::breezeClip:market?city::parade:detail?city::ornaments:foliage?city::garden:city::reel;
            int fpshot=_wtoi(argv[2]),w=_wtoi(argv[3]),spp=_wtoi(argv[4]);
            if(fpshot<2||fpshot>480||w<320||w>4096||spp<1||spp>128)throw std::runtime_error("Bad reel parameters");
            if(!std::filesystem::create_directory(argv[5]))throw std::runtime_error("Select a new reel directory");
            for(int i=0;i<count*fpshot;i++){
                float dusk=0;Camera cam=path(i/fpshot,float(i%fpshot)/(fpshot-1),dusk);
                wchar_t name[64];swprintf_s(name,L"%04d.png",i);
                shoot(cam,w,w*9/16,spp,dusk,i/24.f,(std::filesystem::path(argv[5])/name).wstring());
            }
        }
        else if((mode==L"--still"||mode==L"--travel")&&argc==7){
            int num=_wtoi(argv[2]),w=_wtoi(argv[3]),spp=_wtoi(argv[4]);
            float dusk=(float)_wtof(argv[5]);
            if(num<1||num>1200||w<320||w>6144||spp<1||spp>1024||!(dusk>=0&&dusk<=1))throw std::runtime_error("Bad parameters");
            if(mode==L"--still"){
                if(num>city::shotCount)throw std::runtime_error("Unknown camera");
                shoot(city::shots[num-1].camera,w,w*9/16,spp,dusk,0,argv[6]);
            }else{
                if(!std::filesystem::create_directory(argv[6]))throw std::runtime_error("Choose a new frame directory");
                for(int i=0;i<num;i++){
                    float t=float(i)/std::max(1,num-1);
                    wchar_t name[64];swprintf_s(name,L"%04d.png",i);
                    shoot(city::cruise(t),w,w*9/16,spp,dusk,i/24.f,(std::filesystem::path(argv[6])/name).wstring());
                }
            }
        }else if(mode==L"--sheet"&&argc==6){
            int w=std::clamp(_wtoi(argv[2]),320,4096),spp=std::clamp(_wtoi(argv[3]),1,256);
            if(!std::filesystem::create_directory(argv[5]))throw std::runtime_error("Choose a new output directory");
            for(int j=0;j<city::shotCount;j++){
                shoot(city::shots[j].camera,w,w*9/16,spp,(float)_wtof(argv[4]),0,(std::filesystem::path(argv[5])/(std::to_wstring(j+1)+L".png")).wstring());
            }
        }else throw std::runtime_error("Usage: --kitchen | --pot | --firstbatch | --cold | --drain | --chop | --kitchenquick/--kitchenfilm width spp new-folder | --kitchenwav output.wav | --kitchencheck | --kitchenbudget new-folder | --duty | --matron | --register | --nightwindow | --dutyquick/--dutyfilm width spp new-folder | --dutywav output.wav | --dutycheck | --craft | --craftcheck new-folder | --craftbook/--craftpairs/--craftfilm width spp new-folder | --hues | --huebook/--huepairs/--huefilm/--tiercheck width spp new-folder | --weave | --weavequick/--weavefilm width spp new-folder | --lounge | --lobbydoor | --loungeview | --promise | --hearth | --loungecheck | --loungequick/--loungepreview/--loungefilm width spp folder | --loungewav output.wav | --practice | --junction | --mirror | --reverse | --volume | --practicecheck | --practicequick/--practicefilm/--practicepreview width spp folder | --practicewav output.wav | --morning | --porch | --encounter | --departurecheck | --departurequick/--departurefilm/--departurepreview width spp folder | --departurewav output.wav | --porchpair new-folder | --ignis | --ignischeck | --ignisquick/--ignisfilm/--ignispreview width spp folder | --igniswav output.wav | --visitcheck | --visitwav new-folder | --visitfilm/--visitquick width spp new-folder | --echocheck | --echoes new-folder | --echofilm/--echoquick width spp new-folder | --gustcheck new-folder | --gustfilm mode frames-per-shot width spp new-folder | --headcheck | --headphones new-folder | --soundcheck | --sound new-folder | --walkfilm/--walkquick width spp new-folder | --bakebook/--bakequick/--bakefilm width spp new-folder | --bakecheck new-folder | --bakebench | --bakeplay frames | --watchbench | --watchcheck new-folder | --watchplay frames | --watchbook/--watchquick width spp new-folder | --watchfilm view frames width spp new-folder | --day day hour camera | --dayplay frames | --daybook/--dayquick width spp new-folder | --daycheck new-folder | --dayfilm view frames width spp new-folder | --almanac/--astroquick width spp new-folder | --astrocheck new-folder | --astrobench | --astroplay frames | --astrofilm/--skywatch frames width spp new-folder | --observe day hour [star-id] | --nightclouds/--cloudquick width spp new-folder | --cloudfilm/--hillwatch frames width spp new-folder | --cloudplay frames | --cloudbench | --stars/--starquick width spp new-folder | --starfilm/--starwatch frames width spp new-folder | --starreport | --starcheck new-folder | --starplay frames | --starbench | --night seed moisture minute | --sunbreaks/--sunquick width spp new-folder | --sunfilm/--drywatch frames width spp new-folder | --sunreport | --suncheck new-folder | --sunbench | --sunplay frames | --skies/--skyquick width spp new-folder | --skyplay frames | --skybench | --skyreport | --skycheck new-folder | --skyfilm/--cloudwatch frames width spp new-folder | --eaves/--eavequick width spp new-folder | --eavefilm/--dripwatch frames width spp new-folder | --eavecheck new-folder | --eaveplay frames | --eavebench | --eavereport | --fallen/--fallquick width spp new-folder | --leafwind/--leafwatch frames width spp new-folder | --fallcheck new-folder | --fallplay frames | --fallbench | --doorways new.csv | --sky seed moisture minute | --recall file.rain | --rainshot file.rain width spp new.png | --rain/--rainquick width spp new-folder | --shower frames width spp new-folder | --rainplay frames | --raincheck new-folder | --rainbench | [--solid|--v004|--legacy|--flat] --view | --market | --marketbook/--marketpairs/--marketfilm width spp new-folder | --marketcheck new-folder | --hues | --huebench | --huebook/--huepairs/--huefilm/--tiercheck width spp new-folder | --housebook | --homes/--fronts width spp folder | --housebench | --keepers frames-per-shot width spp folder | --patina/--detail width spp folder | --traces frames-per-shot width spp folder | --wearbench | --finishbench | --surfaces/--finish/--airtest width spp folder | --stones frames-per-shot width spp folder | --weather width spp folder | --lowlands frames-per-shot width spp folder | --windows/--panes width spp new-folder | --lamplight frames width spp new-folder | --windowplay frames | --windowbench | --sway frames width spp new-folder | --swayplay frames | --trees width spp new-folder | --treewalk frames-per-short-shot width spp new-folder | --treebench | --treeplay frames | --plantlight width spp new-folder | --plantwalk frames width spp new-folder | --plantbench | --materials width spp new-folder | --materialbench | --stability new-folder | --session preset oldWater frames | --waterbench | --proof folder | --river frames-per-shot width spp folder | --study water width spp folder | --ink output.png | --cycle/--lockoff width spp folder | --tideviews width spp folder | --tide/--breeze frames-per-shot width spp folder | --cloth width spp folder | --shops width spp folder | --stone width spp folder | --compare | --windbench | --profile | --atlas output.png | --grove width spp folder | --bench | --budget | --addresses | --smoke | --check | --glb file.glb | --reel/--garden/--ornaments/--parade frames-per-shot width spp folder | --still camera width spp dusk file.png | --sheet width spp dusk folder | --travel frames width spp dusk folder");
    }catch(const std::exception& ex){
        if(argc==1)MessageBoxA(nullptr,ex.what(),"Scarlet Renderer",MB_ICONERROR);
        fprintf(stderr,"Scarlet: %s\n",ex.what());ret=1;
    }
    release();CoUninitialize();return ret;
}
