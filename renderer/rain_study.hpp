#pragma once
namespace rain {
constexpr const wchar_t* names[]={L"喫茶店の石畳",L"二筋のわだち",L"食堂の灯り",L"パン屋の雨樋",L"通学路の路肩",L"雨雲の行方",L"運河の雨",L"喫茶店の軒先"};
constexpr int views=int(std::size(names));
inline V point(float u,float v,float h){return city::on(world(u,v))+up(h);}
inline Camera lane(V a,V b,float fov){return {point(a.x,a.z,a.y),point(b.x,b.z,b.y),fov};}
inline Camera look(int id){
    switch(id){
        case 0:return lane({-.85f,.54f,6.82f},{-6.32f,.78f,10.61f},51);
        case 1:return lane({.29f,1.67f,1.84f},{.09f,0,7.12f},51);
        case 2:return lane({1.24f,.41f,5.13f},{6.86f,.57f,.38f},50);
        case 3:return city::downspout();
        case 4:return lane({-3.62f,.32f,12.19f},{-4.46f,.12f,15.77f},47);
        case 5:return {{-22,22,-38},{-270,101,-115},54};
        case 6:return city::shots[107].camera;
        default:return windows::look(8).camera;
    }
}
inline float light(int id){return id==5?.36f:id==3||id==1?.54f:id==6?.96f:.836f;}
inline Camera glide(float u){
    auto c=look(0);V d=city::ovenStreet*((u-.5f)*1.62f);
    c.eye+=d;c.look+=d*.36f;return c;
}
inline void reshoot(const std::filesystem::path& recipe,int w,int spp,const std::filesystem::path& dest){
    if(previousTown||w<320||w>3840||w%16||spp<1||spp>256||std::filesystem::exists(dest)||dest.extension()!=L".png")
        throw std::runtime_error("Choose current city, width 320..3840 divisible by 16, 1..256 spp and a new PNG");
    auto t=Take::read(recipe);
    enable(t.seed,t.moisture,t.leaves,t.spray,t.light);fixedMinute=t.minute;waterSettings(2,-1);
    shoot(t.camera,w,w*9/16,spp,t.dusk,t.time,dest.wstring());
}
inline void plates(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);waterSettings(2,-1);
    for(int j=0;j<(quick?1:8);j++){
        constexpr float minutes[]={0,15,25,35,47,70,120,35};
        float t=quick?35:minutes[j];enable(j==7?18:1450);
        for(int i=0;i<views;i++){
            auto path=dir/(std::to_wstring(i)+L"_"+std::to_wstring(j)+L".png");
            shoot(look(i),w,w*9/16,spp,light(i),t,path.wstring());
            Take{model.seed,model.vapour,t,t,light(i),look(i)}.write(path.replace_extension(L".rain"));
        }
    }
}
inline void film(int frames,int w,int spp,const std::filesystem::path& dir){
    if(frames<2||frames>240)throw std::runtime_error("Use 2..240 frames per take");
    avenue::output(w,spp,dir);waterSettings(2,-1);enable();
    constexpr int cameras[]={5,1,3,0,4,2,0};
    constexpr float from[]={1,12,23,27,33,46,54},to[]={19,24,26,30,36,49,120};
    for(int i=0;i<int(std::size(cameras));i++)for(int j=0;j<frames;j++){
        float u=j/float(frames-1),s=smooth(0,1,u);
        int id=cameras[i],num=i*frames+j;
        fixedMinute=from[i]+(to[i]-from[i])*u;
        Camera c=i==3?glide(s):look(id);
        if(i==4||i==5){V slide=city::ovenStreet*((s-.5f)*.63f);c.eye+=slide;c.look+=slide*.32f;}
        shoot(c,w,w*9/16,spp,light(id),from[i]+j/24.f,(dir/(std::to_wstring(num)+L".png")).wstring());
    }
    fixedMinute=-1;
}
struct Stats {double area=0,wet=0,water=0,rut=0,centre=0,gutter=0,covered=0;};
inline Stats inspect(const State& s){
    Stats st;
    double roof=0,retained=0,track=0,high=0,gutter=0,covered=0;
    for(auto val:s.roof)roof+=val;
    for(int k=0;k<N;k++){
        const auto& b=model.stone[k];auto q=s.road[k];
        if(!(q.water>=0&&q.pores>=0&&std::isfinite(q.water+q.pores)))throw std::runtime_error("Unbounded street water");
        retained+=q.water+q.pores;
        st.area+=q.water>=.8f;st.wet+=q.pores;st.water+=q.water;
        if(b.track>.58f){st.rut+=q.water;track++;}
        if(fabsf(across(b.p))<.25f){st.centre+=q.water;high++;}
        if(b.gutter>.58f){st.gutter+=q.water;gutter++;}
        if(b.roof>.99f){st.covered+=q.pores;covered++;}
    }
    double error=s.incoming-s.lost-roof-retained;
    if(fabs(error)>N*.00005)throw std::runtime_error("Water balance failed");
    st.area*=cell*cell;st.water/=N;st.wet/=N;st.rut/=track;st.centre/=high;st.gutter/=gutter;st.covered/=covered;
    printf("BASIN %u %d t=%.2f rate=%.3f mm/h received=%.4f mm pore=%.4f free=%.4f area=%.2f m2 tracks=%.3f centre=%.3f gutter=%.3f shelter=%.3f error=%.9f mm\n",
        model.seed,model.vapour,dt*s.tick,skyCell(s.air.data(),world(0,10.4f)).b,s.incoming/N,st.wet,st.water,st.area,st.rut,st.centre,st.gutter,st.covered,error/N);
    return st;
}
inline void check(const std::filesystem::path& folder){
    avenue::output(640,3,folder);waterSettings(2,-1);
    enable();Stats before,peak,clearing,late;
    for(int t:{0,10,15,20,25,30,35,40,47,54,60,70,85,100,120}){
        model.seek(float(t));auto st=inspect(t==120?model.high:model.low);
        if(t==0)before=st;if(t==35)peak=st;if(t==70)clearing=st;if(t==120)late=st;
    }
    auto take=Take{1450,100,35.125f,11.625f,light(0),look(0)};
    take.write(folder/L"take.rain");
    auto render=[&](Take t){
        enable(t.seed,t.moisture);fixedMinute=t.minute;
        std::vector<unsigned> pixels(640*360);
        for(int j=0;j<3;j++)draw(t.camera,640,360,t.dusk,t.time,j,false,j==2?pixels.data():nullptr);
        return pixels;
    };
    auto first=render(take);
    auto saved=model.view.road;
    take.camera=look(2);auto other=render(take);
    if(other==first||memcmp(saved.data(),model.view.road.data(),N*sizeof(Tile)))throw std::runtime_error("Rain depends on lens");
    take.camera=look(0);take.minute=90;render(take);
    take.minute=35.125f;
    if(render(take)!=first)throw std::runtime_error("Seek changed frame");
    take.seed=18;auto alt=render(take);
    auto weak=inspect(model.low);
    take.moisture=0;take.minute=120;render(take);
    auto dry=inspect(model.high);
    take.seed=8333;take.moisture=160;take.minute=62.375f;render(take);
    inspect(model.low);
    if(skyCell(model.view.air.data(),world(0,9)).b==skyCell(model.view.air.data(),world(0,950)).b)
        throw std::runtime_error("Missing spatial weather gradient");
    auto same=render(Take::read(folder/L"take.rain"));
    if(same!=first||memcmp(saved.data(),model.view.road.data(),N*sizeof(Tile)))throw std::runtime_error("Saved view changed");
    if(!(before.area==0&&peak.area>0&&peak.rut>peak.centre&&peak.area>weak.area&&alt!=first&&
         clearing.area>0&&late.area==0&&peak.wet>peak.covered&&peak.gutter>peak.centre&&late.wet<peak.wet&&dry.area==0&&dry.water==0&&dry.wet==0))
        throw std::runtime_error("Unexpected rain response");
    printf("RAIN PASS camera independence, exact rewind and reload, alternate seed, zero input, balance, ruts, drying\n");
}
inline void bench(){
    enable();waterSettings(2,-1);
    constexpr int count=31;
    for(int w:{960,1280})for(int id:{0,1,4,6}){
        std::vector<unsigned> image(w*w*9/16);double timing[2][count];
        for(int i=-7;i<count;i++)for(int pass=0;pass<2;pass++){
            int q=(i+pass+7)%2;active=q!=0;
            auto start=steady_clock::now();
            draw(look(id),w,w*9/16,light(id),24+(i+7)/24.f+pass*.00001f,0,w==960,image.data());
            if(i>=0)timing[q][i]=millis(start);
        }
        for(auto& a:timing)std::sort(a,a+count);
        printf("RAINBENCH %d %d %.3f %.3f %.3f %.3f\n",w,id,timing[0][15],timing[1][15],timing[0][29],timing[1][29]);
    }
}
} // namespace rain
