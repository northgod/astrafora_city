#pragma once
// In city::ignis. A short walk through the building at different hours.
inline const Still ageViews[]={
    {L"post",{23.79f,22.475f,-4.535f},{22.55f,22.275f,-5.046f},37,18.48},
    {L"rafters",{28.375f,22.46f,-2.77f},{22.68f,27.295f,-4.93f},54,17.1},
    {L"ink",{59.68f,25.976f,43.286f},{59.47f,25.235f,44.275f},39,7.35},
    {L"rack",{-24.181f,22.678f,-3.293f},{-23.09f,22.095f,-2.474f},42,17.85},
    views[0],views[1],practiceViews[5],views[4],dinnerViews[0],dinnerViews[24],
    {L"binding",{60.292f,25.962f,46.864f},{61.173f,25.235f,47.045f},41,7.35},
    dinnerViews[1],
    {L"pivot",{-31.947f,22.44f,3.15f},{-31,20.884f,1.552f},54,17.85}
};
inline constexpr int ageCount=int(std::size(ageViews));
// Inspection from above is a free camera, separate from the walk at eye height.
inline const Still cleanViews[]={
    {L"wheel",{33.201f,26.378f,-1.51f},{32.53f,25.77f,-.61f},56,17.45},
    {L"shade",{23.331f,25.292f,-4.566f},{22.73f,24.814f,-5.f},37,15.38},
    {L"wardrobe",{58.434f,27.426f,42.556f},{58.026f,26.467f,41.692f},48,7.35},
    {L"pots",{38.982f,22.546f,5.906f},{39.608f,22.015f,5.533f},46,7.4},
    ageViews[3],
    {L"lantern",{-27.336f,28.481f,-3.486f},{-26.2f,27.604f,-2.5f},38,17.85},
    {L"gallery",{34.723f,27.548f,2.458f},{31.f,25.57f,-.75f},57,18.48},
    dinnerViews[0],dinnerViews[24],ageViews[0],ageViews[2]
};
inline constexpr int cleanCount=int(std::size(cleanViews));
inline rain::Take ageTake(int i,bool cleaning=false){
    if(i<0||i>=(cleaning?cleanCount:ageCount))throw std::runtime_error("Invalid interior view");
    auto &v=cleaning?cleanViews[i]:ageViews[i];
    auto a=take(0,v.hour);
    a.camera=fixedOut(v.eye,v.look,v.lens);
    return a;
}
// Capture both finishes with the same exposure, time, random samples and lens.
inline void ageProof(int w,int spp,const std::filesystem::path& dir,const std::vector<int>& ids,bool cleaning=false){
    std::vector<bool> chosen(cleaning?cleanCount:ageCount);
    for(int i:ids){
        if(i<0||i>=int(chosen.size())||chosen[i])throw std::runtime_error("Use distinct interior view numbers");
        chosen[i]=true;
    }
    avenue::output(w,spp,dir);
    bool& setting=cleaning?settledDust:livedIn;
    const bool initial=setting;
    for(int i:ids){
        auto a=ageTake(i,cleaning);
        daybook::prepare(a);
        rain::skyClock=a.observation;
        for(bool enabled:{false,true}){
            setting=enabled;
            auto name=cleaning?std::wstring(cleanViews[i].name)+(enabled?L"_daily.png":L"_clean.png"):
                               std::wstring(ageViews[i].name)+(enabled?L"_after.png":L"_before.png");
            shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/name).wstring());
        }
    }
    setting=initial;
}
// Interleave the two settings at identical times to reduce bias from
// GPU clock changes. The numbers include preview readback to the viewer.
inline void ageBenchmark(bool cleaning=false){
    constexpr int w=960,h=540;
    std::vector<unsigned> pixels(w*h);
    bool& setting=cleaning?settledDust:livedIn;
    const bool initial=setting;
    constexpr int walk[]={0,1,2,3,4,6,8,12};
    for(int jView=0;jView<int(std::size(walk));jView++){
        int i=cleaning?jView:walk[jView];
        auto a=ageTake(i,cleaning);
        daybook::prepare(a);
        rain::skyClock=a.observation;
        std::vector<double> times[2];
        for(int frame=0;frame<37;frame++){
            for(int j=0;j<2;j++){
                int mode=(frame+j)%2;
                setting=mode!=0;
                auto start=steady_clock::now();
                draw(a.camera,w,h,a.dusk,a.time+frame/24.f,0,true,pixels.data());
                if(frame>=6)times[mode].push_back(millis(start));
            }
        }
        for(auto& ms:times)std::sort(ms.begin(),ms.end());
        printf("INTERIOR %d off/on median %.3f %.3f p95 %.3f %.3f ms\n",i,times[0][15],times[1][15],times[0][29],times[1][29]);
    }
    setting=initial;
}
inline void checkDesks(){
    for(bool red:{false,true}){
        V centre=loom::writing::centre(red);
        V flower=loom::writing::flowers(red)-centre,candle=loom::writing::candle(red)-centre;
        if(fabsf(centre.z-bedroom(red)-(red?.535f:1.293f))>.001f||fabsf(centre.y-roomY-.815f)>.001f)
            throw std::runtime_error("Writing desk out of alignment");
        for(V base:{flower,candle})
            if(fabsf(base.x)+.093f>(red?.317f:.755f)||fabsf(base.z)+.093f>(red?.73f:.3215f)||fabsf(base.y)>.001f)
                throw std::runtime_error("Writing desk support");
        if(len(flower-candle)<.231f)throw std::runtime_error("Flowers and taper overlap");
    }
}
