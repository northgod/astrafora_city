#pragma once
namespace staging {
// Fly over the old western plots and settle at the dyers' windows.
// The same lens path drives offline A/Bs and the one-sample timing run.
Camera weaveCamera(float x){
    const auto& a=city::housing::homes[0];
    auto ease=[](float t){t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);};
    float slope=ease((-x-36)/27),turn=ease((x+36)/33);
    // A quadratic flare over the last fourteen metres keeps the
    // vertical velocity continuous as the camera reaches head height.
    float lift=-x-38;
    float altitude=2.04f+.46f*(lift>7?lift:lift<-7?0.f:(lift+7)*(lift+7)/28);
    V eye=city::on(a.at({x,0,-12.59f}))+up(altitude);
    V dir=a.x*(1-.71f*turn)+a.z*(.18f*slope+.93f*turn)+up(.155f*turn-.41f*slope+.033f);
    return {eye,eye+dir,56};
}
void weave(const std::wstring& mode,const std::filesystem::path& folder){
    bool bench=mode==L"--weaversbench",film=mode==L"--weaversfilm";
    if(!pool.leaves||(!bench&&!std::filesystem::create_directory(folder)))
        throw std::runtime_error("Use a fresh weave review folder with a room catalogue");
    auto a=city::estuary::take(458);
    daybook::prepare(a);rain::skyClock=a.observation;
    int w=bench?1280:1920,h=w*9/16;
    std::vector<unsigned> pixels(w*h);
    FocusFrame lens{};
    auto frame=[&](float x,bool moving){
        auto c=weaveCamera(x);
        lens.travelling=moving;lens.predicting=moving;lens.ahead=c.eye+city::housing::homes[0].x*4.5f;
        studyFocus=&lens;
        return c;
    };
    auto travel=[](float t){return -5.f-155.f*(1-t)*(1-t);};
    if(bench){
        std::vector<double> time,stop;
        struct Section {
            std::vector<double> cost;
            size_t transfers=0,pages=0;
        };
        Section sections[3];
        size_t bytes=0,arrivals=0,updates=0,details=0;
        for(int trial=-1;trial<3;trial++)for(int i=0;i<108;i++){
            bool moving=i<96;
            float x=travel(std::min(i/95.f,1.f));
            auto c=frame(x,moving);
            size_t prior=transfers,old=rebuilt,gen=changes;
            auto start=steady_clock::now();
            draw(c,w,h,a.dusk,a.time,0,true,pixels.data());
            double ms=duration<double,std::milli>(steady_clock::now()-start).count();
            if(trial<0)continue;
            if(i==96)printf("WEAVE stop %d %.3f ms +%zu B\n",trial,ms,transfers-prior);
            (moving?time:stop).push_back(ms);
            if(moving){
                auto& part=sections[x<-75?0:x<-30?1:2];
                part.cost.push_back(ms);part.transfers+=transfers-prior;
                part.pages+=(resident&~rooms).count();
                bytes+=transfers-prior;updates+=changes-gen;arrivals+=rebuilt-old;
                details+=(resident&~rooms).count();
            }
        }
        for(int j=0;j<3;j++){
            auto& part=sections[j];
            auto& v=part.cost;
            std::sort(v.begin(),v.end());size_t n=v.size();
            printf("WEAVE section %d %zu frames median %.3f p95 %.3f max %.3f ms %zu B %.2f exterior\n",
                j,n,(v[(n-1)/2]+v[n/2])*.5,v[(n*95+99)/100-1],v.back(),part.transfers,double(part.pages)/n);
        }
        for(auto v:{&time,&stop}){
            std::sort(v->begin(),v->end());auto n=v->size();
            printf("WEAVE %s %zu frames 1280x720 median %.3f p95 %.3f max %.3f ms\n",
                v==&time?"travel":"rest",n,((*v)[n/2-1]+(*v)[n/2])*.5,(*v)[(95*n+99)/100-1],v->back());
        }
        printf("WEAVE travel %zu changes %zu arrivals %zu B %.2f mean exterior pages\n",
            updates,arrivals,bytes,double(details)/time.size());
    }else if(film){
        // A single disposable review, no loose frames. Never interpolate a path into cmd.
        auto cwd=std::filesystem::current_path();
        std::filesystem::current_path(folder);
        FILE* out=_popen("ffmpeg -v error -nostdin -f rawvideo -pixel_format bgra -video_size 1920x1080 "
                         "-framerate 24 -i pipe:0 -c:v libx264 -preset veryfast -crf 16 -pix_fmt yuv420p "
                         "-movflags +faststart -n weave.mp4","wb");
        std::filesystem::current_path(cwd);
        if(!out)throw std::runtime_error("ffmpeg unavailable");
        try{
            for(int i=0;i<312;i++){
                auto c=frame(travel(std::min(1.f,i/263.f)),i<264);
                for(int j=0;j<8;j++)draw(c,w,h,a.dusk,a.time,j,false,j==7?pixels.data():nullptr);
                if(fwrite(pixels.data(),sizeof(unsigned),pixels.size(),out)!=pixels.size())
                    throw std::runtime_error("Incomplete weave preview");
            }
        }catch(...){_pclose(out);throw;}
        if(_pclose(out))throw std::runtime_error("Weave preview encoding failed");
    }else{
        auto capture=[&](Camera c,const char* name){
            shoot(c,w,h,8,a.dusk,a.time,(folder/(std::string(name)+".png")).wstring());
            printf("WEAVE %s %zu rooms %zu joinery %zu fittings\n",name,(resident&rooms).count(),
                (resident&(rooms<<lots)).count(),(resident&(rooms<<(2*lots))).count());
        };
        for(int x:{160,95,62,46,31,16,5})
            capture(frame(-float(x),true),std::to_string(x).c_str());
        capture(frame(-5,false),"pause");
        // Replay selection without redrawing, so the second pause has
        // exactly the same history as the moving frame it is compared to.
        if(!locked){
            publish({});
            for(int x:{160,95,62,46,31}){
                auto c=frame(-float(x),true);stageFrame(&c,h,&lens);
            }
        }
        capture(frame(-31,false),"middle");
        auto& ref=city::housing::homes[0];
        capture({ref.room({-37,2.32f,-11.8f}),ref.room({-20,3.9f,-23}),53},"yard");
        capture({ref.room({-45,64,83}),ref.room({-11,0,14}),54},"lanes");
        capture({ref.room({-26,2.6f,48}),ref.room({-5,4.1f,35}),56},"cloth");
    }
    studyFocus=nullptr;
}
}
