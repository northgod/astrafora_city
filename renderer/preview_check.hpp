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
// No screenshots or video files needed. Exercise the same preview entry
// points as a cut, a continuous walk, a reversal and a shutter mid-transfer.
static void checkFocus(){
    auto require=[](bool ok,const char* why){if(!ok)throw std::runtime_error(why);};
    Editor v;
    auto& p=v.preview;
    p.enableStreaming();
    Frame pixels(width*height);
    auto bakeryView=[&]{v.restore(bakery::shot(0,bakery::cues[0]));};
    auto bath=[&]{v.washAt(0,4);};
    auto render=[&](bool moving,bool automatic=false,float dt=1.f/60){
        auto started=steady_clock::now();
        p.prepare(v.cam,moving,true,dt,v.cycling());
        int w=automatic?p.resolution(moving,true):960,samples=0;
        p.drawPreview(v.cam,w,w*9/16,v.dusk,v.clock,moving,true,pixels.data(),samples,v.cycling());
        require(p.focus.promoted<=5,"Unbounded uploads");
        double ms=millis(started);
        if(automatic)p.regulate(ms,moving);
        return ms;
    };
    auto pending=[&]{return p.focus.waiting||p.focus.weatherPending;};
    auto report=[&](const char* name,const std::vector<double>& times){
        auto sorted=times;std::sort(sorted.begin(),sorted.end());
        printf("FOCUS %s n=%zu first=%.2f median=%.2f p95=%.2f max=%.2f ms\n",name,
            sorted.size(),times.front(),sorted[sorted.size()/2],sorted[(sorted.size()*95-1)/100],sorted.back());
        fflush(stdout);
    };
    auto settle=[&](const char* name,bool expectHit,bool automatic=false){
        std::vector<double> times;
        auto start=steady_clock::now();int uploads=0,steps=0;
        float dt=1.f/60;
        do{
            auto frame=steady_clock::now();
            bool moving=!automatic||millis(start)<140;
            double ms=render(moving,automatic,dt);times.push_back(ms);
            if(times.size()==1&&expectHit)require(p.focus.reused,"Missed weather bookmark");
            steps+=p.focus.forecastSteps;uploads+=p.focus.promoted;
            require(millis(start)<15000,"Preview did not settle");
            if(pending())p.pace(ms,moving);
            dt=float(millis(frame)/1000.);
        }while(pending());
        printf("SETTLED %s elapsed=%.2f ms maps=%d steps=%d\n",name,millis(start),uploads,steps);
        report(name,times);
    };
    auto capture=[&]{
        Frame f(960*540);
        waterSettings(2,-1);p.phase=0;
        for(int s=0;s<3;s++)draw(v.cam,960,540,v.dusk,v.clock,s,false,s<2?nullptr:f.data());
        require(!rain::forecast::sky.pending(),"Shutter used an incomplete forecast");
        loom::primePreview();
        return f;
    };
    // Prime the independent short rain simulation and CUDA startup once.
    bakeryView();auto shopReference=capture();
    bath();settle("cold-bath",false,true);
    auto bathReference=capture();
    bakeryView();settle("cold-bakery",false,true);
    std::vector<double> cuts;
    for(int n=0;n<5;n++){
        bath();cuts.push_back(render(true));
        require(p.focus.reused&&!p.focus.weatherPending,"Bath time not restored");
        bakeryView();render(true);
        require(p.focus.reused&&!p.focus.weatherPending,"Bakery time not restored");
    }
    report("rapid-cuts-to-bath",cuts);
    require(capture()==shopReference,"Interrupted shop exposure changed");
    bath();settle("warm-bath",true);
    require(capture()==bathReference,"Bath exposure changed");
    // A time that has no exact bookmark. Interrupt the history pass with
    // a photo and compare with an independent replay from the dry front.
    v.arriveAt(12);render(true);
    require(p.focus.weatherPending,"Cold time unexpectedly synchronous");
    auto courtyard=capture();
    rain::forecast::sky.ready=false;
    v.arriveAt(12);
    require(capture()==courtyard,"Interrupted forecast changed an exposure");
    bath();settle("return",true);
    p.choose(Balanced);
    std::vector<double> walk,stop;
    v.cam=city::ignis::fixedOut({59.52f,22.4f,18.85f},{59.52f,22.25f,25.625f},76.f);
    V direction=unit(v.cam.look-v.cam.eye);
    for(int i=0;i<32;i++){
        if(i)v.cam.eye=city::ignis::glide(v.cam.eye,city::ignis::axis*.075f);
        v.cam.look=v.cam.eye+direction;
        walk.push_back(render(true,true));
        if(!i)require(city::ignis::local(p.focus.ahead).z>22,"Missing bath lookahead");
    }
    require(city::ignis::local(v.cam.eye).z>21,"Blocked doorway");
    report("walk",walk);
    for(int i=0;i<38;i++){
        int previous=p.previousWidth;
        stop.push_back(render(false,true));
        require(p.previousWidth<=previous+160,"Resolution jumped after a stop");
    }
    report("stop",stop);
    require(!pending(),"Unfinished texture transfers");
    // Compare the settled display to the synchronous renderer with the
    // identical lens, optics, clock, sample and internal resolution.
    Frame exact(width*height);
    int w=p.previousWidth;
    draw(v.cam,w,w*9/16,v.dusk,v.clock,0,false,exact.data());
    require(std::equal(pixels.begin(),pixels.begin()+w*(w*9/16),exact.begin()),"Unresolved preview detail");
    // Switch from the bath to the whole garden, then to the folded-map
    // texture. Both must obey the same per-frame upload ceiling.
    v.arriveAt(city::ignis::arrival::gardenStart);settle("courtyard",false,true);
    v.arriveAt(16);settle("court-map",false,true);
    require(!pending(),"Courtyard preview did not settle");
    v.enterAzure(0);settle("azurite-yard",false,true);
    v.enterAzure(4);settle("azurite-orrery",false,true);
    require(!pending(),"Azurite preview did not settle");
    v.enterChronos(0);settle("chronos-yard",false,true);
    v.enterChronos(5);settle("chronos-bench",false,true);
    require(!pending(),"Chronos preview did not settle");
    v.enterTower(0);settle("clock-spire",false,true);
    v.enterTower(10);settle("clock-arch",false,true);
    require(!pending(),"Clock square preview did not settle");
    v.enterTower(city::meridian::marketStart);settle("square-noon",false,true);
    v.enterTower(city::meridian::marketStart+1);settle("square-evening",false,true);
    require(!pending(),"Market preview did not settle");
    printf("FOCUS PASS shutters=3 exact final_width=%d\n",w);
}
} // namespace stability
