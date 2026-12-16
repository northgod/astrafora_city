#pragma once
#include "sound.hpp"
namespace lane {
inline void wave(const std::filesystem::path& path,bool walk,const Sounds& bank){
    static_assert(sizeof(short)==2&&sizeof(unsigned)==4);
    int seconds=walk?footway::seconds:bakery::filmFrames/24;
    std::ofstream out(path,std::ios::binary);
    out.exceptions(std::ios::badbit|std::ios::failbit);
    auto word=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
    out<<"RIFF";word(36+seconds*rate*4);out<<"WAVEfmt ";word(16);word(1,2);word(2,2);
    word(rate);word(rate*4);word(4,2);word(16,2);out<<"data";word(seconds*rate*4);
    Mixer engine(bank);
    bakery::cutAt(0).start();
    PCM pcm{};
    std::vector<double> times;
    int peak=0;
    for(int k=0;k<seconds*100;k++){
        float t=k*.01f;
        auto take=walk?footway::walk(t):bakery::cutAt(k*24/100);
        auto& model=rain::model;
        rain::forecast::sky.seek(take.observation,
            {model.seed,model.vapour,take.minute,rain::painted,model.solar,take.minute*model.wind/.267f});
        auto q=listener(take.camera,take.observation,true,take.time);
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
    printf("SOUND %s %d s, %d first rolls, peak %.3f, mixer ms/10ms p50 %.4f p95 %.4f\n",
           walk?"walk":"oven",seconds,engine.rolls,peak/32768.f,times[times.size()/2],times[times.size()*95/100]);
}
inline void record(const std::filesystem::path& dir){
    if(!std::filesystem::create_directory(dir))throw std::runtime_error("Choose a fresh sound directory");
    Sounds bank;
    wave(dir/L"walk.wav",true,bank);
    wave(dir/L"oven.wav",false,bank);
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
        first.render(q,x);replay.render(q,y);
        require(x==y,"Sound repeat");
        q.camera=footway::walk(0).camera;
        stationary.render(q,y);
        perspectiveChanged|=x!=y;
        // Only panning and distance may change. The world events, their
        // start samples, and their positions must match for both cameras.
        for(size_t j=0;j<std::size(first.voices);j++){
            auto& m=first.voices[j];auto& s=stationary.voices[j];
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
    printf("SOUNDCHECK PASS stereo, distance, 2400 blocks, camera-independent sources, one board, seek, fire and night\n");
}
} // namespace lane
