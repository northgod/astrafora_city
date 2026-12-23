#pragma once
namespace city::riverbed {
inline void report(int m,bool unmanaged=false){
    const Month& s=history.at(m+(unmanaged?span:0));
    printf("LEAD %5d months %s hook %.4f mean %.4f deep %.4f shoal %.4f m / sand %.3f mud %.3f cm, due %d, %d passes last %d, shoots %d, fines %.3f\n",
           m,unmanaged?"idle":"kept",leads.hook.depth(s.fill),leads.pool(s.fill),
           leads.marks[0].depth(s.fill),leads.shoulder.depth(s.fill),s.sand*100,s.mud*100,
           int(s.waiting),s.works,s.last,clumps(s),s.organic);
    auto& row=fishery::logbook.at(m+(unmanaged?span:0));
    for(int i=0;i<backwater::reaches;i++){
        auto& a=row[i];
        auto& n=a.present;auto& c=a.caught;
        auto high=fishery::tryLine(a,true);
        printf("FISHERY %s%d site %d debris %.3f cloud %.3f upper %.3f lower %.3f fish %d/%d/%d/%d catch %d/%d/%d/%d raised %d/%d/%d/%d\n",
               unmanaged?"n":"",m,i,a.water.detritus,a.water.cloud,a.water.upper,a.water.lower,
               n[0],n[1],n[2],n[3],c[0],c[1],c[2],c[3],high[0],high[1],high[2],high[3]);
    }
}
inline void auditFish(){
    namespace b=backwater;
    namespace f=fishery;
    auto& book=f::logbook;
    if(book.size()!=2*span)throw std::runtime_error("Missing monthly fisheries");
    for(int idx=0;idx<int(book.size());idx++){
        for(int r=0;r<b::reaches;r++){
            auto& s=book[idx][r];
            auto& w=s.water;
            auto high=f::tryLine(s,true);
            if(f::total(high)>f::casts||high[b::Gudgeon])
                throw std::runtime_error("Raised bait trial outside water column");
            for(float v:{w.detritus,w.cloud,w.upper,w.lower})
                if(!(v>=0&&v<=1))throw std::runtime_error("Invalid water index");
            if(w.lower>w.upper||f::catchTotal(s)>f::casts||f::tryLine(s)!=s.caught)
                throw std::runtime_error("Inconsistent trial catch");
            for(int k=0;k<loom::fishCount;k++){
                if(!(s.use[k]>=0&&s.use[k]<=1)||s.present[k]<0||s.present[k]>f::capacity[r][k]||
                   s.caught[k]<0||high[k]<0||(!s.present[k]&&(s.caught[k]||high[k])))
                    throw std::runtime_error("Catch outside habitat");
            }
            if(idx<firstWork){
                auto& twin=book[idx+span][r];
                if(s.present!=twin.present||s.caught!=twin.caught||w.lower!=twin.water.lower||
                   w.upper!=twin.water.upper||w.cloud!=twin.water.cloud||w.detritus!=twin.water.detritus)
                    throw std::runtime_error("Fish react to a future decision");
            }
        }
    }
    // Matched water and weather, changing only the organic stock, then
    // only suspended sediment arriving from the preceding reach.
    f::Water old{},clear{},dirty{};
    f::Habitat canal{.33f,.3f,.15f,0};
    Weather w{};w.heat=.85f;
    auto base=f::exchange(old,clear,canal,w);
    old.detritus=.83f;dirty.cloud=.94f;
    auto dark=f::exchange(old,clear,canal,w);
    auto plume=f::exchange({},dirty,canal,w);
    if(!(dark.lower<base.lower-.2f&&dark.upper>dark.lower&&
         plume.cloud>base.cloud&&plume.lower==base.lower))
        throw std::runtime_error("Oxygen demand and suspended mud coupled incorrectly");
    auto& prior=book[firstWork-1][b::Basin];
    auto& work=book[firstWork][b::Basin];
    auto& after=book[firstWork+12][b::Basin];
    if(work.water.cloud<=prior.water.cloud||work.water.detritus>=prior.water.detritus||
       work.present[b::Gudgeon]>=prior.present[b::Gudgeon]||
       after.present[b::Gudgeon]<=work.present[b::Gudgeon]||after.water.cloud>=work.water.cloud)
        throw std::runtime_error("Missing disturbance and return");
    auto& kept=book[120][b::Basin];auto& abandoned=book[span+120][b::Basin];
    if(abandoned.water.lower>=kept.water.lower-.25f||
       abandoned.present[b::Gudgeon]>=kept.present[b::Gudgeon]||
       !abandoned.present[b::Roach]||f::catchTotal(abandoned)>=f::catchTotal(kept)||
       book[120+span][b::Gate].water.lower<=abandoned.water.lower||
       book[120+span][b::Gate].present[b::Gudgeon]<=book[120][b::Gate].present[b::Gudgeon]||
       book[120+span][b::Gate].caught==book[120][b::Gate].caught)
        throw std::runtime_error("Refuge or fishing gradient missing");
    // A hook higher in the water can reveal the roach already present.
    auto up=f::tryLine(abandoned,true);
    if(up[b::Roach]<=abandoned.caught[b::Roach]||up[b::Trout]||up[b::Perch])
        throw std::runtime_error("Raised bait missed the remaining shoal");
    printf("DEPTH TRIAL 10y idle pond roach bottom %d raised %d\n",abandoned.caught[b::Roach],up[b::Roach]);
    // Compare matched histories. The bypass may alter its own bank but
    // never the decision at the lead or the original four stations.
    auto weather=rainBook();
    f::Transect open{},half{},closed{};
    for(int m=0;m<=120;m++){
        auto& day=weather[m?(m-1)%weather.size():0];
        auto& bed=history[span+m];
        open=f::sample(open,bed,day,false,m==0,1);
        half=f::sample(half,bed,day,false,m==0,.5f);
        closed=f::sample(closed,bed,day,false,m==0,0);
        for(int r=b::Gate;r<=b::Basin;r++)if(open[r].present!=closed[r].present||
                open[r].water.lower!=closed[r].water.lower||open[r].caught!=closed[r].caught)
            throw std::runtime_error("Mill discharge leaked upstream");
    }
    auto& on=open[b::Outfall];auto& off=closed[b::Outfall];
    printf("TAILRACE 10y oxygen %.3f/%.3f/%.3f at 0/50/100, catches %d/%d at 0/100\n",
        off.water.lower,half[b::Outfall].water.lower,on.water.lower,f::catchTotal(off),f::catchTotal(on));
    if(!(on.water.lower>half[b::Outfall].water.lower&&half[b::Outfall].water.lower>off.water.lower&&
         on.water.cloud<off.water.cloud&&on.present[b::Trout]>off.present[b::Trout]&&
         f::catchTotal(on)>f::catchTotal(off)))
        throw std::runtime_error("Missing mill return refuge");
    // Match the notes to every active spine, including after a rewind.
    int saved=page.load();
    for(int p:{0,firstWork-1,firstWork,firstWork+12,120,span+120,span+limit,limit,120,0}){
        seek(p%span,p>=span);
        std::array<f::Shoal,b::reaches> census{};
        for(int i=0;i<b::stock;i++){
            auto& a=b::schools[i];b::Swim fish;
            fish.evaluate(i,b::start(i),10.25f);
            bool hidden=fish.parts[0].hidden;
            for(auto& part:fish.parts)if(part.hidden!=hidden)throw std::runtime_error("Split shoal");
            if(!hidden)census[a.reach][a.species]++;
        }
        for(int r=0;r<b::reaches;r++)
            if(census[r]!=book[p][r].present)throw std::runtime_error("Fish missing from keeper's notes");
    }
    seek(saved%span,saved>=span);
    printf("OXYGEN PASS %zu months x %d sites. 10y basin bottom %.3f vs %.3f, catches %d vs %d\n",
           book.size(),b::reaches,kept.water.lower,abandoned.water.lower,
           f::catchTotal(kept),f::catchTotal(abandoned));
}
inline void auditHistory(){
    if(firstWork<3||firstWork+12>=limit)throw std::runtime_error("No observed clearance");
    Seasons heavier=rainBook(1.45);
    Month dry,wet;
    int different=0,recovered=0;
    for(int m=1;m<=limit;m++){
        const auto& s=history[m];const auto& prior=history[m-1];
        dry=advance(dry,{},m,true);
        wet=advance(wet,heavier[(m-1)%60],m,true);
        for(int k:{m,m+span}){
            const auto& a=history[k];
            if(fabs(a.arrived-a.lifted-a.outflow-a.sand-a.mud)>1e-8||
               a.outflow<history[k-1].outflow-1e-9||
               fabs(leads.loss(a.fill)-a.sand-a.mud)>1e-6)
                throw std::runtime_error("Sediment budget or sounding mismatch");
        }
        if((s.last==m)!=(leads.loss(prior.fill)>=.30f))
            throw std::runtime_error("Scow must follow the 30 cm reading by exactly one month");
        if(s.last==m){
            if(!prior.waiting||s.waiting||leads.loss(s.fill)!=0||s.lifted<=prior.lifted||
               s.works!=prior.works+1||leads.marks[0].depth(s.fill)-leads.marks[0].depth(prior.fill)<.30f||
               clumps(s)||!clumps(prior)||s.fill.z<.001f)
                throw std::runtime_error("Invalid scow decision, clearance or regrowth");
            if(m-prior.last!=firstWork)different++;
            if(s.works>1)recovered++;
        }
        if(history[m+span].works||s.fill.x<0||s.fill.x>.31f||s.fill.y<0||s.fill.y>.86f||
           s.fill.z<0||s.fill.z>.21f||s.organic<0||s.organic>1||s.cover<0||s.cover>1)
            throw std::runtime_error("Invalid sediment history");
    }
    for(int t:{0,12,firstWork-2,firstWork-1,firstWork,firstWork+12,60,1200,limit})report(t);
    report(firstWork,true);report(limit,true);
    printf("SCOW months over 15y:");
    for(int m=1;m<=180;m++)if(history[m].last==m)printf(" %d",m);
    printf("\n");
    if(dry.works||wet.works<=history[limit].works||!different||!recovered)
        throw std::runtime_error("Sediment history does not respond to weather");
    if(clumps(history[0])||!clumps(history[firstWork+12]))
        throw std::runtime_error("No recolonisation on the cleared shoulders after a year");
    // Check every lens against the entire history, also without maintenance.
    for(int id=estuary::firstDive;id<estuary::firstLoft;id++){
        V eye=estuary::take(id).camera.eye;
        Lead lead;
        if(!survey(local(eye),lead))throw std::runtime_error("No bed under lens");
        for(const auto& s:history)if(eye.y-lead.level(s.fill)<.05f)
            throw std::runtime_error("Buried lens "+std::to_string(id));
    }
    // No patch may move a facet above its static acceleration bounds.
    for(int j:variable){
        auto& f=facets[j];
        for(V w:{f.wa,f.wb,f.wc})if(dot(w,V(.31f,.86f,.21f))>.9f)
            throw std::runtime_error("Bed exceeded BVH envelope");
    }
    printf("SOUNDINGS PASS 12000 months no supply=%d normal=%d rain x1.45=%d nonuniform=%d\n",
           dry.works,history[limit].works,wet.works,different);
}
// Use the live switch path, including after a backwards seek with a frozen
// sun and camera. The 'n' prefix suppresses scow work for that entire history.
inline void views(int argc,wchar_t** argv){
    int width=_wtoi(argv[2]),spp=_wtoi(argv[3]),id=_wtoi(argv[5]);
    std::filesystem::path dir(argv[4]);
    if(width<320||width>3840||width%16||spp<1||spp>256||
       id<estuary::firstDive||id>=estuary::firstLoft||!std::filesystem::create_directory(dir))
        throw std::runtime_error("Use --bedviews width spp new-dir dive-id month [nMONTH ...]");
    auto a=estuary::take(id);
    daybook::prepare(a);rain::skyClock=a.observation;
    for(int i=6;i<argc;i++){
        std::wstring token=argv[i];
        bool unkept=token[0]==L'n';
        std::wstring digits=token.substr(unkept?1:0);
        int m=_wtoi(digits.c_str());
        if(m<0||m>limit||digits!=std::to_wstring(m))throw std::runtime_error("Invalid month");
        auto path=dir/(std::to_wstring(i-6)+L"_"+token+L".png");
        auto now=steady_clock::now();
        seek(m,unkept);report(m,unkept);
        printf("BED SEEK %.3f ms\n",duration<double,std::milli>(steady_clock::now()-now).count());
        if(id!=estuary::aboveGate&&immersion(a.camera.eye)<=0)throw std::runtime_error("Buried camera");
        shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,path.wstring());
    }
}
// Run on the unpermuted mesh so every vertex follows its real joint.
inline void verify(const Mesh& mesh){
    auditHistory();
    auditFish();
    backwater::verify(mesh);
    int saved=elapsed();
    seek(limit,true);
    backwater::verify(mesh);
    seek(saved,false);
    int samples=0,roots=0,n=0;
    float low=1e5f,high=-1e5f;
    for(float x=1.37f;x<383;x+=1.76f)for(float z=-52.47f;z<80;z+=1.37f){
        V p(x,0,z);
        float top,y;
        if(island.surface(worldAt(p),top)<256)continue;
        if(!level(p,y)||!(top-y>.23f&&top-y<4.7f)){
            printf("Invalid depth at %.4f,%.4f\n",x,z);throw std::runtime_error("Western reach coverage");
        }
        low=fminf(low,top-y);high=fmaxf(high,top-y);samples++;
        if(immersion(worldAt({x,top+.02f,z}))!=0||immersion(worldAt({x,y-.04f,z}))!=0||
           fabsf(immersion(worldAt({x,top-.051f,z}))-.051f)>.002f)
            throw std::runtime_error("Waterline crossing");
    }
    for(const auto& h:mesh.hands)if(h.door==backwater::ribbon){
        float y;
        auto pose=backwater::plant(h,0);
        if(pose.hidden)continue;
        V p=local(pose.point(h.hub));
        if(!level(p,y)||fabsf(p.y-y)>.017f)throw std::runtime_error("Unrooted river weed");
        if((!elapsed()||current().last==elapsed())&&riverLife::dredged(p.x,riverLife::dredgeOffset(p.x,p.z))>.421f)
            throw std::runtime_error("Fresh dredge track obstructed by rooted plants");
        roots++;
    }
    using namespace estuary;
    for(int i=firstDive;i<firstLoft;i++){
        auto eye=take(i).camera.eye;
        float top,y;
        if(island.surface(eye,top)<256||!level(local(eye),y))throw std::runtime_error("Missing water at lens");
        printf("DIVE %d immersion %.3f m clearance %.3f m\n",i,immersion(eye),eye.y-y);
        if((i!=aboveGate)!=(immersion(eye)>0)||eye.y-y<.05f)throw std::runtime_error("Review camera "+std::to_string(i));
        n++;
    }
    float mark=profile({265,0,51.7f}).depth,edge=profile({265,0,46}).depth; // as-cut datum
    if(samples<7000||roots<100||mark-edge<.2f)throw std::runtime_error("Review sediment or planting");
    // Move the listener down and back through one patch of water. No files or
    // extra sources are needed to exercise the same mixer as the viewer.
    lane::Sounds library;
    lane::Mixer mix(library);lane::PCM pcm{};
    lane::Listener listener{};
    listener.camera=take(firstDive).camera;listener.citySound=true;listener.wind=.56f;
    listener.day=astro::fullDate;listener.hour=10.24;
    float surface=0;
    if(island.surface(listener.camera.eye,surface)<256)throw std::runtime_error("Missing sound station");
    for(int i=0;i<240;i++){
        float depth=.51f-.006f*fabsf(i-120.f);
        listener.camera.eye.y=surface-depth;
        mix.render(listener,pcm);
        if((i==120&&mix.immersed<.99f)||(i==239&&mix.immersed>.01f))throw std::runtime_error("Crossing the waterline by ear");
    }
    printf("RIVERBED PASS %d soundings %.3f..%.3f m, dredge step %.3f m, %d anchored groups, %d lenses\n",samples,low,high,mark-edge,roots,n);
}
// Include changing fish poses, BVH refit and the final copy back to the host.
// Same path, time series and lens for the --barebed waterline comparison.
inline void benchmark(){
    constexpr int width=960,height=540,runs=31;
    std::vector<unsigned> image(width*height);
    for(int id:{46,49,50,120,122,127,estuary::outletDive}){
        if(!enabled&&id>=estuary::firstDive)continue;
        auto a=estuary::take(id);
        daybook::prepare(a);rain::skyClock=a.observation;
        double times[runs];
        for(int j=-7;j<runs;j++){
            auto c=a.camera;
            V slide=intake::D*(.065f*sinf(j*.137f));
            c.eye+=slide;c.look+=slide;
            auto then=steady_clock::now();
            draw(c,width,height,a.dusk,a.time+(j+7)/24.f,0,true,image.data());
            if(j>=0)times[j]=duration<double,std::milli>(steady_clock::now()-then).count();
        }
        std::sort(times,times+runs);
        printf("BEDBENCH enabled=%d view=%d 960x540 31 frames median=%.2f ms p95=%.2f ms\n",int(enabled),id,times[15],times[29]);
        fflush(stdout);
    }
}
}
