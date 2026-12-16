#pragma once
#include <array>
#include <memory>
#include <vector>
#include "phonon.h"

namespace lane {
struct Stereo {
    float l=0,r=0;
    void add(float left,float right){l+=left;r+=right;}
};

// Keep the camera's right vector identical to the CUDA lens, then express
// the source in Steam Audio's listener frame (right, above, backwards).
inline V earDirection(Camera camera,V point){
    V ahead=camera.look-camera.eye,delta=point-camera.eye;
    if(dot(ahead,ahead)<1e-12f)ahead=along();
    ahead=unit(ahead);
    V right=cross(up(),ahead);
    right=dot(right,right)<1e-12f?side():unit(right);
    if(dot(delta,delta)<1e-10f)return V(0,0,-1);
    V d=unit(delta);
    return unit(V(dot(d,right),dot(d,cross(ahead,right)),-dot(d,ahead)));
}

class Spatial {
    // Bind only the DLL beside the viewer. A missing or incompatible runtime
    // must not prevent stereo playback, offline work or the city from opening.
    HMODULE library=nullptr;
    IPLContext context=nullptr;
    IPLHRTF hrtf=nullptr;
    decltype(&iplContextCreate) makeContext=nullptr;
    decltype(&iplContextRelease) dropContext=nullptr;
    decltype(&iplHRTFCreate) makeHrtf=nullptr;
    decltype(&iplHRTFRelease) dropHrtf=nullptr;
    decltype(&iplBinauralEffectCreate) makeEffect=nullptr;
    decltype(&iplBinauralEffectRelease) dropEffect=nullptr;
    decltype(&iplBinauralEffectReset) resetEffect=nullptr;
    decltype(&iplBinauralEffectApply) applyEffect=nullptr;
    decltype(&iplBinauralEffectGetTail) readTail=nullptr;
    decltype(&iplBinauralEffectGetTailSize) tailSize=nullptr;
    template<class Fn> bool bind(Fn& target,const char* symbol){
        target=reinterpret_cast<Fn>(GetProcAddress(library,symbol));
        return target!=nullptr;
    }
    struct Stream {
        IPLBinauralEffect fx=nullptr;
        bool live=false,fed=false,restart=false;
        V dir{},target{};
        float gain=0,air=0,level=0,cut=0,filtered=0;
        alignas(32) float mono[block]{};
    };
public:
    static constexpr int voices=24,oven=voices,quay=voices+1,count=voices+2;
private:
    Stream stream[count];
    using Frame=std::array<Stereo,block>;
    std::vector<Frame> pending;
    alignas(32) float channels[2][block]{};
    bool initialize(){
        library=LoadLibraryExW(L"phonon.dll",nullptr,
            LOAD_LIBRARY_SEARCH_APPLICATION_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
        if(!library||!bind(makeContext,"iplContextCreate")||!bind(dropContext,"iplContextRelease")||
           !bind(makeHrtf,"iplHRTFCreate")||!bind(dropHrtf,"iplHRTFRelease")||
           !bind(makeEffect,"iplBinauralEffectCreate")||!bind(dropEffect,"iplBinauralEffectRelease")||
           !bind(resetEffect,"iplBinauralEffectReset")||!bind(applyEffect,"iplBinauralEffectApply")||
           !bind(readTail,"iplBinauralEffectGetTail")||!bind(tailSize,"iplBinauralEffectGetTailSize"))
            return false;
        IPLContextSettings settings{};
        settings.version=STEAMAUDIO_VERSION;
        settings.simdLevel=IPL_SIMDLEVEL_AVX2;
        if(makeContext(&settings,&context)!=IPL_STATUS_SUCCESS)return false;
        IPLAudioSettings audio{rate,block};
        IPLHRTFSettings head{};
        head.type=IPL_HRTFTYPE_DEFAULT;head.volume=1;
        if(makeHrtf(context,&audio,&head,&hrtf)!=IPL_STATUS_SUCCESS)return false;
        IPLBinauralEffectSettings spec{};spec.hrtf=hrtf;
        for(auto& s:stream)if(makeEffect(context,&audio,&spec,&s.fx)!=IPL_STATUS_SUCCESS)return false;
        // Measure the SDK tail once. At 48 kHz the built-in HRTF returns
        // 544 samples for a 480-sample block, after flushing the input window.
        start(true);
        feed(0,Camera{V(),along(),55},along(),3,1,true)[0]=1;
        finish();
        tailSamples=tailSize(stream[0].fx);
        if(tailSamples<0||tailSamples>rate)return false;
        pending.resize((tailSamples+block-1)/block);
        start(true);
        return true;
    }
    void convolve(Stream& s,float* samples,IPLAudioBuffer& output){
        float* mono[]={samples};
        IPLAudioBuffer input{1,block,mono};
        IPLBinauralEffectParams params{};
        params.direction={s.dir.x,s.dir.y,s.dir.z};
        params.interpolation=IPL_HRTFINTERPOLATION_BILINEAR;
        params.spatialBlend=1;params.hrtf=hrtf;
        applyEffect(s.fx,&params,&input,&output);
    }
    void accumulate(Frame& frame,int n){
        for(int i=0;i<n;i++)frame[i].add(channels[0][i],channels[1][i]);
    }
public:
    Frame mix{};
    int tailSamples=0;
    Spatial()=default;
    Spatial(const Spatial&)=delete;
    Spatial& operator=(const Spatial&)=delete;
    ~Spatial(){
        for(auto& s:stream)if(s.fx)dropEffect(&s.fx);
        if(hrtf)dropHrtf(&hrtf);
        if(context)dropContext(&context);
        if(library)FreeLibrary(library);
    }
    static std::unique_ptr<Spatial> create(){
        auto p=std::make_unique<Spatial>();
        if(!p->initialize())return {};
        return p;
    }
    void start(bool clear=false){
        if(clear)for(auto& frame:pending)frame.fill({});
        if(pending.empty())mix.fill({});
        else{
            mix=pending.front();
            for(size_t i=1;i<pending.size();i++)pending[i-1]=pending[i];
            pending.back().fill({});
        }
        for(auto& s:stream){
            s.fed=false;
            if(clear){resetEffect(s.fx);s.live=false;}
        }
    }
    float* feed(int id,Camera camera,V point,float reach,float level,bool fresh=false){
        Stream& s=stream[id];
        s.fed=true;s.restart=fresh||!s.live;
        s.target=earDirection(camera,point);
        float distance=len(point-camera.eye);
        // HRTF supplies head shadow, interaural level and delay. Only range
        // and air absorption belong here. Do not pan an already panned signal.
        s.level=.82f*level/sqrtf(1+distance*distance/(reach*reach));
        s.cut=1-expf(-1.64f/(1+.027f*distance));
        std::fill_n(s.mono,block,0.f);
        return s.mono;
    }
    void finish(){
        float* lr[]={channels[0],channels[1]};
        IPLAudioBuffer output{2,block,lr};
        for(auto& s:stream){
            if(s.live&&(!s.fed||s.restart)){
                // An old transient may still be ringing when its slot is reused.
                // GetTail reads only the output overlap. One silent block is
                // needed first to flush the final quarter of the input window.
                alignas(32) float flush[block];
                for(auto& x:flush){s.filtered*=1-s.air;x=s.gain*s.filtered;}
                convolve(s,flush,output);
                accumulate(mix,block);
                for(auto& frame:pending){
                    int n=std::min(block,tailSize(s.fx));
                    if(n<=0)break;
                    readTail(s.fx,&output);
                    accumulate(frame,n);
                }
                s.live=false;
            }
            if(!s.fed)continue;
            if(s.restart){
                resetEffect(s.fx);
                s.dir=s.target;s.gain=s.level;s.air=s.cut;s.filtered=0;
            }else s.dir=unit(s.dir*.28f+s.target*.72f);
            for(float& x:s.mono){
                s.gain+=.006f*(s.level-s.gain);
                s.air+=.006f*(s.cut-s.air);
                s.filtered+=s.air*(x-s.filtered);
                x=s.filtered*s.gain;
            }
            convolve(s,s.mono,output);
            accumulate(mix,block);
            s.live=true;
        }
    }
};
} // namespace lane
