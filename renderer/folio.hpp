#pragma once
// Replayable observation points. Never bake a source of light or a star in
// the camera plane. All pictures pass through the normal sky / water paths.
namespace folio {
constexpr const wchar_t* names[]={L"silver",L"quay",L"summer",L"apricot",L"stardust",L"moon",
    L"azurite",L"chronos",L"ignis",L"study",L"depths",L"dawn",L"beyond",L"towers",L"cloudsea",L"footbridge"};
constexpr int count=int(std::size(names));
inline Camera standard(int style,float away=4.2f){
    using namespace city;
    if(style==2&&!previousTown){
        V flag=chronos::world({3.09f,chronos::level+6.38f,8.85f});
        return {flag-chronos::axis*away-chronos::across*(.298f*away)-up(1.29f),flag,49};
    }
    if(style==1&&!previousTown){
        V flag=azurite::world({2.37f,azurite::level+5.66f,10.96f});
        return {flag-azurite::axis*away-azurite::across*(.298f*away)-up(1.29f),flag,49};
    }
    V door=style==1?S::azurite:style==2?S::chronos:S::ignis;
    V to=style==1?S::books:style==2?S::workshop:S::stairTop;
    V f=unit(flat(to-door)),n=rightOf(f);
    V base=on(door+n*8+f*6);
    return {base+f*away-n*(away*.298f)+up(1.73f),base+up(2.48f)+n*.16f,49};
}
inline rain::Take photo(int id){
    auto t=daybook::shot(0,astro::autumn,17.75);
    Camera& c=t.camera;
    switch(id){
    case 0:t=daybook::shot(0,astro::autumn,14.65);c={{-21,2.56f,2.23f},{-32,.18f,-1.61f},44};break;
    case 1:t=daybook::shot(0,astro::autumn,18.48);c={{-15,2.61f,2.6f},{-53,3.59f,-6.64f},51};break;
    case 2:t=daybook::shot(1,astro::autumn,11.3);c=clearing::lens(6);t.moisture=72;break;
    case 3:c=clearing::lens(7);t.moisture=76;break;
    case 4:case 10:
        t=observatory::take(0,2,0);t.stars=id==10?3:2;t.moisture=17;
        c.look=c.eye+unit(astro::north()+up(id==10?.69f:.48f)+astro::east()*(id==10?0:.16f))*1000;
        c.fov=id==10?34.f:70.f;break;
    case 5:{
        t=daybook::shot(2,astro::fullDate+2,1.45);t.moisture=0;
        V axis=astro::orbit(t.observation).moon.vector();
        if(axis.y<.02f)throw std::runtime_error("Moon below horizon");
        c.look=c.eye+axis*1000;c.fov=11;break;}
    case 6:case 7:case 8:t=daybook::shot(0,astro::autumn,9.35);
        c=id==8?city::ignis::swatchTake(0,0).camera:standard(id-5);break;
    case 9:t=city::ignis::swatchTake(5,0);break;
    case 11:t=daybook::shot(0,astro::autumn,6.23);c=city::shots[108].camera;break;
    case 12:t=daybook::shot(2,astro::autumn,12.3);c=city::shots[0].camera;break;
    case 13:t=daybook::shot(6,astro::autumn,16.92);c=clearing::lens(1);break;
    case 14:t=daybook::shot(0,astro::autumn,15.1);c={{-61,32,122},{586,739,-75},62};break;
    case 15:t=daybook::shot(1,astro::autumn,11.3);c=city::shots[107].camera;break;
    default:throw std::runtime_error("Unknown plate");
    }
    return t;
}
inline void book(int w,int spp,const std::filesystem::path& dir,bool pair){
    avenue::output(w,spp,dir);
    for(int i=0;i<count;i++){
        auto t=photo(i);daybook::prepare(t);
        auto path=dir/names[i];
        t.write(path.replace_extension(L".rain"));
        for(int p=pair?0:1;p<=1;p++){
            loom::clothBudget(false,p!=0);
            auto file=dir/(std::wstring(p?L"":L"base_")+names[i]+L".png");
            shoot(t.camera,w,w*9/16,spp,t.dusk,t.time,file.wstring());
        }
        loom::clothReport(std::to_string(i).c_str());
    }
}
inline void motion(int w,int spp,const std::filesystem::path& dir){
    avenue::output(w,spp,dir);
    int frame=0;
    for(int id:{0,1,2,4}){
        auto t=photo(id);daybook::prepare(t);
        for(int j=0;j<96;j++){
            float time=j/24.f;
            auto a=t;
            if(id==2)a.minute+=time*1.38f;
            if(id==4)a.observation.advance(time*.073);
            rain::fixedMinute=a.minute;rain::skyClock=a.observation;
            shoot(a.camera,w,w*9/16,spp,a.dusk,a.time+time,(dir/(std::to_wstring(frame++)+L".png")).wstring());
        }
    }
}
// Preview cost including a synchronous readback, excluding the window and
// display pacing. Compare the six environment maps on the same resident set.
// Then time the first and subsequent frames after two long camera cuts.
inline void bench(){
    constexpr int w=960,h=540,n=31;
    std::vector<unsigned> frame(w*h);
    for(int id:{0,1,2,4,8,9}){
        auto t=photo(id);daybook::prepare(t);
        double times[2][n];
        for(int j=-7;j<n;j++)for(int p=0;p<2;p++){
            int q=(p+j+8)%2;
            loom::clothBudget(false,q!=0);
            auto before=steady_clock::now();
            draw(t.camera,w,h,t.dusk,t.time+(j+7)/24.f,0,true,frame.data());
            if(j>=0)times[q][j]=millis(before);
        }
        for(auto& row:times)std::sort(row,row+n);
        printf("HUETIMES %d median %.3f %.3f p95 %.3f %.3f ms\n",
            id,times[0][15],times[1][15],times[0][29],times[1][29]);
    }
    for(int pass:{1,0}){
        loom::clothBudget(pass!=0,true);
        for(int id:{1,9,1,8,1,9,1}){
            auto t=photo(id);daybook::prepare(t);
            double first=0,times[9];
            for(int j=-1;j<9;j++){
                auto start=steady_clock::now();
                draw(t.camera,w,h,t.dusk,t.time+(j+1)/24.f,0,true,frame.data());
                if(j<0)first=millis(start);else times[j]=millis(start);
            }
            std::sort(times,times+9);
            printf("HUECUT pinned %d shot %d first %.3f median %.3f ms\n",pass,id,first,times[4]);
            loom::clothReport("cut");
        }
    }
    loom::clothBudget(false,true);
}
// Exercise the same lens, atmospheric state and sub-pixel sequence at each
// position, once with resident levels, once with every mip level pinned.
inline void compare(int w,int spp,const std::filesystem::path& dir){
    avenue::output(w,spp,dir);
    auto t=photo(8);daybook::prepare(t);
    int h=w*9/16;
    size_t nearBytes=0,farBytes=0;
    std::vector<Camera> shots={t.camera,photo(9).camera,photo(6).camera,photo(7).camera};
    for(float r:{7.f,12.f,18.f,28.f,45.f,68.f,105.f,160.f,255.f,390.f,640.f}){
        auto a=standard(0,r);
        V p=a.eye-a.look;
        a.eye=a.look+unit(p+up(.5f*r))*r;
        a.fov=41;shots.push_back(a);
    }
    shots.push_back(photo(1).camera);
    shots.push_back(photo(12).camera);
    shots.push_back(t.camera);
    for(int pass=0;pass<2;pass++){
        loom::clothBudget(pass!=0,true);
        for(int j=0;j<int(shots.size());j++){
            std::string label=std::string(pass?"full_":"auto_")+std::to_string(j);
            shoot(shots[j],w,h,spp,t.dusk,t.time,(dir/(label+".png")).wstring());
            size_t n=loom::clothReport(label.c_str());
            if(pass==0&&j==1)nearBytes=n;
            if(pass==0&&j==int(shots.size())-2)farBytes=n;
        }
    }
    if(!farBytes||farBytes*4>=nearBytes)throw std::runtime_error("No texture savings at distance");
    loom::clothBudget(false,true);
}
}
