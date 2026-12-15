#pragma once
namespace autumn {
using rain::lane;
constexpr const wchar_t* names[]={L"パン屋の前",L"石の継ぎ目",L"雨樋の下",L"花鉢の根元",L"流れの行方",L"夕暮れの通り",L"喫茶店",L"並木からの風"};
constexpr int count=int(std::size(names));
inline Camera shot(int i){
    switch(i){
        case 0:return lane({-2.38f,.44f,4.02f},{-6.29f,.84f,-.24f},55);
        case 1:return lane({-3.47f,.56f,2.94f},{-4.04f,.027f,2.02f},41);
        case 2:return city::downspout();
        case 3:return lane({-5.06f,.39f,3.66f},{-5.65f,.082f,5.06f},49);
        case 4:return lane({-3.68f,.38f,-1.18f},{-4.01f,.031f,2.08f},42);
        case 5:return lane({-3.49f,.45f,31.65f},{-4.10f,.034f,33.44f},43);
        case 6:return rain::look(0);
        default:return lane({.04f,.86f,2.49f},{-1.28f,1.68f,14.08f},45);
    }
}
inline float light(int i){return i==1||i==2?.49f:i==3?.73f:i==7?.36f:.83f;}
inline void start(bool on,unsigned seed=1450,int humidity=100){rain::enable(seed,humidity,on);}
inline void plates(int w,int spp,const std::filesystem::path& folder,bool quick){
    avenue::output(w,spp,folder);
    for(bool on:{true,false}){
        if(quick&&!on)break;
        start(on);
        constexpr float times[]={5,25,36,70,116};
        for(int j=0;j<5;j++){
            if(quick&&j!=2&&j!=3)continue;
            for(int i=0;i<count;i++){
                auto path=folder/(std::to_wstring(i)+L"_"+std::to_wstring(j)+(on?L"_on.png":L"_off.png"));
                shoot(shot(i),w,w*9/16,spp,light(i),times[j],path.wstring());
                rain::Take{1450,100,times[j],times[j],light(i),shot(i),on}.write(path.replace_extension(L".rain"));
            }
        }
    }
}
inline void sequence(int frames,int w,int spp,const std::filesystem::path& dir){
    if(frames<2||frames>300)throw std::runtime_error("Use 2..300 frames per shot");
    avenue::output(w,spp,dir);start(true);
    constexpr int spots[]={0,7,2,4,5,1,0};
    constexpr float begin[]={2,12,23,28,34,44,70};
    constexpr float end[]={6,16,27,32,38,48,86};
    for(int i=0;i<int(std::size(spots));i++)for(int j=0;j<frames;j++){
        int n=spots[i];float s=j/float(frames-1);
        rain::fixedMinute=begin[i]+(end[i]-begin[i])*s;
        auto path=dir/(std::to_wstring(i*frames+j)+L".png");
        shoot(shot(n),w,w*9/16,spp,light(n),begin[i]+j/24.f,path.wstring());
    }
}
// One lens, the shower from the first gusts to the last trickle.
inline void watch(int frames,int w,int spp,const std::filesystem::path& dir){
    if(frames<2||frames>2880)throw std::runtime_error("Use 2..2880 frames");
    avenue::output(w,spp,dir);start(true);
    for(int j=0;j<frames;j++){
        rain::fixedMinute=2.f+68.f*j/(frames-1);
        auto path=dir/(std::to_wstring(j)+L".png");
        shoot(shot(0),w,w*9/16,spp,light(0),j/24.f,path.wstring());
    }
}
inline void check(const std::filesystem::path& dir){
    using namespace rain;
    avenue::output(640,3,dir);start(true);
    printf("FALL sources=%d contacts=%zu\n",drift::lane.crowns,drift::lane.obstacles.size());
    double highest=0,mark=0;
    std::vector<rain::Tile> water;
    bool flowed=false,trapped=false;
    for(float t:{0.f,5.f,15.f,25.f,30.f,36.f,40.f,50.f,70.f,90.f,116.f,120.f}){
        model.seek(t);auto& s=t==rain::duration?model.high:model.low;
        inspect(s);
        int air=0,free=0,floating=0,grates=0,pots=0,stuck=0,lost=0;
        float travel=0;int k=0;
        for(auto& q:s.litter.leaves){
            auto& cfg=drift::lane.cuts[k++];
            if(cfg.release>t)continue;
            if(!std::isfinite(len(q.p)+q.travel+q.roll)||q.wet<0||q.wet>1)throw std::runtime_error("Invalid leaf state");
            if(!drift::within(q.p)){lost++;continue;}
            if(q.p.y>0)air++;
            else if(q.caught==8)pots++;
            else if(q.caught>=0)grates++;
            else if(q.afloat>.32f)floating++;
            else if(q.wet>.6f)stuck++;
            else free++;
            travel+=q.travel;
        }
        printf("FALL %.0f air=%d dry=%d stuck=%d floating=%d grate=%d pots=%d gone=%d travel=%.3f slots",t,air,free,stuck,floating,grates,pots,lost,travel);
        for(float v:s.litter.trapped)printf(" %.2f",v);
        printf("\n");
        if(t==36){
            highest=travel;mark=inspect(s).water;water=s.road;
            flowed=floating>0&&air>0&&stuck>0;
        }
        if(t==70)trapped=grates>0&&pots>0;
    }
    auto view=Take{1450,100,36.125f,26.125f,light(1),shot(1),true};
    view.write(dir/L"moment.rain");
    auto render=[](Take take){
        start(take.leaves,take.seed,take.moisture);fixedMinute=take.minute;
        std::vector<unsigned> rgb(640*360);
        for(int i=0;i<3;i++)draw(take.camera,640,360,take.dusk,take.time,i,false,i==2?rgb.data():nullptr);
        return rgb;
    };
    auto reference=render(view);auto original=model.low.litter;
    view.camera=shot(4);auto alt=render(view);
    if(alt==reference)throw std::runtime_error("Camera switch");
    view.camera=shot(1);view.minute=99;render(view);view.minute=36.125f;
    if(render(view)!=reference)throw std::runtime_error("Seek mismatch");
    view.leaves=false;
    auto without=render(view);
    double bare=inspect(model.low).water;
    printf("FALL feedback %.7f mm\n",mark-bare);
    float change=0;
    for(int i=0;i<N;i++)change=fmaxf(change,water[i].water-model.low.road[i].water);
    printf("FALL deepest change %.6f mm\n",change);
    if(!flowed||!trapped||without==reference||highest<=0||!(mark>bare)||!(change>.01f))
        throw std::runtime_error("No leaf response");
    view.leaves=true;view.moisture=0;view.minute=70;render(view);
    for(auto& q:model.low.litter.leaves)if(q.wet||q.travel||q.afloat)throw std::runtime_error("Dry weather moved water");
    if(render(Take::read(dir/L"moment.rain"))!=reference)throw std::runtime_error("Reload mismatch");
    for(int i=0;i<drift::number;i++){
        auto& x=model.low.litter.leaves[i];auto& y=original.leaves[i];
        if(len(x.p-y.p)||x.angle!=y.angle||x.wet!=y.wet||x.caught!=y.caught)throw std::runtime_error("Journey mismatch");
    }
    printf("FALL PASS replay, coordinates, zero moisture, runoff, obstruction, camera and visibility\n");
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
                    draw(shot(id),w,h,light(id),35+(j+8)/24.f,0,w==960,image.data());
                    if(j>=0)times[q][j]=millis(before);
                }
            }
            for(auto& row:times)std::sort(row,row+n);
            printf("FALLBENCH %d %d %.3f %.3f %.3f %.3f\n",w,id,times[0][15],times[1][15],times[0][29],times[1][29]);
        }
    }
}
// Provisional street-side marks for the shared character project. The
// point is the midpoint between soles. No character file is a dependency.
inline void doorways(const Mesh& mesh,const std::filesystem::path& dest){
    if(std::filesystem::exists(dest)||previousTown)throw std::runtime_error("Use a new marks file and the current city");
    std::ostringstream rows;
    rows<<"shop,ground_x_m,ground_y_m,ground_z_m,face_x,face_y,face_z,door_x_m,door_y_m,door_z_m\n"<<std::fixed<<std::setprecision(6);
    const char* ids[]={"bakery","milk_cafe","smith","guild","kitchen","bindery","remedies","flowers","orrery"};
    static_assert(std::size(ids)==city::Trades);
    for(int i=0;i<city::Trades;i++){
        auto b=city::heroFront[i];V door=b.pt(-.328f*b.width,0,.34f);
        bool placed=false;
        for(float forward:{1.06f,1.38f,1.71f,2.04f,2.46f,2.87f,3.31f}){
            V p=city::on(door+b.f*forward);
            float d=0;
            if(mesh.clear(p+up(.045f),p-up(.045f),d)||fabsf(d-.045f)>.022f)continue;
            bool clear=mesh.clear(p+up(.039f),p+up(1.95f),d);
            for(int k=0;k<8&&clear;k++){
                V q=p+disk(k*tau/8)*.29f;
                clear=mesh.clear(q+up(.055f),q+up(1.95f),d);
            }
            if(!clear)continue;
            rows<<ids[i];
            for(V v:{p,-b.f,door})rows<<','<<v.x<<','<<v.y<<','<<v.z;
            rows<<'\n';placed=true;break;
        }
        if(!placed)throw std::runtime_error(std::string("Occupied doorway: ")+ids[i]);
    }
    std::ofstream out(dest,std::ios::binary);out<<rows.str();out.close();
    if(!out)throw std::runtime_error("Street marks write failed");
    printf("MARKS PASS %d street locations\n",city::Trades);
}
} // namespace autumn
