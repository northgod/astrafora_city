#pragma once
#include <future>
#include <bitset>
// The shell and broad colour masses stay visible through all three detail banks.
extern "C" void stageWrite(int,int,const Tri*,int,int,const Node*);
extern "C" void stagePublish(const Node*);
namespace staging {

constexpr int lots=city::housing::n;
constexpr int pages=city::housing::pages;
constexpr int layers=city::housing::Layers;
using Mask=std::bitset<pages>;
Mask bit(int k){return Mask(1)<<k;}
const Mask all=~Mask{},rooms=all>>(pages-lots);
Mask building(int k){return bit(k)|bit(k+lots)|bit(k+2*lots);}
constexpr int slots[]={4,12,8};
struct Band {int face,node,triStride,nodeStride;};
std::array<Band,layers> banks{};
struct District {
    V low=V(1.e10f),high=V(-1.e10f);
    std::vector<int> parcels;
    float range(V eye)const{return len(hi(hi(low-eye,eye-high),V()));}
};
std::array<District,city::housing::Streets> blocks;
enum Motion { Steady, Travel, Bold };
Motion motion=Travel;
const FocusFrame* studyFocus=nullptr;
constexpr const char* names[]={"room","joinery","fittings"};
const Mesh* town=nullptr;
StageLayout pool{};
bool locked=false,verbose=false;
Mask requested=0,resident=0;
size_t transfers=0,changes=0;
double lastMs=0;
std::vector<Node> scratch;
struct Offset {int face=-1,node=-1;Node root{};};
size_t rebuilt=0;
double rebuildMs=0;
// Workers own private geometry only. CUDA and directory publication stay
// on the render thread. At most one predicted lot can survive a frame.
struct Prepared {Mesh room;double ms;};
using Ticket=std::future<Prepared>;
Ticket forecast;
int forecastLot=-1,hits=0;
struct Drain {
    ~Drain(){if(forecast.valid())forecast.wait();}
};
Prepared prepareRoom(int k){
    auto start=steady_clock::now();
    Prepared ready;
    town->rebuildRoom(k,ready.room);
    ready.ms=duration<double,std::milli>(steady_clock::now()-start).count();
    return ready;
}
Ticket startRoom(int k){
    try{return std::async(std::launch::async,prepareRoom,k);}
    catch(const std::system_error&){return {};} // foreground fallback
}
std::array<Offset,pages> offsets;
int address(int k){return city::housing::sites[k%lots].plot+1;}
const Node& box(int k){return town->tree[town->roomPages[k].root];}
float distance(V p,int k){
    const auto& b=box(k);
    return len(hi(hi(b.low-p,p-b.high),V()));
}
// Visibility is deliberately conservative: neighbours behind the lens may
// be reflected, cast shadows, or be the next shot in a reverse angle.
float reach(const Camera& c,int h){
    // Screen footprint of 8 cm at one pixel. Use a resolution floor so
    // dynamic preview resolution doesn't thrash the cache during a turn.
    return std::clamp(.08f*std::max(h,900)/(2*tanf(c.fov*pi/360)),56.f,210.f);
}
// Physical stroke width and minimum projected width in pixels. A long
// connected stroke reads slightly earlier than an isolated small fitting.
struct Stroke {float metres,px;};
constexpr Stroke strokes[]={{.062f,.72f},{.041f,.96f}};
static_assert(std::size(strokes)==layers-1);
float radius(int layer,const Camera& c,int h){
    if(!layer)return reach(c,h);
    auto s=strokes[layer-1];
    return s.metres*h/(2*s.px*tanf(c.fov*pi/360));
}
float rangeTo(V eye,int k){
    if(k<lots)return distance(eye,k);
    // Both exterior layers share the closest extent, even on a corner.
    int lot=k%lots;
    return std::min(distance(eye,lots+lot),distance(eye,2*lots+lot));
}
Mask plan(const Camera& c,int h){
    Mask mask=0;
    for(int tier=0;tier<layers;tier++){
        float limit=radius(tier,c,h)+(tier==0?12.f:0.f);
        for(auto& block:blocks)if(block.range(c.eye)<=limit)
            for(int id:block.parcels){
                int k=id+tier*lots;
                if(rangeTo(c.eye,k)<=limit)mask.set(k);
            }
    }
    return mask;
}
Mask nearest(int layer,const Camera& c,int h,const FocusFrame* focus){
    struct Choice{int k;float score;};
    std::array<Choice,lots> order{};
    int n=0;
    float limit=radius(layer,c,h);
    // Keep the silhouette, fabric and window masses in the fixed mesh.
    // Shorten only the bands of fine strokes while the lens travels.
    if(layer&&focus&&focus->travelling&&motion!=Steady){
        float scale=motion==Bold?(layer==1?.48f:.31f):(layer==1?.82f:.65f);
        limit=std::min(limit,std::max(layer==1?18.f:11.f,limit*scale));
    }
    for(auto& block:blocks){
        float reach=block.range(c.eye);
        if(focus&&focus->predicting)reach=std::min(reach,block.range(focus->ahead));
        if(reach>limit*1.28f)continue;
        for(int id:block.parcels){
            int k=layer*lots+id;
            const bool held=resident.test(k);
            float now=rangeTo(c.eye,k),nearby=now;
            if(focus&&focus->predicting)nearby=std::min(now,rangeTo(focus->ahead,k));
            if(nearby>limit*(held?1.28f:1.f))continue;
            // Give the visible frontage priority in dense lanes, while
            // keeping immediate neighbours for reflections and reverse shots.
            auto& b=box(k);
            bool behind=dot((b.low+b.high)*.5f-c.eye,c.look-c.eye)<0;
            float score=nearby*(held?.86f:1.f)*(behind?1.58f:1.f);
            order[n++]={k,now<12.f?now:12.f+score};
        }
    }
    std::sort(order.begin(),order.begin()+n,[](auto a,auto b){
        return a.score==b.score?a.k<b.k:a.score<b.score;
    });
    Mask mask=0;
    for(int j=0;j<std::min(n,slots[layer]);j++)mask|=bit(order[j].k);
    return mask;
}
Mask roam(const Camera& c,int h,const FocusFrame* f){
    // The adaptive viewer alternates 360..720 lines under load. Keep
    // its target framing stable. Offline frames use the requested height.
    if(f)h=std::max(h,720);
    Mask mid=nearest(1,c,h,f);
    return nearest(0,c,h,f)|mid|(nearest(2,c,h,f)&(mid<<lots));
}
int number(const std::wstring& s,int limit){
    if(s.empty()||s.size()>8||(s.size()>1&&s.front()==L'0'))throw std::runtime_error("Invalid stage ID");
    int id=0;
    for(auto c:s){
        if(c<L'0'||c>L'9')throw std::runtime_error("Expected a decimal stage ID");
        id=id*10+int(c-L'0');
    }
    if(id>=limit)throw std::runtime_error("Stage ID out of range");
    return id;
}
Mask shot(const std::wstring& id,int height){
    int i=number(id,city::estuary::count);
    return plan(city::estuary::take(i).camera,height);
}
Mask parse(const std::wstring& list,int height){
    if(list==L"all")return all;
    Mask mask=0;
    for(size_t p=0;;){
        auto end=list.find(L',',p);
        auto token=list.substr(p,end-p);
        if(!token.empty()&&token[0]==L'W'){
            auto block=number(token.substr(1),3);
            for(int k:blocks[block].parcels)mask|=building(k);
        }else if(!token.empty()&&token[0]==L'P'){
            int id=number(token.substr(1),1000000),k=0;
            while(k<lots&&address(k)!=id)++k;
            if(k==lots)throw std::runtime_error("Unknown pageable address");
            mask|=building(k);
        }else mask|=shot(token,height);
        if(end==std::wstring::npos)break;
        p=end+1;
    }
    return mask;
}
void configure(const Mesh& mesh,const std::wstring& option,const std::wstring& mode,int argc,wchar_t** argv){
    town=&mesh;
    if(mesh.roomPages.empty()){
        if(!option.empty()&&option!=L"legacy")throw std::runtime_error("Stage unavailable in this layout");
        return;
    }
    if(mesh.roomPages.size()!=pages)throw std::runtime_error("Incomplete room catalogue");
    for(int i=0;i<lots;i++){
        auto& b=blocks[city::housing::street(i)];
        b.parcels.push_back(i);
        for(int k=i;k<pages;k+=lots){
            b.low=lo(b.low,box(k).low);b.high=hi(b.high,box(k).high);
        }
    }
    motion=option==L"steady"?Steady:option==L"bold"?Bold:Travel;
    verbose=mode==L"--stagecheck"||mode==L"--islandviews"||mode==L"--facadeviews";
    const bool views=mode==L"--islandviews"&&argc>=6;
    const int height=views?number(argv[2],3841)*9/16:1080;
    locked=option!=L"roam"&&option!=L"steady"&&option!=L"bold"&&(views||!option.empty());
    requested=0;
    if(locked){
        if(!option.empty())requested=parse(option,height);
        // Always union the entire actual batch, even with explicit extras.
        if(views)for(int j=5;j<argc;j++)requested|=shot(argv[j],height);
    }
}
StageLayout layout(const Mesh& mesh){
    if(mesh.roomPages.empty())return {};
    const auto& first=mesh.roomPages.front();
    pool={first.first,first.beginNode,0,0,pages};
    std::array<int,pages> ts{},ns{};
    for(int k=0;k<pages;k++){
        auto& p=mesh.roomPages[k];
        ts[k]=p.end-p.first;ns[k]=p.endNode-p.beginNode;
        if(locked&&requested.test(k)){pool.roomTris+=ts[k];pool.roomNodes+=ns[k];}
        if(verbose)printf("STAGE P%d %s %d triangles %d nodes\n",address(k),names[k/lots],ts[k],ns[k]);
    }
    if(!locked){
        // Stable addresses: a new neighbour must never displace another
        // resident payload. Only the directory and arriving pages change.
        for(int i=0;i<layers;i++){
            int start=i*lots;
            auto peak=[&](auto& a){return *std::max_element(a.begin()+start,a.begin()+start+lots);};
            auto& b=banks[i];
            b={pool.roomTris,pool.roomNodes,peak(ts),peak(ns)};
            pool.roomTris+=b.triStride*slots[i];pool.roomNodes+=b.nodeStride*slots[i];
        }
    }
    if(!mesh.emitRoom)scratch.reserve(pool.roomNodes);
    auto bytes=[](size_t t,size_t n){return t*(sizeof(Tri)+1+sizeof(cityMap::Face))+n*sizeof(Node);};
    printf("STAGE %s reserve %zu of %zu B (triangles, BVH, motion flags, weather)\n",
        locked?"plan":"roam",bytes(pool.roomTris,pool.roomNodes),
        bytes(mesh.roomPages.back().end-pool.fixedTris,mesh.roomPages.back().endNode-pool.fixedNodes));
    return pool;
}
void publish(Mask mask){
    if(mask==resident)return;
    auto begin=steady_clock::now();size_t old=transfers;
    std::array<Node,2*pages+1> head{};
    std::array<Ticket,pages> work;
    if(town->emitRoom&&!locked){
        // A teleport may need an entire block before the next frame.
        // Prepare the first missing room inline and the rest concurrently.
        bool inlineJob=false;
        for(int k=0;k<lots;k++)if(mask.test(k)&&!resident.test(k)){
            if(forecastLot==k&&forecast.valid()){
                work[k]=std::move(forecast);forecastLot=-1;++hits;
            }else if(inlineJob)work[k]=startRoom(k);
            else inlineJob=true;
        }
    }
    int t=0,b=0;
    std::array<Mask,layers> used{};
    if(!locked)for(int k=0;k<pages;k++)if(mask.test(k)&&resident.test(k)){
        auto& bank=banks[k/lots];
        used[k/lots].set((offsets[k].face-bank.face)/bank.triStride);
    }
    for(int k=0;k<pages;k++){
        auto& p=town->roomPages[k];
        auto& slot=offsets[k];
        if(!mask.test(k)){
            head[p.root]={V(1.e10f),0,V(1.e10f),-1};
            slot={};continue;
        }
        int nt=p.end-p.first,nb=p.endNode-p.beginNode;
        if(!locked){
            if(slot.face>=0){head[p.root]=slot.root;continue;}
            int tier=k/lots,j=0;
            auto& bank=banks[tier];
            while(j<slots[tier]&&used[tier].test(j))++j;
            if(j>=slots[tier])throw std::runtime_error("Stage slot overflow");
            used[tier].set(j);
            t=bank.face+j*bank.triStride;b=bank.node+j*bank.nodeStride;
        }
        if(slot.face!=t||slot.node!=b){
            if(town->emitRoom){
                auto ready=work[k].valid()?work[k].get():prepareRoom(k);
                auto& room=ready.room;
                // Node 0 lives in the directory. The rest of this temporary
                // tree can be rebased in place and released after the copy.
                for(Node& q:room.tree)q.start+=q.count?pool.fixedTris+t:pool.fixedNodes+b-1;
                slot.root=room.tree.front();
                rebuildMs+=ready.ms;
                ++rebuilt;
                stageWrite(t,nt,room.tris.data(),b,nb,room.tree.data()+1);
            }else{
                auto rebase=[&](Node q){
                    q.start+=q.count?pool.fixedTris+t-p.first:pool.fixedNodes+b-p.beginNode;
                    return q;
                };
                slot.root=rebase(box(k));
                scratch.clear();
                for(int j=p.beginNode;j<p.endNode;j++)scratch.push_back(rebase(town->tree[j]));
                stageWrite(t,nt,town->tris.data()+p.first,b,nb,scratch.data());
            }
            transfers+=nt*sizeof(Tri)+nb*sizeof(Node);
            slot.face=t;slot.node=b;
        }
        head[p.root]=slot.root;
        t+=nt;b+=nb;
    }
    for(int j=pages;j>=2;--j){
        auto& a=head[j*2-1];auto& c=head[j*2];
        if(a.count<0)head[j]=c;
        else if(c.count<0)head[j]=a;
        else head[j]={lo(a.low,c.low),j*2-1,hi(a.high,c.high),0};
    }
    stagePublish(head.data()+2);
    transfers+=(2*pages-1)*sizeof(Node);++changes;resident=mask;
    lastMs=duration<double,std::milli>(steady_clock::now()-begin).count();
    if(locked||verbose){
        printf("STAGE publish %zu bytes %.3f ms",transfers-old,lastMs);
        for(int i=0;i<pages;i++)if(mask.test(i))printf(" P%d/%s",address(i),names[i/lots]);
        printf("\n");
    }
}
void anticipate(const Camera& c,int h,const FocusFrame* f){
    if(!town->emitRoom)return;
    int want=-1;
    if(f&&f->predicting){
        float best=reach(c,h)+16;
        for(auto& block:blocks)if(block.range(f->ahead)<best)
        for(int k:block.parcels)if(!resident.test(k)){
            float ahead=distance(f->ahead,k);
            if(ahead<best&&ahead<distance(c.eye,k)){best=ahead;want=k;}
        }
    }
    if(forecast.valid()){
        if(forecastLot==want||forecast.wait_for(milliseconds(0))!=std::future_status::ready)return;
        forecast.get();forecastLot=-1;
    }
    if(want>=0){forecast=startRoom(want);if(forecast.valid())forecastLot=want;}
}
void warm(){
    if(town&&!town->roomPages.empty()&&town->emitRoom){
        auto& m=static_cast<const city::Block&>(*town);
        size_t rules=m.dwellings.capacity()*sizeof(city::housing::Recipe),largest=0;
        for(auto& r:m.dwellings)rules+=r.extraBytes();
        for(int base=0;base<pages;base+=lots){
            size_t peak=0;
            for(int k=base;k<base+lots;k++){
                auto& p=m.roomPages[k];
                peak=std::max(peak,sizeof(Mesh)+(p.end-p.first)*sizeof(Tri)+(1+p.endNode-p.beginNode)*sizeof(Node));
            }
            largest+=peak;
        }
        auto& last=m.roomPages.back();
        size_t raw=(last.end-pool.fixedTris)*sizeof(Tri)+(last.endNode-pool.fixedNodes)*sizeof(Node);
        if(m.tris.size()!=pool.fixedTris||m.tree.size()!=pool.fixedNodes||
           m.tris.capacity()!=m.tris.size()||m.tree.capacity()!=m.tree.size())
            throw std::runtime_error("CPU detail still allocated");
        printf("RECIPE CPU full %zu rules %zu index %zu ray caches <= %zu bytes\n",
               raw,rules,m.indexBytes(),largest);
    }
    if(locked){
        publish(requested);
        printf("STAGE locked before first frame, %zu bytes transferred\n",transfers);
    }
}
}
extern "C" void stageFrame(const Camera* c,int h,const FocusFrame* f){
    if(staging::studyFocus)f=staging::studyFocus;
    if(!staging::locked){
        staging::publish(staging::roam(*c,h,f));
        staging::anticipate(*c,h,f);
    }
}
namespace staging {
// Fixed exposure and identical local pans. Separate the first sample of
// each cut from subsequent samples, including readback but no disk or UI.
void benchmark(){
    if(!pool.leaves||(locked&&requested!=all))throw std::runtime_error("Use --stagebench or --stage all --stagebench");
    constexpr int w=1280,h=720;
    std::vector<unsigned> image(w*h);
    std::vector<double> cuts,pans;
    auto light=city::estuary::take(464);
    daybook::prepare(light);rain::skyClock=light.observation;
    for(int round=-1;round<8;round++)for(int id:{464,465,472}){
        auto lens=city::estuary::take(id).camera;
        V right=unit(cross(up(),lens.look-lens.eye));
        auto generation=changes;
        for(int i=0;i<8;i++){
            auto c=lens;
            c.eye+=right*((i-3.5f)*.026f);
            auto start=steady_clock::now();
            draw(c,w,h,light.dusk,light.time,0,true,image.data());
            double ms=duration<double,std::milli>(steady_clock::now()-start).count();
            if(round>=0)(i==0?cuts:pans).push_back(ms);
        }
        if(changes-generation!=(locked?0:1))throw std::runtime_error("Unexpected room reload during pan");
    }
    auto report=[](const char* phase,std::vector<double>& samples){
        std::sort(samples.begin(),samples.end());
        size_t n=samples.size();
        printf("STAGE BENCH %s %s 1280x720 %zu frames median %.3f p95 %.3f max %.3f ms\n",
            locked?"all":"roam",phase,n,(samples[n/2-1]+samples[n/2])*.5,
            samples[(n*95+99)/100-1],samples.back());
    };
    report("cut",cuts);report("move",pans);
    printf("RECIPE GPU uploads %zu rebuild time %.3f ms mean %.3f ms\n",rebuilt,rebuildMs,
        rebuilt?rebuildMs/rebuilt:0.);
}
// Reuse the live cameras' clocks, weather and production renderer. Rows
// describe the same dolly at three addresses, always from far to near.
void facadeViews(const std::filesystem::path& folder){
    if(!pool.leaves||!std::filesystem::create_directory(folder))
        throw std::runtime_error("Use --facadeviews with a fresh folder");
    struct Subject{int shot,lot;float height,side,lift,nearRange;};
    constexpr Subject subjects[]={{458,0,5.7f,-.21f,.53f,17.f},{465,3,4.8f,-.29f,.72f,20.f},{471,5,7.3f,.26f,.46f,25.f}};
    for(auto s:subjects){
        auto a=city::estuary::take(s.shot);
        auto& place=city::housing::homes[s.lot];
        daybook::prepare(a);rain::skyClock=a.observation;
        for(float d:{146.f,67.f,s.nearRange}){
            V focus(0,s.height,0);
            auto eye=focus+V(d*s.side,d==s.nearRange?-.91f:d*s.lift,-d);
            Camera c{place.room(eye),place.room(focus),52};
            auto path=folder/(std::to_string(s.shot)+"_"+std::to_string(int(d))+".png");
            shoot(c,1920,1080,8,a.dusk,a.time,path.wstring());
            auto state=resident&building(s.lot);
            auto expected=locked?requested&building(s.lot):d==146.f?Mask(0):
                d==67.f?bit(s.lot)|bit(s.lot+lots):building(s.lot);
            printf("FACADE P%d dolly %.0f range %.1f m layers %d%d%d\n",address(s.lot),d,
                rangeTo(c.eye,s.lot+lots),int(state.test(s.lot)),int(state.test(s.lot+lots)),int(state.test(s.lot+2*lots)));
            if(state!=expected)throw std::runtime_error("Wrong facade layers for comparison");
        }
    }
}
void test(){
    auto require=[](bool ok){if(!ok)throw std::runtime_error("Residential stage check failed");};
    require(town&&pool.leaves==pages);
    if(locked){
        require(requested==resident);
        auto before=transfers;
        for(int i=0;i<lots;i++){
            Camera c{box(i).low,box(i).high,58};stageFrame(&c,1080,nullptr);
        }
        require(transfers==before&&resident==requested);
        printf("STAGE locked PASS %zu pages, no in-take transfers\n",resident.count());
        return;
    }
    auto selection=parse(L"464,472,P5467",1080);
    require((selection&Mask(63))==(bit(0)|bit(1)|bit(2)|bit(3)|bit(5)));
    require((selection&building(3))==building(3));
    require((parse(L"458,464,465,472,W0,W1,W2",1080)&rooms)==rooms);
    require(parse(L"W0",1080).count()==21&&parse(L"W1",1080).count()==27);
    require(parse(L"W2",1080).count()==9&&parse(L"W2",1080).test(pages-1));
    require((parse(L"458,464,465,472",1080)&Mask(63))==Mask(63));
    for(auto s:{L"-1",L"9999999",L"0458",L"458,",L"P9999",L"W3",L"W",L"1x"}){
        bool failed=false;
        try{parse(s,1080);}catch(const std::runtime_error&){failed=true;}
        require(failed);
    }
    std::vector<unsigned> image(1920*1080);
    for(int id:{464,458,465,472,465,464}){
        auto a=city::estuary::take(id);
        auto expected=id==472?bit(5):id==465?bit(3)|bit(4):bit(0)|bit(1)|bit(2);
        auto before=rebuilt;auto prior=resident;
        daybook::prepare(a);rain::skyClock=a.observation;
        draw(a.camera,1920,1080,a.dusk,a.time,0,false,image.data());
        if(id==458||id==464){
            require((resident&rooms).count()==slots[0]&&resident.test(id==458?0:2));
            require((resident&rooms&~parse(L"W0,W1,W2",1080)).none());
            if(town->emitRoom)require(rebuilt-before==(resident&~prior).count());
        }else require((resident&rooms)==expected);
        auto after=transfers;
        stageFrame(&a.camera,1080,nullptr);
        require(after==transfers);
    }
    Camera c{box(5).high+up(250),box(5).high,60};
    auto move=[&](float d){
        c.eye=box(5).high+up(d);
        stageFrame(&c,1080,nullptr);
    };
    move(250);require(resident.none());
    float radius=reach(c,1080);
    FocusFrame f{};f.predicting=true;f.ahead=c.eye-up(4);
    c.eye=box(5).high+up(radius+10);f.ahead=c.eye-up(4);
    stageFrame(&c,1080,&f);require((resident&rooms).none());
    bool predicted=forecastLot==5;
    auto before=hits;
    c.eye=box(5).high+up(radius+2);f.ahead=c.eye-up(4);
    stageFrame(&c,1080,&f);require((resident&rooms)==bit(5));
    if(predicted)require(hits==before+1);
    printf("RECIPE forecast hits %d\n",hits);
    auto last=changes;
    for(int i=0;i<25;i++)move(radius+(i%2?1.f:-1.f));
    require(last==changes);
    move(radius*1.3f);require((resident&rooms).none());
    c.fov=22;move(radius*1.3f);require(resident==building(5));
    move(360);require(resident.none());
    c.fov=60;
    for(int tier:{1,2}){
        auto m=bit(5+tier*lots);
        c.eye=box(5+lots).high+up(150);
        float top=c.eye.y-rangeTo(c.eye,5+lots);
        auto step=[&](float factor){
            c.eye.y=top+staging::radius(tier,c,1080)*factor;
            stageFrame(&c,1080,nullptr);
        };
        step(1.4f);require((resident&m).none());
        step(1.03f);require((resident&m).none());
        step(.99f);require((resident&m).any());
        for(int j=0;j<25;j++){step(j%2?.99f:1.01f);require((resident&m).any());}
        step(1.31f);require((resident&m).none());
        require((plan(c,540)&m).none()&&(plan(c,2160)&m).any());
        step(.61f);
        FocusFrame preview{};
        stageFrame(&c,720,&preview);
        auto generation=changes;
        for(int height:{360,540,720,360,720})stageFrame(&c,height,&preview);
        require(changes==generation&&(resident&m).any());
    }
    // Movement is distinct from predicting a doorway while standing.
    c.eye=box(5+lots).high+up(140);
    float top=c.eye.y-rangeTo(c.eye,5+lots);
    c.eye.y=top+staging::radius(2,c,1080)*.86f;
    auto rest=roam(c,1080,nullptr);
    FocusFrame travel{};travel.predicting=travel.travelling=true;travel.ahead=c.eye;
    auto moving=roam(c,1080,&travel);
    require(rest==building(5));
    if(motion==Steady)require(moving==rest);
    else require(moving.test(5+lots)&&!moving.test(5+2*lots));
    // Exercise the last address past bit 63, including an actual upload.
    move(360);
    auto& lastBox=box(pages-1);
    c.eye=(lastBox.low+lastBox.high)*.5f;c.look=c.eye+up();
    stageFrame(&c,1080,nullptr);
    require((resident&building(lots-1))==building(lots-1));
    printf("FACADE PASS both thresholds, hysteresis, resolution, adaptive preview, zoom\n");
    printf("STAGE roam PASS cuts, forecast, hysteresis, lens, eviction, parser. %zu switches %zu bytes\n",changes,transfers);
}
}
