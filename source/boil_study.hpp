#pragma once
namespace city::boil {
constexpr int seconds=7,reviewSeconds=seconds*2;
inline Camera lens(float t,int which=0){
    // Measured downstream of the West Gate bridge. Leave enough reflected
    // sky below the bow of the houses for the silver streaks to read.
    if(which==1)return {cut::at(790.41f,1.11f,8.27f),cut::at(watch,.194f,6.9f),43};
    if(which==2)return {cut::at(792.3f,1.55f,4.34f),cut::at(watch,.47f,6.85f),48};
    if(which==3){
        // Walk upstream beside the rail. Slow down as the sound reaches
        // the left bank, then look toward the widening rings.
        float turn=smooth(lead+.135f,lead+1.09f,t);
        float s=797.88f-1.18f*t+.955f*turn*(t-lead-.61f);
        float z=14.94f-.083f*turn;
        V eye=cut::at(s,5.49f,z);
        V onward=cut::at(s-10.03f,2.14f,z-4.71f);
        return {eye,onward*(1-turn)+cut::at(watch,.51f,6.9f)*turn,53-3*turn};
    }
    float k=smooth(-1,seconds+1,t);
    return {cut::at(794.f-1.72f*k,2.1f,10.27f),cut::at(787.48f,.5f,6.72f),47};
}
inline auto shot(float t,int which=0){
    auto a=bakery::town(3,astro::fullDate,17.37);
    a.time=contact-lead+t;a.camera=lens(t,which);
    return a;
}
inline auto review(float t){
    return t<seconds?shot(t,3):shot(t-seconds);
}
inline void preview(int width,int samples,const std::wstring& pipe){
    auto a=shot(0);daybook::prepare(a);rain::skyClock=a.observation;
    intake::renderToPipe(width,samples,pipe,reviewSeconds,review);
}
inline void plates(int width,int samples,const std::wstring& name){
    std::filesystem::path dir(name);
    if(width<320||width>3840||width%16||samples<1||samples>128||!std::filesystem::create_directory(dir))
        throw std::runtime_error("Use --boilviews width spp new-dir");
    auto a=shot(0);daybook::prepare(a);rain::skyClock=a.observation;
    int k=0;
    for(int cam=0;cam<4;cam++){
        for(float offset:{-.34f,.126f,.285f,1.12f,2.71f,.126f}){
            if(cam==2&&offset!=.126f)continue;
            auto v=shot(lead+offset,cam);
            shoot(v.camera,width,width*9/16,samples,v.dusk,v.time,(dir/(std::to_wstring(k++)+L".png")).wstring());
            if(cam==2)break;
        }
    }
}
inline void check(const Mesh& mesh,const wchar_t* record){
    if(lies.empty())throw std::runtime_error("Empty fish survey");
    int checks=0,active=0,stations=0;
    for(auto& l:lies){
        if(l.census>=0){
            int feeding=0;
            auto& book=riverbed::fishery::logbook;
            for(int page=0;page<int(book.size());page++)feeding+=hunting(l,page);
            printf("BOIL station %d feeding %d/%zu months\n",l.census,feeding,book.size());
            if(l.census==backwater::Basin&&riverbed::enabled&&(feeding==0||feeding==int(book.size())))
                throw std::runtime_error("No seasonal or maintenance response in the basin");
            ++stations;
        }
        for(int j=0;j<80;j++){
            auto e=event(l,j,52.f*j);
            if(!e.power)continue;
            float y;
            if(island.surface(e.p,y)<256||fabsf(e.p.y-y)>.04f)
                throw std::runtime_error("Strike on dry bank");
            auto repeated=event(l,j,52.f*j-e.age);
            if(len(e.p-repeated.p)>.0001f||repeated.power!=e.power||fabsf(repeated.age)>.001f)
                throw std::runtime_error("A strike moved during a rewind");
            ++checks;
        }
        active+=hunting(l,riverbed::page.load());
    }
    if(riverbed::enabled&&stations!=(mills::bare?3:4))
        throw std::runtime_error("Missing feeding station");
    auto& first=lies.front();
    auto e=event(first,0,contact);
    float gap;
    if(!mesh.clear(lens(lead).eye,e.p+up(.075f),gap))
        throw std::runtime_error("West bridge splash is obscured");
    for(float t:{lead,lead+.46f,lead+1.1f})
        if(!mesh.clear(lens(t,3).eye,e.p+up(.075f),gap)){
            printf("BOIL view blocked at %.3fs distance %.3fm\n",t,gap);
            throw std::runtime_error("Quay railing obscures the strike");
        }
    feedingRun::Frame frame{};
    for(float offset:{-.32f,.084f,.27f,2.03f,3.9f}){
        fill(lens(lead).eye,contact+offset,frame);
        bool seen=false;
        for(int i=0;i<frame.count;i++)if(frame.events[i].seed==e.seed)seen=true;
        if(!seen)throw std::runtime_error("Strike envelope clipped");
    }
    lane::Sounds bank;
    auto check=std::make_unique<lane::Mixer>(bank);
    lane::Listener ear{};ear.citySound=true;ear.camera=lens(lead);
    auto tick=[&](float t){ear.filmTime=t;check->westWater(ear);};
    for(float t:{contact-.31f,contact,contact,contact+.02f,contact-.84f,contact+.38f})tick(t);
    if(check->splashes!=1)throw std::runtime_error("Paused or skipped strike replayed");
    ear.camera.eye+=up(50);tick(contact-.03f);tick(contact);
    if(check->splashes!=1)throw std::runtime_error("A distant strike played");
    ear.camera=lens(lead);tick(contact-.03f);tick(contact+.02f);
    if(check->splashes!=2)throw std::runtime_error("Missing second take");
    printf("BOIL PASS %d wet events, %d/%zu active margins, pause, seek, range, replay\n",checks,active,lies.size());
    fflush(stdout);
    if(!record)return;
    std::filesystem::path file(record);
    if(std::filesystem::exists(file)||file.extension()!=L".wav")throw std::runtime_error("New WAV required");
    std::ofstream out;out.exceptions(std::ios::badbit|std::ios::failbit);out.open(file,std::ios::binary);
    auto word=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
    constexpr int bytes=reviewSeconds*lane::rate*4;
    out<<"RIFF";word(36+bytes);out<<"WAVEfmt ";word(16);word(1,2);word(2,2);
    word(lane::rate);word(lane::rate*4);word(4,2);word(16,2);out<<"data";word(bytes);
    check.reset();
    auto a=shot(0);daybook::prepare(a);rain::skyClock=a.observation;
    auto& weather=rain::model;
    weather.seek(a.minute);
    rain::forecast::sky.seek(a.observation,
        {weather.seed,weather.vapour,a.minute,rain::painted,weather.solar,a.minute*weather.wind/.267f});
    for(int pass=0;pass<2;pass++){
        auto mix=std::make_unique<lane::Mixer>(bank);
        bool phones=mix->prepareHeadphones();
        lane::PCM block{};int peak=0;
        for(int k=0;k<seconds*100;k++){
            float t=k*.01f;
            auto v=review(pass*seconds+t);
            auto q=lane::listener(v.camera,v.observation,true,v.time);
            q.citySound=true;q.headphones=phones;
            mix->render(q,block);
            for(int j=0;j<lane::block*2;j++){
                float u=t+float(j/2)/lane::rate;
                peak=std::max(peak,abs(int(block[j])));
                block[j]=short(block[j]*smooth(0,.082f,u)*smooth(seconds,seconds-.24f,u));
            }
            out.write(reinterpret_cast<const char*>(block.data()),sizeof(block));
        }
        printf("BOIL audio hits=%d peak=%.4f spatial=%d\n",mix->splashes,peak/32768.,int(phones));
        if(!peak||peak>=32767||mix->splashes!=1)throw std::runtime_error("Review splash mix");
    }
    out.close();
}
}
