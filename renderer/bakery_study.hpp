#pragma once
namespace bakery {
constexpr double cues[]={4.25,4.8,5.4,6.2,6.32,8.5,18.5,23.5};
constexpr const wchar_t* names[]={L"仕込みの灯り",L"窯の前",L"煙突",L"四つ葉の蜂蜜パン",L"通学の朝",L"朝の客足",L"店じまい",L"深夜の店先"};
constexpr int count=int(std::size(cues));
inline Camera lens(int id){
    using namespace city;
    if(id==1)return windows::front(Bakery,{-.94f,1.61f,1.64f},{-1.21f,1.39f,-4.2f},38);
    if(id==2){
        V p=honeyShop.flue.at();
        return {p-V(2,-3,13),p+V(2.05f,2.02f,0),40};
    }
    if(id==3)return windows::front(Bakery,{-.43f,1.95f,2.47f},{.62f,1.19f,1.45f},32);
    if(id==5)return windows::front(Bakery,{-1.47f,1.62f,3.44f},{1.21f,1.31f,1.21f},35);
    return watch::lens(3);
}
inline rain::Take town(int id,double day,double hour){
    auto t=watch::shot(id,day,hour);t.observation.bakery=true;
    return t;
}
inline rain::Take shot(int id,double h){
    auto t=town(3,astro::fullDate,h);
    t.camera=lens(id);
    return t;
}
inline int stock(const bake::Frame& f,int a=0,int b=bake::rolls){
    int n=0;for(int j=a;j<b;j++)n+=f.has(j);
    return n;
}
inline void book(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);
    bake::Shift shift(astro::fullDate);
    for(auto b:shift.run)printf("FIRING start %.3f load %.3f ready %.3f residual %.3f\n",b.start,b.load,b.done,b.initial);
    for(int id=0;id<count;id++){
        auto t=shot(id,cues[id]);
        auto f=shift.at(float(cues[id]*60),1);
        printf("ROLLS %d %d %d %d smoke %.2f steam %.2f\n",id,stock(f),stock(f,bake::jars,bake::upper),stock(f,bake::lower,bake::items),f.smoke,f.steam[0]);
        for(int pass=1;pass>=0;pass--){
            if(quick&&!pass)continue;
            t.observation.bakery=pass!=0;
            daybook::plate(t,w,spp,dir/(std::to_wstring(id)+(pass?L"_on":L"_off")));
        }
    }
    if(quick)return;
    std::ofstream ledger(dir/L"counter.js");
    ledger<<"window.counter=[\n";
    constexpr int minutes[]={255,348,363,366,372,390,450,510,585,632,646,694,750,840,915,990,1065,1110,1140,1410};
    int i=0;
    for(int minute:minutes){
        auto t=shot(5,minute/60.);
        auto f=shift.at(float(minute),1);
        ledger<<"["<<minute<<","<<stock(f)<<","<<int(100*f.heat+.5f)<<"],\n";
        daybook::plate(t,w,spp,dir/(L"trays_"+std::to_wstring(i++)));
    }
    ledger<<"];\n";ledger.close();
    if(!ledger)throw std::runtime_error("Cannot save bakery ledger");
}
// Six shots on one autumn day, 24 fps. A short slide along the counter
// uses the same scene clock as the stationary cuts. Record one take per second.
constexpr int filmFrames=28*24;
inline rain::Take cutAt(int frame){
    struct Cut {int id,seconds;double a,b;};
    const Cut cuts[]={{0,4,3.62,4.33},{1,4,4.72,4.89},{2,6,5.09,5.55},
                      {3,5,6.20,6.32},{5,5,6.35,10.27},{6,4,18.32,20.19}};
    int j=frame;
    for(auto cut:cuts){
        if(j>=cut.seconds*24){j-=cut.seconds*24;continue;}
        double u=j/double(cut.seconds*24-1);
        auto t=shot(cut.id,cut.a+(cut.b-cut.a)*u);
        t.time+=frame/24.f;
        if(cut.id==1){
            float move=smooth(0,1,float(u));
            t.camera.eye=t.camera.eye-city::heroFront[city::Bakery].f*(.46f*move);
            t.camera.fov-=move*5;
        }
        if(cut.id==3){
            V slide=city::rightOf(city::heroFront[city::Bakery].f)*(.81f*(smooth(0,1,float(u))-.18f));
            t.camera.eye+=slide;t.camera.look+=slide*.73f;
        }
        return t;
    }
    throw std::runtime_error("Outside bakery film");
}
inline void film(int w,int spp,const std::filesystem::path& dir){
    avenue::output(w,spp,dir);
    daybook::prepare(cutAt(0));
    int frame=0;
    for(;frame<filmFrames;frame++){
        auto t=cutAt(frame);
        rain::skyClock=t.observation;
        auto path=dir/std::to_wstring(frame);
        shoot(t.camera,w,w*9/16,spp,t.dusk,t.time,path.replace_extension(L".png").wstring());
        if(frame%24==0)t.write(path.replace_extension(L".rain"));
    }
    printf("BAKEFILM %d frames\n",frame);
}
inline void check(const std::filesystem::path& dir){
    avenue::output(640,4,dir);
    auto require=[](bool ok,const char* why){if(!ok)throw std::runtime_error(why);};
    int registered[bake::items+1]{};
    for(auto a:street->shopFaces){
        auto& t=street->tris.at(a.index);
        require(a.mode==t.mat.mode&&len(a.edge-t.e)==0,"Stock remapping");
        registered[a.slot]++;
    }
    for(int n:registered)require(n>0,"Empty display slot");
    for(int day=-7;day<7;day++){
        double date=astro::fullDate+day;
        bake::Shift shift(date);
        for(auto& b:shift.run){
            require(b.start<b.load&&b.load<b.done,"Oven chronology");
            require((b.initial>0)==(b.start!=shift.run[0].start),"Residual heat");
            auto f=shift.at(b.done+11,1);
            require(stock(f)==36&&f.smoke==0&&f.steam[0]>.5f,"First tray");
            require(stock(shift.at(b.load+1,1))==0||b.start!=shift.run[0].start,"Bread before first bake");
            require(shift.at(b.start+10,1).smoke>0,"Missing smoke");
        }
        unsigned last[4]{};
        for(int m=0;m<1440;m++){
            auto f=bake::sample(date,m/60.,1);
            bool loading=false;
            for(auto b:shift.run)loading|=m>=b.done&&m<=b.done+25;
            if(m<330||m>=1140)require(stock(f,0,bake::items)==0,"Goods after hours");
            for(int i=0;i<bake::items;i++){
                bool bread=i<bake::jars||i>=bake::upper;
                if(bread&&f.has(i)&&!loading)require((last[i>>5]>>(i%32))&1,"Unexpected refill");
            }
            require(!f.has(bake::oldCuts),"Duplicate score marks");
            for(int i=0;i<4;i++)last[i]=f.mask[i];
            for(int j=0;j<4;j++)if(f.steam[j]>0)
                require(stock(f,j*9,j*9+9)>0,"Vapour above empty tray");
        }
    }
    auto capture=[](rain::Take t){
        daybook::prepare(t);std::vector<unsigned> pixels(640*360);
        for(int i=0;i<4;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==3?pixels.data():nullptr);
        return pixels;
    };
    for(int i:{0,1,2,3,4,5,6,7,8}){
        auto t=i==8?town(0,astro::fullDate,6.2):shot(i,cues[i]);
        auto image=capture(t);
        auto file=dir/(std::to_wstring(i)+L".rain");
        t.write(file);
        auto old=t;old.observation.bakery=false;
        auto fixed=capture(old);
        require((image==fixed)==(i==8),"Missing effect or changed canal");
        capture(shot(5,16.4));
        require(image==capture(rain::Take::read(file)),"Shop seek or weather replay");
        require(fixed==capture(old),"Legacy display not restored");
    }
    printf("BAKECHECK PASS %zu faces, 14 days x 1440 minutes, 9 seeks, legacy restoration, canal control\n",street->shopFaces.size());
}
inline void bench(){
    std::vector<unsigned> pixels(1280*720);
    for(int id:{0,1,2,3,4,5,6,7,8}){
        double ms[2][41];
        for(int pass=0;pass<2;pass++){
            int q=(id+pass)%2;
            auto t=id==8?town(0,astro::fullDate,6.2):shot(id,cues[id]);
            t.observation.bakery=q!=0;
            daybook::prepare(t);
            for(int i=-9;i<41;i++){
                rain::skyClock.hour=t.observation.hour+i*.002;
                auto start=steady_clock::now();
                draw(t.camera,1280,720,t.dusk,t.time+i/24.f,0,false,pixels.data());
                if(i>=0)ms[q][i]=millis(start);
            }
            std::sort(ms[q],ms[q]+41);
        }
        printf("BAKEBENCH %d %.3f %.3f %.3f %.3f\n",id,ms[0][20],ms[1][20],ms[0][38],ms[1][38]);
    }
}
} // namespace bakery
