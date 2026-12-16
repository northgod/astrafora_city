#pragma once
#include <mmsystem.h>
#include <atomic>
#include <memory>
#include <mutex>
#include <thread>

namespace lane {
// One producer for six interleaved 10 ms buffers. The graphics thread
// only posts a listener snapshot, including when the frame rate drops.
class Device {
    struct Buffer {PCM samples{};WAVEHDR header{};};
    std::array<Buffer,6> pool{};
    HWAVEOUT output=nullptr;
    HANDLE ready=nullptr;
    std::thread worker;
    std::mutex lock;
    Listener latest;
    HWND owner=nullptr;
    std::atomic<bool> stop{false},failed{false};
    std::atomic<bool> noSpatial{false};
    void stream(){
        Sounds sounds;
        Mixer engine(sounds);
        // All 26 convolution states are ready before the first device buffer.
        noSpatial=!engine.prepareHeadphones();
        float gain=0;
        int slot=0;
        while(!stop){
            auto& buf=pool[slot];
            if(buf.header.dwFlags&WHDR_INQUEUE){
                WaitForSingleObject(ready,30);
                continue;
            }
            Listener q;
            {std::lock_guard<std::mutex> guard(lock);q=latest;}
            bool foreground=GetForegroundWindow()==owner&&!IsIconic(owner);
            if(foreground||gain>0){
                engine.render(q,buf.samples);
                for(int i=0;i<block;i++){
                    gain=sat(gain+(foreground?.00055f:-.0021f));
                    for(int j:{2*i,2*i+1})buf.samples[j]=short(buf.samples[j]*gain);
                }
            }else buf.samples.fill(0);
            if(!queue(buf)){failed=true;return;}
            slot=(slot+1)%int(pool.size());
        }
    }
    bool queue(Buffer& buf){
        return waveOutWrite(output,&buf.header,sizeof(WAVEHDR))==MMSYSERR_NOERROR;
    }
    bool open(){
        ready=CreateEventW(nullptr,FALSE,FALSE,nullptr);
        if(!ready)return false;
        WAVEFORMATEX format{WAVE_FORMAT_PCM,2,rate,rate*4,4,16,0};
        if(waveOutOpen(&output,WAVE_MAPPER,&format,DWORD_PTR(ready),0,CALLBACK_EVENT)!=MMSYSERR_NOERROR)return false;
        for(auto& buf:pool){
            buf.header.lpData=reinterpret_cast<char*>(buf.samples.data());
            buf.header.dwBufferLength=sizeof(PCM);
            if(waveOutPrepareHeader(output,&buf.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR)return false;
        }
        return true;
    }
public:
    ~Device(){
        stop=true;
        if(ready)SetEvent(ready);
        if(worker.joinable())worker.join();
        if(output){
            waveOutReset(output);
            for(auto& buf:pool)if(buf.header.dwFlags&WHDR_PREPARED)
                waveOutUnprepareHeader(output,&buf.header,sizeof(WAVEHDR));
            waveOutClose(output);
        }
        if(ready)CloseHandle(ready);
    }
    bool start(HWND window,const Listener& q){
        if(!open())return false;
        owner=window;latest=q;
        try{worker=std::thread([this]{try{stream();}catch(...){failed=true;}});}
        catch(const std::system_error&){return false;}
        return true;
    }
    bool missingSpatial()const{return noSpatial.load();}
    bool post(const Listener& q){
        std::lock_guard<std::mutex> guard(lock);latest=q;
        return !failed;
    }
    static void silentProbe(bool exerciseSpatial=false){
        Device d;
        if(!d.open()){printf("OUTPUT unavailable, use WAV\n");return;}
        // Only zeroes. Exercise the API without any audible test tone.
        if(waveOutPause(d.output)!=MMSYSERR_NOERROR)throw std::runtime_error("Audio pause");
        for(auto& buf:d.pool)if(!d.queue(buf))throw std::runtime_error("Audio queue");
        if(waveOutRestart(d.output)!=MMSYSERR_NOERROR)throw std::runtime_error("Audio restart");
        for(int tries=0;tries<80&&(d.pool.back().header.dwFlags&WHDR_INQUEUE);tries++)
            WaitForSingleObject(d.ready,25);
        if(!(d.pool.back().header.dwFlags&WHDR_DONE))throw std::runtime_error("Audio buffer completion");
        printf("OUTPUT PASS 6 x 10 ms silence, default device\n");
        if(!exerciseSpatial)return;
        Sounds bank;
        Mixer engine(bank);
        if(!engine.prepareHeadphones())throw std::runtime_error("No HRTF device test");
        PCM result{};
        auto began=steady_clock::now();
        int empty=0,submitted=0;
        // Mix the walk at the hardware clock, but submit only the original
        // zero-filled buffers. No sound leaves this diagnostic.
        for(int i=0;i<240;i++){
            auto& slot=d.pool[i%d.pool.size()];
            while(slot.header.dwFlags&WHDR_INQUEUE){
                if(millis(began)>7500)throw std::runtime_error("Audio test timeout");
                WaitForSingleObject(d.ready,25);
            }
            auto walk=footway::walk(i*.1f);
            Listener q{walk.camera,walk.observation.day,walk.observation.hour,1,0,true};
            q.headphones=i<100||i>=130;q.shopAudition=true;
            engine.render(q,result);
            if(i>=int(d.pool.size())&&!(d.pool[(i-1)%d.pool.size()].header.dwFlags&WHDR_INQUEUE))++empty;
            if(!d.queue(slot))throw std::runtime_error("Audio requeue");
            submitted++;
        }
        printf("SPATIAL OUTPUT %d blocks, %d empty queues before refill, silent test\n",submitted,empty);
    }
};
} // namespace lane
