#pragma once
#include "foley.hpp"
#include "shop_pcm.hpp"
#include "spatial.hpp"
#include "acoustics.hpp"
namespace lane {
// Only the render thread reads the city clock and weather. The device thread
// receives value snapshots. It never touches the GPU, rain model or camera.
struct Listener {
    Camera camera{};
    double day=0,hour=0;
    float wind=1,rain=0;
    bool bakery=false;
    float sign=1,waves=1,perchRain=0,cafeWind=1;
    bool shopAudition=false,headphones=false;
    // Historical WAV exports keep the v035 source layout and signal path.
    bool citySound=false,bypass=false;
    int study=-1;
    float manualDoor=-1,dormDoor=0,gate=0;
    unsigned entry=0;
    float practiceDoor=0,commonLeaf=0;
    float officeFront=0,officeRear=0;
};
inline Listener listener(Camera c,const astro::Epoch& sky,bool calendar,float sec){
    Listener q{c,sky.day,sky.hour,1,0,calendar&&sky.bakery};
    auto flow=rain::windField();
    V board=city::heroFront[city::Bakery].board();
    if(flow.mode==squall::Repeat)q.wind=q.sign=q.cafeWind=calendar?rain::model.wind/14:1;
    else{
        q.wind=.09f+2.25f*flow.power(c.eye,sec,.08f);
        q.sign=flow.power(board,sec,.48f);
        q.cafeWind=flow.power(city::heroFront[city::MilkCafe].board(),sec,.48f);
        q.waves=flow.wave(city::S::bridgeS,sec);
    }
    if(rain::active){
        const auto& air=rain::seasonal()?rain::forecast::sky.exposed.water.air:rain::model.view.air;
        q.rain=rain::skyCell(air.data(),c.eye).b;
        q.perchRain=rain::skyCell(air.data(),board).b;
    }
    return q;
}
struct Path {
    float l,r,pan,damping;
    static Path from(Camera c,V source,float reach,float level){
        V d=source-c.eye,f=unit(c.look-c.eye);
        float range=len(d),pan=dot(unit(cross(up(),f)),unit(d));
        float behind=sat(-dot(unit(d),f));
        float gain=level*(1-.23f*behind)/sqrtf(1+dot(d,d)/(reach*reach));
        float air=1-expf(-1.64f/(1+.027f*range+1.6f*behind));
        return {gain*sqrtf(.5f-.42f*pan),gain*sqrtf(.5f+.42f*pan),pan,air};
    }
};
struct Ears {
    // Fractional delay between ears (up to 25 samples). Glide between
    // successive poses to avoid clicks on a pan, a cut or a change in heat.
    float ring[32]{},filtered=0;
    unsigned index=0;
    Path p{0,0,0,.5f};
    void apply(float dry,Path goal,Stereo& mix){
        if(index==0)p=goal;
        p.l+=.006f*(goal.l-p.l);p.r+=.006f*(goal.r-p.r);
        p.pan+=.006f*(goal.pan-p.pan);p.damping+=.006f*(goal.damping-p.damping);
        filtered+=p.damping*(dry-filtered);
        ring[index&31]=filtered;
        float lag=25*fabsf(p.pan);
        unsigned i=index-unsigned(lag);
        float a=ring[i&31],delayed=a+(ring[(i-1)&31]-a)*(lag-int(lag));
        mix.add(p.l*(p.pan>0?delayed:filtered),p.r*(p.pan>0?filtered:delayed));
        index++;
    }
};
struct Voice {
    const Clip* clip=nullptr;
    V pos{};
    float reach=0,level=0;
    int cursor=0;
    Ears ears;
    Path goal{};
    bool fresh=true;
    acoustic::Shade shade;
    bool simmer=false;
    float sample(Stereo& out){
        int n=int(clip->wave.size());
        float x=cursor>=0&&cursor<n?clip->wave[cursor]:0;
        x=shade.process(x);
        if(cursor>=0)ears.apply(x,goal,out);
        ++cursor;
        if(simmer&&cursor==n)cursor=0;
        else if(cursor>n+48)clip=nullptr;
        return x;
    }
};
// Different return times for the hard shopfronts and the open ends of
// the street. A lossy orthogonal feedback network diffuses the late sound.
template<int N> struct Wall {
    float wave[N]{},last=0;
    int cursor=0;
    float next(float x){
        last+=.46f*(wave[cursor]-last);
        wave[cursor]=x;
        if(++cursor==N)cursor=0;
        return last;
    }
};
struct Street {
    Wall<1123> left;Wall<1493> right;Wall<2143> opposite;Wall<3011> roof;
    float a=0,b=0,c=0,d=0;
    void bounce(Stereo& s){
        float mid=.235f*(a+b+c+d);
        a=left.next(.7f*s.r+.3f*s.l+mid-.47f*a);
        b=right.next(.7f*s.l+.3f*s.r+mid-.47f*b);
        c=opposite.next(.5f*(s.l+s.r)+mid-.47f*c);
        d=roof.next(.5f*(s.l-s.r)+mid-.47f*d);
        s.add(.24f*a+.14f*c+.11f*d,.23f*b+.15f*c-.11f*d);
    }
};
// Short early returns from the curved soffit, followed by diffuse stone
// reflections. Delay reads glide with clearance under an arch. Only the wet
// send and return are changed at the mouth, never the source clock.
struct Returns {
    struct Line {
        std::array<float,4096> ring{};
        unsigned cursor=0;
        float read(float lag)const{
            unsigned n=unsigned(lag);
            float a=ring[(cursor-n)&4095],b=ring[(cursor-n-1)&4095];
            return a+(lag-n)*(b-a);
        }
        void put(float v){ring[cursor++&4095]=v;}
    };
    // A first reflection from each face, then a common diffuse tail.
    // Round-trip distances use a source at the listener. Each tap carries
    // a one-pole loss and a bearing. Values are art controls, not lab data.
    struct SurfaceReturn {
        float lag=0,target=0,pan=0,bearing=0,volume=0,level=0,low=0,cut=0;
        void aim(float distance,float balance,float weight,float treble,bool reset){
            target=std::clamp(2.f*distance*rate/343.f,57.f,3950.f);
            bearing=balance;level=weight/(1+.28f*distance);cut=treble;
            if(reset){lag=target;pan=bearing;volume=level;low=0;}
        }
        void add(const Line& line,Stereo& out,float wet){
            lag+=.002f*(target-lag);pan+=.003f*(bearing-pan);volume+=.002f*(level-volume);
            low+=cut*(line.read(lag)-low);
            float x=wet*volume*low;
            out.add(x*(1-.66f*pan),x*(1+.66f*pan));
        }
    };
    SurfaceReturn faces[6];
    float timber=0,targetTimber=0,feedback=.39f;
    void boundaries(Camera view,bool on,float opened,bool fresh){
        auto box=::rooms::cafe();V p=box.local(view.eye);
        targetTimber=on&&box.contains(view.eye)?smooth(0,.66f,p.z):0;
        bool wake=!timber&&targetTimber>0;
        if(fresh)timber=targetTimber;
        if(targetTimber<=0)return;
        V right=unit(cross(up(),view.look-view.eye));
        float side=dot(right,box.right),forward=dot(right,box.inward);
        bool init=wake||fresh;
        // Soft rug at the entrance, boards, beams, plaster, curtains
        // in front of the glass and a full wall of stocked shelves.
        float rug=(1-smooth(.66f,.91f,fabsf(p.x+3.24f)))*(1-smooth(2.21f,2.69f,p.z));
        float seal=1-opened*(1-smooth(.58f,2.26f,fabsf(p.x+3.28f)));
        faces[0].aim(p.y-.14f,0,.24f-.16f*rug,.59f-.43f*rug,init);
        faces[1].aim(box.height-p.y,0,.192f,.47f,init);
        faces[2].aim((5+p.x)*box.width*.1f,-side,.22f,.52f,init);
        faces[3].aim((5-p.x)*box.width*.1f,side,.22f,.52f,init);
        faces[4].aim(p.z,-forward,.247f*seal,.71f,init);
        faces[5].aim(box.depth-p.z,forward,.115f,.21f,init);
        feedback=.355f-.061f*rug-.084f*(1-seal);
    }
    Line early;
    Wall<1361> north;
    Wall<1889> south;
    Wall<2333> east;
    Wall<2843> west;
    float a=0,b=0,c=0,d=0,delay=680,stone=0,room=0,windL=0,windR=0;
    float stoneGoal=0,roomGoal=0,delayGoal=680;
    void set(V ear,bool on,bool fresh,float open=0,float gate=0){
        acoustic::Space space(ear);
        if(open>0){
            V p=city::ignis::local(ear);
            if(p.x>=56.4f&&p.x<62&&p.z>=41.2f&&p.z<48.4f)
                space.indoors-=.294f*open*(1-smooth(56.4f,60.44f,p.x));
        }
        if(gate>0){
            V p=city::ignis::local(ear);
            if(fabsf(p.x)<6&&p.z>=12&&p.z<19&&p.y>=20.8f&&p.y<28.1f){
                float vent=gate*smooth(19,12,p.z)*smooth(5,1.8f,fabsf(p.x));
                space.vault*=1-.64f*vent;space.indoors*=1-.77f*vent;
            }
        }
        stoneGoal=on?space.vault:0;roomGoal=on?space.indoors:0;
        if(!stoneGoal&&stone<1.e-7f)stone=0;
        if(!roomGoal&&room<1.e-7f)room=0;
        delayGoal=stoneGoal>0?std::clamp(2*space.clearance*rate/343.f,100.f,1075.f):delay;
        if(fresh){stone=stoneGoal;room=roomGoal;delay=delayGoal;}
    }
    void apply(Stereo& sound,Stereo& weather){
        if(stone==0&&room==0&&stoneGoal==0&&roomGoal==0&&!timber&&!targetTimber)return;
        timber+=.00057f*(targetTimber-timber);
        if(!targetTimber&&timber<1.e-6f)timber=0;
        stone+=.00045f*(stoneGoal-stone);
        room+=.00045f*(roomGoal-room);
        delay+=.00014f*(delayGoal-delay);
        float shelter=.72f*stone+.92f*room;
        windL+=.137f*(weather.l-windL);windR+=.137f*(weather.r-windR);
        weather.l+=shelter*(.37f*windL-weather.l);
        weather.r+=shelter*(.37f*windR-weather.r);
        float strength=stone+.45f*room;
        float dry=.5f*(sound.l+sound.r);
        early.put(dry*strength);
        float first=early.read(delay),second=early.read(1250+delay*.44f);
        // Orthogonal feedback, with absorption increasing in the high band.
        float k=.67f*stone+.40f*room+(feedback-.40f)*timber;
        float mid=.5f*(a+b+c+d),input=strength*dry;
        float x=north.next(input+k*(mid-a));
        float y=south.next(.80f*input+k*(mid-b));
        float z=east.next(.69f*first+k*(mid-c));
        float w=west.next(.64f*second+k*(mid-d));
        a=x;b=y;c=z;d=w;
        float wet=stone+.5f*room-.22f*timber;
        if(timber>0)for(auto& face:faces)face.add(early,sound,timber*1.31f);
        sound.add(wet*(.43f*first+.24f*second+.34f*a+.31f*c-.16f*d),
                  wet*(.33f*first+.34f*early.read(1609+delay*.41f)+.31f*b+.35f*d-.19f*c));
    }
};
struct Air {
    Band deep{47,202},leaves{520,2600},cloth{148,680},drizzle{970,5400};
    float sample(Dice& d,float wind,float rain){
        return (.0016f+.0027f*wind)*deep(d.noise())+wind*(.00145f*leaves(d.noise())+.00285f*cloth(d.noise()))
              +rain*.012f*drizzle(d.noise());
    }
};
using PCM=std::array<short,2*block>;
// The PCM lives in the viewer, so playback never opens a file on the audio thread.
struct ShopSounds {
    template<size_t N> static Clip mono(const short (&samples)[N]){
        Clip out;out.wave.reserve(N);
        for(short x:samples)out.wave.push_back(x/32768.f);
        return out;
    }
    static Clip kettle(){
        auto id=FindResourceW(nullptr,MAKEINTRESOURCEW(363),MAKEINTRESOURCEW(10));
        if(!id)throw std::runtime_error("Missing simmer");
        auto pcm=static_cast<const short*>(LockResource(LoadResource(nullptr,id)));
        int n=int(SizeofResource(nullptr,id)/sizeof(short));
        if(!pcm||n!=426240)throw std::runtime_error("Kitchen PCM");
        Clip c;c.wave.reserve(n);
        for(int i=0;i<n;i++)c.wave.push_back(pcm[i]/32768.f);
        return c;
    }
    Clip broth=kettle();
    Clip bell=mono(shop_pcm::doorbell),oak=mono(shop_pcm::oak),iron=mono(shop_pcm::iron);
    // Night staff move slowly at the hall and let the lighter rear leaf
    // settle quietly. Derive each cue once, never allocate in the audio loop.
    static Clip hinge(const Clip& wood,float speed,float damping){
        Clip result;
        float low=0;
        for(size_t i=0;;i++){
            float t=float(i)*speed;
            size_t j=size_t(t);
            if(j+1>=wood.wave.size())break;
            float x=wood.wave[j]+(wood.wave[j+1]-wood.wave[j])*(t-j);
            low+=damping*(x-low);
            result.wave.push_back(low*smooth(0,154.f,float(wood.wave.size())-t));
        }
        return result;
    }
    Clip frontIn=hinge(oak,.909f,.37f),frontOut=hinge(oak,1.036f,.128f);
    Clip rearIn=hinge(oak,1.184f,.306f),rearOut=hinge(oak,1.284f,.121f);
    static const ShopSounds& get(){static const ShopSounds clips;return clips;}
    bool contains(const Clip* src)const{return src==&bell||src==&oak||src==&iron;}
};
inline V doorway(){
    const auto& cafe=city::heroFront[city::MilkCafe];
    return cafe.pt(-.328f*cafe.width,2.28f,.34f);
}
struct Mixer {
    const Sounds& bank;
    Dice d{1615803u},air{4913u};
    Air west,east;
    Band low{53,326},hiss{750,4700},foam{460,2200},lap{145,700};
    Street street;
    acoustic::Shade ovenShade,quayShade;
    std::unique_ptr<Returns> rooms=std::make_unique<Returns>();
    Ears water,hearth;
    Voice voices[Spatial::voices];
    std::unique_ptr<Spatial> spatial;
    float blend=0;
    bool prepareHeadphones(){
        if(!spatial)spatial=Spatial::create();
        return spatial!=nullptr;
    }
    const ShopSounds& shopSounds=ShopSounds::get();
    Dice visits{731963u},hardware{253204u};
    int nextBell=1930,nextWood=691,nextIron=1570,nextCool=242;
    int tick=0,rolls=0,songCount=0;
    float wind=0,rain=0;
    double previous=-1;
    bool wasOpen=false;
    float lastGate=0,lastPractice=0,lastCommon=0;
    float lastOfficeFront=0,lastOfficeRear=0;
    int nextBird=75,nextLap=16,nextSpark=7;
    explicit Mixer(const Sounds& library):bank(library){}
    void play(const Clip& clip,V p,float reach,float gain,int delay=0){
        for(auto& v:voices)if(!v.clip){
            v={&clip,p,reach,gain,-delay};return;
        }
    }
    template<size_t N> const Clip& one(const Clip (&clips)[N]){
        return clips[unsigned(d.unit01()*N)%N];
    }
    // The audition uses a separate set of scheduled events. No change of
    // viewpoint, occlusion switch or head movement can trigger a visit.
    int visitor=-100000;
    float aperture=0;
    unsigned lastEntry=0;
    void arrive(){
        visitor=tick;
        play(shopSounds.bell,doorway(),3.3f,.137f);
    }
    void audition(const Listener& q){
        const bool hours=acoustic::openForService(q.hour);
        auto at=[&](int a,int b,int c){return tick==a||tick==b||tick==c;};
        if(q.study==0&&hours){
            if(tick==424)arrive();
            if(at(120,558,935))play(bank.cups[0],acoustic::innerTable(),3.5f,.158f);
        }
        if(q.study==::rooms::visitID&&hours){
            auto site=::rooms::cafe();
            if(tick==143)arrive();
            if(at(49,527,1350))play(bank.birds[2],site.world({-.08f,3.38f,-5.1f}),9,.123f);
            if(tick==893)play(bank.cups[1],site.world({-1.925f,1.14f,3.73f}),2.14f,.074f);
            if(tick==1525)play(bank.cups[0],site.world({-1.663f,1.03f,1.803f}),2.53f,.093f);
        }
        if(q.study==1&&at(105,506,944)){
            auto& corner=city::heroFront[city::Orrery];
            play(bank.birds[2],corner.pt(-1.6f,3.68f,1.63f),10,.152f);
        }
        if(q.study==2&&at(142,556,949))
            play(bank.laps[1],acoustic::ripple(1.32f),13,.52f);
        ++tick;
    }
    // One visit, two strikes in the same clip. The timer is independent of the
    // camera, of the sign gusts, and of the RNG driving birds and canal water.
    void shopEvents(const Listener& q){
        if(tick>=nextBell){
            if(q.shopAudition&&q.manualDoor<0&&acoustic::openForService(q.hour))arrive();
            nextBell=tick+int(visits.range(7000,16000));
        }
        if(tick>=nextWood&&q.sign>.51f){
            if(q.shopAudition)
                play(shopSounds.oak,city::heroFront[city::Bakery].board(),2.8f,.217f*sat(q.sign));
            nextWood=tick+int(hardware.range(1180,2380));
            nextIron=std::max(nextIron,tick+157);
        }
        if(tick>=nextIron&&q.cafeWind>.64f){
            if(q.shopAudition)
                play(shopSounds.iron,city::heroFront[city::MilkCafe].board(),2.65f,.182f*sat(q.cafeWind));
            nextIron=tick+int(hardware.range(1330,2560));
            nextWood=std::max(nextWood,tick+157);
        }
    }
    // The scene emits sounds independently of where a camera moves.
    void events(const Listener& q,const bake::Frame& batch){
        double day=q.day,hour=q.hour;
        bool bakery=q.bakery;
        float flame=batch.flame,rainLevel=q.perchRain,waves=q.waves;
        auto& shop=city::heroFront[city::Bakery];
        // Use actual changes of the bread inventory. Limit the rate when
        // the solar clock runs fast and skip seeks, cuts and rewinds.
        double minute=hour*60;
        if(bakery&&wasOpen&&minute>previous&&minute-previous<1.8){
            bake::Shift shift(day);
            for(auto& bake:shift.run)for(int board=0;board<4;board++){
                double first=bake.done+2.+board*2.25;
                auto crosses=[&](double t){return previous<t&&minute>=t;};
                V p=shop.pt(.062f+board*.85f,1.12f,1.48f);
                if(crosses(first-.016))play(bank.cloth,p,2,.54f);
                if(crosses(first)){
                    play(bank.bread[board],p,2.6f,.83f);
                    rolls++;
                }
                if(crosses(first+.18)&&minute-previous<.01)
                    play(bank.bread[(board+2)%4],p,2.1f,.57f);
            }
        }
        previous=minute;wasOpen=bakery;
        if(q.manualDoor>=0&&q.entry!=lastEntry){
            if(q.entry&&acoustic::openForService(q.hour))arrive();
            lastEntry=q.entry;
        }
        if(q.manualDoor>=0&&acoustic::openForService(q.hour)&&(tick%2181==868||tick%2181==1644)){
            bool bar=tick%2181==868;
            play(bank.cups[bar?1:0],::rooms::cafe().world(bar?V(-1.925f,1.14f,3.73f):V(-1.663f,1.03f,1.803f)),2.38f,.072f);
        }
        // Use the existing small crockery and embers, only during service.
        // Place sounds at the tables and fire, never attach them to the lens.
        V room=city::ignis::local(q.camera.eye);
        // A loop keeps its phase on the mixer clock. Crossing the service
        // threshold changes its level, never restarts it on the first bubble.
        bool nearRange=q.citySound&&!previousTown&&room.x>=22&&room.x<=39&&
            room.z> -34&&room.z< -16&&room.y>=20.8f&&room.y<26.4f;
        float boil=nearRange?loom::busy(float(hour)):0;
        float level=boil*smooth(-16.f,-21.f,room.z)*(.26f+.74f*smooth(-21.f,-23.6f,room.z));
        bool playing=false;
        for(auto& v:voices)if(v.simmer){
            if(level<=0){v.clip=nullptr;v.simmer=false;continue;}
            playing=true;v.level=.179f*level;
        }
        if(level>0&&!playing)for(auto& v:voices)if(!v.clip){
            v={&shopSounds.broth,city::ignis::world({30.32f,loom::stockSurface,loom::hearthZ}),11.f,.179f*level,(tick%888)*block};
            v.simmer=true;break;
        }
        if(boil>.03f&&(tick%213==53||tick%367==19))
            play(bank.sparks[(tick/53)%2],city::ignis::world({35.57f,21.96f,-32.07f}),7,.28f*level);
        if(q.citySound&&!previousTown&&room.x>21&&room.x<41&&room.z<12&&room.z> -22&&
           room.y>20.8f&&room.y<32){
            bool meal=(hour>=6&&hour<9)||(hour>=11.5&&hour<14)||(hour>=17.5&&hour<20.5);
            if(meal&&(tick%951==104||tick%951==696)){
                int n=(tick/951+(tick%951==104?0:1))%3;
                play(bank.cups[n%2],city::ignis::world({city::ignis::columns[n],21.72f,n?4.2f:-11.39f}),5,.129f);
            }
            if(hour>=16&&hour<23&&tick%247==64)
                play(bank.sparks[(tick/247)%2],city::ignis::world({38.85f,21.36f,5.68f}),4.65f,.328f);
        }
        // Oak under load, water and two morning perches. Use the common
        // sound palette without consuming the bakery's random sequence.
        if(q.citySound&&!previousTown&&room.x> -42&&room.x<27&&room.z> -43&&room.z<24&&room.y>15&&room.y<31){
            using namespace city::ignis;
            if((lastGate<=.075f&&q.gate>.075f)||(lastGate>=.925f&&q.gate<.925f))
                play(shopSounds.oak,world({q.gate>lastGate?1.83f:-1.83f,22.39f,12}),4.28f,.23f);
            if(tick%13==0){
                int i=tick/13;
                V point=world(spring+disk((i%8+.5f)*tau/8)*1.35f);
                point.y=city::terrain.floor(world(spring))+.575f;
                // Overlap eight raised envelopes. Each spout starts a
                // different variation on the next pass, independent of cuts.
                int variation=(3*i+5*(i/8))%8;
                play(bank.jets[variation],point,5.92f,.269f);
            }
            if(hour>=5.3&&hour<18.2&&(tick%809==103||tick%809==471)){
                bool left=tick%809==103;
                play(bank.birds[left?2:1],world({left?-5.74f:6.62f,23.35f,left?6.89f:-3.15f}),11.12f,.162f*(1-.82f*sat(rainLevel)));
            }
        }
        if(q.citySound&&!previousTown&&fabsf(room.x+31)<11&&fabsf(room.z-12)<14&&
           ((lastPractice<=.075f&&q.practiceDoor>.075f)||(lastPractice>=.925f&&q.practiceDoor<.925f))){
            using namespace city::ignis;
            float x=practiceX+(q.practiceDoor>lastPractice?halfGate:-halfGate);
            play(shopSounds.oak,world({x,22.26f,12}),4.03f,.186f);
        }
        // A quiet hearth behind the rug. Its small sparks are not a loop and
        // use no random numbers from the street. No invented students or steps.
        if(q.citySound&&!previousTown&&room.x> -23&&room.x< -6&&room.z>12&&room.z<24&&room.y<25.72f){
            using namespace city::ignis;
            if((lastCommon<=.075f&&q.commonLeaf>.075f)||(lastCommon>=.925f&&q.commonLeaf<.925f))
                play(shopSounds.oak,world({pivotX,22.12f,commonZ}),3.6f,.158f);
            if(room.z>16&&(tick%1229==123||tick%1229==504||tick%1229==687||tick%1229==1064))
                play(bank.sparks[(tick/163)%2],world({-7.07f,21.3f,20.05f}),4.56f,.369f);
        }
        if(q.citySound&&!previousTown&&room.x>0&&room.x<20&&room.z>10&&room.z<23){
            auto leaf=[&](float old,float now,int door){
                bool opening=old<=.075f&&now>.075f;
                if(!opening&&!(old>=.925f&&now<.925f))return;
                bool rear=door==city::ignis::officeExit;
                const Clip& clip=rear?(opening?shopSounds.rearIn:shopSounds.rearOut):
                                      (opening?shopSounds.frontIn:shopSounds.frontOut);
                play(clip,city::ignis::world(city::ignis::officePivot(door)+up(1.15f)),rear?3.2f:3.6f,opening?.093f:.061f);
            };
            leaf(lastOfficeFront,q.officeFront,city::ignis::officeEntry);
            leaf(lastOfficeRear,q.officeRear,city::ignis::officeExit);
        }
        lastOfficeFront=q.officeFront;lastOfficeRear=q.officeRear;
        lastCommon=q.commonLeaf;
        lastPractice=q.practiceDoor;
        lastGate=q.gate;
        shopEvents(q);
        if(q.manualDoor<0&&q.citySound&&q.shopAudition&&acoustic::openForService(q.hour)&&tick-visitor==116)
            play(bank.cups[0],acoustic::innerTable(),3.5f,.072f);
        if(tick>=nextCool){
            int board=int(d.range(0,4));
            if(batch.steam[board]>.1f)
                play(one(bank.crust),shop.pt(.062f+board*.85f,1.18f,1.48f),.92f,batch.steam[board]*.41f);
            nextCool=tick+int(d.range(131,299));
        }
        if(tick>=nextBird){
            if(hour>4.93&&hour<18.6&&rainLevel<3.2f){
                bool closeSong=songCount%2!=0;
                V perch=closeSong?shop.pt(d.range(-8,11),6,1):shop.pt(d.range(-9,26),8,14);
                float gain=(hour<8.5?.19f:.102f)*d.range(.6f,1.f);
                play(one(bank.birds),perch,10,gain);
                songCount++;
            }
            nextBird=tick+int(d.range(320,654));
        }
        if(tick>=nextLap){
            play(one(bank.laps),(q.citySound?acoustic::ripple():city::S::bridgeS-up(3))+side(d.range(-11,11)),26,d.range(.19f,.34f)*waves);
            nextLap=tick+int(d.range(41,207));
        }
        if(tick>=nextSpark){
            if(flame>.02f)play(one(bank.sparks),shop.pt(-1.21f,1.4f,-3.86f),5,d.range(.26f,1.18f)*flame);
            nextSpark=tick+int(d.range(7,43));
        }
        tick++;
    }
    static short pcm(float v){
        float x=3.2f*v;
        return short(std::lround(32767*x/sqrtf(1+x*x)));
    }
    void render(const Listener& q,PCM& out){
        auto& shop=city::heroFront[city::Bakery];
        float t=tick*.01f;
        auto batch=q.bakery?bake::Shift(q.day).at(float(q.hour*60),q.wind):bake::Frame{};
        float flame=batch.flame;
        if(q.study>=0)audition(q);else events(q,batch);
        const bool propagation=q.citySound&&!q.bypass;
        aperture=q.shopAudition&&acoustic::openForService(q.hour)?
            acoustic::visitOpening((tick-1-visitor)*.01f):0;
        if(q.study==::rooms::visitID)aperture=acoustic::openForService(q.hour)?::rooms::doorAt(t):0;
        if(q.manualDoor>=0)aperture=q.manualDoor;
        const V furnace=shop.pt(-1.21f,1.4f,-3.86f);
        const V canal=q.citySound?acoustic::ripple():city::S::bridgeS-up(3);
        if(q.citySound){
            rooms->set(q.camera.eye,propagation,tick==1,q.dormDoor,q.gate);
            rooms->boundaries(q.camera,propagation,aperture,tick==1);
        }
        ovenShade.aim(q.camera.eye,furnace,aperture,propagation,tick==1);
        quayShade.aim(q.camera.eye,canal,aperture,propagation,tick==1);
        V oven=ovenShade.path.point,bankPoint=quayShade.path.point;
        float heat=flame*(.96f+.18f*sinf(5.22f*t)+.12f*sinf(12.1f*t));
        float waves=q.waves*(.79f+.16f*sinf(1.7f*t)+.11f*cosf(3.32f*t));
        auto firePath=Path::from(q.camera,oven,6,heat);
        auto quay=Path::from(q.camera,bankPoint,30,waves);
        const bool target=q.headphones&&spatial;
        auto* head=(target||blend>0)?spatial.get():nullptr;
        float* input[Spatial::count]{};
        if(head){
            head->start(blend==0);
            if(tick==1&&target)blend=1;
            input[Spatial::oven]=head->feed(Spatial::oven,q.camera,oven,6,heat);
            input[Spatial::quay]=head->feed(Spatial::quay,q.camera,bankPoint,30,waves);
        }
        for(int k=0;k<Spatial::voices;k++){
            auto& v=voices[k];
            if(!v.clip)continue;
            float gain=v.level;
            V emitter=city::ignis::local(v.pos);
            bool hinges=v.clip==&shopSounds.oak&&(fabsf(emitter.x)<2||fabsf(emitter.x+31)<2)&&fabsf(emitter.z-12)<.2f;
            if(shopSounds.contains(v.clip)&&!hinges)
                gain*=q.shopAudition?1-smooth(5,14,len(q.camera.eye-v.pos)):0;
            v.shade.aim(q.camera.eye,v.pos,aperture,propagation,v.fresh);
            if(propagation&&!previousTown&&fabsf(emitter.x)<10&&emitter.z<11.9f&&emitter.z> -14){
                V p=city::ignis::local(q.camera.eye);
                if((p.z>=12||p.x<-22)&&p.x>=-40&&p.x<27&&p.z<24&&p.y>=20.8f&&p.y<28.1f){
                    float pass=q.gate*smooth(6,1.78f,fabsf(p.x));
                    v.shade.path.gain*=.071f+.929f*pass;
                    v.shade.path.cut*=.043f+.957f*pass*pass;
                    if(v.fresh){v.shade.gain=v.shade.path.gain;v.shade.cut=v.shade.path.cut;}
                }
            }
            V audible=v.shade.path.point;
            v.goal=Path::from(q.camera,audible,v.reach,gain);
            if(head)input[k]=head->feed(k,q.camera,audible,v.reach,gain,v.fresh);
            v.fresh=false;
        }
        // Generate each signal once, in the original random order. Keep the
        // stereo path warm for live A/B switches, including mid-note changes.
        std::array<Stereo,block> direct{},weather{};
        for(int i=0;i<block;i++){
            Stereo& sample=direct[i];
            for(int k=0;k<Spatial::voices;k++)if(voices[k].clip){
                float x=voices[k].sample(sample);
                if(head)input[k][i]=x;
            }
            float fire=.030f*low(air.noise())+.0095f*hiss(air.noise());
            float wave=.0068f*foam(air.noise())+.0128f*lap(air.noise());
            fire=ovenShade.process(fire);wave=quayShade.process(wave);
            if(head){input[Spatial::oven][i]=fire;input[Spatial::quay][i]=wave;}
            hearth.apply(fire,firePath,sample);
            water.apply(wave,quay,sample);
            wind+=.0004f*(q.wind-wind);rain+=.0004f*(sat(sqrtf(q.rain/18.f))-rain);
            weather[i].add(.83f*west.sample(air,wind,rain),.83f*east.sample(air,wind,rain));
        }
        if(head)head->finish();
        for(int i=0;i<block;i++){
            Stereo s=direct[i];
            if(head){
                blend=sat(blend+(target?1.f:-1.f)/(6*block));
                const auto& h=head->mix[i];
                s.l+=(h.l-s.l)*blend;s.r+=(h.r-s.r)*blend;
            }
            if(q.citySound)rooms->apply(s,weather[i]);
            street.bounce(s);
            s.add(weather[i].l,weather[i].r);
            out[2*i]=pcm(s.l);out[2*i+1]=pcm(s.r);
        }
    }
};
} // namespace lane
