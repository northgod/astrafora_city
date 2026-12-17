#pragma once
// Inside city::ignis. Key times include the turns and pauses. The PDF and
// cut sheet use the same interpolated pose as the live visitor.
constexpr float commonTime=31.5f;
inline float commonOpening(float t){return smooth(6.95f,8.31f,t);}
struct TeaKey{float t;V eye,focus;float lens;};
inline const TeaKey teaWalk[]={
    {0,{-7.39f,22.4f,14.02f},{-17.6f,22.48f,14.98f},70},
    {2.4f,{-9.71f,22.4f,14.12f},{-16.4f,22.61f,15.16f},68},
    {5.1f,{-13.82f,22.4f,14.16f},{-15.25f,22.26f,15.9f},70},
    {6.8f,{-15.094f,22.4f,14.16f},{-15.1f,22.14f,16.25f},72},
    {8.2f,{-15.099f,22.4f,14.54f},{-15.08f,22.29f,18.36f},72},
    {10.5f,{-15.095f,22.4f,17.56f},{-13.47f,22.31f,21.13f},72},
    {12.7f,{-14.83f,22.4f,18.33f},{-11.21f,22.12f,20.66f},70},
    {15.1f,{-14.86f,22.4f,18.89f},{-8.52f,22.63f,20.6f},62},
    {17.8f,{-15.34f,22.4f,19.19f},{-14.62f,22.53f,23.57f},68},
    {20.6f,{-16.23f,22.4f,19.61f},{-20.48f,21.73f,21.31f},65},
    {22.5f,{-16.66f,22.4f,19.86f},{-19.52f,21.89f,16.62f},62},
    {24.8f,{-16.17f,22.4f,20.68f},{-14.72f,22.17f,16.21f},68},
    {27.2f,{-15.21f,22.36f,21.66f},{-11.46f,22.01f,19.09f},61},
    {29.4f,{-14.42f,22.29f,21.83f},{-12.31f,21.7f,20.42f},54},
    {31.5f,{-14.17f,22.24f,21.68f},{-12.42f,21.63f,20.53f},46}
};
template<size_t N> inline Camera teaCamera(const TeaKey (&teaWalk)[N],float t){
    int i=0,last=int(std::size(teaWalk))-1;
    while(i<last-1&&t>teaWalk[i+1].t)i++;
    auto &a=teaWalk[std::max(i-1,0)],&b=teaWalk[i],&c=teaWalk[i+1],&d=teaWalk[std::min(i+2,last)];
    float u=sat((t-b.t)/(c.t-b.t));
    auto spline=[=](V x,V y,V z,V w){
        return mix(y,z,u*u*(3-2*u))+((z-x)*(1-u)-(w-y)*u)*(.42f*u*(1-u));
    };
    return fixedOut(spline(a.eye,b.eye,c.eye,d.eye),spline(a.focus,b.focus,c.focus,d.focus),b.lens+(c.lens-b.lens)*smooth(0,1,u));
}
inline Camera commonCamera(float t){return teaCamera(teaWalk,t);}
inline const Still commonViews[]={
    {L"closed",{-13.98f,22.4f,13.56f},{-15.22f,22.19f,16.24f},72,17.85},
    {L"open",{-13.98f,22.4f,13.56f},{-15.22f,22.19f,16.24f},72,17.85},
    {L"evening",{-16.53f,22.42f,17.94f},{-11.37f,22.34f,21.33f},74,17.85},
    {L"morning",{-16.53f,22.42f,17.94f},{-11.37f,22.34f,21.33f},74,8.55},
    {L"night",{-16.53f,22.42f,17.94f},{-11.37f,22.34f,21.33f},74,21.65},
    {L"hearth",{-11.49f,22.24f,21.96f},{-6.95f,22.76f,20.12f},55,18.61},
    {L"promise",{-14.19f,22.175f,21.77f},{tableX,21.67f,tableZ},46,17.85},
    {L"circle",{-14.47f,23.597f,19.11f},{tableX,21.49f,tableZ},53,17.85},
    {L"game",{-17.52f,22.32f,20.28f},{-20.35f,21.72f,21.38f},66,17.85},
    {L"pack",{-17.45f,22.12f,18.87f},{-19.15f,21.71f,16.58f},63,17.85},
    {L"slate",{-12.72f,22.31f,18.37f},{-10.43f,22.6f,16.21f},65,8.55},
    {L"return",{-15.63f,22.43f,20.51f},{-15.1f,22.13f,15.86f},70,17.85},
    {L"window",{-10.54f,22.29f,18.34f},{-13.35f,22.35f,21.79f},71,17.85},
    {L"gallery",{-7.02f,22.4f,13.91f},{-27,22.36f,14.35f},67,9.35},
    {L"hush",{-16.38f,22.4f,20.79f},{-10.25f,22.56f,20.21f},66,21.65}
};
inline Camera seatView(int k){
    const auto& s=commonViews[k];return fixedOut(s.eye,s.look,s.lens);
}
inline void commonStills(int w,int spp,const std::filesystem::path& dir){
    avenue::output(w,spp,dir);
    std::ofstream f(dir/"lounge.js");
    f.exceptions(std::ios::failbit|std::ios::badbit);
    f<<"window.lounge={length:"<<commonTime<<",step:0.1,points:[";
    for(int i=0;i<=315;i++){
        Camera c=commonCamera(i*.1f);V p=local(c.eye),r=unit(flat(local(c.look)-p));
        f<<(i?",\n":"")<<"["<<p.x<<","<<p.z<<","<<r.x<<","<<r.z<<","<<commonOpening(i*.1f)<<"]";
    }
    f<<"]};\n";
    for(int i=0;i<int(std::size(commonViews));i++){
        auto a=take(0,commonViews[i].hour);a.camera=seatView(i);
        daybook::prepare(a);rain::skyClock=a.observation;
        open[commonDoor]=(i==1||i==11);refreshDoors();
        std::wstring name=commonViews[i].name;
        if(!open[commonDoor])a.write(dir/(name+L".rain"));
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(name+L".png")).wstring());
    }
}
inline void filmCommon(int w,int spp,const std::filesystem::path& dir,int fps){
    avenue::output(w,spp,dir);
    for(int i=0;i<int(commonTime*fps);i++){
        float t=i/float(fps);
        auto a=take(t,17.85);a.camera=commonCamera(t);
        if(!i)daybook::prepare(a);
        rain::skyClock=a.observation;
        float leaf=commonOpening(t);
        if(!i||leaf!=open[commonDoor]){open[commonDoor]=leaf;refreshDoors();}
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(std::to_wstring(i)+L".png")).wstring());
    }
}
inline void checkCommon(const Mesh& mesh){
    int errs=0,rays=0;float peak=0,travel=0;
    auto bad=[&](const char* why,V p){
        if(errs++<16)printf("LOUNGE failed %s %.3f %.3f %.3f\n",why,p.x,p.y,p.z);
    };
    auto requireBlocked=[&](V a,V b){
        if(len(flat(local(glide(world(a),world(b)-world(a)))-b))<.2f)bad("pass",b);
    };
    requireBlocked({commonX,22.4f,14},{commonX,22.4f,18});
    requireBlocked({commonX,22.4f,18},{commonX,22.4f,14});
    requireBlocked({-15,22.4f,20},{tableX,22.4f,tableZ});
    requireBlocked({-17,22.4f,20},{-20,22.4f,20});
    V prev{},dir{};
    for(int i=0;i<=int(commonTime*60);i++){
        float t=i/60.f;
        auto c=commonCamera(t);V p=local(c.eye),v=unit(c.look-c.eye);
        open[commonDoor]=commonOpening(t);
        if(!inside(p))bad("walk",p);
        if(i){
            peak=fmaxf(peak,len(v-dir));
            travel+=len(p-prev);
            if(len(p-prev)>.042f)bad("speed",p);
        }
        prev=p;dir=v;
        // The CPU mesh has its door shut. Gate clearance is tested above
        // with the moving pose. Use the static shell away from the leaf.
        if(fabsf(p.z-commonZ)<.25f)continue;
        float hit=0;
        if(mesh.clear(c.eye,c.eye-up(2.19f),hit)||fabsf(p.y-hallY-hit)>.075f)bad("floor",p);
        if(!mesh.clear(c.eye-up(1.04f),c.eye+up(.248f),hit))bad("head",p);
        rays++;
    }
    for(int i:{0,2,4,6,8,9,10,12,14})
        if(!inside(commonViews[i].eye))bad("view",commonViews[i].eye);
    for(auto &a:open)a=1;
    auto sweep=[&](std::vector<V> points){
        for(int j:{1,-1}){
            V pos=world(j>0?points.front():points.back());
            for(int k=1;k<int(points.size());k++){
                int i=j>0?k:int(points.size())-1-k;
                pos=glide(pos,world(points[i])-world(points[i-j]));
                if(len(flat(local(pos))-points[i])>.035f)bad("sweep",local(pos));
            }
        }
    };
    V fork(commonX,0,14.45f),lane(commonX,0,18.1f);
    sweep({{31,0,9.46f},{31,0,14.45f},{0,0,14.45f},fork,lane,{commonX,0,22.68f}});
    sweep({firstMark,{practiceX,0,14.45f},fork,lane,{-9,0,18.1f},{-9,0,21.93f},{-10.84f,0,21.93f},{-10.84f,0,22.65f},{commonX,0,22.65f}});
    sweep({{0,0,5},{0,0,14.45f},fork,lane,{-17.35f,0,18.1f},{-17.35f,0,22.64f}});
    for(auto &a:open)a=0;
    // Four people leaning forward can see the centre from each place.
    for(float a:{.23f,1.69f,3.37f,4.81f}){
        V centre(tableX,21.68f,tableZ);float hit=0;
        if(!mesh.clear(world(centre+up(.51f)+disk(a)*.81f),world(centre),hit))bad("hands",centre);
    }
    printf("LOUNGE %.2f s, %.3f m, look delta %.5f, %d floor and head pairs, %d errors\n",commonTime,travel,peak,rays,errs);
    if(errs||peak>.075f)throw std::runtime_error("Common room");
    printf("LOUNGE doors, dining, practice, exterior, seats PASS\n");
}
