#pragma once
namespace city::visitors {
inline constexpr const wchar_t* titles[]={L"石段のイトヨ",L"銀色のブリーク",L"流木の下のオオナマズ",
                                          L"一日一度の狩り　水面",L"一日一度の狩り　水中"};
constexpr int order[]={0,1,2,4,3},duration[]={3,3,3,6,6},total=21;
constexpr float lead=2.76f;
inline int findEvening(){
    // Find a real evening in the calendar, without forcing a second event.
    for(int i=149;i<880;i++){
        auto d=drawFor(i);
        if(d.site||d.second<17*3600||d.second>19*3600)continue;
        auto sky=bakery::town(3,i,d.second/3600.).observation;
        if(astro::orbit(sky).sun.y>.077f)return i;
    }
    throw std::runtime_error("Missing feeding evening");
}
inline int date(){
    static int evening=findEvening();
    return evening;
}
inline Camera lens(int i,float t){
    auto& b=pools[0];
    float u=smooth(-.4f,i<3?3.6f:6.4f,t);
    if(i==0){
        V p=animals[animals.size()-13].home;
        return {p+intake::D*(-.119f+.12f*u)-intake::L*.296f+up(.042f),p+up(.001f),39};
    }
    if(i==1){
        float x=.44f*sinf(.93f*(41+t-.37f)+.235f*sinf((41+t-.37f)*1.83f));
        return {b.at(-.45f+.39f*u,-.51f,-1.12f),b.at(x,-.18f,0),40};
    }
    if(i==2)return {b.at(-.54f+.57f*u,-b.rest+.22f,-1.46f),b.at(1.56f,-b.rest+.063f,0),39};
    if(i==3)return {b.at(-3.78f+.56f*u,1.53f,-3.46f),b.at(.22f,.28f,0),47};
    return {b.at(-1.07f+.82f*u,-.87f,-2.09f),b.at(.55f,-1.22f+.74f*smooth(.43f,2.82f,t)*smooth(4.86f,3.06f,t),0),53};
}
inline auto shot(int i,float t){
    int day=date();
    auto cue=drawFor(day);
    auto a=bakery::town(3,day,i<3?13.69:(cue.second+double(t)-lead)/3600.);
    a.time=41+t;
    a.camera=lens(i,t);
    return a;
}
inline void setup(const rain::Take& a){
    daybook::prepare(a);rain::skyClock=a.observation;
}
inline void film(int width,int spp,const std::wstring& pipe){
    int last=-1;
    intake::renderToPipe(width,spp,pipe,total,[&](float t){
        int j=0;
        while(t>=duration[j]){t-=duration[j];++j;}
        auto a=shot(order[j],t);
        if(last!=j){setup(a);last=j;}
        rain::skyClock=a.observation;
        return a;
    });
}
inline void views(int width,int spp,const std::wstring& name){
    std::filesystem::path out(name);
    if(width<320||width>1920||width%16||spp<1||spp>64||!std::filesystem::create_directory(out))
        throw std::runtime_error("Use --shoalviews width spp new-dir");
    int k=0;
    for(int i=0;i<5;i++){
        for(float t:{.56f,1.63f,2.36f,2.84f,3.11f,3.68f,4.76f,2.84f}){
            if(i<3&&t>2.f)continue;
            auto a=shot(i,t);setup(a);
            shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,(out/(std::to_wstring(k++)+L".png")).wstring());
        }
    }
}
inline void checkBodies(const Mesh& m){
    if(bare)throw std::runtime_error("Use live registry");
    size_t links=0;
    int overlap=0;
    float travel=0,clear=100,crest=-99;
    int at=-1;float moment=0;
    std::vector<int> visits(pools.size(),0);
    int mornings=0,evenings=0;
    for(int d=-300;d<365243;d++){
        auto one=drawFor(d);
        if(one.site<0||one.site>=int(pools.size())||one.second<3600||one.second>=23*3600)
            throw std::runtime_error("Invalid feeding date");
        if(d>=0&&d<365){
            visits[one.site]++;
            if(one.second<43200)mornings++;else evenings++;
        }
        for(double pace:{1.,300.,720.,1800.}){
            auto early=phase(d+.61,(one.second-.25*pace)/3600.,pace);
            auto late=phase(d+.61,(one.second+.25*pace)/3600.,pace);
            if(early.site!=one.site||late.site!=one.site||fabsf(early.age+.25f)>.001f||fabsf(late.age-.25f)>.001f)
                throw std::runtime_error("City timeline mismatch");
        }
    }
    if(!mornings||!evenings||std::find(visits.begin(),visits.end(),0)!=visits.end())
        throw std::runtime_error("Missing first year hunting site or time");
    printf("WELS year one %d morning %d evening %zu sites\n",mornings,evenings,visits.size());
    for(int i=0;i<5;i++){
        auto a=shot(i,0);
        if((i!=3)!=(riverbed::immersion(a.camera.eye)>.03f))throw std::runtime_error("Lens on wrong side of surface");
    }
    for(auto& h:m.hands)if(h.door==tag)++links;
    if(links!=animals.size()*muscles)throw std::runtime_error("Broken fish spine");
    // Measure body joints with a conservative thickness against the bed, including
    // the managed and unmanaged calendars, through the ascent and return.
    Bend bend;
    V fill{};
    for(auto& month:riverbed::history)fill=hi(fill,month.fill);
    for(int i=0;i<int(animals.size());i++){
        auto& a=animals[i];
        auto& b=pools[a.site];
        int frames=a.kind==Wels?192:36;
        for(int frame=0;frame<=frames;frame++){
            float t=-3+10.f*frame/frames;
            bend.swim(a,41+t+lead,{a.site,date(),t});
            if(bend.link[0].hidden)continue;
            if(a.kind==Wels)crest=fmaxf(crest,bend.link[0].point(a.home).y-b.p.y);
            for(int j=0;j<=muscles;j++){
                V q=a.home+b.d*(joint[j]*a.size);
                auto& pose=bend.link[std::min(j,muscles-1)];
                V p=pose.point(q);
                float reach=a.kind==Wels?7.2f:a.kind==Stickle?.25f:2.23f;
                travel=fmaxf(travel,len(p-q)/reach);
                if(j>0&&j<muscles&&len(p-bend.link[j-1].point(q))>.00062f)
                    throw std::runtime_error("Fish spine separated");
                float surface;
                if(island.surface(p,surface)<256)throw std::runtime_error("Animal outside the river");
                if(a.kind!=Wels&&p.y>=surface-.01f)throw std::runtime_error("Unplanned jump");
                if(b.gauge<0)continue;
                riverbed::Lead soil;
                if(!riverbed::survey(riverbed::local(p),soil))throw std::runtime_error("Missing floor");
                float dist=p.y-soil.level(fill)-a.size*(a.kind==Wels?.111f:.16f);
                if(dist<clear){at=i;clear=dist;moment=t;}
                if(dist<0)overlap++;
            }
        }
    }
    printf("WELS ground %.4fm worst animal %d t %.2f strikes %d, travel %.3f crest %.3f\n",clear,at,moment,overlap,travel,crest);
    printf("WELS day %d site %d second %d elapsed at camera %.2f\n",date(),drawFor(date()).site,drawFor(date()).second,lead);
    fflush(stdout);
    if(overlap||travel>1||crest<.025f)throw std::runtime_error("Review wildlife clearance");
}
inline void check(const wchar_t* record){
    // Two pools are within sight of each other. Walk the whole canal at
    // the same instant: the listener can move but the impact cannot.
    for(float dt:{-3.f,.1f,7.f}){
        auto take=shot(4,lead+dt);
        setup(take);
        int witnesses=0;
        V origin=pools[0].p;
        for(int i=0;i<int(pools.size());i++){
            feedingRun::Frame events{};
            boil::fill(pools[i].p,take.time,events);
            int count=0;
            for(int j=0;j<events.count;j++)if(events.events[j].power>2){
                auto& e=events.events[j];
                if(j!=0||len(e.p-origin)>.001f||fabsf(e.age-dt)>.001f||e.seed!=drawFor(date()).seed)
                    throw std::runtime_error("Breach moved, changed time, or lost priority");
                ++count;
            }
            if(count!=int(dt==.1f&&len(pools[i].p-origin)<65.f))
                throw std::runtime_error("Breach missing, duplicated or outside viewing radius");
            witnesses+=count;
        }
        printf("WELS age %+.1f observers %d at same strike\n",dt,witnesses);
    }
    lane::Sounds library;
    auto meter=std::make_unique<lane::Mixer>(library);
    auto tick=[&](float t,int where=0){
        lane::Listener ear{};
        ear.filmTime=41+t;
        ear.citySound=true;
        ear.camera.eye=pools[where].at(-3,2,1);
        ear.wels=phase(date(),(drawFor(date()).second+double(t))/3600.,1.);
        meter->westWater(ear);
    };
    tick(-.1f,2);tick(.02f,2);tick(.08f);
    if(meter->breaches)throw std::runtime_error("Remote hunt replayed on approach");
    tick(-.2f);tick(-.05f);tick(.02f);tick(.02f);tick(.42f);tick(-3.f);tick(3.f);
    if(meter->breaches!=1)throw std::runtime_error("Duplicate hunt or skipped strike");
    printf("WELS PASS calendar, four speeds, crossings, replay, bed and joints\n");
    if(!record)return;
    std::filesystem::path dest(record);
    if(std::filesystem::exists(dest)||dest.extension()!=L".wav")throw std::runtime_error("New WAV required");
    std::ofstream out;out.exceptions(std::ios::badbit|std::ios::failbit);out.open(dest,std::ios::binary);
    auto u=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
    constexpr int bytes=total*lane::rate*4;
    out<<"RIFF";u(36+bytes);out<<"WAVEfmt ";u(16);u(1,2);u(2,2);u(lane::rate);u(lane::rate*4);u(4,2);u(16,2);out<<"data";u(bytes);
    for(int s=0;s<5;s++){
        int view=order[s];
        auto mix=std::make_unique<lane::Mixer>(library);
        auto a=shot(view,0);setup(a);
        auto& w=rain::model;
        w.seek(a.minute);
        rain::forecast::sky.seek(a.observation,{w.seed,w.vapour,a.minute,rain::painted,w.solar,a.minute*w.wind/.267f});
        bool phones=mix->prepareHeadphones();
        int peak=0;
        lane::PCM block{};
        for(int k=0;k<duration[s]*100;k++){
            float t=k*.01f;
            auto v=shot(view,t);
            auto q=lane::listener(v.camera,v.observation,true,v.time);
            q.headphones=phones;q.citySound=true;
            mix->render(q,block);
            for(int j=0;j<lane::block*2;j++){
                peak=std::max(peak,abs(int(block[j])));
                float when=t+float(j/2)/lane::rate;
                block[j]=short(block[j]*smooth(0,.08f,when)*smooth(float(duration[s]),duration[s]-.13f,when));
            }
            out.write(reinterpret_cast<const char*>(block.data()),sizeof(block));
        }
        printf("WELS audio view %d strikes %d peak %.4f spatial %d\n",view,mix->breaches,peak/32768.,phones);
        if(mix->breaches!=int(view>=3)||peak>=32767||!peak)throw std::runtime_error("Hunt sound envelope");
    }
    out.close();
}
}
