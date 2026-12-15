#pragma once
// Headless playback test, after Editor has been defined. The measured image is
// the BGRA buffer handed to the window, before the map and text are drawn.
namespace stability {
using Frame=std::vector<unsigned>;
struct Changes{
    uint64_t total=0,over=0,sum=0;
    int peak=0;
    void add(const Frame& a,const Frame& b){
        total+=a.size();
        for(size_t i=0;i<a.size();i++){
            int largest=0;
            for(int shift:{0,8,16}){
                int d=std::abs(int((a[i]>>shift)&255)-int((b[i]>>shift)&255));
                largest=std::max(largest,d);sum+=d;
            }
            peak=std::max(peak,largest);over+=largest>8;
        }
    }
    double fraction() const {return 100.*over/total;}
    double mean() const {return double(sum)/(3*total);}
};
constexpr int width=1280,height=720;
static void take(Preview& preview,Camera cam,float dusk,float time,Frame& dst){
    int samples=0;
    preview.drawPreview(cam,width,height,dusk,time,false,true,dst.data(),samples);
}
static void checkSettling(){
    Preview test;
    auto step=[&](double cost){
        test.phase=std::min(ViewSamples+1,test.phase+1);
        test.regulate(cost,false);
    };
    for(int j=0;j<ViewSamples;j++)step(37);
    if(test.width!=1280||test.phase!=ViewSamples)throw std::runtime_error("Premature preview restart");
    test.choose(Balanced);
    for(int j=0;j<ViewSamples+3;j++)step(59);
    if(test.width!=960||test.phase!=ViewSamples)throw std::runtime_error("Repeated preview restart");
    for(int j=0;j<7;j++)step(22);
    if(test.width!=800||test.phase!=0)throw std::runtime_error("Preview overload");
}
static void run(const std::filesystem::path& dir){
    checkSettling();
    if(!std::filesystem::create_directory(dir))throw std::runtime_error("Choose a new stability directory");
    Frame previous(width*height),current(width*height),held(width*height),adjacent(width*height),reference(width*height);
    for(int id:{24,46,105,127,134,64,136,118,144,143,117,109,100,91}){
        Editor editor;editor.preset(id-1);
        Camera cam=editor.cam;
        float x=editor.yaw,y=editor.pitch;
        cam.look=cam.eye+V(sinf(x)*cosf(y),sinf(y),cosf(x)*cosf(y));
        float dusk=city::sceneDusk(id-1);
        auto& preview=editor.preview;
        Changes still,live,offset;
        double times[32]{};
        for(int pass=0;pass<2;pass++){
            preview.choose(Balanced);
            for(int j=0;j<=48;j++){
                float t=.75f+(pass?j/60.f:0.f);
                auto start=steady_clock::now();
                take(preview,cam,dusk,t,current);
                if(pass&&j>=17)times[j-17]=millis(start);
                if(j>32)(pass?live:still).add(current,previous);
                if(j==32&&!pass)held=current;
                if(j==33&&!pass)adjacent=current;
                current.swap(previous);
            }
            if(!pass){
                auto name=dir/std::to_wstring(id);
                png(name.wstring()+L"_a.png",width,height,held.data());
                png(name.wstring()+L"_b.png",width,height,adjacent.data());
                waterSettings(2,-1);
                for(int n=0;n<16;n++)draw(cam,width,height,dusk,.75f,n,false,n==15?reference.data():nullptr);
                offset.add(held,reference);
            }
        }
        std::sort(times,times+32);
        printf("STABILITY id=%d fixed8=%.5f fixedMax=%d live8=%.5f MAEvs16=%.4f renderMs=%.3f\n",
               id,still.fraction(),still.peak,live.fraction(),offset.mean(),(times[15]+times[16])*.5);
        fflush(stdout);
        // A still screen must be stable, and playback must not freeze a boat
        // or a reflection. The reference checks against a spurious flat image.
        if(still.peak>1||offset.mean()>7.0||((id==100||id==117||id==109)&&!live.over))
            throw std::runtime_error("Preview stability check failed");
        // Crossing a cut must equal the first frame of a fresh preview.
        Camera next=city::shots[id==136?142:135].camera;
        take(preview,next,dusk,.75f,current);
        preview.choose(Balanced);take(preview,next,dusk,.75f,previous);
        if(current!=previous)throw std::runtime_error("Stale preview after camera cut");
    }
    // A paused comparison must refresh even if the time did not advance.
    // Reversing the switch (and an intervening time step) must be lossless.
    if(!previousTown){
        for(int i=0;i<avenue::windViews;i++){
            auto f=avenue::inWind(i);
            auto render=[&](bool bend,float t,Frame& dst){
                flexibleWind=bend;
                draw(f.camera,width,height,f.light,t,0,false,dst.data());
            };
            render(true,.75f,held);render(false,.75f,reference);
            render(true,.75f,current);
            if(held!=current||held==reference)throw std::runtime_error("Stale paused wind");
            render(true,.75f+1.f/WindHz,adjacent);
            render(true,.75f,current);
            if(held!=current||held==adjacent)throw std::runtime_error("Stale tip geometry");
            Changes movement;movement.add(held,adjacent);
            printf("BEND view=%d restored=exact live8=%.4f\n",i,movement.fraction());
        }
    }
    if(!previousTown){
        for(int i=0;i<windows::count;i++){
            auto f=windows::look(i);
            auto pane=[&](bool on,float t,Frame& dst){
                windowLife=on;
                draw(f.camera,width,height,f.light,t,0,false,dst.data());
            };
            pane(true,.75f,held);pane(false,.75f,reference);pane(true,.75f,current);
            if(current!=held||current==reference)throw std::runtime_error("Window toggle");
            if(i==1){
                pane(true,1.25f,adjacent);pane(true,.75f,current);
                if(current!=held||current==adjacent)throw std::runtime_error("Supper clock");
            }
            Changes change;change.add(current,reference);
            printf("PANE view=%d restored=exact change8=%.4f\n",i,change.fraction());
        }
    }
    puts("Preview stability PASS");
}
} // namespace stability
