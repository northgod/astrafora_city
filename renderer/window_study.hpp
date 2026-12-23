#pragma once
namespace windows {
using avenue::Frame;
constexpr const wchar_t* names[]={L"食堂の窓辺",L"ふたりの食卓",L"白猫の喫茶店",L"製本屋の棚",L"パン屋の朝",L"花屋の窓",L"河岸の家",L"灯りの落ちる道",L"窓のかたち"};
constexpr int count=int(std::size(names));
inline Camera front(int trade,V a,V b,float fov){
    const auto& m=city::heroFront[trade];
    return {m.pt(a.x,a.y,a.z),m.pt(b.x,b.y,b.z),fov};
}
inline Frame look(int i){
    using namespace city;
    if(i==0)return {front(Kitchen,{-2.67f,1.61f,2.73f},{-1.07f,1.55f,.19f},36),.81f};
    if(i==1)return {front(Kitchen,{-1.695f,1.385f,1.024f},{-1.504f,1.286f,.17f},45),.96f};
    if(i==2)return {front(MilkCafe,{.32f,1.57f,2.57f},{1.23f,1.47f,.19f},41),.81f};
    if(i==3&&bookshop::enabled())return {front(Bindery,{-1.492f,1.643f,2.41f},{-.934f,1.442f,-.175f},42),.64f};
    if(i==3)return {front(Bindery,{-2.118f,1.672f,.82f},{-1.796f,1.581f,.17f},39),.96f};
    if(i==4)return {front(Bakery,{-2.63f,1.98f,2.93f},{-.65f,1.637f,.21f},38),.0f};
    if(i==5)return {front(Flowers,{2.14f,2.225f,2.66f},{1.16f,1.98f,.17f},37),.30f};
    if(i==6)return {shots[142].camera,.96f};
    if(i==8)return {front(MilkCafe,{-3.32f,1.72f,4.74f},{.35f,.426f,1.18f},44),.96f};
    return {front(Kitchen,{-5.41f,1.69f,4.12f},{-.54f,1.21f,1.16f},53),.96f};
}
inline Camera pass(float u){
    return front(city::Kitchen,{-2.82f+u*1.125f,1.611f-.226f*u,2.553f-u*1.529f},{-1.22f-u*.284f,1.533f-u*.247f,.17f},36+u*9);
}
inline void plates(int w,int spp,const std::filesystem::path& dest,bool quick){
    avenue::output(w,spp,dest);
    for(int i=0;i<count;i++)for(int j=0;j<4;j++){
        Frame f=look(i);
        if(quick&&j!=lightingKey(f.light))continue;
        for(bool on:{false,true}){
            windowLife=on;
            auto name=std::to_wstring(i)+L"_"+std::to_wstring(j)+(on?L"_in.png":L"_out.png");
            shoot(f.camera,w,w*9/16,spp,lightingKeys[j],.75f,(dest/name).wstring());
        }
    }
}
inline void sequence(int frames,int w,int spp,const std::filesystem::path& dir){
    if(frames<2||frames>240)throw std::runtime_error("Use 2-240 frames per take");
    avenue::output(w,spp,dir);
    for(int shot=0;shot<5;shot++)for(int j=0;j<frames;j++){
        float u=smooth(0,1,j/float(frames-1));
        Frame f=look(shot==0?2:shot==1?0:shot==2?1:shot==3?8:7);
        if(shot==0){
            f.light=.018f+.28f*u;
            f.camera.eye+=city::rightOf(city::heroFront[city::MilkCafe].f)*((u-.5f)*1.8f);
        }
        if(shot==1)f.light=.28f+.66f*u;
        if(shot==2){f.camera=pass(u);f.light=.84f+.11f*u;}
        if(shot==3)f.camera.eye+=city::rightOf(city::heroFront[city::MilkCafe].f)*((u-.5f)*1.46f);
        if(shot==4)f.camera.eye+=city::heroFront[city::Kitchen].f*(1.25f*u);
        int index=shot*frames+j;
        shoot(f.camera,w,w*9/16,spp,f.light,index/24.f,(dir/(std::to_wstring(index)+L".png")).wstring());
    }
}
} // namespace windows
