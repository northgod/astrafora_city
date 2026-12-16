#pragma once
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <avrt.h>
#include <atomic>
#include <memory>
#include <mutex>
#include <thread>

namespace lane {
// One producer for interleaved 10 ms buffers. The graphics thread
// only posts a listener snapshot, including when the frame rate drops.
class Device {
    // A 10 ms mix block is also our cue resolution. Limit the amount of
    // audio ahead of the displayed scene even on a high-latency device.
    static constexpr int capacity=12;
    static constexpr DWORD wakeTimeout=6;
    // This applies only to the mixer thread and only while streaming.
    struct PlaybackPriority {
        DWORD task=0;
        HANDLE audio=AvSetMmThreadCharacteristicsW(L"Audio",&task);
        int old=GetThreadPriority(GetCurrentThread());
        bool changed=!audio&&old==THREAD_PRIORITY_NORMAL&&SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_ABOVE_NORMAL);
        ~PlaybackPriority(){
            if(audio)AvRevertMmThreadCharacteristics(audio);
            if(changed)SetThreadPriority(GetCurrentThread(),old);
        }
    };
    // The owning thread creates and releases the endpoint and all COM objects.
    struct Endpoint {
        HRESULT apartment=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
        ComPtr<IAudioClient> client;
        ComPtr<IAudioRenderClient> writer;
        HANDLE ready=CreateEventW(nullptr,FALSE,FALSE,nullptr);
        UINT32 frames=0;
        bool started=false;
        ~Endpoint(){
            if(started)client->Stop();
            writer.Reset();
            client.Reset();
            if(ready)CloseHandle(ready);
            if(SUCCEEDED(apartment))CoUninitialize();
        }
        bool open(){
            ComPtr<IMMDeviceEnumerator> list;
            ComPtr<IMMDevice> output;
            WAVEFORMATEX format{WAVE_FORMAT_PCM,2,rate,rate*4,4,16,0};
            constexpr DWORD flags=AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM|
                AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY|AUDCLNT_STREAMFLAGS_EVENTCALLBACK;
            if(FAILED(apartment)||!ready||FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_ALL,IID_PPV_ARGS(&list)))||
               FAILED(list->GetDefaultAudioEndpoint(eRender,eConsole,&output))||
               FAILED(output->Activate(__uuidof(IAudioClient),CLSCTX_ALL,nullptr,(void**)client.GetAddressOf()))||
               FAILED(client->Initialize(AUDCLNT_SHAREMODE_SHARED,flags,capacity*100000LL,0,&format,nullptr))||
               FAILED(client->GetBufferSize(&frames))||frames<block*2||
               FAILED(client->GetService(IID_PPV_ARGS(&writer)))||
               FAILED(client->SetEventHandle(ready)))return false;
            frames=std::min<UINT32>(block*capacity,frames/block*block);
            return true;
        }
        bool submit(const PCM& samples){
            BYTE* out=nullptr;
            if(FAILED(writer->GetBuffer(block,&out)))return false;
            memcpy(out,samples.data(),sizeof(PCM));
            return SUCCEEDED(writer->ReleaseBuffer(block,0));
        }
        bool padding(UINT32& queued){
            return SUCCEEDED(client->GetCurrentPadding(&queued))&&queued<=frames;
        }
        bool push(const PCM& samples,UINT32 queued){
            if(!submit(samples))return false;
            if(!started&&queued+block>=frames)started=SUCCEEDED(client->Start());
            return started||queued+block<frames;
        }
    };
    std::thread worker;
    std::mutex lock;
    Listener latest;
    HWND owner=nullptr;
    std::atomic<bool> stop{false},failed{false};
    std::atomic<bool> noSpatial{false};
    // Per-block cues follow endpoint consumption, even if the output device
    // requests several blocks at once or provides a smaller shared buffer.
    struct Cue {int tick=0;float opening=0;};
    std::array<Cue,capacity> markers{};
    std::atomic<int> heard{0};
    std::atomic<float> aperture{0};
    void stream(){
        Sounds sounds;
        Mixer engine(sounds);
        // All 26 convolution states are ready before the first device buffer.
        noSpatial=!engine.prepareHeadphones();
        Endpoint endpoint;
        if(!endpoint.open()){failed=true;return;}
        float gain=0;
        int slot=0;
        PCM samples{};
        PlaybackPriority priority;
        while(!stop){
            UINT32 queued=0;
            if(!endpoint.padding(queued)){failed=true;return;}
            if(queued+block>endpoint.frames){
                WaitForSingleObject(endpoint.ready,wakeTimeout);
                continue;
            }
            Listener q;
            {std::lock_guard<std::mutex> guard(lock);q=latest;}
            bool foreground=GetForegroundWindow()==owner&&!IsIconic(owner);
            if(foreground||gain>0){
                if(q.study>=0)q.camera=echo::view(q.study,engine.tick*.01f);
                engine.render(q,samples);
                for(int i=0;i<block;i++){
                    gain=sat(gain+(foreground?.00055f:-.0021f));
                    for(int j:{2*i,2*i+1})samples[j]=short(samples[j]*gain);
                }
            }else samples.fill(0);
            // Refresh after the mix in case the device consumed another block.
            if(!endpoint.padding(queued)||!endpoint.push(samples,queued)){failed=true;return;}
            markers[slot]={engine.tick,engine.aperture};
            if(endpoint.started){
                int ahead=int((queued+block-1)/block);
                auto cue=markers[(slot+capacity-ahead)%capacity];
                heard=cue.tick;aperture=cue.opening;
            }
            slot=(slot+1)%capacity;
        }
    }
