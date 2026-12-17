#pragma once
// In city::ignis, after the common cameras.
#include "practice_walk.hpp"
inline const Still practiceViews[]={
    {L"junction",{1.02f,22.46f,14.36f},{-8.44f,22.49f,14.02f},78,9.35},
    {L"gallery",{-7.02f,22.4f,13.91f},{-27,22.36f,14.35f},67,9.35},
    {L"doors",{-27.28f,22.4f,14.73f},{-31.12f,22.68f,11.84f},68,17.6},
    {L"inside",{-31,22.4f,14.65f},{-31,23.02f,1.45f},64,17.6},
    {L"morning",{-36.42f,23.45f,9.73f},{-30.46f,24.27f,-4.62f},68,9.35},
    {L"evening",{-36.42f,23.45f,9.73f},{-30.46f,24.27f,-4.62f},68,17.85},
    {L"reverse",{-29.16f,22.52f,-9.48f},{-31.38f,23.42f,10.38f},62,17.85},
    {L"mirror",{-31.42f,22.48f,-6.41f},{-30.33f,23.65f,-16.53f},58,17.85},
    {L"arrival",{-31.42f,22.48f,-6.41f},{-30.33f,23.65f,-16.53f},58,17.85},
    {L"grass",{-33.13f,21.73f,3.23f},{-30.98f,20.83f,1.31f},52,9.35},
    {L"clock",{-36.715f,22.585f,8.017f},{-37.872f,22.22f,6.854f},52,17.85},
    {L"notes",{-35.597f,22.42f,-10.28f},{-39.02f,22.903f,-11.93f},57,9.35},
    {L"side",{-36.13f,22.4f,-12.8f},{-37.89f,22.45f,-17.85f},62,17.85},
    {L"changing",{-33.04f,22.4f,-21.28f},{-29.47f,22.25f,-24.03f},64,17.85},
    {L"night",{-36.42f,23.45f,9.73f},{-30.46f,24.27f,-4.62f},68,21.6},
    {L"outside",{.52f,21.62f,-19.58f},{-15.5f,27.843f,10.45f},68,9.35},
    {L"blind",{-24.12f,22.72f,-2.5f},{-31,21.98f,-2.5f},46,17.85},
    {L"waiting",{-31.65f,22.39f,11.29f},{-31,22.55f,-6.4f},62,17.85},
    {L"return",{-37.73f,22.4f,-18.42f},{-32.48f,22.29f,-18.63f},65,17.85},
    {L"court",{-37.58f,23.06f,-2.5f},{-31,22.14f,-2.5f},48,17.85},
    {L"fork",{0,22.4f,19.91f},{.01f,22.5f,13.8f},79,17.85},
    {L"back",{-24.84f,22.42f,-22.45f},{-34.48f,22.23f,-20.4f},62,17.85},
    {L"volume",{-23.814f,22.301f,1.514f},{-23.052f,21.76f,.976f},39,17.85},
    {L"empty",{-23.814f,22.301f,1.514f},{-23.052f,21.76f,.976f},39,9.35}
};
inline Camera practiceLens(int id){
    const auto &v=practiceViews[id];
    return fixedOut(v.eye,v.look,v.lens);
}
inline void practiceStills(int w,int spp,const std::filesystem::path& dir){
    avenue::output(w,spp,dir);
    routeData(dir);
    for(int i=0;i<int(std::size(practiceViews));i++){
        const auto& v=practiceViews[i];
        auto a=take(0,v.hour);a.camera=practiceLens(i);
        daybook::prepare(a);rain::skyClock=a.observation;
        borrowed=v.hour>=17.5&&v.hour<=18;
        open[studio]=i==3||i==8?1.f:0.f;
        refreshDoors();
        std::wstring name=v.name;
        if(!open[studio]&&!borrowed)a.write(dir/(name+L".rain"));
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(name+L".png")).wstring());
    }
}
