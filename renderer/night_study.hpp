#pragma once
namespace nocturne {void census(V p,float* data);}
namespace vigil {
constexpr const wchar_t* names[]={L"商店街",L"灯りの運河",L"時計塔",L"学園の庭",L"南の石橋",L"屋根の海",L"防壁の外",L"星の欠けるところ",L"街に背を向けて"};
constexpr int starCount=8;
constexpr const wchar_t* cloudNames[]={L"  雲・従来",L"  雲・月のない夜",L"  雲・街の照り返し"};
constexpr float cloudTimes[]={25,65,89.25f};
constexpr const wchar_t* modes[]={L"  宵の空",L"  星明かり",L"  街明かり",L"  深遠"};
constexpr int opening=6;
constexpr int count=int(std::size(names));
constexpr float times[]={65,84,89.25f,93};
constexpr float cues[]={25,65,84,89.25f,93};
constexpr float first=84;
constexpr int moisture=61;
inline Camera lens(int id){
    using namespace city;
    switch(id){
        case 0:return rain::lane({.18f,1.28f,3.6f},{-.12f,7.18f,16.42f},68);
        case 1:return {{-14,3.2f,2},{-73,20,-8},63};
        case 2:return {world(82,-242,128),S::clock+up(171),59};
        case 3:return {S::quad-N*40+up(2.4f),S::northWing+E*22+up(63),66};
        case 4:return {world(7,-1840,7.5f),world(-18,-1680,76),64};
        case 5:return {world(150,-720,79),world(20,-400,169),59};
        case 6:return {world(-656,-2290,90),world(-126,-1162,550),63};
        case 7:return {world(-656,-2290,90),world(-656,-1290,780),36};
        default:return {world(-656,-2290,90),world(-1186,-3418,550),63};
    }
}
inline void start(int mode=3,int clouds=2){
    rain::enable(1450,moisture,true,true,true,true,true,1.f,mode,clouds);
}
inline void plates(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);waterSettings(2,-1);
    for(int mode=3;mode>=(quick?3:0);mode--){
        start(mode,0);
        for(int j=0;j<int(std::size(times));j++){
            if(quick&&j!=2)continue;
            float t=times[j];rain::fixedMinute=t;
            for(int id=0;id<starCount;id++){
                auto path=dir/(std::to_wstring(id)+L"_"+std::to_wstring(j)+L"_"+std::to_wstring(mode)+L".png");
                shoot(lens(id),w,w*9/16,spp,1,t,path.wstring());
                rain::Take{1450,moisture,t,t,1,lens(id),true,true,true,true,true,mode,0}.write(path.replace_extension(L".rain"));
            }
        }
    }
}
inline void cloudPlates(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);waterSettings(2,-1);
    for(int q=2;q>=(quick?2:0);q--){
        start(3,q);
        for(int j=0;j<int(std::size(cloudTimes));j++){
            float t=cloudTimes[j];rain::fixedMinute=t;
            for(int id=0;id<count;id++){
                auto path=dir/(std::to_wstring(id)+L"_"+std::to_wstring(j)+L"_"+std::to_wstring(q)+L".png");
                shoot(lens(id),w,w*9/16,spp,1,t,path.wstring());
                rain::Take{1450,moisture,t,t,1,lens(id),true,true,true,true,true,3,q}.write(path.replace_extension(L".rain"));
            }
        }
    }
}
inline void report(){
    start();
    for(float t:{25.f,65.f,84.f,87.f,88.f,89.f,89.25f,90.f,91.f,92.f,93.f,105.f}){
        rain::fixedMinute=t;
        draw(lens(0),16,9,1,t,0,true,nullptr);
        for(int i=0;i<starCount;i++){
            float s[6];nocturne::census(lens(i).eye,s);
            printf("STARS %.2f %d %.5f %.0f %.0f %.0f %.5f %.5f\n",t,i,s[0],s[1],s[2],s[3],s[4],s[5]);
        }
    }
}
inline Camera glide(float u){
    auto c=lens(4);c.eye+=V(1.4f,.14f,3.2f)*(u-.5f);return c;
}
// Weather time drives the disappearance. Wind is a separate clock, so
// the same sky can be photographed again from a different street.
inline void film(int frames,int w,int spp,const std::filesystem::path& dir,bool fixed,bool clouds=false){
    if(frames<2||frames>(fixed?2880:300))throw std::runtime_error("Check stargazing frame count");
    avenue::output(w,spp,dir);waterSettings(2,-1);
    struct Cut {int view;float from,to;V travel;};
    const Cut cuts[]={
        {0,63,66,{.46f,.18f,1.16f}},
        {1,66,69,{-1.64f,.29f,-.48f}},
        {5,69,72,{8,3,6}},
        {3,72,75,{1.62f,.39f,1.7f}},
        {2,75,78,{9,2,1}},
        {4,78,81,{1.4f,.14f,3.2f}},
        {6,82,88,{14,1,2}},
        {7,88,93,{}}
    };
    const Cut overcast[]={
        {1,23,26,{-1.64f,.29f,-.48f}},
        {5,27,30,{8,3,6}},
        {6,32,35,{}},
        {8,32,35,{}},
        {0,56,59,{.46f,.18f,1.16f}},
        {3,60,63,{1.62f,.39f,1.7f}},
        {2,64,67,{9,2,1}},
        {4,87,93,{1.4f,.14f,3.2f}}
    };
    static_assert(std::size(cuts)==std::size(overcast));
    int seq=0;start(3,clouds?2:0);
    for(int i=0;i<(fixed?1:int(std::size(cuts)));i++){
        auto cut=clouds?overcast[i]:cuts[i];
        if(fixed)cut=clouds?Cut{6,20,38,{}}:Cut{4,82,94,{}};
        for(int j=0;j<frames;j++){
            float u=j/float(frames-1);
            auto c=lens(cut.view);
            c.eye+=cut.travel*(u-.5f);
            rain::fixedMinute=cut.from+u*(cut.to-cut.from);
            auto path=dir/(std::to_wstring(seq++)+L".png");
            shoot(c,w,w*9/16,spp,1,cut.from+j/24.f,path.wstring());
        }
    }
}
inline void check(const std::filesystem::path& dir){
    using namespace rain;
    avenue::output(640,3,dir);waterSettings(2,-1);
    auto frame=[](const Take& t){
        t.start();fixedMinute=t.minute;
        std::vector<unsigned> image(640*360);
        for(int i=0;i<3;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==2?image.data():nullptr);
        return image;
    };
    Take test{1450,moisture,times[2],85.5f,1,lens(7),true,true,true,true,true,3};
    auto original=frame(test);
    auto road=model.view.road,air=model.view.air;
    auto same=[&](){
        if(memcmp(road.data(),model.view.road.data(),N*sizeof(rain::Tile))||
           memcmp(air.data(),model.view.air.data(),M*sizeof(rain::Tile))||model.low.sunMinutes!=0)
            throw std::runtime_error("Night sky changed the water or air");
    };
    if(frame(test)!=original)throw std::runtime_error("Unstable star frame");
    float street[6],hill[6];nocturne::census(lens(0).eye,street);nocturne::census(lens(6).eye,hill);
    printf("GLOW clear %.0f street %.0f (%.0f after clouds) hill %.0f (%.0f after clouds) hero %.4f\n",
           street[1],street[2],street[3],hill[2],hill[3],hill[5]);
    if(street[1]!=hill[1]||hill[2]<.89f*hill[1]||street[2]>.5f*hill[2]||
       street[3]>=street[2]||hill[3]>=hill[2]||hill[5]<.97f)
        throw std::runtime_error("Check star contrast");
    auto alt=test;alt.stars=2;
    if(frame(alt)==original)throw std::runtime_error("Missing occultation");
    same();
    alt.camera=lens(0);
    std::vector<unsigned> prev;
    for(int mode:{0,1,2,3}){
        alt.stars=mode;
        auto path=dir/(std::to_wstring(mode)+L".rain");alt.write(path);
        auto read=Take::read(path);
        if(read.stars!=mode)throw std::runtime_error("Stellar flags");
        auto image=frame(alt);same();
        if(image!=frame(read)||((mode==1||mode==2)&&prev==image))
            throw std::runtime_error("Star replay or haze");
        prev=std::move(image);
    }
    alt=test;alt.dusk=.54f;alt.stars=0;auto day=frame(alt);alt.stars=3;
    if(frame(alt)!=day)throw std::runtime_error("Starlight during the day");
    alt=test;alt.minute=25;frame(alt);float cloud[6];nocturne::census(alt.camera.eye,cloud);
    if(cloud[5]>.65f)throw std::runtime_error("Star seen through thick clouds");
    alt.minute=93;
    if(frame(alt)==original)throw std::runtime_error("Seek ignored");
    alt.seed=176;alt.moisture=0;frame(alt);
    if(model.low.incoming!=0)throw std::runtime_error("Rain at zero moisture");
    test.write(dir/L"sky.rain");
    if(frame(Take::read(dir/L"sky.rain"))!=original)throw std::runtime_error("Stored sky drift");
    same();
    // Facing into and away from town from the same hill lets us check
    // cloud illumination without changing local haze, weather, or exposure.
    auto lift=[&](int id,float t){
        Take shot=test;
        shot.camera=lens(id);shot.time=shot.minute=t;
        std::vector<unsigned> image[3];
        for(int q:{0,1,2}){
            shot.clouds=q;image[q]=frame(shot);
            auto path=dir/("cloud_"+std::to_string(id)+"_"+std::to_string(q)+".rain");
            shot.write(path);
            auto read=Take::read(path);
            if(read.clouds!=q||read.stars!=3||frame(read)!=image[q])
                throw std::runtime_error("Cloud take replay");
            if(t==test.minute)same();
        }
        double r=0,g=0,b=0,old=0,now=0;
        constexpr int pixels=640*180;
        for(int i=0;i<pixels;i++){
            auto rgb=[](unsigned p,int shift){return int((p>>shift)&255);};
            auto diff=[&](int shift){return rgb(image[2][i],shift)-rgb(image[1][i],shift);};
            r+=diff(16);g+=diff(8);b+=diff(0);
            old+=rgb(image[0][i],0);now+=rgb(image[2][i],0);
        }
        printf("CLOUDLIFT view=%d t=%.2f red=%.4f green=%.4f blue=%.4f oldBlue=%.4f newBlue=%.4f\n",
            id,t,r/pixels,g/pixels,b/pixels,old/pixels,now/pixels);
        if(old<=now||g<-.1||b<-.1)throw std::runtime_error("Cloud tone");
        return r/pixels;
    };
    double city=lift(6,test.minute),wild=lift(8,test.minute);
    if(city<.25||wild>city*.15||lift(1,25)<1)
        throw std::runtime_error("Cloud illumination did not follow city");
    alt=test;alt.camera=lens(5);alt.moisture=0;
    auto clear=frame(alt);alt.clouds=0;
    if(frame(alt)!=clear)throw std::runtime_error("Illumination without clouds");
    alt=test;alt.stars=1;auto noCity=frame(alt);alt.clouds=1;
    if(frame(alt)!=noCity)throw std::runtime_error("Unexpected source in dark sky");
    alt=test;alt.dusk=.78f;auto twilight=frame(alt);alt.clouds=0;
    if(frame(alt)!=twilight)throw std::runtime_error("Changed sunset");
    if(frame(test)!=original)throw std::runtime_error("Weather or cloud light drifted");
    same();
    printf("CLOUDCHECK PASS city, reverse view, exposure, clear air, sunset, old and new takes\n");
    printf("STARCHECK PASS day, city, hill, clouds, seed, seek, rain, camera, replay, modes\n");
}
inline void bench(bool clouds=false){
    waterSettings(2,-1);
    constexpr int n=31;
    for(int w:{960,1280}){
        int h=w*9/16;
        std::vector<unsigned> image(w*h);
        for(int id=0;id<(clouds?count:starCount);id++){
            double times[2][n];
            for(int pass=0;pass<2;pass++){
                int q=(id+pass)%2;
                auto prepare=steady_clock::now();
                if(clouds)start(3,q*2);
                else start(q*3,0);
                rain::fixedMinute=first;
                draw(lens(id),16,9,1.f,first,0,true,nullptr);
                printf("%sPREP %d %d %d %.3f\n",clouds?"CLOUD":"STAR",w,id,q,millis(prepare));
                for(int j=-8;j<n;j++){
                    auto before=steady_clock::now();
                    draw(lens(id),w,h,1.f,first+(j+8)/24.f,0,w==960,image.data());
                    if(j>=0)times[q][j]=millis(before);
                }
            }
            for(auto& row:times)std::sort(row,row+n);
            printf("%sBENCH %d %d %.3f %.3f %.3f %.3f\n",clouds?"CLOUD":"STAR",w,id,times[0][15],times[1][15],times[0][29],times[1][29]);
        }
    }
}
} // namespace vigil
