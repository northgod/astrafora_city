#pragma once
namespace watch {
constexpr int infirmary=7,stones=8,town=9,count=10;
inline Camera lens(int id){
    if(id==infirmary){
        V p=city::S::infirmary-city::E*8;
        return {p-city::E*19+city::N*10+up(3.4f),p-city::N*2+up(8.75f),45};
    }
    if(id==3)return rain::lane({-1,.95f,-6},{-7.34f,1.72f,.7f},49);
    if(id==stones)return rain::look(0);
    if(id==town)return vigil::lens(5);
    return daybook::lens(id);
}
inline rain::Take shot(int view,double day,double hour){
    auto t=daybook::shot(0,day,hour);
    t.camera=lens(view);t.observation.living=true;return t;
}
inline rain::Tile here(V p){
    return rain::skyCell(rain::forecast::sky.exposed.water.air.data(),p);
}
inline void book(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);
    constexpr double hours[]={17.5,18.5,20.5,22.5,23.5,24,25,26.75,27.5,28.25,29.25,30.25,31.5,33,36};
    for(double h:hours){
        if(quick&&h!=18.5&&h!=26.75&&h!=28.25&&h!=30.25&&h!=33)continue;
        for(int id:{0,infirmary,3,stones,town}){
            auto t=shot(id,astro::autumn,h);
            daybook::plate(t,w,spp,dir/(std::to_wstring(id)+L"_"+std::to_wstring(int(h*60))));
        }
    }
    // A matched pair per location. Only the household schedules and their light change.
    for(int id:{0,infirmary,3,stones,town})for(int i=0;i<2;i++){
        auto t=shot(id,astro::autumn,26.75);
        t.observation.living=t.observation.hold=i!=0;
        daybook::plate(t,w,spp,dir/(L"match_"+std::to_wstring(id)+L"_"+std::to_wstring(i)));
    }
    if(!quick)for(int day=1;day<=7;day++)for(int id:{0,1,stones}){
        auto t=shot(id,astro::autumn+day,6.25);
        daybook::plate(t,w,spp,dir/(L"dawn_"+std::to_wstring(day)+L"_"+std::to_wstring(id)));
    }
}
inline void film(int id,int frames,int w,int spp,const std::filesystem::path& dir){
    if(id<0||id>=count||frames<2||frames>5760)throw std::runtime_error("Use camera 0..9 and 2..5760 frames");
    avenue::output(w,spp,dir);
    auto t=shot(id,astro::autumn,17.5);
    daybook::prepare(t);
    for(int j=0;j<frames;j++){
        auto s=t;s.observation.advance(18.*j/frames);s.time+=j/24.f;
        rain::skyClock=s.observation;
        auto path=dir/std::to_wstring(j);
        shoot(s.camera,w,w*9/16,spp,s.dusk,s.time,path.replace_extension(L".png").wstring());
        if(j%std::max(1,frames/18)==0)s.write(path.replace_extension(L".rain"));
    }
}
// Matched 1280-wide shots, with time moving through two forecast knots.
// A second pass isolates the cost of the new hours with the weather held.
inline void bench(){
    std::vector<unsigned> pixels(1280*720);
    for(int id:{0,3,infirmary,stones}){
        double ms[3][41];
        for(int pass=0;pass<3;pass++){
            int q=(id+pass)%3;
            auto t=shot(id,astro::autumn,2.65);
            t.observation.living=q>0;t.observation.hold=q==1;
            daybook::prepare(t);
            for(int i=-9;i<41;i++){
                rain::skyClock.hour=2.65+.005*i;
                auto start=steady_clock::now();
                draw(t.camera,1280,720,t.dusk,84+i*.025f,0,false,pixels.data());
                if(i>=0)ms[q][i]=millis(start);
            }
            std::sort(ms[q],ms[q]+41);
        }
        printf("WATCHBENCH %d %.3f %.3f %.3f %.3f %.3f %.3f\n",id,ms[0][20],ms[1][20],ms[2][20],ms[0][38],ms[1][38],ms[2][38]);
    }
}
inline void check(const std::filesystem::path& dir){
    using namespace rain;
    avenue::output(640,4,dir);
    auto require=[](bool ok,const char* why){if(!ok)throw std::runtime_error(why);};
    for(auto& h:city::properties)for(float hour:{0.f,1.f,2.f,3.f,3.44f,23.98f})
        for(float room:{0.f,.5f,1.f})
            require(astro::occupied(hour,room,h.lot,h.trade,room)==0,"Occupied home after midnight");
    require(astro::occupied(4.5f,.5f,.5f,0,.5f)==1&&astro::occupied(4.5f,.5f,.5f,-1,.5f)==0,"Baker's shift");
    Field field{};
    V lamp=city::infirmaryLamp;
    field.postX=lamp.x;field.postY=lamp.y;field.postZ=lamp.z;
    int lit=0;
    for(auto& tr:street->tris)if(tr.mat.mode==Glass){
        V p=tr.a+(tr.e+tr.f)/3;
        if(field.onWatch(p))++lit;
    }
    require(lit==13,"Missing or ambiguous duty window");
    printf("WATCH %zu properties asleep, %d duty glass triangles\n",city::properties.size(),lit);
    auto take=shot(stones,astro::autumn,17.5);
    daybook::prepare(take);model.seek(take.minute);
    forecast::Passage recipe{take.seed,take.moisture,take.minute,take.art,take.dry,take.minute*model.wind/.267f};
    std::ofstream out(dir/L"week.csv");
    out<<"hours,rain_mm_h,puddle_mm,pores_mm,damp_fraction,canal_mist,cloud\n";
    auto sample=[&](double h)->const forecast::Snapshot& {
        auto t=take.observation;t.advance(h-17.5);
        return forecast::sky.seek(t,recipe);
    };
    auto same=[](const State& a,const State& b){
        auto eq=[](rain::Tile x,rain::Tile y){return x.water==y.water&&x.pores==y.pores&&x.a==y.a&&x.b==y.b;};
        return std::equal(a.road.begin(),a.road.end(),b.road.begin(),eq)&&std::equal(a.air.begin(),a.air.end(),b.air.begin(),eq)
            &&std::equal(a.roof,a.roof+8,b.roof);
    };
    double maximum=0;int wet=0,dry=0;
    bool vivid=false;
    std::vector<std::pair<double,State>> saved;
    for(int i=0;i<=1680;i++){
        double h=17.5+i*.1;
        const auto& f=sample(h);
        auto a=here(world(0,8));
        double liquid=0,damp=0;int moist=0;
        for(const auto& q:f.water.road){
            require(q.water>=0&&q.water<=5.801f&&q.pores>=0&&q.pores<=2,"Road water out of bounds");
            liquid+=q.water;damp+=q.pores;moist+=q.pores+q.water>.05f;
        }
        for(const auto& q:f.water.air)require(q.water>=0&&q.pores>=0&&q.b>=0,"Invalid regional water");
        maximum=std::max(maximum,liquid/N);
        out<<h<<','<<a.b<<','<<liquid/N<<','<<damp/N<<','<<double(moist)/N<<','<<f.mist<<','<<a.a<<'\n';
        if(i%240==125||i%240==190||i==85)
            printf("WEATHER %g h, %.3f mm/h, %.3f free, %.3f retained, %.1f%% damp, mist %.3f\n",
                h,a.b,liquid/N,damp/N,100.*moist/N,f.mist);
        wet+=a.b<.01f&&damp/N>.15;dry+=a.b==0&&damp==0;
        if(i==125)vivid=a.b==0&&damp/N>.25&&liquid>0;
        if(i==165)require(vivid&&damp/N<.01,"First morning did not dry after a wet dawn");
        if(i%240==125||i%240==124||i==85||i==170||i==411)saved.emplace_back(h,f.water);
    }
    out.close();require(bool(out)&&wet&&dry&&maximum>.05,"Missing wet or dry phase");
    for(auto it=saved.rbegin();it!=saved.rend();++it){
        forecast::sky.ready=false;
        if(!same(sample(it->first).water,it->second)){
            auto& s=forecast::sky.exposed.water;
            const auto& ref=it->second;
            auto diff=[](const std::vector<rain::Tile>& a,const std::vector<rain::Tile>& b){
                float peak[4]={};
                for(size_t k=0;k<a.size();++k){
                    float d[]={a[k].pores-b[k].pores,a[k].water-b[k].water,a[k].a-b[k].a,a[k].b-b[k].b};
                    for(int i=0;i<4;i++)peak[i]=fmaxf(peak[i],fabsf(d[i]));
                }
                printf("DELTA %.9f %.9f %.9f %.9f\n",peak[0],peak[1],peak[2],peak[3]);
            };
            printf("SEEK %.2f\n",it->first);diff(s.air,ref.air);diff(s.road,ref.road);
            throw std::runtime_error("Direct seek disagrees with playback");
        }
    }
    auto midnight=sample(24-1.e-7).water;
    const auto& after=sample(24+1.e-7).water;
    for(int k=0;k<N;k++)require(fabsf(midnight.road[k].pores-after.road[k].pores)<.0001f,"Midnight jump");
    // Independent of the sky last visible to the camera, including
    // the optional non-painted cloud volume and a jump to another season.
    recipe.painted=false;
    auto natural=sample(108.5).water;
    forecast::sky.ready=false;
    require(same(sample(108.5).water,natural),"Cloud history");
    recipe.painted=true;recipe.moisture=160;
    auto peak=sample(126).water;sample(114);
    require(same(sample(126).water,peak),"High humidity history");
    recipe.moisture=0;
    const auto& clear=sample(26.75).water;
    for(auto q:clear.road)require(q.water==0&&q.pores==0,"Rain without moisture");
    auto capture=[](rain::Take t){
        daybook::prepare(t);std::vector<unsigned> pixels(640*360);
        for(int i=0;i<4;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==3?pixels.data():nullptr);
        return pixels;
    };
    auto t=shot(stones,astro::autumn,26.75);
    auto first=capture(t);auto file=dir/L"wet.rain";t.write(file);
    t.observation.hold=true;t.write(dir/L"held.rain");
    require(first!=capture(Take::read(dir/L"held.rain")),"Frozen weather ignored");
    capture(daybook::shot(0,astro::autumn,19));
    require(first==capture(Take::read(file)),"Weather replay failed");
    printf("WATCHCHECK PASS 7 days, %zu seeks, %d damp after rain, %d dry, peak %.3f mm, overnight, exact replay\n",
           saved.size(),wet,dry,maximum);
}
} // namespace watch
