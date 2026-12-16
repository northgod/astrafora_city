#pragma once
namespace footway {
// Walk from the dormitory towards the bridge. The listener is at the eye,
// not at the target of the lens. Deceleration keeps the last step short.
constexpr int seconds=24;
inline float approach(float t){
    float x=std::clamp(9.8f-t,0.f,10.f);
    return x<1.6f?x*x/3.2f:x-.8f;
}
inline float distance(float t){return 1.23f*(approach(0)-approach(t)+approach(seconds-t));}
inline double start(){
    // The first roll reaches the third board 12 s into the take.
    return (bake::Shift(astro::fullDate).run[0].done+2.+2*2.25)/60.-12./3600.;
}
inline rain::Take walk(float t){
    auto take=bakery::shot(0,start()+t/3600.);
    float x=.21f+distance(t)-distance(10);
    float stop=smooth(4.2f,10,t)*(1-smooth(14,20.8f,t));
    float turn=smooth(2.6f,10.7f,t)*(1-smooth(14.6f,21.6f,t));
    float z=4.25f-1.49f*stop+.33f*smooth(16,23,t);
    float phase=pi*distance(t)/.692f;
    float stride=1-smooth(8.2f,9.8f,t)+smooth(14.2f,15.8f,t);
    V eye(x,1.57f+.012f*stride*cosf(2*phase),z+.024f*stride*sinf(phase));
    float yaw=.23f+.60f*turn+.033f*smooth(10.6f,13.1f,t)-.20f*smooth(17,24,t);
    V view(cosf(yaw),.075f-.32f*stop+.06f*smooth(17,24,t),-sinf(yaw));
    take.time+=t;
    take.camera=windows::front(city::Bakery,eye,eye+view,55-14*stop);
    return take;
}
inline void film(int w,int spp,const std::filesystem::path& dir,bool quick){
    avenue::output(w,spp,dir);
    daybook::prepare(walk(0));
    for(int frame=0;frame<seconds*24;frame+=(quick?24:1)){
        auto t=walk(frame/24.f);
        rain::skyClock=t.observation;
        auto path=dir/std::to_wstring(frame);
        shoot(t.camera,w,w*9/16,spp,t.dusk,t.time,path.replace_extension(L".png").wstring());
        if(frame%24==0){
            t.write(path.replace_extension(L".rain"));
            printf("LANE %d %.8f %.3f wind %.2f rain %.2f\n",frame,t.observation.hour,distance(frame/24.f),rain::model.wind,watch::here(t.camera.eye).b);
        }
    }
}
} // namespace footway
