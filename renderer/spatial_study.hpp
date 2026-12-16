#pragma once
#include "sound_study.hpp"

namespace lane {
// Headphone QA uses the actual 480-sample mixer and the viewer's camera basis.
inline void checkSpatial(){
    auto require=[](bool ok,const char* why){if(!ok)throw std::runtime_error(why);};
    Camera c{V(),along(),55};
    auto device=Spatial::create();
    require(device!=nullptr,"Missing Steam Audio runtime or HRTF");
    printf("HRTF Steam Audio %d.%d.%d, %d Hz, %d samples, tail %d\n",
        STEAMAUDIO_VERSION_MAJOR,STEAMAUDIO_VERSION_MINOR,STEAMAUDIO_VERSION_PATCH,rate,block,device->tailSamples);
    auto impulse=[&](V p,Camera camera){
        device->start(true);
        device->feed(0,camera,p,3,1,true)[0]=1;
        device->finish();
        return device->mix;
    };
    auto energy=[&](const auto& frame){
        Stereo result{};
        for(auto s:frame)result.add(s.l*s.l,s.r*s.r);
        require(std::isfinite(result.l+result.r),"Invalid impulse");
        return result;
    };
    auto difference=[](const auto& a,const auto& b){
        float sum=0;
        for(int i=0;i<block;i++)sum+=fabsf(a[i].l-b[i].l)+fabsf(a[i].r-b[i].r);
        return sum;
    };
    auto left=energy(impulse(-side(),c)),right=energy(impulse(side(),c));
    require(left.l>2*left.r&&right.r>2*right.l,"Left/right mismatch");
    auto front=impulse(along(),c),back=impulse(-along(),c),above=impulse(up(),c),below=impulse(-up(),c);
    require(difference(front,back)>.1f&&difference(above,below)>.1f,"Missing elevation or rear cues");
    require(difference(front,impulse(side(),Camera{V(),side(),98}))<.0001f,"Yaw/FOV");
    require(difference(front,impulse(up(),Camera{V(),up(),24}))<.0001f,"Vertical camera");
    require(len(earDirection(c,V()))>.999f,"Coincident ear and source");
    auto close=energy(impulse(along(),c)),distant=energy(impulse(along(12),c));
    require(close.l+close.r>5*(distant.l+distant.r),"Range");
    printf("HRTF left %.2f dB L/R, right %.2f dB R/L, 1 m to 12 m %.2f dB\n",
           10*log10(left.l/left.r),10*log10(right.r/right.l),10*log10((distant.l+distant.r)/(close.l+close.r)));

    // An impulse on the last sample of a block must finish even if another
    // source takes that slot immediately. Check both the old and new tails.
    auto ring=[&](int mask){
        device->start(true);
        std::array<std::array<Stereo,block>,5> signal{};
        for(int k=0;k<5;k++){
            device->start();
            if(k==0&&(mask&1))device->feed(0,c,-side(),3,1,true)[block-1]=1;
            if(k==1&&(mask&2))device->feed(0,c,side(),3,1,true)[8]=1;
            device->finish();signal[k]=device->mix;
        }
        return signal;
    };
    auto a=ring(1),b=ring(2),both=ring(3);
    require(energy(a[1]).l>.01f&&energy(both[4]).r<1e-10f,"Tail duration");
    for(int k=0;k<5;k++)for(int i=0;i<block;i++){
        auto sum=both[k][i],old=a[k][i],now=b[k][i];
        require(fabsf(sum.l-old.l-now.l)<1e-5f&&fabsf(sum.r-old.r-now.r)<1e-5f,"Tail reuse");
    }
    Sounds bank;
    Mixer test(bank),repeat(bank),baseline(bank);
    require(test.prepareHeadphones()&&repeat.prepareHeadphones(),"Headphone session creation");
    PCM x{},y{},z{};
    std::vector<double> times,reference;
    int peak=0,changed=0;
    auto sameEvents=[&](const auto& first,const auto& second){
        for(int j=0;j<Spatial::voices;j++){
            auto& m=first.voices[j];auto& n=second.voices[j];
            require(m.clip==n.clip&&m.cursor==n.cursor&&len(m.pos-n.pos)==0,"HRTF changed a world event");
        }
    };
    for(int i=0;i<footway::seconds*100;i++){
        auto t=footway::walk(i*.01f);
        Listener q{t.camera,t.observation.day,t.observation.hour,.83f,0,true};
        q.shopAudition=true;
        auto start=steady_clock::now();
        baseline.render(q,z);reference.push_back(millis(start));
        q.headphones=true;
        start=steady_clock::now();
        test.render(q,x);times.push_back(millis(start));
        repeat.render(q,y);
        require(x==y,"Non-repeatable HRTF");
        sameEvents(test,baseline);
        changed+=x!=z;
        for(auto value:x)peak=std::max(peak,abs(int(value)));
    }
    require(peak>300&&peak<32700&&changed>2000,"Missing or clipped spatial walk");
    auto report=[](const char* name,std::vector<double>& values){
        std::sort(values.begin(),values.end());
        printf("HEADBENCH %s %zu blocks / 10ms, p50 %.4f p95 %.4f p99 %.4f max %.4f >=10ms %zu\n",
            name,values.size(),values[values.size()/2],values[values.size()*95/100],
            values[values.size()*99/100],values.back(),size_t(values.end()-std::lower_bound(values.begin(),values.end(),10.)));
    };
    report("stereo",reference);report("HRTF",times);
    Listener q{c,0,12,1,0,false};q.headphones=true;
    std::vector<double> full;
    Mixer worst(bank);require(worst.prepareHeadphones(),"Stress setup");
    for(int i=0;i<600;i++){
        for(int j=0;j<Spatial::voices;j++)if(!worst.voices[j].clip){
            float angle=tau*j/Spatial::voices;
            worst.play(bank.birds[j%6],V(4*cosf(angle),float(j%5-2),4*sinf(angle)),4,.02f);
        }
        q.camera.look=V(sinf(.015f*i),.3f*cosf(.02f*i),cosf(.015f*i));
        auto now=steady_clock::now();worst.render(q,x);full.push_back(millis(now));
    }
    report("HRTF-26",full);
    for(int k=0;k<22;k++){
        q.headphones=k>=9;worst.render(q,x);
        if(k==8)require(worst.blend==0,"Stereo fade");
    }
    require(worst.blend==1,"HRTF fade");
    printf("HEADCHECK PASS tail reuse, rotation, elevation, range, stereo events, crossfade and replay (peak %.4f)\n",peak/32768.f);
}

// One short broadband wooden contact and one birdsong, identical at every
// bearing. Only the source direction, its range or the listening mode changes.
inline void compass(const std::filesystem::path& path,const Sounds& bank,bool headphones){
    auto head=headphones?Spatial::create():nullptr;
    if(headphones&&!head)throw std::runtime_error("HRTF missing");
    constexpr int seconds=18;
    Camera c{V(),along(),55};
    const V positions[]={along(3),side(3),along(-3),side(-3),
        unit(along()+up(2))*3,unit(along()-up(2))*3,along(1),along(4),along(12)};
    std::ofstream out(path,std::ios::binary);
    out.exceptions(std::ios::badbit|std::ios::failbit);
    auto word=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
    out<<"RIFF";word(36+seconds*rate*4);out<<"WAVEfmt ";word(16);word(1,2);word(2,2);
    word(rate);word(rate*4);word(4,2);word(16,2);out<<"data";word(seconds*rate*4);
    auto read=[](const Clip& clip,int i){return i>=0&&i<int(clip.wave.size())?clip.wave[i]:0.f;};
    for(V p:positions){
        Ears ears;
        Path goal=Path::from(c,p,3,.68f);
        for(int k=0;k<200;k++){
            std::array<Stereo,block> reference{};
            float* input=nullptr;
            if(head){head->start(k==0);input=head->feed(0,c,p,3,.68f,k==0);}
            for(int i=0;i<block;i++){
                int t=k*block+i;
                float x=read(bank.bread[0],t-rate/10)+.58f*read(bank.birds[2],t-rate*7/10);
                if(head)input[i]=x;
                else ears.apply(x,goal,reference[i]);
            }
            if(head)head->finish();
            PCM pcm{};
            for(int i=0;i<block;i++){
                auto v=head?head->mix[i]:reference[i];
                pcm[2*i]=Mixer::pcm(v.l);pcm[2*i+1]=Mixer::pcm(v.r);
            }
            out.write(reinterpret_cast<const char*>(pcm.data()),block*4);
        }
    }
    out.close();
}
inline void headphoneStudy(const std::filesystem::path& dir){
    if(!std::filesystem::create_directory(dir))throw std::runtime_error("Choose a new headphone directory");
    Sounds bank;
    compass(dir/L"compass_stereo.wav",bank,false);
    compass(dir/L"compass_hrtf.wav",bank,true);
    wave(dir/L"walk_stereo.wav",Take::Walk,bank,false,true);
    wave(dir/L"walk_hrtf.wav",Take::Walk,bank,true,true);
    wave(dir/L"street_stereo.wav",Take::Shop,bank,false);
    wave(dir/L"street_hrtf.wav",Take::Shop,bank,true);
}
} // namespace lane
