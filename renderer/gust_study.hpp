#pragma once
namespace gust {
constexpr const wchar_t* names[]={L"自然風",L"微風",L"強風",L"旧版"};
constexpr int cameras[]={92,91,102,100,107};
constexpr int views=int(std::size(cameras));
inline rain::Take shot(int k,int mode){
    rain::Take t{1450,100,32.5f,1.25f,.72f,city::shots[cameras[k]].camera,true,true,true,true,true};
    t.wind=mode;
    return t;
}
inline void use(const rain::Take& t){
    t.start();rain::fixedMinute=t.minute;
}
// Natural wind follows one front through all five shots. The comparison
// modes hold the same weather minute and restart the same clock per angle.
inline void film(int mode,int frames,int w,int spp,const std::filesystem::path& dir){
    if(mode<0||mode>squall::Repeat||frames<1||frames>1440)
        throw std::runtime_error("Wind mode 0..3 and 1..1440 frames per shot");
    avenue::output(w,spp,dir);
    waterSettings(2,-1);
    lane::Sounds bank;
    lane::Mixer engine(bank);
    std::ofstream out(dir/L"street.s16le",std::ios::binary);
    out.exceptions(std::ios::badbit|std::ios::failbit);
    lane::PCM pcm{};
    int written=0;
    for(int k=0;k<views;k++){
        auto t=shot(k,mode);
        if(mode==squall::Natural){
            t.minute=6.5f+8*k;
            t.time+=k*frames/24.f;
        }
        use(t);
        t.write(dir/(std::to_wstring(k)+L".rain"));
        for(int j=0;j<frames;j++){
            int n=k*frames+j;
            if(mode==squall::Natural)rain::fixedMinute=t.minute+8.f*j/frames;
            float at=t.time+j/24.f;
            shoot(t.camera,w,w*9/16,spp,t.dusk,at,(dir/(std::to_wstring(n)+L".png")).wstring());
            if(!j||j==frames-1){
                auto& f=squall::current;
                auto air=rain::skyCell(rain::model.view.air.data(),t.camera.eye);
                printf("CUT %d minute %.2f sec %.2f cloud %.3f rain %.2f wind %.3f\n",
                       k,rain::fixedMinute,at,air.a,air.b,f.power(t.camera.eye,at));
            }
            int end=(n+1)*(lane::rate/24);
            while(written<end){
                int off=written%lane::block;
                if(!off){
                    auto q=lane::listener(t.camera,t.observation,false,t.time+(written-k*frames*(lane::rate/24))/float(lane::rate));
                    q.hour=17;
                    engine.render(q,pcm);
                }
                int count=std::min(lane::block-off,end-written);
                out.write(reinterpret_cast<const char*>(pcm.data()+2*off),count*4);
                written+=count;
            }
        }
    }
    out.close();
}
inline void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
inline void check(const std::filesystem::path& dir){
    avenue::output(640,3,dir);
    waterSettings(2,-1);
    auto t=shot(0,squall::Natural);use(t);
    rain::upload(t.time,t.dusk);
    auto wind=rain::windField();
    V p=rain::world(0,5);
    auto cell=rain::skyCell(wind.air,p);
    float storm=wind.power(p,t.time);
    rain::fixedMinute=0;
    rain::upload(t.time,t.dusk);
    float quiet=rain::windField().power(p,t.time);
    require(storm>quiet+.06f,"Wind ignores the local sky");
    rain::fixedMinute=t.minute;
    rain::upload(t.time,t.dusk);
    require(storm==rain::windField().power(p,t.time),"Weather seek changed wind");
    printf("GUST fixed clock before front %.3f under cloud %.3f\n",quiet,storm);
    float lo=1,hi=0,prev=-1,repeat=0;
    for(int n=0;n<24*60;n++){
        float s=n/24.f;
        float w=wind.power(p,s);
        require(w>=0&&w<=1&&wind.clock(s)>prev,"Nonmonotonic gust");
        lo=fminf(lo,w);hi=fmaxf(hi,w);prev=wind.clock(s);
        repeat=fmaxf(repeat,fabsf(w-wind.power(p,s+6)));
    }
    require(cell.b>1&&hi-lo>.25f&&repeat>.2f,"Missing rain or variable wind");
    printf("GUST natural min %.3f max %.3f six-second difference %.3f cloud %.2f rain %.2f\n",lo,hi,repeat,cell.a,cell.b);
    std::vector<Pose> poses(street->rigs.size());
    float swing[3]{},bob[3]{},lineError=0,tip[3]{};
    for(int m=0;m<3;m++){
        auto f=wind;f.mode=m;
        rain::setWind(m);
        auto a=lane::listener(t.camera,t.observation,false,t.time);
        auto b=lane::listener(shot(4,m).camera,t.observation,false,t.time);
        require(a.sign==b.sign&&a.cafeWind==b.cafeWind&&a.waves==b.waves&&a.perchRain==b.perchRain&&a.rain>0,
                "Camera changed wind sources or rain was silent");
        if(m==squall::Gale)require(a.wind>1&&a.waves>.60f,"Missing gale sound");
        for(int i=0;i<96;i++){
            float at=i*.25f;
            street->poseAt(at,poses.data(),true,f);
            for(size_t j=0;j<poses.size();j++){
                auto& r=street->rigs[j];auto& a=poses[j];
                if(r.type==Blade){
                    require(len(a.point(r.root)-r.root)<.0001f,"Detached sign");
                    swing[m]=fmaxf(swing[m],acosf(sat(a.y.y))*180.f/pi);
                }
                if(r.type==Keel)bob[m]=fmaxf(bob[m],fabsf(a.offset.y)*1000);
                if(r.type==Hawser&&r.phase==0){
                    V end=r.start;float length=0;
                    for(int k=0;k<RopeCount;k++){
                        auto& piece=poses[j+k];
                        lineError=fmaxf(lineError,len(piece.point(piece.pivot)-end));
                        V next=piece.point(piece.pivot+street->rigs[j+k].axis);
                        length+=len(next-end);end=next;
                    }
                    lineError=fmaxf(lineError,fmaxf(fabsf(length-r.slack),len(end-poses[r.parent].point(r.end))));
                }
            }
            for(size_t j=0;j<street->threads.size();j+=13){
                const auto& a=street->threads[j];
                V d=clothAt(a,at,winds,f)-a.rest;
                if(!a.reach)require(len(d)==0,"Pin drift");
                if(a.kind==Bunting)tip[m]=fmaxf(tip[m],len(d));
            }
        }
        printf("GUST mode %d peak sign %.2f deg hull %.1f mm pennant %.3f m\n",m,swing[m],bob[m],tip[m]);
    }
    require(swing[2]>2*swing[1]&&bob[2]>1.5f*bob[1]&&tip[2]>2*tip[1]&&lineError<.0001f,"Rig response or rope");
    auto road=rain::model.view.road;
    auto render=[](const rain::Take& a){
        use(a);
        std::vector<unsigned> pixels(640*360);
        for(int j=0;j<3;j++)draw(a.camera,640,360,a.dusk,a.time,j,false,j==2?pixels.data():nullptr);
        return pixels;
    };
    for(int k=0;k<views;k++){
        std::vector<unsigned> calm;
        for(int m:{squall::Sheltered,squall::Gale,squall::Natural,squall::Repeat}){
            auto a=shot(k,m);
            auto name=dir/(std::to_wstring(k)+L"_"+std::to_wstring(m));
            auto file=name.wstring()+L".rain";
            a.write(file);
            auto pixels=render(a);
            png(name.wstring()+L".png",640,360,pixels.data());
            if(m==squall::Sheltered)calm=pixels;
            if(m==squall::Gale)require(calm!=pixels,"Identical wind images");
            rain::setWind((m+1)%4);
            auto cut=shot((k+1)%views,(m+1)%4);cut.time+=13;render(cut);
            auto b=rain::Take::read(file);
            require(b.wind==m&&pixels==render(b),"Wind take replay");
            require(!memcmp(road.data(),rain::model.view.road.data(),sizeof(rain::Tile)*rain::N),"Wind changed runoff");
        }
    }
    // Alternate which mode runs first. Use the same moving rain and readback.
    std::vector<unsigned> image(960*540);
    for(int k:{0,4}){
        std::vector<double> costs[2];
        for(int pair=0;pair<6;pair++)for(int pass=0;pass<2;pass++){
            int n=(pass+pair)%2;auto a=shot(k,n?squall::Natural:squall::Repeat);
            use(a);
            for(int j=-2;j<7;j++){
                auto start=steady_clock::now();
                draw(a.camera,960,540,a.dusk,a.time+(pair*7+j)/24.f,0,true,image.data());
                if(j>=0)costs[n].push_back(millis(start));
            }
        }
        for(auto& c:costs)std::sort(c.begin(),c.end());
        printf("GUSTBENCH camera %d p50 ms loop %.3f natural %.3f p95 %.3f %.3f\n",
               cameras[k]+1,costs[0][21],costs[1][21],costs[0][39],costs[1][39]);
    }
    printf("GUST PASS line error %.5f mm, weather fixed, paused changes, cuts and reloads\n",lineError*1000);
}
}
