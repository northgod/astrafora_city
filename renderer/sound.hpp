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
    float terraceDoor=0,meeting=-1;
    float filmTime=0;
    unsigned showerMask=0;
    bool squareVoices=true;
    city::visitors::Moment wels{};
};
inline city::cut::Echo waterside(V eye){
    if(!previousTown&&city::eastlock::beside(eye)){
        V p=city::eastlock::local(eye);
        V bank=city::eastlock::point({std::clamp(p.x,-42.f,60.f),-.44f,std::clamp(p.z,-4.91f,4.91f)});
        float gain=.64f*smooth(35,7,len(bank-eye));
        if(gain>.001f)return {bank,gain};
    }
    if(!previousTown&&city::wholesale::enabled()){
        namespace trade=city::wholesale;
        V p=trade::local(eye);
        if(p.x>=0&&p.x<trade::span+46&&fabsf(p.z)<50){
            V lip=trade::point({fminf(p.x,trade::span),city::northfair::frame().water+.07f,-2.4f});
            float level=smooth(46,9,len(lip-eye));
            if(level>.001f)return {lip,.71f*level};
        }
    }
    // A continuous waterline under the landing stage. The winches are idle.
    int dock=city::ports::beside(eye);
    if(dock>=0&&!previousTown){
        const auto& b=city::ports::banks[dock];V p=b.local(eye);
        float lower=dock==city::ports::Sea&&city::haven::enabled()?-58.f:-b.half;
        if(dock==city::ports::Timber&&city::northfair::enabled())lower=-103;
        V lip=b.point({std::clamp(p.x,lower,b.half),b.water+.07f,-2.4f});
        float level=smooth(dock==city::ports::East?32.f:46.f,9,len(lip-eye));
        if(level>.001f)return {lip,(dock==city::ports::East?.56f:.71f)*level};
    }
    if(!city::slip::bare&&!previousTown){
        // Project along the submerged sleepers so a moving lens does not
        // jump from one row of piles to the other in the middle of the bay.
        V p=city::slip::local(eye);
        if(p.x>-57&&p.x<29&&p.z>-31&&p.z<40){
            V lip=city::slip::point({-18.28f,city::slip::water+.06f,fminf(3.22f,fmaxf(-3.22f,p.z))});
            float k=smooth(47,13,len(lip-eye));
            if(k>.001f)return {lip,.63f*k};
        }
    }
    if(!city::sail::bare&&!previousTown){
        V p=city::sail::local(eye);
        if(p.x>-68&&p.x<88&&fabsf(p.z)<61){
            float best=48.f;city::cut::Echo echo{};
            for(float x:{-26.f,-10.14f,3.38f,13.52f,27.f,55.f}){
                V pole=city::sail::soundPoint(x);
                float d=len(pole-eye);
                if(d<best){best=d;echo={pole,.62f*smooth(48,17,d)};}
            }
            if(echo.level>0)return echo;
        }
    }
    return city::cut::sound(eye);
}
inline Listener listener(Camera c,const astro::Epoch& sky,bool calendar,float sec){
    Listener q{c,sky.day,sky.hour,1,0,calendar&&sky.bakery};
    q.filmTime=sec;
    if(calendar&&sky.cycle&&!city::visitors::bare&&!city::visitors::pools.empty())
        q.wels=city::visitors::phase(sky.day,sky.hour,city::visitors::speed);
    auto flow=rain::windField();
    V board=city::heroFront[city::Bakery].board();
    if(flow.mode==squall::Repeat)q.wind=q.sign=q.cafeWind=calendar?rain::model.wind/14:1;
    else{
        q.wind=.09f+2.25f*flow.power(c.eye,sec,.08f);
        q.sign=flow.power(board,sec,.48f);
        q.cafeWind=flow.power(city::heroFront[city::MilkCafe].board(),sec,.48f);
        auto channel=city::cut::chart.locate(c.eye);
        q.waves=flow.wave(city::eastlock::beside(c.eye)||(channel.reach>0&&fabsf(channel.z)<64)||
            (!city::sail::bare&&len(c.eye-city::sail::soundPoint(0))<84)||
            (!city::slip::bare&&len(c.eye-city::slip::point({}))<60)||
            city::ports::beside(c.eye)>=0?c.eye:city::S::bridgeS,sec);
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
    int square=-1,sluice=-1;
    float sample(Stereo& out){
        int n=int(clip->wave.size());
        float x=cursor>=0&&cursor<n?clip->wave[cursor]:0;
        x=shade.process(x);
        if(cursor>=0)ears.apply(x,goal,out);
        ++cursor;
        if((simmer||square>=0||sluice>=0)&&cursor==n)cursor=0;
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
    void set(V ear,bool on,bool fresh,float open=0,float gate=0,float terrace=0){
        acoustic::Space space(ear);
        if(terrace>0){
            V p=city::ignis::local(ear);
            if(p.x>=35&&p.x<=41.5f&&p.y>20.7f&&p.y<24){
                float vent=terrace*smooth(35,40,p.x)*smooth(3,.54f,fabsf(p.z-loom::dining::doorZ));
                space.vault*=1-.69f*vent;space.indoors*=1-.79f*vent;
            }
        }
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
    static Clip resource(int number,int samples){
        auto id=FindResourceW(nullptr,MAKEINTRESOURCEW(number),MAKEINTRESOURCEW(10));
        if(!id)throw std::runtime_error("Missing dorm sound");
        auto pcm=static_cast<const short*>(LockResource(LoadResource(nullptr,id)));
        int n=int(SizeofResource(nullptr,id)/sizeof(short));
        if(!pcm||n!=samples)throw std::runtime_error("Dorm PCM length");
        Clip c;c.wave.reserve(n);
        for(int i=0;i<n;i++)c.wave.push_back(pcm[i]/32768.f);
        return c;
    }
    Clip broth=resource(363,426240),watcher=resource(366,54720),chime=resource(367,185280);
    Clip chatter=resource(372,576000),falls=resource(751,13*rate);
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
    Clip greatBell=hinge(chime,.58f,.42f);
    Clip strike=resource(752,34560),fry=hinge(strike,1.21f,.84f),heavy=hinge(strike,.92f,.67f);
    // The same slap, pitched down and followed by water returning to the pool.
    Clip lunge=hinge(strike,.586f,.85f);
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
    float immersed=0,waterLowL=0,waterLowR=0;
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
    float lastTerrace=0,lastMeeting=-1;
    double hallSecond=-1;
    int tolls=0,calls=0;
    int bathJets=0,drips=0,showerJets=0;
    float lastFilm=-1,lastRiver=-1,lastWheel=-1,lastLock=-1;
    float lastHunt=-1;
    int splashes=0;
    city::visitors::Moment priorWels{};
    int breaches=0;
    int nextBird=75,nextLap=16,nextSpark=7,nextCanvas=83;
    int yardKnocks=0,innSounds=0;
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
    double towerSecond=-1.e30;
    int nextStroke=0,strokesLeft=0,towerStrikes=0;
    void towerHour(const Listener& q){
        using namespace city::meridian;
        float radius=len(city::flat(q.camera.eye-city::S::clock));
        if(!q.citySound||previousTown||radius>=535||q.study>=0){
            towerSecond=-1.e30;strokesLeft=0;return;
        }
        // Epoch.day includes a fractional seasonal offset, independent
        // of local solar time. Only changes in its integer day count here.
        double now=3600*(floor(q.day)*24+q.hour);
        // No chimes on a camera cut, a time seek or a repeated snapshot.
        // The count follows the city clock; spacing follows the sound card.
        if(now<towerSecond||now-towerSecond>1.)strokesLeft=0;
        else if(floor(now/3600)>floor(towerSecond/3600)){
            strokesLeft=chimes(int(floor(q.hour)));
            nextStroke=tick;
        }
        towerSecond=now;
        if(strokesLeft<=0||tick<nextStroke)return;
        V bell=world(up(bellHeight)),wall=world({62,18,53});
        float gain=(1-smooth(271,535,radius))*(.487f-.012f*(strokesLeft%3));
        auto lag=[](float distance){return int(distance*(rate/343.f));};
        play(shopSounds.greatBell,bell,141,gain,lag(len(bell-q.camera.eye)));
        if(!q.bypass)play(shopSounds.greatBell,wall,72,gain*.219f,
                          lag(len(bell-wall)+len(wall-q.camera.eye)));
        ++towerStrikes;--strokesLeft;nextStroke=tick+beatTicks;
    }
    void marketVoices(const Listener& q){
        using namespace city::meridian;
        // No listener footsteps. Each group emits at head height, a
        // different phase of the same edited field, with normal occlusion.
        const bool nearSquare=q.citySound&&!previousTown&&q.squareVoices&&
            city::sq(q.camera.eye-city::S::clock)<128*128;
        // Reuse the three market voices. Only one of the two markets
        // can be within earshot, even from their nearest approach.
        namespace fair=city::northfair;
        static_assert(fair::groups==3);
        bool nearFair=q.citySound&&!previousTown&&q.squareVoices&&fair::enabled()&&
            city::sq(q.camera.eye-fair::point({0,0,29}))<91*91;
        for(int patch=0;patch<3;patch++){
            float weight=0;
            V source;
            if(nearSquare){
                for(int i=3*patch;i<std::min(3*patch+3,noon::count);i++){
                    auto& row=noon::rows[i];
                    if(!noon::visible(i,float(q.hour),true))continue;
                    float w=smooth(row.open+.143f,row.open+.6f,float(q.hour))*
                            smooth(row.close-.197f,row.close-.59f,float(q.hour));
                    source+=row.at(0,1.62f)*w;weight+=w;
                }
            }
            V position=world(source/fmaxf(weight,.001f)+up(1.44f));
            if(nearFair){
                position=fair::point(fair::talks[patch]);
                weight=fair::gain(patch,float(q.hour))*(patch==1?1.41f:.69f);
            }
            if(!nearSquare&&!previousTown&&q.citySound&&q.squareVoices&&city::wholesale::enabled()){
                namespace trade=city::wholesale;
                V p=trade::local(q.camera.eye);
                // Patch 0 still belongs to the small market. The nearest
                // active landing and the ledger hall share the other loops.
                if(p.x>7&&p.x<255&&fabsf(p.z-49)<105&&patch>0){
                    unsigned mask=trade::mask(float(q.hour));
                    V at(106,4.68f,84);
                    if(patch==1){
                        float best=1e6f;
                        for(int i=0;i<8;i++)if(mask&(1u<<i)){
                            float d=fabsf(trade::berth(i)-p.x);
                            if(d<best){best=d;at={trade::berth(i),3.08f,22};}
                        }
                        weight=best<46?.76f:0;
                    }else weight=(mask&0x3fffffu)?.85f:0;
                    float blend=smooth(7,19,p.x);
                    position=trade::point(at);weight*=blend;
                }
            }
            if(!previousTown&&q.citySound&&q.squareVoices&&city::northgate::enabled()&&
               city::sq(q.camera.eye-city::northgate::gate)<205*205){
                position=city::northgate::voicesAt(patch,float(q.hour),weight);
                // The first group of merchants is a hundred metres away.
                // Reuse their voices after the original loop has faded.
                if(patch==0&&city::letters::enabled()){
                    V porch=city::letters::at({-5.5f,1.971f,-1.42f});
                    if(city::sq(q.camera.eye-porch)<48*48){
                        position=porch;
                        weight=city::letters::visible(city::letters::Counter,float(q.hour))?.137f:0;
                    }
                }
            }
            float fade=smooth(47,16,len(q.camera.eye-position));
            float target=fade*sqrtf(weight)*(.088f+.017f*sinf(.73f*patch+tick*.0042f));
            Voice* v=nullptr;
            for(auto& a:voices)if(a.square==patch){v=&a;break;}
            if(target<=.00001f){
                if(v){v->level*=.87f;if(v->level<.0005f)*v={};}
                continue;
            }
            if(!v)for(auto& a:voices)if(!a.clip){
                v=&a;
                a={&shopSounds.chatter,position,6.3f,0.f,((tick+patch*413)%1200)*block};
                a.square=patch;break;
            }
            if(v){v->level+=(target-v->level)*.08f;v->pos=position;}
        }
    }
    // Each apron radiates from the foot of the sheet. Never restart the loop
    // when a listener comes back into range. No RNG shared with other streets.
    void westWater(const Listener& q){
        namespace w=city::intake;
        namespace mill=city::mills;
        const bool present=q.citySound&&!previousTown;
        // The lighter is moored. Only water against the planking, never
        // an off-screen shift of men at the empty fitting benches.
        if(present&&!city::relay::bare&&tick%62==13&&city::sq(q.camera.eye-city::relay::origin)<36*36){
            int slot=(tick/62)%6;
            V p=city::relay::point(city::relay::keel()+V(-4.5f+1.8f*slot,.15f,slot%2?1.39f:-1.39f));
            play(bank.laps[slot],p,6.8f,.205f);
        }
        // Idle workshop: the same hearth embers heard in the hall, with
        // their own clock. No footsteps or blows from absent workers.
        const auto& court=city::cut::chart;
        if(present&&!city::cut::noCourt&&!city::cut::bare&&
           q.hour>=7&&q.hour<18&&tick%193==49&&
           fabsf(q.camera.eye.x-court.courtX)<17&&fabsf(q.camera.eye.z-court.courtZ)<17)
            play(bank.sparks[(tick/193)%3],city::cut::craftBank.point({2.02f,1.14f,5.91f}),5.12f,.41f);
        // Do not read the renderer's moving poses from the mixer thread.
        namespace lock=city::eastlock;
        bool atLock=present&&lock::beside(q.camera.eye);
        if(atLock||lastLock>=0){
            auto s=lock::sample(q.filmTime,float(q.hour));
            if(atLock&&lastLock>=0&&q.filmTime>lastLock&&q.filmTime-lastLock<.54f){
                auto prev=lock::sample(lastLock,float(q.hour));
                for(bool in:{false,true})if((in?prev.inGate:prev.outGate)>0&&(in?s.inGate:s.outGate)==0)
                    play(bank.mallet[1],lock::point({(in?-lock::heel:lock::heel)-lock::mitre,1.52f,0}),7.65f,.47f);
                if(fabsf(s.velocity)>.5f&&tick%47==8)
                    play(bank.laps[(tick/47)%6],lock::point({s.boat-5.76f,s.level,.22f}),5.8f,.172f*fabsf(s.velocity));
            }
            for(int j=0;j<2;j++){
                V source=lock::point(s.jet(j?1.f:-1.f));
                float gain=atLock?.272f*s.flow*smooth(51,14,len(source-q.camera.eye)):0;
                Voice* v=nullptr;
                for(auto& c:voices)if(c.sluice==5+j){v=&c;break;}
                if(!v&&gain>.0001f)for(auto& c:voices)if(!c.clip){
                    c={&shopSounds.falls,source,5.85f,0,((tick%1300)*block+33391+j*166117)%(13*rate)};
                    c.sluice=5+j;v=&c;break;
                }
                if(v){
                    v->pos=source;v->level+=.13f*(gain-v->level);
                    if(!atLock||v->level<.00001f)*v={};
                }
            }
        }
        lastLock=atLock?q.filmTime:-1;
        V millJet=mill::at(1.09f,.41f,0);
        float yardDist=len(q.camera.eye-millJet);
        bool working=present&&!mill::bare&&mill::opening>0&&yardDist<73;
        if(working&&lastWheel>=0&&q.filmTime>lastWheel&&q.filmTime-lastWheel<.54f){
            for(int k=0;k<3;k++){
                auto cycle=[&](float t){
                    return floorf(mill::phase(t,k)-(.925f+mill::dropPhase()));
                };
                if(cycle(q.filmTime)>cycle(lastWheel))
                    play(bank.mallet[k],mill::at(1.06f,4.42f,5.28f+.98f*k),5.4f,.56f);
            }
            int paddle=int(mill::turns(q.filmTime)*24);
            if(paddle!=int(mill::turns(lastWheel)*24))
                play(bank.laps[paddle%6],millJet,5.72f,.253f*sqrtf(mill::opening));
        }
        lastWheel=working?q.filmTime:-1;
        Voice* rush=nullptr;
        for(auto& v:voices)if(v.sluice==4){rush=&v;break;}
        if(working&&!rush)for(auto& v:voices)if(!v.clip){
            v={&shopSounds.falls,millJet,4.08f,0.f,((tick%1300)*block+33391)%(13*rate)};
            v.sluice=4;rush=&v;break;
        }
        if(rush){
            float level=working?.161f*sqrtf(mill::opening)*smooth(73,25,yardDist):0;
            rush->level+=.087f*(level-rush->level);
            if(!working&&rush->level<.00001f)*rush={};
        }
        const bool close=present&&city::sq(q.camera.eye-w::gate)<152*152;
        for(int i=0;i<4;i++){
            Voice* v=nullptr;
            for(auto& a:voices)if(a.sluice==i){v=&a;break;}
            if(!v&&!close)continue;
            V source=w::strike(i);
            float r=len(q.camera.eye-source);
            float gain=close?smooth(132,42,r)*(.302f+.026f*sat(q.rain*.06f)):0.f;
            if(gain<.0001f){
                if(v){v->level*=.84f;if(v->level<.0001f)*v={};}
                continue;
            }
            if(!v)for(auto& a:voices)if(!a.clip){
                v=&a;
                a={&shopSounds.falls,source,5.7f,0,((tick%1300)*block+i*153331)%(13*rate)};
                a.sluice=i;break;
            }
            if(v)v->level+=(gain-v->level)*.091f;
        }
        // Film time is also used by the swimming rig. Do not replay a
        // take on every audio block while paused or after a large seek.
        if(close&&lastRiver>=0&&q.filmTime>lastRiver&&q.filmTime-lastRiver<.55f&&
           riverLife::feeding(lastRiver)<0&&riverLife::feeding(q.filmTime)>=0){
            V rise=w::at(riverLife::riseX,.257f,riverLife::riseZ);
            if(city::sq(q.camera.eye-rise)<9*9)play(bank.rise,rise,2.68f,.462f);
        }
        lastRiver=close?q.filmTime:-1;
        // Crossing in film time, never a proximity trigger. Leave enough
        // distance for the spatial path to move the source behind the ear.
        float advance=q.filmTime-lastHunt;
        if(present&&lastHunt>=0&&advance>0&&advance<.55f){
            city::boil::nearby(q.camera.eye,q.filmTime,34.f,[&](const feedingRun::Strike& e){
                if(e.age<0||lastHunt>=q.filmTime-e.age)return;
                float r=len(q.camera.eye-e.p);
                float gain=.81f*e.power*smooth(34,16,r);
                const auto& clip=e.power<.76f?shopSounds.fry:e.power>1.02f?shopSounds.heavy:shopSounds.strike;
                // A block may arrive one frame late. Never discard the snap.
                play(clip,e.p+up(.06f),4.4f,gain,int(rate*fmaxf(0,r/343.f-e.age)));
                splashes++;
            });
        }
        auto a=q.wels;
        if(present&&advance>0&&advance<.55f&&a.site>=0&&priorWels.site==a.site&&
           priorWels.day==a.day&&priorWels.age<0&&a.age>=0&&a.age-priorWels.age<.56f){
            V p=city::visitors::pools[a.site].p+up(.12f);
            float dist=len(q.camera.eye-p);
            if(dist<61.f){
                int delay=int(rate*fmaxf(0,dist/343.f-a.age));
                float gain=smooth(61,29,dist);
                play(shopSounds.lunge,p,8.9f,.985f*gain,delay);
                play(shopSounds.strike,p,7.2f,.346f*gain,delay+int(.068f*rate));
                play(bank.laps[3],p,6.5f,.51f*gain,delay+int(.273f*rate));
                ++breaches;
            }
        }
        priorWels=present?a:city::visitors::Moment{};
        lastHunt=present?q.filmTime:-1;
        // Water brushes the piles and the half-submerged creel, quietly
        // underneath the four falls. No footsteps for a moving camera.
        if(close&&len(q.camera.eye-w::at(13,.39f,11))<18.f){
            int k=tick%1821;
            if(k==228||k==835||k==1281){
                bool basket=k==1281;
                V p=basket?w::at(14.36f,.43f,10.75f):w::at(k==228?10.32f:13.8f,.34f,11.44f);
                play(bank.laps[(tick/1821+(k==228?2:basket?3:5))%6],p,2.8f,basket?.182f:.103f);
            }
        }
        if(present&&city::sq(q.camera.eye-w::landing())<65*65){
            int cycle=tick/490,k=tick%490;
            if(k==19||k==162||k==387){
                int slot=(cycle+(k==19?0:k==162?2:5))%6;
                play(bank.laps[slot],w::pool(-37+slot*3.f,.41f,31+(slot%3)*1.1f),9.f,.34f);
            }
        }
    }
    void careRoom(const Listener& q){
        namespace c=city::care;
        if(!q.citySound||!c::enabled()||tick%857!=231)return;
        for(int i=0;i<c::Outside;i++){
            V p=c::local(i,q.camera.eye);
            if(fabsf(p.x)>=c::sites[i].half||p.z<.16f||p.z>c::sites[i].depth-.2f||p.y<0||p.y>5.4f)continue;
            if(i==c::Watch){
                if(c::visible(c::Inventory,float(q.hour)))
                    play(shopSounds.iron,c::at(i,{5.99f,1.19f,4.43f}),2.63f,.106f);
            }else if(q.hour>=9&&q.hour<17)
                play(bank.cloth,c::at(i,i==c::Home?V(-5.39f,.96f,4.9f):V(-3.24f,1.01f,3.47f)),2.83f,.081f);
        }
    }
    void bookCourt(const Listener& q){
        namespace bc=city::bookcourt;
        if(!q.citySound||previousTown||!bc::enabled()||(tick%701!=178&&tick%547!=91))return;
        int i=tick%701==178?bc::InkMill:bc::Foundry;
        if(!bc::open(i,float(q.hour)))return;
        V p=bc::local(i,q.camera.eye);
        if(fabsf(p.x)>6.81f||p.z<.13f||p.z>10.21f||p.y<0||p.y>5.6f)return;
        if(i==bc::InkMill)play(bank.cloth,bc::at(i,{3.26f,1.066f,4.42f}),2.94f,.081f);
        else play(bank.mallet[2],bc::at(i,{3.052f,1.152f,4.231f}),3.49f,.124f);
    }
    void bookRoom(const Listener& q){
        namespace b=city::bookshop;
        if(!q.citySound||!b::enabled()||!b::inside(q.camera.eye)||!b::visible(b::Trading,float(q.hour)))return;
        // A dry brush of cloth against a cover, close to the binder only.
        if(tick%709==178)
            play(bank.cloth,b::at(b::visible(b::Sewing,float(q.hour))?b::sewingDesk:V(1.53f,1.09f,-5.19f)),2.42f,.087f);
    }
    void printRoom(const Listener& q){
        namespace shop=city::imprint;
        if(!q.citySound||previousTown||!shop::enabled()||
           city::sq(q.camera.eye-city::northgate::gate)>184*184||
           !shop::visible(shop::Open,float(q.hour)))return;
        V d=q.camera.eye-shop::base();
        if(fabsf(dot(d,shop::X))>11.4f||fabsf(dot(d,shop::Z)-4.8f)>6.1f||d.y<0||d.y>4.4f)return;
        // A quiet double tap seating the forme; the paper belongs to the
        // other end of the room. No outside loop or voices of a new crowd.
        int beat=tick%593;
        if(beat==91||beat==122)
            play(bank.mallet[beat==91?0:2],shop::at({-.39f,1.112f,3.77f}),4.12f,beat==91?.121f:.074f);
        if(tick%709==178&&shop::visible(shop::Bind,float(q.hour)))
            play(bank.cloth,shop::at({7.273f,1.102f,4.473f}),2.6f,.074f);
    }
    void serviceLane(const Listener& q){
        namespace yards=city::ostler;
        if(!q.citySound||previousTown||!yards::enabled()||city::sq(q.camera.eye-city::northgate::gate)>155*155)return;
        auto p=city::northgate::local(q.camera.eye);
        float hour=float(q.hour);
        if(p.x<37||p.x>78||p.y>15)return;
        if(yards::awake(yards::Breakfast,hour)&&p.x>49.2f&&p.x<66.4f&&
           p.z>108.2f&&p.z<118.8f&&tick%911==113)
            play(bank.cups[(tick/911)%2],yards::cupAt,3.7f,.102f);
        if(yards::awake(yards::Forge,hour)&&p.z>38&&p.z<67){
            if(tick%179==47)play(bank.sparks[(tick/179)%3],yards::coalAt,4.29f,.34f);
            if(tick%857==687)play(shopSounds.iron,yards::rackAt,3.16f,.176f);
        }
        if(yards::awake(yards::Woodshop,hour)&&p.z>19&&p.z<48){
            int beat=tick%567;
            if(beat==277||beat==315||beat==382)play(bank.mallet[beat%3],yards::spokeAt,4.12f,.365f);
        }
    }
    void events(const Listener& q,const bake::Frame& batch){
        towerHour(q);
        marketVoices(q);
        westWater(q);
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
        serviceLane(q);
        printRoom(q);
        bookRoom(q);
        bookCourt(q);
        careRoom(q);
        namespace inn=city::haven;
        if(q.citySound&&!previousTown&&inn::enabled()&&inn::open(inn::Tap,float(hour))&&inn::inside(inn::cabin(q.camera.eye))){
            if(tick%927==182){
                play(bank.cups[(tick/927)%2],inn::guest(inn::service),4.2f,.103f);
                ++innSounds;
            }
            if(tick%283==56){
                play(bank.sparks[(tick/283)%2],inn::guest(inn::fire),5.3f,.282f);
                ++innSounds;
            }
        }
        // Use the existing small crockery and embers, only during service.
        // Place sounds at the tables and fire, never attach them to the lens.
        V room=city::ignis::local(q.camera.eye);
        int wetWing=loom::waterworks::bayWing(room);
        if(q.citySound&&!previousTown&&wetWing>=0){
            namespace w=loom::waterworks;
            V ear=w::drawing(room,wetWing);
            auto atWing=[&](V p){return city::ignis::world(w::place(p,wetWing));};
            int level=w::level(room.y);
            // The spout is the same moving water as the forecourt jets.
            // Keep the closed stack silent in the rooms above.
            if(level==1&&tick%17==0&&w::flow(float(hour))>.01f){
                V p=atWing({w::spoutX,w::water+.069f,w::spoutZ});
                float baffle=ear.z<20.41f?.24f:1.f;
                play(bank.jets[(tick/17)%8],p,6.49f,.226f*baffle*w::flow(float(hour)));
                bathJets++;
            }
            if(level==1&&q.showerMask)for(int i=0;i<w::showers;i++){
                if(!(q.showerMask&(1u<<i))||tick%13!=(4+3*i)%13)continue;
                V foot=atWing({w::roseX(i),w::bath+.23f,w::roseZ(i)});
                float gain=ear.z<20.41f?.052f:.217f;
                play(bank.jets[((tick/13)+3+2*i)%8],foot,4.1f,gain);
                showerJets++;
            }
            if(!level){
                V p=city::ignis::world({w::dropX,w::works+.161f,w::dropZ});
                if(tick%45==8)play(bank.laps[(tick/45)%6],p,5.74f,.138f);
                if(lastFilm>=0&&q.filmTime>lastFilm&&q.filmTime-lastFilm<.45f&&
                   floorf(q.filmTime*.487f)>floorf(lastFilm*.487f)){
                    play(bank.laps[(drips+3)%6],p,7.59f,.37f);
                    drips++;
                }
            }
        }
        lastFilm=q.filmTime;
        // At the entrance the very same clock is audible during a free
        // walk. Do not toll on an edit, a backwards jump or a time preset.
        // The chapter 5 take already has its own sample-accurate schedule.
        double now=(hour-23.)*3600.;
        if(q.citySound&&!previousTown&&q.meeting<0&&lastMeeting<0&&
           fabsf(room.x)<12&&room.z>=8&&room.z<24&&room.y>19.6f&&room.y<28&&
           now>hallSecond&&now-hallSecond<.48){
            using namespace city::ignis;
            for(int j=0;j<terrace::strikes;j++){
                double at=j*double(arrival::halfBeat);
                if(hallSecond<at&&now>=at){
                    play(shopSounds.chime,world(arrival::dial),8.f,.291f-.007f*(j%3));
                    ++tolls;
                }
            }
        }
        hallSecond=now;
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
        if(q.citySound&&!previousTown&&room.x>21&&room.x<44&&room.z<12&&room.z> -22&&
           room.y>20.8f&&room.y<32){
            using namespace city::ignis;
            if(lastTerrace<=.07f&&q.terraceDoor>.07f)
                play(shopSounds.frontIn,world(terrace::hingeAt(-1)+up(1.36f)),3.7f,.173f);
            if(lastTerrace>.19f&&q.terraceDoor<=.19f)
                play(shopSounds.frontOut,world({terrace::x,21.94f,terrace::z}),3.4f,.17f);
            if(q.meeting>=0&&lastMeeting>=0&&q.meeting>=lastMeeting){
                auto crossed=[&](float at){return lastMeeting<at&&q.meeting>=at;};
                if(crossed(terrace::meowAt)){
                    play(shopSounds.watcher,world(terrace::watcher(q.meeting)+up(.286f)),3.6f,.255f);
                    ++calls;
                }
                for(int j=0;j<terrace::strikes;j++)if(crossed(terrace::bellAt+j*terrace::interval)){
                    // The clock is back in the entrance hall. Use its actual bearing.
                    play(shopSounds.chime,world(arrival::dial),32.f,.46f-.009f*(j%3));
                    ++tolls;
                }
            }
            if(q.meeting>=0&&q.meeting<terrace::bellAt&&(tick==78||tick==464||tick==934))
                play(bank.cups[tick==464?0:1],world({36.24f,21.78f,2.31f}),5,.073f);
            bool meal=city::ignis::diningNow(hour,city::ignis::welcome);
            if(meal&&(tick%951==104||tick%951==696)){
                int n=(tick/951+(tick%951==104?0:1))%3;
                V place=n?V(city::ignis::columns[n],21.72f,4.2f):V(loom::dining::returnX,21.87f,-21.68f);
                play(bank.cups[n%2],city::ignis::world(place),5,.129f);
            }
            if(hour>=16&&hour<23&&tick%247==64)
                play(bank.sparks[(tick/247)%2],city::ignis::world({loom::dining::grateX,21.36f,loom::dining::fireZ}),4.65f,.328f);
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
        lastTerrace=q.terraceDoor;lastMeeting=q.meeting;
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
        if(q.citySound&&!previousTown&&!city::slip::bare&&city::slip::work(hour)){
            // Dry wooden mallet, shielded by the doors of the side bay.
            // Leave pauses to set the next joint. Same timing on playback.
            int beat=tick%1739;
            if(beat==133||beat==177||beat==249||beat==832||beat==906||beat==956||beat==1014){
                V p=city::slip::knocking();
                if(len(q.camera.eye-p)<36.f){
                    play(bank.mallet[beat%3],p,8.31f,beat==133||beat==906?.78f:.54f);
                    yardKnocks++;
                }
            }
        }
        if(tick>=nextCanvas&&!city::sail::bare&&q.citySound&&!previousTown){
            const V hem=city::sail::point({18.1f,2.71f,15.62f});
            if(len(q.camera.eye-hem)<19.f&&q.wind>.64f){
                play(bank.cloth,hem,5.3f,.148f*smooth(.61f,1.48f,q.wind));
                nextCanvas=tick+487;
            }else nextCanvas=tick+27;
        }
        if(tick>=nextLap){
            auto site=q.citySound?waterside(q.camera.eye):city::cut::Echo{};
            if(site.level>0)play(one(bank.laps),site.p,18,d.range(.18f,.31f)*waves*site.level);
            else play(one(bank.laps),(q.citySound?acoustic::ripple():city::S::bridgeS-up(3))+side(d.range(-11,11)),26,d.range(.19f,.34f)*waves);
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
        const float submerge=propagation&&!previousTown?smooth(0,.118f,city::riverbed::immersion(q.camera.eye)):0;
        if(tick==1)immersed=submerge;
        float windGoal=q.wind;
        V keeper;
        float shelter=0;
        if(propagation&&!previousTown&&city::sq(q.camera.eye-city::intake::gate)<27*27){
            V rel=q.camera.eye-city::intake::gate;
            keeper=V(dot(rel,city::intake::D),rel.y,dot(rel,city::intake::L));
            shelter=smooth(18.79f,19.43f,keeper.z)*smooth(23.16f,22.68f,keeper.z)*
                smooth(-4.53f,-4.04f,keeper.x)*smooth(1.37f,.79f,keeper.x)*
                smooth(4.69f,5.04f,keeper.y)*smooth(8.41f,7.97f,keeper.y);
            windGoal*=1-.58f*shelter;
        }
        if(propagation&&!previousTown&&(q.terraceDoor>0||q.meeting>=0)){
            V p=city::ignis::local(q.camera.eye);
            float draught=smooth(3.3f,.24f,len(p-V(40,22.3f,loom::dining::doorZ)));
            if(q.meeting>=0)windGoal*=.64f+.19f*sinf(q.meeting*1.07f)+.14f*sinf(q.meeting*.63f);
            windGoal*=1+.54f*draught*q.terraceDoor;
        }
        aperture=q.shopAudition&&acoustic::openForService(q.hour)?
            acoustic::visitOpening((tick-1-visitor)*.01f):0;
        if(q.study==::rooms::visitID)aperture=acoustic::openForService(q.hour)?::rooms::doorAt(t):0;
        if(q.manualDoor>=0)aperture=q.manualDoor;
        const V furnace=shop.pt(-1.21f,1.4f,-3.86f);
        const float dock=q.citySound&&!previousTown?smooth(85,50,len(q.camera.eye-city::intake::landing())):0;
        auto site=q.citySound&&dock==0?waterside(q.camera.eye):city::cut::Echo{};
        const V canal=site.level>0?site.p:dock>0?city::intake::landing():q.citySound?acoustic::ripple():city::S::bridgeS-up(3);
        if(q.citySound){
            rooms->set(q.camera.eye,propagation,tick==1,q.dormDoor,q.gate,q.terraceDoor);
            rooms->boundaries(q.camera,propagation,aperture,tick==1);
        }
        ovenShade.aim(q.camera.eye,furnace,aperture,propagation,tick==1);
        quayShade.aim(q.camera.eye,canal,aperture,propagation,tick==1);
        V oven=ovenShade.path.point,bankPoint=quayShade.path.point;
        float heat=flame*(.96f+.18f*sinf(5.22f*t)+.12f*sinf(12.1f*t));
        float waves=q.waves*(.79f+.16f*sinf(1.7f*t)+.11f*cosf(3.32f*t));
        if(dock>0)waves*=.64f*dock;
        if(site.level>0)waves*=site.level;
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
            if(propagation&&v.sluice>=0&&v.sluice<4){
                // From behind the oak leaf the high spray is masked first.
                V delta=q.camera.eye-city::intake::gate;
                float back=smooth(.38f,-1.9f,dot(delta,city::intake::D))*
                    smooth(6.4f,1.7f,q.camera.eye.y);
                float farBank=smooth(8,66,len(q.camera.eye-v.pos));
                v.shade.path.cut*=1.f/(1+7.f*back+5.f*farBank);
                v.shade.path.gain*=1-.49f*back;
                if(shelter>0){
                    V rel=v.pos-city::intake::gate;
                    V dst(dot(rel,city::intake::D),rel.y,dot(rel,city::intake::L));
                    V ray=dst-keeper;
                    V wall=keeper+ray*((18.947f-keeper.z)/ray.z);
                    float door=smooth(.91f,.61f,fabsf(wall.x+.85f))*smooth(7.49f,7.14f,wall.y)*smooth(4.55f,4.89f,wall.y);
                    float sash=smooth(.74f,.51f,fabsf(wall.x+3.075f))*smooth(1.06f,.75f,fabsf(wall.y-6.56f));
                    float screen=shelter*(1-.78f*fmaxf(door,sash));
                    v.shade.path.gain*=1-.72f*screen;
                    v.shade.path.cut*=1-.87f*screen;
                }
                if(v.fresh){v.shade.cut=v.shade.path.cut;v.shade.gain=v.shade.path.gain;}
            }
            if(propagation&&!previousTown){
                V p=city::ignis::local(q.camera.eye);
                if(p.x>39.72f&&p.x<44.f&&p.z> -4.6f&&p.z<5.6f&&p.y>=20.7f&&p.y<25&&
                   emitter.x<39.99f&&emitter.x>=0&&emitter.z> -22&&emitter.z<24&&emitter.y>20.7f){
                    float outside=smooth(39.72f,40.36f,p.x);
                    float direct=q.terraceDoor*smooth(5.f,1.f,fabsf(p.z-loom::dining::doorZ));
                    bool clock=v.clip==&shopSounds.chime;
                    v.shade.path.gain*=1-outside*(clock?.55f:.89f)*(1-.93f*direct);
                    v.shade.path.cut*=1-outside*(clock?.81f:.964f)*(1-.94f*direct);
                    if(v.fresh){v.shade.cut=v.shade.path.cut;v.shade.gain=v.shade.path.gain;}
                }
            }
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
            wind+=.0004f*(windGoal-wind);rain+=.0004f*(sat(sqrtf(q.rain/18.f))-rain);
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
            // Same weir and quay sources across the surface, rolled off above
            // about 530 Hz with a pressure fade over the first handbreadth.
            immersed+=.00135f*(submerge-immersed);
            waterLowL+=.067f*(s.l-waterLowL);waterLowR+=.067f*(s.r-waterLowR);
            s.l+=(.73f*waterLowL-s.l)*immersed;
            s.r+=(.73f*waterLowR-s.r)*immersed;
            out[2*i]=pcm(s.l);out[2*i+1]=pcm(s.r);
        }
    }
};
} // namespace lane
