#pragma once
// Physical positions shared by the photo book and the live inserts.
inline const Still clothViews[]={
    {L"procession",{6.56f,22.52f,-9.98f},{8.27f,22.85f,-6.212f},50,9.35},
    {L"shield",{1.16f,24.95f,2.75f},{0,29.37f,10.19f},37,15.15},
    {L"standard",{-10.61f,22.46f,12.75f},{-9.89f,22.87f,15.52f},52,9.35},
    {L"mantel",{-10.99f,22.72f,20.71f},{-7.15f,23.68f,20.05f},52,17.85},
    {L"notices",{-9.83f,22.84f,18.08f},{-9.57f,23.1f,16.24f},42,8.55},
    {L"notes",{-12.43f,22.26f,20.52f},{-12.29f,21.633f,20.91f},37,17.85},
    {L"timber",{-14.26f,22.39f,13.24f},{-15.07f,22.33f,15.79f},49,17.85},
    {L"approach",{3.18f,22.25f,-2.23f},{5.93f,21.845f,-1.92f},56,9.35},
    {L"training",practiceViews[5].eye,practiceViews[5].look,practiceViews[5].lens,17.85},
    practiceViews[15],practiceViews[22],
    views[0],views[1],views[6],views[7],views[10],
    commonViews[2],commonViews[3],commonViews[4],commonViews[5],commonViews[7],commonViews[8],
    commonViews[10],commonViews[13],commonViews[6],commonViews[0],commonViews[1],commonViews[12]
};
inline rain::Take swatchTake(int i,float sec){
    auto v=clothViews[i];
    auto a=take(sec,v.hour);
    a.camera=fixedOut(v.eye,v.look,v.lens);
    return a;
}
inline void swatchBook(int w,int spp,const std::filesystem::path& dir,bool movie){
    avenue::output(w,spp,dir);
    for(int j=0;j<(movie?144:int(std::size(clothViews)));j++){
        int i=movie?0:j;
        auto a=swatchTake(i,movie?j/24.f:0);
        if(!movie||j==0)daybook::prepare(a);
        rain::skyClock=a.observation;
        borrowed=i==10;
        open[commonDoor]=i==26;
        refreshDoors();
        std::wstring name=movie?std::to_wstring(j):clothViews[i].name;
        if(!movie&&!borrowed&&!open[commonDoor])a.write(dir/(name+L".rain"));
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(name+L".png")).wstring());
    }
}
