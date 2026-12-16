#pragma once
namespace observatory {
constexpr int views=5;
constexpr const wchar_t* names[]={L"北の丘から南天",L"南天の拡大",L"北天の時計",L"学園の庭",L"南の石橋"};
constexpr const wchar_t* signs[]={L"春　双葉の杖",L"夏　渡し舟",L"秋　渡り鳥",L"冬　手提げ灯"};
inline Camera lens(int view){
    using city::world;
    V hill=world(0,2270,90);
    // One wide lens and elevation for the walk. Only the explicit close-up
    // magnifies the sky. Keep the old composing lenses in vigil::lens.
    if(view==1)return {hill,hill-astro::north()*1000+up(790),32};
    if(view==0)return {hill,world(0,1270,725),75};
    if(view==2)return {world(-656,-2290,90),world(-656,-1290,725),75};
    Camera c=vigil::lens(view==3?3:4);
    V horizontal=c.look-c.eye;horizontal.y=0;
    return {c.eye,c.eye+unit(horizontal)*1000+up(635),75};
}
inline rain::Take take(int season,int view,int mode){
    return {1450,45,84,84,1,lens(view),true,true,true,true,true,2,2,
            {season*astro::year/4,22,1+mode/2,float(mode%2)}};
}

// The same immutable directions drive the renderer, the CSV and camera pointing.
// The zero meridian is the south meridian on the reference evening.
inline float degrees(float r){return r*(180.f/pi);}
inline void catalogue(const std::filesystem::path& dir){
    using namespace astro;
    std::ofstream csv(dir/L"catalogue.csv");
    csv<<"id,meridian_deg,declination_deg,x,y,z,old_only,parent_id\n"<<std::setprecision(9);
    for(int id=0;id<astro::size;id++){
        V d=direction(id);
        int n=id-field,link=n<0?-1:astro::ink[n/count][n%count].parent;
        float ra=degrees(atan2f(dot(d,east()),dot(d,cross(polar(),east()))));
        csv<<id<<','<<(ra<0?ra+360:ra)<<','<<degrees(asinf(std::clamp(dot(d,polar()),-1.f,1.f)))
           <<','<<d.x<<','<<d.y<<','<<d.z<<','<<absent(id)<<','<<(link<0?-1:id-n%count+link)<<'\n';
    }
    csv.close();
    if(!csv)throw std::runtime_error("Cannot write star catalogue");
    std::ofstream out(dir/L"marks.js");
    out<<"const marks=[\n"<<std::setprecision(9);
    for(int v=0;v<views;v++){
        Camera cam=lens(v);
        V f=unit(cam.look-cam.eye),r=unit(cross(up(),f)),u=cross(f,r);
        float scale=2*tanf(cam.fov*pi/360);
        out<<"[";
        for(int s=0;s<4;s++){
            out<<"[";
            auto q=dial(take(s,v,0).observation);
            for(int id=field;id<astro::size;id++){
                V d=local(direction(id),q);
                float depth=dot(f,d)*scale;
                if(depth<=0||d.y<=0)continue;
                float x=.5f+dot(d,r)/depth*9/16,y=.5f-dot(d,u)/depth;
                if(x<0||x>1||y<0||y>1)continue;
                float az=degrees(atan2f(dot(d,east()),dot(d,north())));
                out<<'['<<id<<','<<x<<','<<y<<','<<(az<0?az+360:az)<<','<<degrees(asinf(d.y))<<','<<absent(id)<<"],";
            }
            out<<"],";
        }
        out<<"],\n";
    }
    out<<"];\n";out.close();
    if(!out)throw std::runtime_error("Cannot write star positions");
}

inline rain::Take point(int argc,wchar_t** argv){
    auto number=[](wchar_t* src){
        wchar_t* end;
        double x=std::wcstod(src,&end);
        if(end==src||*end||!std::isfinite(x))throw std::runtime_error("Invalid sky argument");
        return x;
    };
    auto t=take(0,0,0);
    t.observation={number(argv[2]),number(argv[3]),1,0};
    if(!t.observation.valid())throw std::runtime_error("Use day [0,365.2422) and hour [0,24)");
    if(argc==5){
        double id=number(argv[4]);
        if(id!=std::floor(id)||id<0||id>=astro::size)throw std::runtime_error("Unknown star id");
        t.start();rain::fixedMinute=t.minute;
        draw(t.camera,16,9,1,t.time,0,true,nullptr);
        V ray=astro::local(astro::direction(int(id)),astro::dial(t.observation));
        if(ray.y<=0)throw std::runtime_error("Star below the horizon at this time");
        t.camera.look=t.camera.eye+ray*1000;t.camera.fov=16;
        printf("TARGET %.0f altitude %.5f historical %d\n",id,degrees(asinf(ray.y)),int(astro::absent(int(id))));
    }
    return t;
}
inline void plates(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);waterSettings(2,-1);
    take(0,0,0).start();
    for(int v=0;v<views;v++)for(int s=0;s<4;s++)for(int m=0;m<5;m++){
        if(quick&&(s!=2||m==2||m==3))continue;
        // The last exposure isolates optics at exactly the same time and pose.
        auto t=take(s,v,m==4?0:m);
        if(m==4)t.observation.fine=false;
        rain::skyClock=t.observation;rain::fixedMinute=t.minute;
        auto path=dir/(std::to_wstring(v)+L"_"+std::to_wstring(s)+L"_"+std::to_wstring(m)+L".png");
        shoot(t.camera,w,w*9/16,spp,1,t.time,path.wstring());
        t.write(path.replace_extension(L".rain"));
    }
    if(!quick)catalogue(dir);
}
inline void film(int frames,int w,int spp,const std::filesystem::path& dir,bool watch){
    if(frames<2||frames>(watch?2880:300))throw std::runtime_error("Invalid astronomy film length");
    avenue::output(w,spp,dir);waterSettings(2,-1);
    struct Cut {int view,season,mode;double from,to;};
    const Cut scenes[]={
        {2,2,0,21.75,22},{3,2,1,22,22.25},{0,0,1,21,23},{0,1,1,21,23},
        {0,2,1,21,23},{0,3,1,21,23},{1,3,3,21.72,22},{1,3,1,22,22.28}
    };
    take(0,0,0).start();
    for(int i=0;i<(watch?1:int(std::size(scenes)));i++){
        auto cut=watch?Cut{3,2,0,19,27}:scenes[i];
        auto t=take(cut.season,cut.view,cut.mode);
        for(int j=0;j<frames;j++){
            double f=j/double(frames-1);
            rain::skyClock=t.observation;
            rain::skyClock.advance(cut.from-22+(cut.to-cut.from)*f);
            // Keep the final chart comparison continuous across the cut.
            if(!watch&&cut.mode%2){
                float enter=i==7?1:sat(float((f-.17)/.28));
                float leave=i==6?1:sat(float((.94-f)/.20));
                rain::skyClock.guide=enter*leave;
            }
            rain::fixedMinute=watch?float(78+12*f):t.minute;
            auto path=dir/(std::to_wstring(i*frames+j)+L".png");
            shoot(t.camera,w,w*9/16,spp,1,t.time+(i*frames+j)/24.f,path.wstring());
        }
    }
}
inline void beginBench(bool current){
    auto t=take(0,0,0);
    t.observation.fine=current;
    t.start();
}


