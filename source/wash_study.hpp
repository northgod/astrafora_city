// Within city::ignis. Views of the same stair bay on three levels.
namespace baths {
constexpr float keeper=w::works+1.6f;
inline const Still views[]={
    {L"夕方の共同浴室",{59.819f,22.4f,20.971f},{59.159f,22.224f,25.247f},76,18.58},
    {L"朝の洗面台",{57.417f,26,25.688f},{61.624f,25.667f,24.342f},61,6.79},
    {L"便房と洗い場",{59.022f,26,21.984f},{59.121f,25.573f,18.039f},79,6.79},
    {L"引き鎖の水槽",{57.293f,26,20.926f},{57.141f,25.486f,18.105f},51,6.79},
    {L"踊り場",{55,26,27.9f},{55,22.84f,19.41f},68,18.48},
    {L"階段下、湯殿へ",{54.478f,22.4f,19.07f},{58.921f,22.293f,19.301f},67,18.58},
    {L"十六の脱衣棚",{59.364f,22.4f,20.297f},{59.856f,21.878f,17.991f},65,18.58},
    {L"石のアーチとシャワー",{59.178f,22.4f,21.486f},{56.97f,22.057f,21.889f},74,17.29},
    {L"獅子と湯気",{59.16f,22.4f,21.788f},{59.2f,22.038f,25.641f},62,20.21},
    {L"朝湯の高窓",{58.303f,22.4f,22.766f},{60.438f,22.291f,25.269f},72,6.46},
    {L"点検室の止水弁",{58.174f,keeper,19.162f},{61.625f,keeper-.049f,21.684f},62,20.21},
    {L"暗渠の端",{59.256f,keeper,20.754f},{59.148f,keeper-.08f,25.986f},68,20.21},
    {L"名のない環",{58.329f,keeper,23.078f},{59.166f,keeper+.278f,25.8f},52,20.21},
    {L"湯の止まったあと",{59.16f,22.4f,21.788f},{59.2f,22.038f,25.641f},62,23.25},
    {L"稽古帰り、四つのシャワー",{59.2f,22.4f,22.935f},{59.2f,22.205f,20.45f},103,17.29},
    {L"湯口と石の腰掛け",{60.022f,22.4f,22.94f},{57.545f,21.73f,25.07f},57,18.58},
    {L"石の仕切りと引き紐",{58.6f,22.4f,21.32f},{56.86f,22.539f,21.174f},62,17.29},
    {L"着替えの腰掛けと寮靴",{58.241f,22.4f,19.028f},{61.159f,21.757f,19.272f},68,18.58},
    {L"住棟の入口",{44,22.4f,19.5f},{53.6f,22.4f,19.5f},69,18.58},
    {L"洗面室へ続く廊下",{55,26,37.6f},{55.7f,25.86f,26.21f},71,6.79}
};
inline const V approachEye[]={{-36.81f,22.4f,14},{-26,22.4f,13.31f},{-1.82f,22.4f,18.32f},{30,22.4f,18.68f}};
inline const V approachLook[]={{-48,22.28f,14},{-26,22.39f,20},{-2.52f,22.26f,24.51f},{30,22.34f,25}};
constexpr int count=int(std::size(views));
inline bool cellar(int id){return id>=10&&id<=12;}
inline int wingFrom(const wchar_t *name){
    if(!name[0]||name[1]||!((name[0]>=L'A'&&name[0]<=L'E')||(name[0]>=L'a'&&name[0]<=L'e')))
        throw std::runtime_error("Expected a residential wing A..E");
    return int(name[0]-(name[0]>=L'a'?L'a':L'A'));
}
inline Still position(int id,int i){
    if(i<0||i>=w::wingCount||id<0||id>=count||(cellar(id)&&i!=w::east))
        throw std::runtime_error("Bath views 0..19, service vault 10..12 only in E");
    Still v=views[id];
    if(i==w::east)return v;
    if(id==18){v.eye=approachEye[i];v.look=approachLook[i];}
    else{v.eye=w::place(v.eye,i);v.look=w::place(v.look,i);}
    return v;
}
inline rain::Take shot(int id,float elapsed=0,int i=w::east){
    if(id<0||id>=count||!std::isfinite(elapsed)||elapsed<0||elapsed>3600)
        throw std::runtime_error("Shared bath: view 0..19, elapsed 0..3600 s");
    auto v=position(id,i);
    auto a=take(0,v.hour+elapsed/3600.);
    a.time=elapsed;a.camera=fixedOut(v.eye,v.look,v.lens);
    return a;
}
inline void wingStill(int i,int id,int width,int spp,const std::filesystem::path& name,float sec){
    if(width<320||width>3840||width%16||spp<1||spp>256||name.extension()!=L".png"||
       std::filesystem::exists(name))throw std::runtime_error("Shared bath: use fresh PNG and valid resolution and spp");
    auto a=shot(id,sec,i);
    setTake(id,i);
    daybook::prepare(a);rain::skyClock=a.observation;
    open[entrance]=0;setPortal(0);
    shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,name.wstring());
}
// A planning example, not an NPC timetable. Admit in arrival order, reserving
// the shelf until departure. Nobody should have to queue on the wet floor.
struct Use {
    int finish=0,wait=0;
    std::array<int,4> peak{};
};
inline Use evening(int people,int pairGap,int soak=8){
    constexpr int undress=3,wash=6,dress=4;
    const int duration=undress+wash+soak+dress;
    const int limit[]={w::shelves,4,w::showers,w::poolSeats};
    auto stage=[&](int m){
        if(m<undress||m>=duration-dress)return 1;
        return m<undress+wash?2:3;
    };
    Use result;
    std::vector<std::array<int,4>> used(people*(duration+pairGap));
    int start=0;
    for(int i=0;i<people;i++){
        int arrival=(i/2)*pairGap;
        start=std::max(start,arrival);
        for(;;start++){
            bool free=true;
            for(int m=0;m<duration;m++){
                const auto& u=used.at(start+m);
                int k=stage(m);
                if(u[0]>=limit[0]||u[k]>=limit[k]){free=false;break;}
            }
            if(free)break;
        }
        for(int m=0;m<duration;m++)for(int k:{0,stage(m)})
            result.peak[k]=std::max(result.peak[k],++used[start+m][k]);
        result.wait=std::max(result.wait,start-arrival);
        result.finish=start+duration;
    }
    printf("BATH %d people, pair gap %d, soak %d min: finish %d, max wait %d, peak shelves/change/shower/soak %d/%d/%d/%d\n",
        people,pairGap,soak,result.finish,result.wait,result.peak[0],result.peak[1],result.peak[2],result.peak[3]);
    return result;
}
inline void check(Mesh& m){
    int failures=0,points=0;
    auto expect=[](bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);};
    float peak=-100,low=100;
    for(int i=0;i<=12;i++)for(int j=0;j<=20;j++){
        float y=terrain.floor(world({56.4f+i*.463f,0,17.62f+j*.456f}));
        peak=fmaxf(y,peak);low=fminf(y,low);
    }
    printf("WORKS site ground %.3f .. %.3f m\n",low,peak);
    expect(low>w::works+w::fall,"Exposed works vault");
    auto probe=[&](V p){
        float support=0,obstruction=0;
        p.y=floorY(p)+1.6f;
        V eye=world(p);
        bool ok=!m.clear(eye,eye-up(2.031f),support)&&fabsf(support-1.6f)<.208f&&
            m.clear(eye-up(1.276f),eye+up(.292f),obstruction)&&inside(p);
        if(!ok&&failures++<9)printf("WET collision %.3f %.3f %.3f support %.4f block %.3f inside %d\n",
            p.x,p.y,p.z,support,obstruction,int(inside(p)));
        points++;
    };
    int viewCount=0;
    for(int i=0;i<w::wingCount;i++)for(int id=0;id<count;id++){
        if(i!=w::east&&cellar(id))continue;
        V p=position(id,i).eye;
        probe(p);viewCount++;
        expect(fabsf(floorY(p)+1.6f-p.y)<.003f,"View on wrong floor");
    }
    auto follow=[&](std::initializer_list<V> route,int iWing=w::east){
        for(auto it=route.begin()+1;it!=route.end();++it){
            V a=w::place(*(it-1),iWing),b=w::place(*it,iWing),d=flat(b-a);
            int n=int(ceilf(len(d)/.07f));
            // A straight chord between the landings cuts through the upper
            // nosing. Sweep the actual walking plane including both flats.
            for(float s:{-.19f,0.f,.19f}){
                V prior;
                int segments=fabsf(a.y-b.y)>.01f?n:1;
                for(int j=0;j<=segments;j++){
                    V end=mix(a,b,j/float(segments))+unit(cross(d,up()))*s;
                    end.y=floorY(end)+1.6f;
                    if(j)for(float h:{.06f,.63f,1.14f}){
                        float hit=0;
                        if(!m.clear(world(prior-up(h)),world(end-up(h)),hit)){
                            V p=prior+unit(end-prior)*hit;
                            printf("WET barrier %.3f %.3f %.3f\n",p.x,p.y-h,p.z);failures++;
                        }
                    }
                    prior=end;
                }
            }
            for(int j=0;j<=n;j++)for(float s:{-.19f,0.f,.19f})
                probe(mix(a,b,j/float(n))+unit(cross(d,up()))*s);
            if(len(local(glide(world(a),world(d)-datum))-b)>.01f||
               len(local(glide(world(b),datum-world(d)))-a)>.01f){
                printf("WET blocked glide %.3f %.3f -> %.3f %.3f\n",a.x,a.z,b.x,b.z);failures++;
            }
        }
    };
    follow({{55,26,42.88f},{55,26,26.14f},{58.3f,26,26.14f},{58.3f,26,24.416f},{60.562f,26,24.416f},
            {60.562f,26,20.774f},{chamber(0),26,20.774f},{chamber(0),26,19.233f}});
    follow({{chamber(2),26,20.774f},{chamber(2),26,19.159f}});
    follow({{55,26,26.14f},{55,22.4f,19.14f},{57.161f,22.4f,19.14f},{57.161f,22.4f,19.909f},
            {58.26f,22.4f,19.909f},{58.26f,22.4f,18.85f},{59.52f,22.4f,18.85f},
            {59.52f,22.4f,21.224f},{59.2f,22.4f,21.224f},{59.2f,22.4f,22.85f}});
    follow({{58.238f,22.4f,18.85f},{60.82f,22.4f,18.85f},{60.82f,22.4f,19.49f}});
    for(float x:{58.73f,59.68f})follow({{x,22.4f,20.93f},{x,22.4f,22.87f}});
    for(int j=0;j<4;j++)probe({58.217f+.896f*j,22.4f,18.846f});
    for(int i=0;i<w::showers;i++){
        V here(w::roseX(i),22.4f,w::roseZ(i));
        follow({{59.52f,22.4f,21.08f},{59.52f,22.4f,here.z},here});
        expect(nearestRose(here)==i,"Shower control in wrong alcove");
    }
    follow({{59.21f,keeper,18.96f},{59.21f,keeper,23.99f},{60.52f,keeper,23.99f}});
    // From the same spot in the hall, test both ways across every link.
    follow({{0,22.4f,14},{-57,22.4f,14},{-57,22.4f,13.54f}});
    follow({{-26,22.4f,14},{-26,22.4f,53.54f}});
    follow({{0,22.4f,14},{0,22.4f,20},{-2.5f,22.4f,20},{-2.5f,22.4f,27.8f},{0,22.4f,27.8f},{0,22.4f,54.54f}});
    follow({{0,22.4f,19.5f},{55,22.4f,19.5f},{55,22.4f,19.14f}});
    follow({{30,22.4f,19.5f},{30,22.4f,53.54f}});
    for(int i=0;i<w::wingCount;i++){
        int before=failures;
        V a=w::place({59.2f,22.4f,25.2f},i);
        expect(w::bayWing(a)==i,"Bath outside its own wing");
        if(i!=w::east){
            follow({{55,26,52.14f},{55,26,26.14f},{58.3f,26,26.14f},{58.3f,26,24.416f},
                    {60.562f,26,24.416f},{60.562f,26,20.774f},{chamber(0),26,20.774f},{chamber(0),26,19.233f}},i);
            follow({{chamber(2),26,20.774f},{chamber(2),26,19.159f}},i);
            follow({{55,26,26.14f},{55,22.4f,19.14f},{57.161f,22.4f,19.14f},{57.161f,22.4f,19.909f},
                    {58.26f,22.4f,19.909f},{58.26f,22.4f,18.85f},{59.52f,22.4f,18.85f},
                    {59.52f,22.4f,21.224f},{59.2f,22.4f,21.224f},{59.2f,22.4f,22.85f}},i);
            follow({{58.238f,22.4f,18.85f},{60.82f,22.4f,18.85f},{60.82f,22.4f,19.49f}},i);
            for(int j=0;j<w::showers;j++){
                V here(w::roseX(j),22.4f,w::roseZ(j));
                follow({{59.52f,22.4f,21.08f},{59.52f,22.4f,here.z},here},i);
                expect(nearestRose(w::place(here,i))==j,"Incorrect wing or shower");
            }
            float t;
            for(V target:{V(61.5f,21.93f,19.54f),V(60.3f,21.93f,19.95f),V(59.2f,21.9f,25.2f)})
                expect(!m.clear(world(w::place({55,22.4f,19.14f},i)),world(w::place(target,i)),t),"Exposed bath");
            expect(!inside(w::place({59.2f,keeper,22.4f},i)),"Duplicated relic access");
        }
        printf("WING %c bath centre %.1f / %.1f base %.2f, %d errors\n",'A'+i,a.x,a.z,terrain.floor(world(a)),failures-before);
    }
    printf("BATH %d views, %d supports and head tests, %d failures\n",viewCount,points,failures);
    expect(failures==0,"Shared facilities clearance");
    float hit;
    for(float z:{18.72f,19.14f,19.51f}){
        for(float a:{60.31f,60.96f,61.64f})
            expect(!m.clear(world({55,22.4f,z}),world({a,21.932f,19.954f}),hit),"Bench visible from stair");
        for(float b:{18.57f,18.97f,19.34f,19.66f})
            expect(!m.clear(world({55,22.4f,z}),world({61.5f,21.932f,b}),hit),"Return bench visible from stair");
    }
    for(int j=0;j<5;j++){
        float x=58.29f+.461f*j;
        expect(!m.clear(world({55,26,26.14f}),world({chamber(j%4),25.3f,18.55f}),hit),"WC visible from stair");
        expect(!m.clear(world({55,22.4f,19.14f}),world({x,21.59f,25.26f}),hit),"Pool visible from stair");
    }
    expect(!inside({59.2f,22.4f,25.24f})&&!inside({56.69f,keeper,19.14f})&&
           !inside({chamber(1),26,19.35f})&&!inside({60.74f,22.4f,18.09f}),"Closed booth, bench or service boundary");
    auto wing=evening(100,4),rush=evening(26,0),spread=evening(26,4),quick=evening(100,4,0);
    expect(!wing.wait&&wing.finish==217&&wing.peak==std::array<int,4>{12,4,4,4},"Wing evening capacity");
    expect(rush.wait==63&&rush.finish==84&&!spread.wait&&spread.finish==69,"Practice group capacity");
    expect(!quick.wait&&!quick.peak[3]&&quick.finish==209,"Bypass pool");
    lane::Sounds bank;
    for(int iWing=0;iWing<w::wingCount;iWing++)for(int id:{7,14,8,11,13}){
        if(iWing!=w::east&&cellar(id))continue;
        setTake(id,iWing);
        lane::Mixer mix(bank);lane::Listener ear{};lane::PCM pcm;
        ear.camera=shot(id,0,iWing).camera;ear.citySound=true;ear.hour=views[id].hour;
        int crest=0;
        for(int i=0;i<=500;i++){
            ear.filmTime=i*.01f;ear.showerMask=w::rinse.at(ear.filmTime);mix.render(ear,pcm);
            for(auto s:pcm)crest=std::max(crest,abs(int(s)));
        }
        printf("WET SOUND %c %d jet %d showers %d drops %d peak %d\n",'A'+iWing,id,mix.bathJets,mix.showerJets,mix.drips,crest);
        expect((id==8||id==7||id==14?mix.bathJets>25:mix.bathJets==0)&&mix.drips==(id==11?2:0)&&crest<32700,"Water sound schedule");
        int taps=id==7?1:id==14?w::showers:0;
        expect(mix.showerJets>=38*taps&&mix.showerJets<=39*taps&&!w::rinse.at(w::rinseSeconds),"Rinse sound schedule");
    }
    printf("BATH stairs, privacy, separate levels, closed works, sound PASS\n");
}
}
