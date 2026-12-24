#pragma once
// View presets govern preview cost only. A photo is always a fresh exposure.
#ifdef REFERENCE_KERNEL
static void setWaterSources(V,float,float,const int*,int) {}
static void waterSettings(int,int) {}
#else
void setWaterSources(V center,float radius,float halfWidth,const int *keels,int count);
void waterSettings(int optics,int historyFrame);
#endif
enum Profile { Reference, Economical, Balanced, Fidelity };
static const wchar_t *profileNames[]={L"旧表示",L"軽量",L"自動",L"精細"};
namespace loom {void primePreview();}
struct Preview {
    Profile profile=Balanced;
    bool classic=false;
    int width=1280,travelWidth=960,phase=0;
    Camera previous{};
    int previousWidth=0,previousHeight=0;
    float previousDusk=0;
    bool previousClassic=false;
    bool lastMove=false;
    float fps=0,mean=0;
    int slow=0,fast=0,frames=0;
    double elapsed=0;
    // Interactive only. Direct draw() and photo callers never see this state.
    bool streaming=false;
    FocusFrame focus{};
    float recovery=1;
    int ceiling=1280;
    float frameCost=0;
    void enableStreaming(){
        loom::primePreview();
        streaming=true;
    }
    HANDLE timer=nullptr;
    Preview(){
        // CREATE_WAITABLE_TIMER_HIGH_RESOLUTION. Fall back on older systems.
        timer=CreateWaitableTimerExW(nullptr,nullptr,2,TIMER_ALL_ACCESS);
    }
    ~Preview(){if(timer)CloseHandle(timer);}
    Preview(const Preview&)=delete;
    void choose(Profile p){
        profile=p;phase=0;mean=0;width=1280;travelWidth=960;lastMove=false;slow=fast=frames=0;elapsed=0;fps=0;
        recovery=1;ceiling=1280;focus={};frameCost=0;
    }
    void prepare(Camera c,bool moving,bool active,float dt,bool dynamicSky){
        if(!streaming)return;
        const bool forecast=focus.weatherPending;
        const bool backlog=focus.waiting||forecast;
        focus={};
        if(profile!=Balanced&&profile!=Economical)return;
        // Leave at least one atomic promotion possible even on a slow GPU.
        focus.textureMs=frameCost>17?.85f:frameCost>13?1.5f:2.8f;
        // Respond to a cut first. Recover the preceding rain in small slices
        // on subsequent frames, rather than starving it on a busy view.
        focus.weatherMs=forecast?8.f:2.f;
        V delta=c.eye-previous.eye;
        float travel=len(delta);
        V gaze=unit(c.look-c.eye);
        V direction=previousWidth&&travel>.001f&&travel<1.5f?unit(delta):gaze;
        focus.travelling=moving;focus.predicting=moving;
        focus.ahead=c.eye+direction*4.5f;
        // Anticipate a turn through a doorway, including the staggered
        // changing-room entrance where a straight ray would hit a wall.
        using namespace city::ignis;
        V p=local(c.eye);
        auto doorway=[&](V gate,V beyond){
            V to=world(gate)-c.eye;
            if(len(to)>5.f||fabsf(to.y)>1.1f||dot(direction,to)<.3f*len(to))return;
            focus.ahead=world(beyond);focus.predicting=true;
        };
        namespace bay=loom::waterworks;
        int wing=bay::nearestWing(p.x);
        auto through=[&](V from,V to){doorway(bay::place(from,wing),bay::place(to,wing));};
        through({bay::left,22.4f,baths::lowGate},{59.52f,22.4f,21.22f});
        through({59.49f,22.4f,20.43f},{59.2f,22.4f,24.4f});
        through({bay::left,26,baths::topGate},{59.2f,26,23});
        doorway({0,22.4f,13},{0,22.4f,18});
        doorway({31,22.4f,11.4f},{31,22.4f,6});
        for(int i=0;i<2;i++)doorway({56.4f,26,bedroom(i)},{59.2f,26,bedroom(i)});
        // Keep the travel raster for the first expensive shaded frames.
        // Only change resolution after observing their cost. A locked sky
        // already integrates 16 samples and must not restart at each step.
        if(!active||profile!=Balanced){recovery=1;ceiling=1280;return;}
        if(moving){recovery=0;ceiling=travelWidth;return;}
        if(recovery>=.48f)return;
        if(!dynamicSky){
            // Commit once before starting the 16-frame integration.
            width=std::min(width,ceiling+(frameCost<10?160:0));
            recovery=1;ceiling=1280;return;
        }
        float before=recovery;
        recovery+=std::min(.08f,dt);
        if(int(before/.12f)!=int(recovery/.12f)&&!backlog&&frameCost<13)
            ceiling=std::min(1280,ceiling+160);
        if(recovery>=.48f){width=std::min(width,ceiling);ceiling=1280;}
    }
    int resolution(bool moving,bool active)const{
        if(!moving&&!active)return 1344;
        if(profile==Reference)return moving?768:1024;
        if(profile==Economical)return moving?640:768;
        if(profile==Fidelity)return moving?1152:1440;
        return std::min(width,moving?travelWidth:ceiling);
    }
    int optics(bool moving,bool active)const{
        if(profile==Reference||classic)return 0;
        if(!moving&&!active)return 2;
        return profile==Economical||(profile==Balanced&&resolution(moving,active)<960)?1:2;
    }
    void drawPreview(Camera c,int w,int h,float dusk,float time,bool moving,bool active,
                     unsigned* dst,int &samples,bool dynamicSky=false){
        const bool temporal=active&&!dynamicSky&&!moving&&profile==Balanced;
        // A stored correction is valid only for the exact same rays. The
        // editor also invalidates phase for material and detail changes.
        auto differs=[](V a,V b){return a.x!=b.x||a.y!=b.y||a.z!=b.z;};
        if(!temporal||w!=previousWidth||h!=previousHeight||dusk!=previousDusk||
           classic!=previousClassic||c.fov!=previous.fov||differs(c.eye,previous.eye)||
           differs(c.look,previous.look))phase=0;
        previous=c;previousWidth=w;previousHeight=h;previousDusk=dusk;previousClassic=classic;
        waterSettings(optics(moving,active),temporal?phase:-1);
        if(temporal)phase=std::min(phase+1,ViewSamples+1);
        if(active&&!moving&&(profile==Fidelity||profile==Reference)){
            draw(c,w,h,dusk,time,0,false,nullptr);
            draw(c,w,h,dusk,time,1,false,dst);samples=2;
        }else{
            FocusFrame* work=streaming&&(active||moving)&&(profile==Balanced||profile==Economical)?&focus:nullptr;
            draw(c,w,h,dusk,time,samples,moving||(active&&profile==Economical),dst,detailMode,work);
            // Do not integrate a provisional map into the static AO history.
            if(work&&(work->waiting||work->promoted||work->weatherPending))phase=0;
            samples++;
        }
    }
    void regulate(double cost,bool moving){
        frameCost=frameCost==0?float(cost):.7f*frameCost+.3f*float(std::min(cost,50.));
        if(profile!=Balanced)return;
        if(moving!=lastMove){slow=fast=0;mean=0;lastMove=moving;}
        // Never count the 16 expensive AO samples as steady-state frames.
        // If the first three are all very slow, restart just once at a
        // cheaper width. Further drops wait for the cached preview.
        if(!moving&&phase>0&&phase<=ViewSamples){
            if(phase==1)slow=fast=0;
            mean=0;
            if(width==1280&&phase<=3&&cost>41.0)++slow;
            if(phase==3&&slow==3){width=960;phase=0;}
            if(phase==0||phase>=3)slow=0;
            return;
        }
        int &scale=moving?travelWidth:width;
        const int maximum=moving?960:1280;
        mean=mean==0?float(cost):mean*.88f+float(cost)*.12f;
        slow=mean>15.9f?slow+1:0;
        fast=mean<9.4f?fast+1:0;
        if((slow>=7&&scale>640)||(fast>=60&&scale<maximum)){
            scale=std::clamp(scale+(slow>=7?-160:160),640,maximum);
            phase=slow=fast=0;mean=0;
        }
    }
    void pace(double cost,bool moving){
        if(profile==Reference){
            if(!moving&&int(cost)<32)Sleep(32-int(cost));
            MsgWaitForMultipleObjects(0,nullptr,FALSE,1,QS_ALLINPUT);
            return;
        }
        double spare=(profile==Fidelity&&!moving?1000./30:1000./60)-cost;
        if(spare<.15)return;
        LARGE_INTEGER due;due.QuadPart=-LONGLONG(spare*10000.);
        if(timer&&SetWaitableTimer(timer,&due,0,nullptr,nullptr,FALSE)){
            WaitForSingleObject(timer,50);return;
        }
        Sleep(DWORD(spare));
    }
    void count(double ms){
        elapsed+=ms;frames++;
        if(elapsed>=500){fps=float(1000*frames/elapsed);frames=0;elapsed=0;}
    }
};
inline double millis(steady_clock::time_point since){
    return duration<double,std::milli>(steady_clock::now()-since).count();
}
// Replays pass through the same draw, HUD, GDI and frame-pacing path as the
// viewer. The window stays hidden, so these timings exclude desktop composition.
struct Replay {
    static constexpr int warmup=10;
    int count=0,scene=0,frame=0;
    // The optional tree study alternates detailed and card views per camera.
    // Each pair starts at the same clock. Its final pair is a moving shot.
    int treeViews=0;
    bool sway=false,windows=false,rainy=false,autumn=false,dripping=false,clearingSky=false,sunbreaks=false,stars=false,clouds=false,astronomy=false,diurnal=false,watching=false,baking=false;
    bool fine()const{return ((scene/2+scene)%2)!=0;}
    static constexpr int ids[]={100,101,108,103,105,100,108,1,58,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,118,120,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144};
    std::vector<double> gpu,paint,wall;
    std::vector<int> widths;
    bool moving()const{if(treeViews)return scene/2==treeViews;return scene==5||scene==6||scene==8||scene==27||scene==28;}
    int id()const{return treeViews?scene/2:ids[scene];}
    Camera camera(float t)const{
        if(scene==8)return city::track(10,15.f*t);
        Camera c=city::shots[id()-1].camera;
        if(moving()){
            V v=unit(c.look-c.eye),d=unit(cross(up(),v));
            c.eye+=d*(1.25f*sinf(t*1.55f))+v*(t*.73f);
        }
        return c;
    }
    bool record(Preview &screen,int width,double trace,double present,double seconds){
        if(frame>=warmup){
            gpu.push_back(trace);paint.push_back(present);wall.push_back(seconds);widths.push_back(width);
        }
        if(++frame<warmup+count)return false;
        std::sort(gpu.begin(),gpu.end());std::sort(paint.begin(),paint.end());
        std::sort(wall.begin(),wall.end());std::sort(widths.begin(),widths.end());
        double sum=0;int over=0;
        for(double t:wall){sum+=t;if(t>1000./30.)over++;}
        printf("%s %d %d %d %s %d %d %d %d %.3f %.3f %.3f %.3f %.3f %d\n",
            baking?"BAKEPLAY":watching?"WATCHPLAY":diurnal?"DAYPLAY":astronomy?"ASTROPLAY":clouds?"CLOUDPLAY":stars?"STARPLAY":sunbreaks?"SUNPLAY":clearingSky?"SKYPLAY":dripping?"DRIPPLAY":autumn?"FALLPLAY":rainy?"RAINPLAY":windows?"PANEPLAY":sway?"SWAYPLAY":treeViews?"TREEPLAY":"PLAY",int(screen.profile),treeViews?int(fine()):int(screen.classic),id(),!treeViews&&scene==8?"route11":moving()?"move":"hold",count,widths[0],widths[count/2],widths.back(),
            gpu[count/2],paint[count/2],wall[count/2],wall[(count*95-1)/100],1000*count/sum,over);
        fflush(stdout);
        gpu.clear();paint.clear();wall.clear();widths.clear();frame=0;
        return ++scene==(treeViews?2*(treeViews+1):int(sizeof(ids)/sizeof(*ids)));
    }
};
