#pragma once
namespace city::intake {
constexpr int previewSeconds=19;
inline Camera tracking(float t,bool landingShot){
    if(landingShot){
        float u=smooth(10.5f,21,t);
        return {pool(-48+11*u,3.3f-.96f*u,14+5*u),pool(-25.f+3.1f*u,4.32f-.44f*u,34),43};
    }
    float u=smooth(-.35f,8.85f,t),v=smooth(6,13,t);
    V p=at(24-19.23f*u+.56f*v,3.51f-2.28f*u,-6.92f+11.52f*u+.56f*v);
    V aim=at(.31f,3.55f-2.26f*u,1.35f+5.23f*u+2.95f*v);
    return {p,aim,46+4.8f*v};
}
// Stream BGRA to a local encoder so preview-only frames never reach disk.
template<class Lens>
inline void renderToPipe(int width,int samples,const std::wstring& pipeId,int seconds,Lens lens){
    if(width<320||width>1920||width%32||samples<1||samples>64||pipeId.empty()||
       pipeId.size()>16||pipeId.find_first_not_of(L"0123456789")!=std::wstring::npos)
        throw std::runtime_error("Expected width, spp and local pipe id");
    const int height=width*9/16;
    std::vector<unsigned> pixels(width*height);
    std::wstring path=LR"(\\.\pipe\astrafora-west-)"+pipeId;
    struct StreamHandle{
        HANDLE h;
        ~StreamHandle(){if(h!=INVALID_HANDLE_VALUE)CloseHandle(h);}
    } out{CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr)};
    if(out.h==INVALID_HANDLE_VALUE)throw std::runtime_error("Preview pipe unavailable");
    for(int frame=0;frame<seconds*24;frame++){
        auto a=lens(frame/24.f);
        for(int i=0;i<samples;i++)
            draw(a.camera,width,height,a.dusk,a.time,i,false,i==samples-1?pixels.data():nullptr);
        DWORD written=0,bytes=DWORD(pixels.size()*sizeof(unsigned));
        if(!WriteFile(out.h,pixels.data(),bytes,&written,nullptr)||written!=bytes)
            throw std::runtime_error("Preview pipe interrupted");
        if(frame%48==0){printf("WEST frame %d / %d\n",frame,seconds*24);fflush(stdout);}
    }
    if(!FlushFileBuffers(out.h))throw std::runtime_error("Incomplete preview");
}
inline void preview(int width,int samples,const std::wstring& pipeId){
    auto a=bakery::town(3,astro::fullDate,9.62);
    daybook::prepare(a);rain::skyClock=a.observation;
    renderToPipe(width,samples,pipeId,previewSeconds,[&](float t){
        auto frame=a;frame.camera=tracking(t,t>=12);frame.time+=t;return frame;
    });
}
inline void verify(const wchar_t* record){
    static_assert(lane::rate==48000&&lane::block==480);
    for(float z:{-12.36f,-6.6f,6.6f,12.36f}){
        float hi=0,lo=0;
        if(island.surface(at(-1,0,z),hi)<256||island.surface(at(2,0,z),lo)<256||
           fabsf(hi-lo-.58f)>.003f)throw std::runtime_error("Sill height");
    }
    float last=0;
    for(int i=-22;i<=22;i++){
        float y=0;
        if(island.surface(at(.5f*i,0,0),y)<256||(i>-22&&(y>last+.001f||last-y>.028f)))
            throw std::runtime_error("Boat chute");
        last=y;
    }
    lane::Sounds library;
    auto pose=[](V eye,V facing){
        lane::Listener q{};
        q.camera={eye,eye+facing,48};q.citySound=true;q.wind=.56f;
        q.day=astro::fullDate;q.hour=9.62;return q;
    };
    auto levels=[&](lane::Listener q){
        lane::Mixer mix(library);
        lane::PCM pcm{};
        double energy[2]={};
        for(int k=0;k<180;k++){
            mix.render(q,pcm);
            if(k>=30)for(int j=0;j<lane::block*2;j++)energy[j%2]+=double(pcm[j])*pcm[j];
        }
        for(auto& e:energy)e=sqrt(e/(150*lane::block))/32768.;
        return V(float(energy[0]),float(energy[1]),float(sqrt((energy[0]*energy[0]+energy[1]*energy[1])*.5)));
    };
    V close=levels(pose(at(4,1.65f,6.63f),-D)),back=levels(pose(at(-2,1.65f,6.63f),D)),
      distant=levels(pose(at(51,1.65f,6.63f),-D)),quiet=levels(pose(pool(-35,1.71f,29),B));
    V a=levels(pose(at(5,1.65f,6.63f),L)),b=levels(pose(at(5,1.65f,6.63f),-L));
    printf("INTAKE four 0.58m falls, centre grade PASS. Mix RMS close %.5f behind %.5f distant %.5f dock %.5f\n",
        close.z,back.z,distant.z,quiet.z);
    printf("INTAKE stereo turn %.5f / %.5f -> %.5f / %.5f\n",a.x,a.y,b.x,b.y);
    if(!(close.z>.018f&&close.z<.32f&&back.z<close.z*.8f&&distant.z<close.z*.37f&&
        quiet.z<close.z*.39f&&quiet.z>.0001f&&a.x>a.y&&b.y>b.x))
        throw std::runtime_error("Check fall attenuation and pan");
    if(!record)return;
    std::filesystem::path name(record);
    if(std::filesystem::exists(name)||name.extension()!=L".wav")throw std::runtime_error("Use a new WAV");
    constexpr int seconds=previewSeconds,bytes=seconds*lane::rate*4;
    std::ofstream out(name,std::ios::binary);out.exceptions(std::ios::badbit|std::ios::failbit);
    auto word=[&](unsigned n,int count=4){out.write(reinterpret_cast<const char*>(&n),count);};
    out<<"RIFF";word(36+bytes);out<<"WAVEfmt ";word(16);word(1,2);word(2,2);
    word(lane::rate);word(lane::rate*4);word(4,2);word(16,2);out<<"data";word(bytes);
    lane::Mixer first(library),second(library);
    lane::PCM water{},landing{};
    for(int k=0;k<seconds*100;k++){
        float t=k*.01f;
        auto q=pose({},D);q.camera=tracking(t,false);
        q.hour+=t/3600;first.render(q,water);
        auto p=pose({},B);p.camera=tracking(t,true);
        p.hour+=t/3600;second.render(p,landing);
        for(int j=0;j<lane::block*2;j++){
            float u=t+(j/2)/float(lane::rate),v=smooth(11.45f,12.55f,u);
            float sample=(1-v)*water[j]+v*landing[j];
            water[j]=short(sample*smooth(0,.14f,u)*smooth(seconds,seconds-.49f,u));
        }
        out.write(reinterpret_cast<const char*>(water.data()),sizeof(water));
    }
    out.close();
}
}
