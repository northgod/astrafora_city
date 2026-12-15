#pragma once
namespace eaves {
constexpr const wchar_t* names[]={L"銅の雨樋",L"着水の瞬間",L"パン屋の軒先",L"白猫の天幕",L"雨宿り",L"軒下の波紋",L"通学路",L"花屋の雫"};
constexpr int count=int(std::size(names));
inline Camera lens(int id){
    auto& b=city::heroFront[city::Bakery];
    auto& c=city::heroFront[city::MilkCafe];
    auto& h=city::heroFront[city::Flowers];
    float u=b.width*-.5f+.176f;
    switch(id){
        case 0:return {b.pt(u+.83f,.48f,2.02f),b.pt(u+.09f,.13f,.931f),31};
        case 1:return {b.pt(u+.65f,.246f,1.27f),b.pt(u+.04f,.082f,.986f),29};
        case 2:return {b.pt(-2.08f,1.47f,3.29f),b.pt(.014f,2.031f,2.12f),44};
        case 3:return {c.pt(-.91f,1.94f,2.54f),c.pt(-.24f,2.203f,2.094f),31};
        case 4:return {c.pt(-2.84f,1.06f,1.68f),c.pt(.73f,1.35f,2.92f),51};
        case 5:return {b.pt(-2.39f,.46f,2.98f),b.pt(-1.45f,.041f,2.16f),38};
        case 6:return autumn::shot(0);
        default:return {h.pt(3.28f,1.68f,3.02f),h.pt(1.86f,2.17f,2.09f),38};
    }
}
inline float light(int id){return id==0?.59f:id==2||id==7?.36f:.83f;}
inline void start(bool on,unsigned seed=1450,int moisture=100){rain::enable(seed,moisture,true,on);}
constexpr float minutes[]={5,25,36,64,70};
inline void plates(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);
    for(bool on:{true,false}){
        if(quick&&!on)break;
        start(on);
        for(int j=0;j<5;j++){
            if(quick&&j!=1&&j!=2&&j!=3)continue;
            float t=minutes[j];rain::fixedMinute=t;
            for(int i=0;i<count;i++){
                auto path=dir/(std::to_wstring(i)+L"_"+std::to_wstring(j)+(on?L"_on.png":L"_off.png"));
                shoot(lens(i),w,w*9/16,spp,light(i),t,path.wstring());
                rain::Take{1450,100,t,t,light(i),lens(i),true,on}.write(path.replace_extension(L".rain"));
            }
        }
    }
}
inline void report(){
    start(true);
    for(float t:{0.f,5.f,15.f,25.f,30.f,36.f,40.f,45.f,47.f,53.f,60.f,61.f,62.f,63.f,64.f,65.f,66.f,67.f,68.f,69.f,70.f,90.f,120.f}){
        rain::fixedMinute=t;rain::upload(t);
        auto& s=rain::model.view;
        float rate=rain::skyCell(s.air.data(),city::heroFront[city::Bakery].origin).b;
        printf("EAVES %.1f rain=%.4f discharge=%.6f hems=%zu pipes=%d drops=%d crests=%d splash=%d shapes=%zu links=%zu\n",
            t,rate,s.roof[0]*.0041,shower.hems.size(),shower.spouts,shower.airborne,shower.impacts,
            shower.crowns,shower.beads.size(),shower.waves.size());
    }
}
inline void film(int frames,int w,int spp,const std::filesystem::path& dir,bool fixed){
    if(frames<2||frames>(fixed?2880:300))throw std::runtime_error("Check number of frames");
    avenue::output(w,spp,dir);
    start(true);
    if(fixed){
        // Same lamp and composition; the rain returns once before clearing.
        for(int j=0;j<frames;j++){
            float minute=5.f+65.f*j/float(frames-1);
            rain::fixedMinute=minute;
            shoot(lens(0),w,w*9/16,spp,.69f,j/24.f,(dir/(std::to_wstring(j)+L".png")).wstring());
        }
        return;
    }
    struct Cut{int camera;float minute,clock,speed;};
    constexpr Cut cuts[]={{2,19,19,1},{3,25,25,.2f},{0,25,25,.5f},{1,36,36,.2f},
                          {5,36,36,.37f},{4,39,39,1},{0,64,64,1}};
    int seq=0;
    for(auto c:cuts)for(int j=0;j<frames;j++){
        rain::fixedMinute=c.minute;
        auto path=dir/(std::to_wstring(seq++)+L".png");
        shoot(lens(c.camera),w,w*9/16,spp,light(c.camera),c.clock+c.speed*j/24.f,path.wstring());
    }
}
inline void check(const std::filesystem::path& dir){
    avenue::output(640,3,dir);start(true);
    auto frame=[](const rain::Take& t){
        rain::enable(t.seed,t.moisture,t.leaves,t.spray);rain::fixedMinute=t.minute;
        std::vector<unsigned> image(640*360);
        for(int i=0;i<3;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==2?image.data():nullptr);
        return image;
    };
    rain::Take take{1450,100,36.25f,25.125f,light(1),lens(1),true,true};
    auto original=frame(take);
    int cold=shower.contacts;
    if(!cold||original!=frame(take)||shower.contacts!=0)throw std::runtime_error("Flight reuse");
    shower.hems.clear();
    if(original!=frame(take)||cold!=shower.contacts)throw std::runtime_error("Flight reset");
    printf("DRIPCHECK first frame %d contacts, identical warm frame 0\n",cold);
    take.write(dir/L"crest.rain");
    auto& s=rain::model.view;
    auto streetWet=s.road;
    if(shower.hems.size()!=126||shower.spouts!=14||!shower.airborne||!shower.impacts||!shower.crowns)
        throw std::runtime_error("No spray or disconnected canvas");
    for(auto& b:shower.beads)if(!(std::isfinite(len(b.a)+len(b.b))&&b.radius>0&&b.radius<.1f&&b.opacity>0&&b.opacity<=1))
        throw std::runtime_error("Unbounded water detail");
    for(int i=0;i<int(shower.tree.size());i++){
        const auto& b=shower.tree[i];
        if(b.next<=i||b.next>int(shower.tree.size())||b.first>=int(shower.beads.size()))
            throw std::runtime_error("Splash tree");
    }
    auto haveWater=[&](){
        for(int i=0;i<rain::N;i++)if(streetWet[i].water!=s.road[i].water||streetWet[i].pores!=s.road[i].pores)
            throw std::runtime_error("Detail changed stored water");
    };
    // Change only the exposure clock: the shower keeps falling over the
    // same puddle, even while the weather clock is held.
    std::vector<unsigned> advanced(640*360);
    for(int i=0;i<3;i++)draw(take.camera,640,360,take.dusk,take.time+.13f,i,false,i==2?advanced.data():nullptr);
    haveWater();
    if(original==advanced)throw std::runtime_error("Frozen exposure");
    auto alt=take;alt.camera=lens(3);frame(alt);
    alt.minute=96;frame(alt);
    if(!shower.beads.empty()||!shower.waves.empty())throw std::runtime_error("Late shower");
    if(original!=frame(rain::Take::read(dir/L"crest.rain")))throw std::runtime_error("Reload");
    haveWater();
    alt=take;alt.spray=false;
    if(original==frame(alt))throw std::runtime_error("No change from v020");
    haveWater();
    alt=take;alt.moisture=0;
    auto empty=frame(alt);
    if(!shower.beads.empty()||!shower.waves.empty())throw std::runtime_error("Dry spray");
    alt.spray=false;
    if(empty!=frame(alt))throw std::runtime_error("Dry frame mismatch");
    alt=take;alt.leaves=false;
    alt.write(dir/L"leafless.rain");
    auto loaded=rain::Take::read(dir/L"leafless.rain");
    if(!loaded.spray||loaded.leaves)throw std::runtime_error("Recipe flags");
    auto leafless=frame(loaded);
    alt.spray=false;
    if(leafless==frame(alt))throw std::runtime_error("Detail requires leaves");
    alt=take;alt.minute=64;
    frame(alt);
    float rate=rain::skyCell(s.air.data(),city::heroFront[city::Bakery].origin).b;
    if(rate>=.05f||shower.beads.empty()||shower.spouts)throw std::runtime_error("Lingering drops");
    printf("DRIPCHECK after rain %.6f mm/h, %zu shapes\n",rate,shower.beads.size());
    printf("DRIPCHECK PASS independent clocks, same water, dry, residual, no leaves, replay, geometry\n");
}
inline void bench(){
    waterSettings(2,-1);
    constexpr int n=31;
    for(int w:{960,1280}){
        int h=w*9/16;
        std::vector<unsigned> image(w*h);
        for(int id:{0,1,3,5,6}){
            double times[2][n];
            for(int pass=0;pass<2;pass++){
                int q=(id+pass)%2;
                start(q!=0);
                for(int j=-8;j<n;j++){
                    auto before=steady_clock::now();
                    draw(lens(id),w,h,light(id),25+(j+8)/24.f,0,w==960,image.data());
                    if(j>=0)times[q][j]=millis(before);
                }
            }
            for(auto& row:times)std::sort(row,row+n);
            printf("DRIPBENCH %d %d %.3f %.3f %.3f %.3f\n",w,id,times[0][15],times[1][15],times[0][29],times[1][29]);
        }
    }
}
} // namespace eaves
