#pragma once
#include "foley.hpp"
#include "shop_pcm.hpp"
#include "spatial.hpp"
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
    float sample(Stereo& out){
        int n=int(clip->wave.size());
        float x=cursor>=0&&cursor<n?clip->wave[cursor]:0;
        if(cursor>=0)ears.apply(x,goal,out);
        if(++cursor>n+48)clip=nullptr;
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
    Clip bell=mono(shop_pcm::doorbell),oak=mono(shop_pcm::oak),iron=mono(shop_pcm::iron);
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
    // One visit, two strikes in the same clip. The timer is independent of the
    // camera, of the sign gusts, and of the RNG driving birds and canal water.
    void shopEvents(const Listener& q){
        if(tick>=nextBell){
            if(q.shopAudition&&q.hour>5.1&&q.hour<18.4)
                play(shopSounds.bell,doorway(),3.3f,.137f);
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
        shopEvents(q);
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
            play(one(bank.laps),city::S::bridgeS+side(d.range(-11,11))-up(3),26,d.range(.19f,.34f)*waves);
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
        events(q,batch);
        const V oven=shop.pt(-1.21f,1.4f,-3.86f),bankPoint=city::S::bridgeS-up(3);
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
            if(shopSounds.contains(v.clip))
                gain*=q.shopAudition?1-smooth(5,14,len(q.camera.eye-v.pos)):0;
            v.goal=Path::from(q.camera,v.pos,v.reach,gain);
            if(head)input[k]=head->feed(k,q.camera,v.pos,v.reach,gain,v.fresh);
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
            street.bounce(s);
            s.add(weather[i].l,weather[i].r);
            out[2*i]=pcm(s.l);out[2*i+1]=pcm(s.r);
        }
    }
};
} // namespace lane