public:
    ~Device(){
        stop=true;
        if(worker.joinable())worker.join();
    }
    bool start(HWND window,const Listener& q){
        owner=window;latest=q;
        try{worker=std::thread([this]{try{stream();}catch(...){failed=true;}});}
        catch(const std::system_error&){return false;}
        return true;
    }
    float seconds()const{return .01f*heard.load();}
    float door()const{return aperture.load();}
    bool missingSpatial()const{return noSpatial.load();}
    bool post(const Listener& q){
        std::lock_guard<std::mutex> guard(lock);latest=q;
        return !failed;
    }
    static void silentProbe(bool exerciseSpatial=false,bool citySound=false){
        Endpoint endpoint;
        if(!endpoint.open()){printf("OUTPUT unavailable, use WAV\n");return;}
        const PCM silence{};
        PCM result{};
        std::unique_ptr<Sounds> bank;
        std::array<std::unique_ptr<Mixer>,3> engines;
        if(exerciseSpatial){
            bank=std::make_unique<Sounds>();
            for(int i=0;i<(citySound?3:1);i++){
                engines[i]=std::make_unique<Mixer>(*bank);
                if(!engines[i]->prepareHeadphones())throw std::runtime_error("No HRTF device test");
            }
        }
        PlaybackPriority priority;
        auto began=steady_clock::now(),last=began;
        double maxGap=0;
        UINT32 queued=0,lowest=endpoint.frames;
        int empty=0;
        constexpr int segment=echo::seconds*100;
        int blocks=exerciseSpatial?(citySound?3*segment:240):capacity;
        auto poll=[&](){
            if(!endpoint.padding(queued))throw std::runtime_error("WASAPI padding");
            if(millis(began)>blocks*10+5000)throw std::runtime_error("Audio test timeout");
        };
        // Use the same mix, prefill and transfer as playback, but send only zeroes.
        for(int i=0;i<blocks;i++){
            poll();
            while(queued+block>endpoint.frames){
                WaitForSingleObject(endpoint.ready,wakeTimeout);
                poll();
            }
            if(citySound){
                int chapter=i/segment;
                auto q=echo::pose(chapter,(i%segment)*.01f,false);
                engines[chapter]->render(q,result);
            }else if(exerciseSpatial){
                auto walk=footway::walk(i*.1f);
                Listener q{walk.camera,walk.observation.day,walk.observation.hour,1,0,true};
                q.headphones=i<100||i>=130;q.shopAudition=true;
                engines[0]->render(q,result);
            }
            poll();
            if(endpoint.started){
                lowest=std::min(lowest,queued);
                if(!queued)++empty;
            }
            maxGap=std::max(maxGap,double(millis(last)));last=steady_clock::now();
            if(!endpoint.push(silence,queued))throw std::runtime_error("WASAPI write");
        }
        if(!endpoint.started)throw std::runtime_error("WASAPI prefill");
        poll();
        while(queued){
            WaitForSingleObject(endpoint.ready,wakeTimeout);
            poll();
        }
        printf("OUTPUT PASS WASAPI shared %u frames, default device, silence\n",endpoint.frames);
        if(!exerciseSpatial)return;
        printf("STREAM %s gap max %.3f ms, minimum padding %u frames\n",priority.audio?"MMCSS Audio":"fallback",maxGap,lowest);
        printf("SPATIAL OUTPUT %d blocks, %d empty queues before refill, %.3f s silent test\n",blocks,empty,millis(began)*.001);
    }
};
} // namespace lane
