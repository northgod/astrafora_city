#pragma once
namespace sunbreak {
constexpr const wchar_t* names[]={L"運河の金縁",L"石橋の積雲",L"時計塔の上",L"西の薄明",L"パン屋の前",L"轍と雲間",L"路肩の木陰",L"軒先の照り返し"};
constexpr int count=int(std::size(names));
constexpr float times[][5]={{32,45,56,65,76},{48,65,78,95,115}};
inline Camera lens(int id){
    switch(id){
        case 0:return clearing::lens(0);
        case 1:return clearing::lens(6);
        case 2:return {{-192,141,720},city::S::clock+up(180),59};
        case 3:return clearing::lens(7);
        case 4:return clearing::lens(4);
        case 5:return rain::look(1);
        case 6:return rain::look(4);
        default:return rain::look(0);
    }
}
inline float light(int id){
    constexpr float cue[]={.759f,.27f,.45f,.835f,.48f,.48f,.48f,.48f};
    return cue[id];
}
constexpr float first=65;
inline void start(int id,int mode=2){
    rain::enable(1450,100,true,true,true,mode>=1,mode>=2,light(id));
}
inline void plates(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);waterSettings(2,-1);
    for(int mode=2;mode>=(quick?2:0);mode--)for(int id=0;id<count;id++){
        start(id,mode);
        for(int j=0;j<5;j++){
            float t=times[id>=4][j];rain::fixedMinute=t;
            auto path=dir/(std::to_wstring(id)+L"_"+std::to_wstring(j)+L"_"+std::to_wstring(mode)+L".png");
            shoot(lens(id),w,w*9/16,spp,light(id),t,path.wstring());
            rain::Take{1450,100,t,t,light(id),lens(id),true,true,true,mode>=1,mode>=2}.write(path.replace_extension(L".rain"));
        }
    }
}
inline void report(){
    using namespace rain;
    for(int mode:{1,2}){
        start(4,mode);
        for(int t=0;t<=120;t++){
            model.seek(float(t));
            auto& s=t==120?model.high:model.low;
            auto m=inspect(s);
            double shadow=0,sunny=0;int ns=0,nl=0;
            for(int k=0;k<N;k++)if(model.solar&&model.stone[k].roof<.01f){
                if(model.receivers[k].open>.95f){sunny+=s.road[k].pores;nl++;}
                if(model.receivers[k].open<.05f){shadow+=s.road[k].pores;ns++;}
            }
            printf("SUN %d %d %.5f %.5f %.5f %.3f %.3f %.3f %.3f %.3f %d %d\n",mode,t,
                skyCell(s.air.data(),world(0,10)).b,m.wet,m.water,m.area,
                mode==2&&t<120?model.through(N/2+W/2):0,s.sunMinutes,nl?sunny/nl:0,ns?shadow/ns:0,nl,ns);
        }
    }
}
// Eight three-second shots or one fixed observation. A cue describes
// one entire shower. Advancing the wind clock never changes the solar dose.
inline void film(int frames,int w,int spp,const std::filesystem::path& dir,bool fixed){
    if(frames<2||frames>(fixed?2880:300))throw std::runtime_error("Check sunbreak frame count");
    avenue::output(w,spp,dir);waterSettings(2,-1);
    struct Cut {int view;float from,to;V travel;};
    const Cut cuts[]={
        {4,43,47,{.07f,.09f,.52f}},
        {2,54,59,{8,4,6}},
        {1,62,66,{1.48f,.57f,-.83f}},
        {5,69,74,{.18f,.06f,.69f}},
        {6,77,86,{.12f,.075f,.52f}},
        {7,90,96,{.67f,.12f,-.35f}},
        {0,43,47,{-2.35f,.48f,.64f}},
        {3,62,67,{-2,1.1f,.46f}}
    };
    int seq=0;
    for(int i=0;i<(fixed?1:int(std::size(cuts)));i++){
        auto cut=fixed?Cut{6,56,100,V()}:cuts[i];
        start(cut.view);
        for(int j=0;j<frames;j++){
            float u=j/float(frames-1);
            auto c=lens(cut.view);
            c.eye+=cut.travel*(u-.5f);
            rain::fixedMinute=cut.from+u*(cut.to-cut.from);
            auto path=dir/(std::to_wstring(seq++)+L".png");
            shoot(c,w,w*9/16,spp,light(cut.view),cut.from+j/24.f,path.wstring());
        }
    }
}
// Hold every input except the cloud shape fixed. The two histories must
// receive exactly the same rain, yet retain different amounts of water.
inline void check(const std::filesystem::path& dir){
    using namespace rain;
    avenue::output(640,3,dir);waterSettings(2,-1);
    auto frame=[](const Take& t){
        t.start();fixedMinute=t.minute;
        std::vector<unsigned> image(640*360);
        for(int i=0;i<3;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==2?image.data():nullptr);
        return image;
    };
    Take test{1450,100,95,10.25f,light(4),lens(6),true,true,true,true,true};
    test.write(dir/L"sun.rain");
    auto original=frame(test);
    auto road=model.view.road,air=model.view.air;
    double dose=model.low.sunMinutes,incoming=model.low.incoming;
    auto wet=inspect(model.low);
    auto same=[&](){
        if(memcmp(road.data(),model.view.road.data(),N*sizeof(rain::Tile))||
           memcmp(air.data(),model.view.air.data(),M*sizeof(rain::Tile))||model.low.sunMinutes!=dose)
            throw std::runtime_error("Water history drifted");
    };
    auto rainOnly=[&](){
        if(model.low.incoming!=incoming)throw std::runtime_error("Rain input changed");
        for(int k=0;k<M;k++){
            auto b=model.view.air[k];
            if(b.a!=air[k].a||b.b!=air[k].b)throw std::runtime_error("Forecast changed");
        }
    };
    if(frame(test)!=original)throw std::runtime_error("Solar frame unstable");
    Take alt=test;alt.camera=lens(1);alt.time+=9;
    if(frame(alt)==original)throw std::runtime_error("Alternate camera ignored");
    same();
    alt=test;alt.minute=112;frame(alt);alt.minute=29.25f;frame(alt);
    if(frame(test)!=original)throw std::runtime_error("Seek altered solar frame");
    same();
    alt=test;alt.art=false;frame(alt);rainOnly();
    double diff=0,largest=0;int index=0;
    for(int k=0;k<N;k++){
        double delta=fabs(road[k].pores-model.view.road[k].pores);
        diff+=delta;
        if(delta>largest){largest=delta;index=k;}
    }
    auto other=inspect(model.low);
    printf("SHAPE at %.2f min received=%.6f meanOpenMinutes %.5f -> %.5f meanPores %.5f -> %.5f absolute=%.5f mm peak=%.5f cell=%d pores=%.5f -> %.5f mm\n",
        test.minute,incoming/N,model.low.sunMinutes,dose,other.wet,wet.wet,diff/N,largest,index,model.view.road[index].pores,road[index].pores);
    if(diff/N<.001||model.low.sunMinutes==dose)throw std::runtime_error("Cloud shape did not reach the road");
    alt=test;alt.dry=false;
    if(frame(alt)==original)throw std::runtime_error("Drying switch invisible");
    rainOnly();
    auto control=model.view.road;alt.art=false;frame(alt);rainOnly();
    if(memcmp(control.data(),model.view.road.data(),N*sizeof(rain::Tile)))throw std::runtime_error("Art-only switch changed water");
    alt=test;alt.dusk=.99f;frame(alt);rainOnly();
    if(model.low.sunMinutes!=0||inspect(model.low).wet<=wet.wet)throw std::runtime_error("Twilight drying");
    // Switch lighting through draw(), as in the viewer, without calling enable().
    draw(test.camera,16,9,test.dusk,test.time,0,true,nullptr);same();
    alt=test;alt.seed=19;frame(alt);
    if(model.low.incoming==incoming)throw std::runtime_error("Seed ignored");
    alt.moisture=0;frame(alt);
    auto dry=inspect(model.low);
    if(model.low.incoming!=0||dry.water!=0||dry.wet!=0)throw std::runtime_error("Water from dry sky");
    if(frame(Take::read(dir/L"sun.rain"))!=original)throw std::runtime_error("Saved solar take drifted");
    same();
    for(int mask=0;mask<16;mask++){
        alt=test;alt.leaves=mask&1;alt.spray=mask&2;alt.art=mask&4;alt.dry=mask&8;
        auto path=dir/(std::to_wstring(mask)+L".rain");alt.write(path);auto read=Take::read(path);
        if(!read.light||alt.leaves!=read.leaves||alt.spray!=read.spray||alt.art!=read.art||alt.dry!=read.dry)
            throw std::runtime_error("Solar take flags");
    }
    double error=0;float worst=0,full=0,lightest=0,darkest=1;int rays=0;
    for(int id:{4,0,1}){
        start(id);
        for(int t=32;t<120;t+=2){
            fixedMinute=float(t);
            draw(lens(id),16,9,light(id),fixedMinute,0,true,nullptr);
            for(int k:{W*50+12,N/2+W/2,N-W*60-8}){
                float value[2];breaks::skyProbe(city::on(model.stone[k].p)+up(.055f),value);
                float historical=model.through(k);
                if(!(historical>=0&&historical<=1.00001f))throw std::runtime_error("Solar range");
                lightest=fmaxf(historical,lightest);darkest=fminf(historical,darkest);
                full=fmaxf(full,fabsf(historical-value[0]));
                float delta=fabsf(historical-value[1]);error+=delta;worst=fmaxf(worst,delta);rays++;
            }
        }
    }
    printf("SUNCHECK rays=%d min=%.6f max=%.6f vsDisplayed=%.6f vsDenseMean=%.6f vsDensePeak=%.6f\n",
        rays,darkest,lightest,full,error/rays,worst);
    if(darkest>.1f||lightest<.9f||full>.005f||error/rays>.04||worst>.33f)
        throw std::runtime_error("Solar field mismatch");
    printf("SUNCHECK PASS shape, water balance, light, shade, rain, seek, camera, replay, seed, dry air, projection\n");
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
                auto prepare=steady_clock::now();
                start(id,q*2);
                draw(lens(id),16,9,light(id),first,0,true,nullptr);
                printf("SUNPREP %d %d %d %.3f\n",w,id,q,millis(prepare));
                for(int j=-8;j<n;j++){
                    auto before=steady_clock::now();
                    draw(lens(id),w,h,light(id),first+(j+8)/24.f,0,w==960,image.data());
                    if(j>=0)times[q][j]=millis(before);
                }
            }
            for(auto& row:times)std::sort(row,row+n);
            printf("SUNBENCH %d %d %.3f %.3f %.3f %.3f\n",w,id,times[0][15],times[1][15],times[0][29],times[1][29]);
        }
    }
}
} // namespace sunbreak