inline void check(const std::filesystem::path& dir){
    using namespace astro;
    avenue::output(640,4,dir);waterSettings(2,-1);
    auto require=[](bool ok,const char* why){if(!ok)throw std::runtime_error(why);};
    require(len(city::N-astro::north())<1e-6f&&len(city::E-astro::east())<1e-6f,"Survey mismatch");
    Epoch a{0,22,1,0};
    auto at=[&](double hours,V d){auto t=a;t.advance(hours);return local(d,dial(t));};
    require(at(1,east()).y>.1f&&dot(at(1,up()),east())<0,"Sense of rotation");
    require(len(at(24/rate,east())-east())<1.e-5f&&len(at(24,east())-east())>.017f,"Sidereal period");
    require(len(at(7,polar())-polar())<1.e-6f,"Axis drift");
    auto eve=a;eve.advance(-1);eve.advance(3);
    require(eve.hour==0&&eve.day==1,"Midnight");
    eve.advance(-27);eve.advance(25);
    require(eve.day==0&&eve.hour==22,"Year wrap");
    auto frame=[](const rain::Take& t){
        t.start();rain::fixedMinute=t.minute;
        std::vector<unsigned> image(640*360);
        for(int i=0;i<4;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==3?image.data():nullptr);
        return image;
    };
    auto t=take(0,1,0);
    auto base=frame(t);
    auto air=rain::model.view.air,streetData=rain::model.view.road;
    int missing=0;
    for(int id=0;id<astro::size;id++){
        V d=direction(id);
        if(absent(id))missing++;
        require(fabsf(len(d)-1)<1.e-5f,"Star direction");
        for(int s=0;s<4;s++){
            Dial q=dial(take(s,0,0).observation);
            V now=local(d,q);
            require(len(fixed(now,q)-d)<1.e-5f,"Inverse projection");
            if(id>=field+4*count)require(now.y>.5f,"North clock set");
        }
    }
    require(missing==4,"Old chart count");
    require(len(direction(poleStar)-polar())<1e-6f,"Wrong pole star");
    auto garden=take(2,3,0),hill=take(2,2,0);
    auto aim=[](Camera c){return unit(c.look-c.eye);};
    require(garden.camera.fov==hill.camera.fov&&len(aim(garden.camera)-aim(hill.camera))<1e-5f,"Sky scale");
    auto old=garden;old.observation.fine=false;
    auto previous=frame(old);
    old.write(dir/L"previous.rain");
    auto archived=rain::Take::read(dir/L"previous.rain");
    require(!archived.observation.fine&&frame(archived)==previous,"v026 optical replay");
    auto naked=frame(garden);
    require(naked!=previous&&!garden.observation.guide,"Unaided view");
    garden.observation.guide=.4125f;
    auto partial=frame(garden);
    garden.write(dir/L"mid.rain");
    auto saved=rain::Take::read(dir/L"mid.rain");
    require(saved.observation.fine&&saved.observation.guide==garden.observation.guide&&frame(saved)==partial,"Partial reveal");
    garden.observation.guide=1;
    auto revealed=frame(garden);
    require(naked!=partial&&partial!=revealed&&naked!=revealed,"No gradual reveal");
    printf("STARLIGHT PASS pole, wide lenses, unaided, partial, restored, v026\n");
    for(int s=0;s<4;s++){
        auto current=take(s,1,0),past=take(s,1,2);
        current.clouds=past.clouds=s%3;
        auto left=frame(current),right=frame(past);
        require(s==0||left!=base,"No seasonal movement");
        int id=field+s*count+4;
        auto m=astro::ink[s][4];
        float k=3.6f/(2*tanf(current.camera.fov*pi/360));
        int x=int(320+k*m.x),y=int(180-k*m.y),rise=0;
        for(int j=y-5;j<=y+5;j++)for(int i=x-5;i<=x+5;i++){
            int p=j*640+i;
            rise=std::max(rise,int((right.at(p)>>16)&255)-int((left.at(p)>>16)&255));
        }
        printf("SKYWITNESS %d x%d y%d red +%d\n",id,x,y,rise);
        require(rise>=65,"Missing record cannot be distinguished");
        past.observation.guide=1;
        past.observation.advance(2.39876);
        auto before=frame(past);
        auto path=dir/(std::to_wstring(s)+L".rain");
        past.write(path);
        auto restored=rain::Take::read(path);
        require(restored.observation.guide&&restored.observation.era==2&&restored.observation.hour==past.observation.hour&&
            restored.observation.day==past.observation.day&&frame(restored)==before,"Chart recall");
        require(!memcmp(air.data(),rain::model.view.air.data(),air.size()*sizeof(rain::Tile))&&
            !memcmp(streetData.data(),rain::model.view.road.data(),streetData.size()*sizeof(rain::Tile)),"Astronomy changed weather");
    }
    t.observation.guide=1;require(frame(t)!=base,"No lines");
    t.observation=a;t.observation.advance(1);require(frame(t)!=base,"No diurnal movement");
    t.observation=a;require(frame(t)==base,"Seek");
    printf("ASTROCHECK PASS %d records, %d historical, %.3f s, directions, pole, midnight, replay, weather, guides\n",
        astro::size,missing,86400/rate);
}
inline void bench(){
    waterSettings(2,-1);
    constexpr int n=31;
    for(int w:{960,1280}){
        int h=w*9/16;
        std::vector<unsigned> image(w*h);
        for(int id=0;id<views;id++){
            double times[2][n];
            for(int pass=0;pass<2;pass++){
                int q=(id+pass)%2;
                auto prepare=steady_clock::now();
                beginBench(q!=0);
                rain::fixedMinute=vigil::first;
                draw(lens(id),16,9,1.f,vigil::first,0,true,nullptr);
                printf("%sPREP %d %d %d %.3f\n","ASTRO",w,id,q,millis(prepare));
                for(int j=-8;j<n;j++){
                    rain::skyClock.hour=22+(j+8)/288.;
                    auto before=steady_clock::now();
                    draw(lens(id),w,h,1.f,vigil::first+(j+8)/24.f,0,w==960,image.data());
                    if(j>=0)times[q][j]=millis(before);
                }
            }
            for(auto& row:times)std::sort(row,row+n);
            printf("%sBENCH %d %d %.3f %.3f %.3f %.3f\n","ASTRO",w,id,times[0][15],times[1][15],times[0][29],times[1][29]);
        }
    }
}
} // namespace observatory
