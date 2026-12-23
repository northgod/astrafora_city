#pragma once
namespace city::sail {
constexpr int seconds=16;
inline auto shot(float t){
    auto a=bakery::town(3,astro::fullDate,9.31);
    a.time=41+t;
    if(t<5){
        // From the works, past the two sails. Downstream is decreasing X.
        a.camera={point({34.3f-2.71f*t,-1.92f+.044f*sinf(t*2),.45f-.42f*t}),
                  point({23.61f-2.01f*t,4.63f,15.77f}),60};
    }else if(t<10){
        float u=(t-5)*.2f,turn=smooth(.19f,1.18f,u);
        a.camera={point({14.f-7.43f*u,-5.38f+.68f*turn,2.18f+1.22f*u}),
                  point({9.27f-7.1f*u,-5.17f+1.47f*turn,5.33f+.25f*u}),60};
    }else{
        float u=(t-10)/6;
        a.camera={point({21.76f-15.24f*u,.85f+.72f*u,-7.39f}),
                  point({3.71f-4.45f*u,4.91f+.11f*u,16.71f}),56};
    }
    return a;
}
inline void film(int width,int samples,const std::wstring& pipe){
    auto a=shot(0);daybook::prepare(a);rain::skyClock=a.observation;
    intake::renderToPipe(width,samples,pipe,seconds,shot);
}
template<class Shot>inline void previewSound(const wchar_t*,Shot,std::initializer_list<int>,const char*);
inline void check(const Mesh& mesh,const wchar_t* record){
    float hit=0;int casts=0;
    auto segment=[&](V p,V q,const char* label){
        casts++;
        if(!mesh.clear(point(p),point(q),hit))throw std::runtime_error(
            std::string(label)+" at "+std::to_string(p.x)+","+std::to_string(p.z)+", hit="+std::to_string(hit));
    };
    auto walk=[&](V p){
        casts++;
        if(mesh.clear(point(p+up(.18f)),point(p-up(.112f)),hit)||fabsf(hit-.18f)>.012f)
            throw std::runtime_error("Footing at "+std::to_string(p.x)+","+std::to_string(p.z)+", hit="+std::to_string(hit));
        segment(p+up(.06f),p+up(2.21f),"Headroom");
    };
    // Sample the actual mesh. Every longitudinal slice must lead back to
    // the 8 m navigation corridor checked at the relay works.
    for(int i=-72;i<=92;i++)for(int j=-8;j<=8;j++){
        float x=.5f*i,z=.5f*j,h=0;
        if(island.surface(point({x,0,z}),h)<256||fabsf(h-datum-water)>.03f)
            throw std::runtime_error("Canal surface at "+std::to_string(x)+","+std::to_string(z));
        segment({x,water+.07f,z},{x,water+3.7f,z},"Mast");
        segment({x,water-.07f,z},{x,water-2.25f,z},"Keel");
        if(mesh.clear(point({x,water-2.25f,z}),point({x,water-3.6f,z}),hit)||
           fabsf(hit+2.25f+bed(x,z)-water)>.065f)
            throw std::runtime_error("Bed at "+std::to_string(x)+","+std::to_string(z)+", hit="+std::to_string(hit));
    }
    for(int i=-72;i<=92;i++)for(float z:{11.5f,12.5f,13.5f})walk({.5f*i,path(.5f*i,z),z});
    for(int i=0;i<14;i++)for(float z:{6.89f,7.24f,7.71f})
        walk({3.79f-.33f*i,pier+(lip-pier)*(i+1)/14,z});
    for(float z:{6.94f,7.54f,8.06f,8.48f})walk({-1.68f,lip,z});
    for(int i=0;i<=16;i++)walk({-1.68f,path(-1.68f,9.f+i*.5f),9.f+i*.5f});
    for(float z:{-4.f,0.f,4.f})for(float y:{water+1.f,water-.51f,water-1.97f})
        segment({-36.f,y,z},{46.f,y,z},"Through passage");
    int fixed=0,free=0;
    for(const auto& v:mesh.threads){
        V p=local(v.rest);
        if(p.x<12.2f||p.x>31.2f||p.z<14.8f||p.z>15.84f||p.y<1.54f||p.y>10.4f)continue;
        for(int k=0;k<WindFrames;k++){
            V p1=local(windPoint(v,k/float(WindHz),winds));
            if(p1.z<=13.5f)throw std::runtime_error("Loose hem in cart path");
        }
        float motion=len(windPoint(v,1.2f,winds)-windPoint(v,2.7f,winds));
        if(v.v==0){
            if(motion>0||v.reach!=0)throw std::runtime_error("Unpinned sail head");
            fixed++;
        }else if(v.v>.91f&&motion>.001f)free++;
    }
    if(fixed!=54||free<90)throw std::runtime_error("Rigging: fixed "+std::to_string(fixed)+", free "+std::to_string(free));
    auto lens=[&](Camera c,bool wet,int idx){
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.36f,hit)||(immersion(c.eye)>.01f)!=wet)
            throw std::runtime_error("Obstructed or dry lens "+std::to_string(idx));
    };
    for(int i=estuary::firstLoft;i<estuary::firstSlip;i++){
        int slot=i-estuary::firstLoft;
        lens(estuary::take(i).camera,slot==5||slot==6,i);
    }
    for(int j=0;j<seconds*24;j++)lens(shot(j/24.f).camera,j>=5*24&&j<10*24,j);
    printf("SAIL PASS: %d rays, 8 m through lane, 14 risers, 2 m apron path, %d pinned/%d moving, %d lenses, %d frames\n",
           casts,fixed,free,estuary::firstSlip-estuary::firstLoft,seconds*24);
    fflush(stdout);
    previewSound(record,shot,{0,5,10,seconds},"SAIL");
}
template<class Shot>inline void previewSound(const wchar_t* record,Shot frameAt,
                                            std::initializer_list<int> cuts,const char* tag){
    if(!record)return;
    lane::Sounds bank;
    std::filesystem::path file(record);
    if(std::filesystem::exists(file)||file.extension()!=L".wav")throw std::runtime_error("New WAV required");
    std::ofstream out;out.exceptions(std::ios::badbit|std::ios::failbit);out.open(file,std::ios::binary);
    auto word=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
    constexpr int bytes=seconds*lane::rate*4;
    out<<"RIFF";word(36+bytes);out<<"WAVEfmt ";word(16);word(1,2);word(2,2);
    word(lane::rate);word(lane::rate*4);word(4,2);word(16,2);out<<"data";word(bytes);
    auto a=frameAt(0);daybook::prepare(a);rain::skyClock=a.observation;
    auto& weather=rain::model;weather.seek(a.minute);
    rain::forecast::sky.seek(a.observation,
        {weather.seed,weather.vapour,a.minute,rain::painted,weather.solar,a.minute*weather.wind/.267f});
    if(cuts.size()<2||*cuts.begin()!=0||cuts.end()[-1]!=seconds)throw std::runtime_error("Review cuts");
    for(auto cut=cuts.begin();cut+1!=cuts.end();++cut){
        int from=*cut,until=cut[1];
        if(until<=from)throw std::runtime_error("Review cut order");
        auto mix=std::make_unique<lane::Mixer>(bank);
        bool phones=mix->prepareHeadphones();
        lane::PCM block{};int peak=0;
        for(int k=from*100;k<until*100;k++){
            float t=k*.01f;auto v=frameAt(t);
            auto q=lane::listener(v.camera,v.observation,true,v.time);
            q.citySound=true;q.headphones=phones;
            mix->render(q,block);
            for(int j=0;j<lane::block*2;j++){
                float u=t+float(j/2)/lane::rate;
                peak=std::max(peak,abs(int(block[j])));
                block[j]=short(block[j]*smooth(float(from),from+.073f,u)*smooth(float(until),until-.142f,u));
            }
            out.write(reinterpret_cast<const char*>(block.data()),sizeof(block));
        }
        printf("%s sound %d..%d peak=%.4f spatial=%d knocks=%d\n",tag,from,until,peak/32768.,int(phones),mix->yardKnocks);
        if(!peak||peak>=32767)throw std::runtime_error("Preview mix");
    }
    out.close();
}
}
