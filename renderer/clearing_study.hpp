#pragma once
namespace breaks {void skyProbe(V p,float *values);}
namespace clearing {
constexpr const wchar_t* names[]={L"運河の晴れ間",L"時計塔の空",L"屋根を渡る影",L"青い路地",L"光を映す石",L"橋の下の靄",L"石橋の上の雲",L"西の残照"};
constexpr int count=int(std::size(names));
constexpr float minutes[]={25,41,56,65,72};
constexpr float startMinute=64;
inline Camera lens(int id){
    switch(id){
        case 0:return {{-13.5f,3.69f,4},{-71,22,-10},58};
        case 1:return {{-320,137,512},city::S::clock+up(124),47};
        case 2:return {{-43,19,-53},{-12,20.5f,-22},42};
        case 3:return rain::lane({.98f,1.39f,1.47f},{-.13f,5.21f,15.14f},64);
        case 4:return rain::lane({.18f,.25f,4.47f},{-2.36f,.775f,12.06f},56);
        case 5:return city::shots[107].camera;
        case 6:return {{-25,4,6},{45,35,-7},62};
        default:return {{41,13,-6},{-72,35,2},52};
    }
}
inline float light(int id){
    constexpr float key[]={.759f,.68f,.37f,.51f,.58f,.21f,.18f,.839f};
    return key[id];
}
inline void start(bool on){rain::enable(1450,100,true,true,on);}
inline void plates(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);waterSettings(2,-1);
    for(bool on:{true,false}){
        if(!on&&quick)break;
        start(on);
        for(int j=0;j<5;j++){
            float t=minutes[j];rain::fixedMinute=t;
            for(int i=0;i<count;i++){
                auto path=dir/(std::to_wstring(i)+L"_"+std::to_wstring(j)+(on?L"_on.png":L"_off.png"));
                shoot(lens(i),w,w*9/16,spp,light(i),t,path.wstring());
                rain::Take{1450,100,t,t,light(i),lens(i),true,true,on}.write(path.replace_extension(L".rain"));
            }
        }
    }
}
inline void report(){
    start(true);
    for(float t=5;t<=80;t+=1){
        rain::fixedMinute=t;
        for(int id:{0,2,3,5}){
            draw(lens(id),16,9,light(id),t,0,true,nullptr);
            float value[2],roof[2],canal[2];
            breaks::skyProbe(city::S::bakery,value);
            breaks::skyProbe(city::S::bakery+up(14),roof);
            breaks::skyProbe(V(-43,0,3),canal);
            auto s=rain::skyCell(rain::model.view.air.data(),city::S::bakery);
            printf("LIGHT %.0f %d %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f\n",
                t,id,s.b,s.pores,value[0],value[1],roof[0],roof[1],canal[0],canal[1]);
        }
    }
}
inline Camera glide(float u){
    Camera c=lens(0);c.eye+=V(-6,1.25f,1.9f)*(u-.5f);return c;
}
// Eight three-second shots at 24 fps in the standard cut. Weather minutes
// advance independently from the wind and river clock; each lens has its
// own lighting cue. The single-shot study keeps both sun and camera fixed.
inline void film(int frames,int w,int spp,const std::filesystem::path& dir,bool fixed){
    if(frames<2||frames>(fixed?2880:300))throw std::runtime_error("Check sky frame count");
    avenue::output(w,spp,dir);waterSettings(2,-1);start(true);
    struct Cut {int view;float from,to;V travel;};
    const Cut cuts[]={
        {4,27,32,{.12f,.08f,.44f}},
        {3,38,43,{.23f,.12f,.94f}},
        {1,44,50,{16,4,8}},
        {5,51,55,{.60f,.13f,-.24f}},
        {2,55,59,{.73f,.41f,.94f}},
        {6,60,65,{1.35f,.69f,-.93f}},
        {0,65,68,{-2.7f,.32f,.39f}},
        {7,68,74,{-2,1.1f,.44f}}
    };
    int seq=0;
    for(int i=0;i<(fixed?1:int(std::size(cuts)));i++){
        auto cut=fixed?Cut{0,34,73,V()}:cuts[i];
        for(int j=0;j<frames;j++){
            float u=j/float(frames-1),t=cut.from+u*(cut.to-cut.from);
            auto c=lens(cut.view);
            c.eye+=cut.travel*(u-.5f);
            auto sun=light(cut.view);
            if(!fixed&&cut.view==7)sun+=.078f*smooth(0,1,u);
            rain::fixedMinute=t;
            float clock=cut.from+j/24.f;
            auto path=dir/(std::to_wstring(seq++)+L".png");
            shoot(c,w,w*9/16,spp,sun,clock,path.wstring());
        }
    }
}
// Test actual render, weather data and solar visibility in one process.
// Use a dense march on three independent rays to audit the cached light.
inline void check(const std::filesystem::path& dir){
    avenue::output(640,3,dir);waterSettings(2,-1);
    auto frame=[](const rain::Take& t){
        rain::enable(t.seed,t.moisture,t.leaves,t.spray,t.light);
        rain::fixedMinute=t.minute;
        std::vector<unsigned> image(640*360);
        for(int i=0;i<3;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==2?image.data():nullptr);
        return image;
    };
    rain::Take test{1450,100,64.25f,13.625f,light(0),lens(0),true,true,true};
    test.write(dir/L"take.rain");
    auto original=frame(test);
    auto road=rain::model.view.road,air=rain::model.view.air;
    auto water=[&](){
        if(memcmp(air.data(),rain::model.view.air.data(),rain::M*sizeof(rain::Tile))||
           memcmp(road.data(),rain::model.view.road.data(),rain::N*sizeof(rain::Tile)))
            throw std::runtime_error("Optics modified the forecast");
    };
    float first[2],after[2];
    breaks::skyProbe(city::S::bakery,first);
    if(frame(test)!=original)throw std::runtime_error("Fixed sky instability");
    auto alt=test;alt.camera=lens(1);
    if(frame(alt)==original)throw std::runtime_error("Sky camera");
    breaks::skyProbe(city::S::bakery,after);
    if(first[0]!=after[0])throw std::runtime_error("Camera moved the sun shadow");
    water();
    alt=test;alt.light=false;
    if(original==frame(alt))throw std::runtime_error("No change from v021");
    water();
    alt=test;alt.minute=103;alt.dusk=.16f;frame(alt);
    if(original!=frame(rain::Take::read(dir/L"take.rain")))throw std::runtime_error("Sky take changed");
    water();
    alt=test;alt.seed=18;
    if(original==frame(alt))throw std::runtime_error("Sky seed ignored");
    for(bool leaves:{true,false})for(bool spray:{true,false}){
        alt=test;alt.spray=spray;alt.leaves=leaves;
        auto path=dir/(std::to_wstring(2*int(spray)+int(leaves))+L".rain");
        alt.write(path);auto read=rain::Take::read(path);
        if(!read.light||read.leaves!=leaves||read.spray!=spray)throw std::runtime_error("Sky take flags");
    }
    alt=test;alt.moisture=0;frame(alt);
    breaks::skyProbe(city::S::bakery,after);
    if(after[0]!=1||after[1]!=1)throw std::runtime_error("Dry atmosphere");
    start(true);
    float low=1,high=0,gap=0,maximum=0;
    int samples=0;double error=0;
    for(int m=20;m<=78;m+=2){
        rain::fixedMinute=float(m);
        for(int k:{0,1,3,5}){
            draw(lens(k),16,9,light(k),float(m),0,true,nullptr);
            float prev=0;int i=0;
            for(V p:{city::S::bakery,city::S::bakery+up(14),V(-43,0,3)}){
                float value[2];breaks::skyProbe(p,value);
                if(!(value[0]>=0&&value[0]<=1&&value[1]>=0&&value[1]<=1))throw std::runtime_error("Invalid solar visibility");
                low=fminf(low,value[0]);high=fmaxf(high,value[0]);
                if(i++==1)gap=fmaxf(gap,fabsf(value[0]-prev));
                prev=value[0];
                float diff=fabsf(value[1]-value[0]);
                error+=diff;maximum=fmaxf(maximum,diff);++samples;
            }
        }
    }
    printf("SKYCHECK %d rays min=%.6f max=%.6f vertical=%.6f MAE=%.6f worst=%.6f\n",samples,low,high,gap,error/samples,maximum);
    if(low>.05f||high<.92f||gap<.15f||error/samples>.035||maximum>.25f)
        throw std::runtime_error("Cloud projection outside tolerance");
    printf("SKYCHECK PASS sky, shadow, water, alternate seed, dry air, camera independence, rewind, file replay\n");
}
inline void bench(){
    waterSettings(2,-1);
    constexpr int n=31;
    for(int w:{960,1280}){
        int h=w*9/16;
        std::vector<unsigned> image(w*h);
        for(int id=0;id<count;id++){
            double times[2][n];
            for(int pass=0;pass<2;pass++){
                int q=(id+pass)%2;
                start(q!=0);
                for(int j=-8;j<n;j++){
                    auto before=steady_clock::now();
                    draw(lens(id),w,h,light(id),startMinute+(j+8)/24.f,0,w==960,image.data());
                    if(j>=0)times[q][j]=millis(before);
                }
            }
            for(auto& row:times)std::sort(row,row+n);
            printf("SKYBENCH %d %d %.3f %.3f %.3f %.3f\n",w,id,times[0][15],times[1][15],times[0][29],times[1][29]);
        }
    }
}
} // namespace clearing
