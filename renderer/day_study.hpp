#pragma once
namespace daybook {
constexpr const wchar_t* names[]={L"西を望む運河",L"石橋の東空",L"時計塔と南天",L"パン屋の朝",L"東の稜線",L"学園の庭",L"中央時計塔"};
constexpr int views=int(std::size(names));
constexpr double times[]={0,1,2,3,3.5,4,4.5,5,5.5,5.8,6,6.25,6.5,7,8,9,10,11,12,13,14,15,16,17,17.5,17.75,18,18.25,18.5,19,19.5,20,21,22,23,24};
inline Camera lens(int id){
    using namespace city;
    if(id==0)return {{-14,3.2f,2},{-73,14,-8},56};
    if(id==1)return {{-44,3.86f,-5},{-1,10.1f,4.6f},55};
    if(id==2)return {world(0,1340,126),world(0,340,483),65};
    if(id==3)return rain::lane({-.62f,1.69f,4.85f},{1.03f,3.87f,15.34f},55);
    if(id==4)return {world(-2190,90,134),world(-1190,90,286),46};
    if(id==6)return {S::clock-N*74+E*18+up(89),S::clock+up(105),37};
    return observatory::lens(3);
}
inline rain::Take shot(int view,double day,double hour){
    auto t=observatory::take(2,3,0);
    t.camera=lens(view);
    t.observation={day,0,1,0,true,true};
    t.observation.advance(hour);
    t.moisture=64;
    return t;
}
inline void prepare(const rain::Take& t){
    t.start();rain::fixedMinute=t.minute;waterSettings(2,-1);
}
inline void plate(rain::Take t,int w,int spp,std::filesystem::path stem){
    prepare(t);
    auto a=astro::orbit(t.observation);
    printf("DIURNAL %.6f %.5f sun %.3f moon %.3f age %.3f lit %.3f\n",t.observation.day,t.observation.hour,
           observatory::degrees(asinf(a.sun.y)),observatory::degrees(asinf(a.moon.y)),a.age,a.lit);
    shoot(t.camera,w,w*9/16,spp,t.dusk,t.time,stem.replace_extension(L".png").wstring());
    t.write(stem.replace_extension(L".rain"));
}
inline void book(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);
    std::ofstream log(dir/L"orbit.js");
    log<<"const orbit=[\n";
    for(double h:times){
        auto a=astro::orbit(shot(0,astro::autumn,h).observation);
        log<<'['<<h<<','<<observatory::degrees(asinf(a.sun.y))<<','<<observatory::degrees(asinf(a.moon.y))<<','<<a.age<<','<<a.lit<<"],\n";
    }
    log<<"];\n";log.close();
    if(!log)throw std::runtime_error("Cannot write orbit table");
    for(int view=0;view<views;view++)for(int j=0;j<int(std::size(times));j++){
        if(quick&&j!=0&&j!=8&&j!=11&&j!=18&&j!=25&&j!=28&&j!=30&&j!=33)continue;
        auto t=shot(view,astro::autumn,times[j]);
        plate(t,w,spp,dir/(std::to_wstring(view)+L"_"+std::to_wstring(j)));
    }
    for(int part=0;part<8;part++){
        double hour=std::fmod(12+part*3,24.);
        auto t=shot(2,astro::fullDate+(part-4)*astro::lunation/8-hour/24,hour);
        // The plate series isolates the terminator. The city plates above
        // retain the cloud layer and the observer's actual location.
        t.moisture=0;
        V d=astro::orbit(t.observation).moon.vector();
        if(d.y<=0)throw std::runtime_error("Moon below horizon");
        t.camera.look=t.camera.eye+1000*d;t.camera.fov=10;
        plate(t,w,spp,dir/(L"lunation_"+std::to_wstring(part)));
    }
}
inline void film(int view,int frames,int w,int spp,const std::filesystem::path& dir){
    if(view<0||view>=views||frames<2||frames>5760)throw std::runtime_error("Use view 0..5, 2..5760 frames");
    avenue::output(w,spp,dir);
    auto t=shot(view,astro::autumn,0);
    prepare(t);
    for(int j=0;j<frames;j++){
        double hour=4+48.*j/frames;
        auto i=t;i.observation.advance(hour);i.time+=j/24.f;
        rain::skyClock=i.observation;
        auto path=dir/(std::to_wstring(j)+L".png");
        shoot(i.camera,w,w*9/16,spp,i.dusk,i.time,path.wstring());
        if(j%(std::max(1,frames/48))==0)i.write(path.replace_extension(L".rain"));
    }
}
inline void check(const std::filesystem::path& dir){
    avenue::output(640,4,dir);
    auto require=[](bool ok,const char* why){if(!ok)throw std::runtime_error(why);};
    auto at=[](double day,double hour){return astro::orbit(shot(0,day,hour).observation);};
    using namespace astro;
    require(dot(at(0,6).sun.vector(),east())>.999f&&dot(at(0,18).sun.vector(),east())<-.999f,"Solar east/west");
    require(std::abs(at(0,12).sun.y-.62932f)<.001f,"Solar meridian");
    for(int i=0;i<4;i++){
        int minutes=0;
        for(int j=0;j<1440;j++){
            auto a=at(i*year/4,j/60.);
            minutes+=a.sun.y>0;
            require(a.source().y>.03f&&a.cue>=0&&a.cue<=1.001f&&a.lit>=0&&a.lit<=1&&
              fabsf(dot(a.lunarUp.vector(),a.moon.vector()))<1.e-5f,"Orbit invariant");
        }
        printf("DAYLIGHT %d %d minutes\n",i,minutes);
        require(i==1?minutes>950:i==3?minutes<500:std::abs(minutes-720)<5,"Seasonal daylight");
    }
    // Doors, cat and library book share the clock's rigid pose buffer.
    // Four tower faces and the reception clock must each have two hands.
    int perFace[5][2]={};
    for(const auto& hand:street->hands){
        if(city::meridian::noon::isMarket(hand.door)){
            require(hand.visibilityOnly&&hand.travel>=0,"Market span");
            continue;
        }
        if(hand.door==city::meridian::clapper){
            require(len(hand.hub-city::meridian::world(up(city::meridian::bellHeight+2.43f)))<.001f,
                    "Tower clapper pivot");
            continue;
        }
        if(hand.door==city::ignis::arrival::bob||hand.door==city::ignis::terrace::spray)continue;
        if(hand.door<=city::ignis::terrace::firstPart&&
           hand.door>city::ignis::terrace::firstPart-city::ignis::terrace::count)continue;
        if(hand.visibilityOnly||hand.door>=0||hand.door==city::ignis::observer||hand.door==city::ignis::libraryCopy)continue;
        require(hand.door==-1,"Unknown clock pose");
        require(hand.period==12.f||hand.period==1.f,"Clock period");
        int side=-1;
        for(int k=0;k<4;k++)
            if(dot(hand.normal,city::radial(k*pi/2))>.9999f&&len(city::flat(hand.hub-city::S::clock))<18)side=k;
        if(dot(hand.normal,-city::ignis::axis)>.9999f&&
           len(city::flat(hand.hub-city::ignis::datum)-city::ignis::axis*22.838f)<.01f)side=4;
        if(side<0||hand.end<=hand.first)
            fprintf(stderr,"Invalid face %d normal %.6f %.6f %.6f hub %.6f %.6f %.6f door %d indices %zu %zu\n",
                side,hand.normal.x,hand.normal.y,hand.normal.z,hand.hub.x,hand.hub.y,hand.hub.z,hand.door,hand.first,hand.end);
        require(side>=0&&hand.end>hand.first,"Clock face orientation");
        ++perFace[side][hand.period==1.f];
        V right=cross(hand.normal,up());
        V rest=up(cosf(hand.initial))+right*sinf(hand.initial);
        for(float h:{0.f,3.25f,6.5f,11.75f,12.f,17.5f,23.996f,24.f}){
            float angle=tau*h/hand.period;
            require(len(hand.at(h).vector(rest)-(up(cosf(angle))+right*sinf(angle)))<.00003f,"Clock hand");
        }
    }
    for(const auto& face:perFace)require(face[0]==1&&face[1]==1,"Clock faces");
    printf("CLOCKCHECK 4 tower faces and reception, 5 hour and 5 minute hands, %zu other poses\n",street->hands.size()-10);
    auto f=at(fullDate,0),n=at(fullDate+lunation/2,0),q=at(fullDate-lunation/4,0);
    require(f.lit>.997f&&n.lit<.003f&&fabsf(q.lit-.5f)<.004f,"Lunar phases");
    require(dot(f.moon.vector(),at(fullDate+1,0).moon.vector())<.991f,"Repeating moon");
    auto mid=shot(2,year-.1,23.99999).observation;
    auto before=orbit(mid);mid.advance(.00002);
    require(mid.day>year&&len(before.moon.vector()-orbit(mid).moon.vector())<.0001f&&
            fabsf(before.drift-orbit(mid).drift)<.005f,"Year seam");
    auto capture=[](const rain::Take& t){
        prepare(t);std::vector<unsigned> frame(640*360);
        for(int i=0;i<4;i++)draw(t.camera,640,360,t.dusk,t.time,i,false,i==3?frame.data():nullptr);
        return frame;
    };
    auto t=shot(0,astro::autumn,17.71);
    auto evening=capture(t);t.write(dir/L"evening.rain");
    auto path=dir/L"midnight.rain";t.observation.advance(6.29);
    auto night=capture(t);t.write(path);
    auto other=t;other.observation.advance(24);
    require(capture(other)!=night&&evening!=night,"Static day");
    auto legacy=capture(observatory::take(2,3,0));
    require(capture(rain::Take::read(dir/L"evening.rain"))==evening&&capture(rain::Take::read(path))==night,"Cycle replay");
    require(capture(observatory::take(2,3,0))==legacy,"Leaked orbit");
    printf("DAYCHECK PASS east west, seasons, moon, year seam, two days, exact replay, legacy\n");
}
} // namespace daybook
