#pragma once
#include "sound.hpp"
namespace lane {
// A short passage for direct A/B listening. Both takes have identical weather,
// footsteps (none), camera motion, street reflections and background RNG.
enum class Take { Walk, Oven, Base, Shop };
inline void wave(const std::filesystem::path& path,Take kind,const Sounds& bank,bool headphones=false,bool shops=false){
    bool walk=kind==Take::Walk,comparison=kind==Take::Base||kind==Take::Shop;
    static_assert(sizeof(short)==2&&sizeof(unsigned)==4);
    int seconds=comparison?12:walk?footway::seconds:bakery::filmFrames/24;
    std::ofstream out(path,std::ios::binary);
    out.exceptions(std::ios::badbit|std::ios::failbit);
    auto word=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
    out<<"RIFF";word(36+seconds*rate*4);out<<"WAVEfmt ";word(16);word(1,2);word(2,2);
    word(rate);word(rate*4);word(4,2);word(16,2);out<<"data";word(seconds*rate*4);
    Mixer engine(bank);
    if(headphones&&!engine.prepareHeadphones())throw std::runtime_error("Steam Audio unavailable");
    if(comparison){
        engine.nextWood=152;engine.nextIron=627;engine.nextBell=903;
        // Keep the one birdsong between subjects in the listening test.
        engine.nextBird=344;
    }
    bakery::cutAt(0).start();
    PCM pcm{};
    std::vector<double> times;
    int peak=0;
    for(int k=0;k<seconds*100;k++){
        float t=k*.01f;
        auto take=comparison?footway::walk(12):walk?footway::walk(t):bakery::cutAt(k*24/100);
        auto& model=rain::model;
        rain::forecast::sky.seek(take.observation,
            {model.seed,model.vapour,take.minute,rain::painted,model.solar,take.minute*model.wind/.267f});
        auto q=listener(take.camera,take.observation,true,take.time);
        q.headphones=headphones;
        q.shopAudition=shops;
        if(comparison){
            const auto& baker=city::heroFront[city::Bakery];
            const auto& cafe=city::heroFront[city::MilkCafe];
            V a=baker.pt(-.332f*baker.width,1.61f,3.56f),b=cafe.pt(-.328f*cafe.width,1.61f,3.56f);
            q.camera.eye=a+(b-a)*smooth(1.3f,7.9f,t);
            q.camera.look=q.camera.eye+unit(b-a)*.77f-baker.f;
            q.wind=.72f;q.sign=.84f;q.cafeWind=.81f;q.rain=q.perchRain=0;
            q.shopAudition=kind==Take::Shop;
            if(engine.songCount)engine.nextBird=seconds*100;
        }
        auto before=steady_clock::now();
        engine.render(q,pcm);
        times.push_back(millis(before));
        for(int i=0;i<block;i++){
            float clock=t+i/float(rate);
            float fade=smooth(0,.21f,clock)*(1-smooth(seconds-1.15f,float(seconds),clock));
            for(int j:{2*i,2*i+1}){
                pcm[j]=short(std::lround(fade*pcm[j]));
                peak=std::max(peak,std::abs(int(pcm[j])));
            }
        }
        out.write(reinterpret_cast<const char*>(pcm.data()),block*4);
    }
    out.close();
    if(!peak||peak>=32700||engine.rolls!=(walk?1:0))
        throw std::runtime_error("Invalid sound mix");
    std::sort(times.begin(),times.end());
    printf("SOUND %s %s %d s, %d first rolls, peak %.3f, mixer ms/10ms p50 %.4f p95 %.4f\n",
           headphones?"HRTF":"stereo",comparison?(kind==Take::Shop?"street":"base"):walk?"walk":"oven",seconds,engine.rolls,peak/32768.f,times[times.size()/2],times[times.size()*95/100]);
}
inline void record(const std::filesystem::path& dir){
    if(!std::filesystem::create_directory(dir))throw std::runtime_error("Choose a fresh sound directory");
    Sounds bank;
    wave(dir/L"walk.wav",Take::Walk,bank);
    wave(dir/L"oven.wav",Take::Oven,bank);
    wave(dir/L"street_base.wav",Take::Base,bank);
    wave(dir/L"street.wav",Take::Shop,bank);
}
inline void check(){
    auto require=[](bool pass,const char* what){if(!pass)throw std::runtime_error(what);};
    auto& shop=city::heroFront[city::Bakery];
    V source=shop.pt(-1.21f,1.4f,-3.86f);
    Camera c=bakery::lens(1);
    auto close=Path::from(c,source,6,1);
    auto farPath=Path::from(footway::walk(0).camera,source,6,1);
    require(close.l*close.l+close.r*close.r>2*(farPath.l*farPath.l+farPath.r*farPath.r),"Near/far attenuation");
    V right=unit(cross(up(),unit(c.look-c.eye)));
    auto a=Path::from(c,c.eye+right,6,1),b=Path::from(c,c.eye-right,6,1);
    require(a.r>2*a.l&&b.l>2*b.r&&fabsf(a.l-b.r)<.0001f,"Pan and orientation");
    Sounds bank;
    Mixer first(bank),replay(bank),stationary(bank);
    bool perspectiveChanged=false;
    PCM x{},y{};
    for(int i=0;i<footway::seconds*100;i++){
        float t=i*.01f;
        auto take=footway::walk(t);
        auto& sky=take.observation;
        Listener q{take.camera,sky.day,sky.hour,1,0,true};
        q.shopAudition=true;
        first.render(q,x);replay.render(q,y);
        require(x==y,"Sound repeat");
        q.camera=footway::walk(0).camera;
        stationary.render(q,y);
        perspectiveChanged|=x!=y;
        // Only panning and distance may change. The world events, their
        // start samples, and their positions must match for both cameras.
        for(size_t j=0;j<std::size(first.voices);j++){
            auto& m=first.voices[j];auto& s=stationary.voices[j];
            for(auto& cup:bank.cups)require(m.clip!=&cup,"Outdoor cup");
            require(m.clip!=&bank.sign,"Old sign");
            require(m.clip==s.clip&&m.cursor==s.cursor&&len(m.pos-s.pos)==0,
                    "Moving camera triggered a sound");
        }
        if(i==1199)require(first.rolls==0,"Early board");
        if(i==1201)require(first.rolls==1,"Late board");
    }
    require(perspectiveChanged&&first.rolls==1&&stationary.rolls==1,"Lane events");
    Listener q{bakery::lens(7),astro::fullDate,23.5,1,0,true};
    Mixer dark(bank),off(bank);
    auto compare=[&](){
        dark.render(q,x);q.bakery=false;off.render(q,y);q.bakery=true;
        return x==y;
    };
    for(int i=0;i<400;i++)require(compare(),"Night shop");
    q.hour=4.8;
    require(!compare(),"Oven not heard");
    q.hour=6.2;dark.render(q,x);
    require(!dark.rolls,"Spurious seek");
    // Ten minutes without rendering samples: check both wind probes, opening
    // hours, rare single visits and the opt-in switch, including source positions.
    auto count=[&](bool enabled,double hour,float wood,float metal){
        Mixer test(bank);
        Listener pose{};pose.shopAudition=enabled;pose.hour=hour;
        pose.sign=wood;pose.cafeWind=metal;
        int last=-1,bells=0,boards=0,rings=0;
        for(int k=0;k<60000;k++){
            test.shopEvents(pose);
            for(auto& v:test.voices)if(v.clip){
                if(v.clip==&test.shopSounds.bell){
                    require(len(v.pos-doorway())<.001f,"Bell source");
                    require(last<0?k==1930:(k-last>=7000&&k-last<16000),"Visit spacing");
                    ++bells;last=k;
                }else if(v.clip==&test.shopSounds.oak){
                    require(len(v.pos-shop.board())<.001f,"Wood source");++boards;
                }else if(v.clip==&test.shopSounds.iron){
                    require(len(v.pos-city::heroFront[city::MilkCafe].board())<.001f,"Iron source");++rings;
                }else require(false,"Unexpected shop sound");
                v.clip=nullptr;
            }
            ++test.tick;
        }
        require(enabled&&hour==8?(bells>=4&&bells<=9):bells==0,"Opening hours");
        require((boards>0)==(enabled&&wood>.51f)&&(rings>0)==(enabled&&metal>.64f),"Sign wind");
        return bells;
    };
    int visits=count(true,8,0,0);
    require(visits==count(true,8,1,1),"Wind triggered a visit");
    count(true,2,1,0);count(true,23,0,1);count(false,8,1,1);
    printf("SHOPCHECK PASS %d visits / 10 min, independent signs, no outdoor cups, closed and bypass\n",visits);
    printf("SOUNDCHECK PASS stereo, distance, 2400 blocks, camera-independent sources, one board, seek, fire and night\n");
}
} // namespace lane
