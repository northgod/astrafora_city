// Inside city::ignis. The shot begins at the entrance hall and ends on
// the previously modelled way to wing E. Wall clock in hours, film in seconds.
constexpr float dutyTime=24;
constexpr double beforeDawn=4.35;
inline float dutyOpening(int i,float t){
    if(i==officeEntry)return smooth(2.12f,3.32f,t)*(1-smooth(7.24f,8.46f,t));
    if(i==officeExit)return smooth(16.85f,18.17f,t)*(1-smooth(21.27f,22.49f,t));
    return 0;
}
inline const TeaKey dutyWalk[]={
    {0,{2.16f,22.4f,16.07f},{6,22.41f,16.75f},67},
    {1.9f,{4.83f,22.4f,16.75f},{6,22.35f,16.75f},71},
    {3.3f,{5.12f,22.4f,16.75f},{8.58f,22.32f,16.79f},71},
    {4.7f,{6.76f,22.4f,16.77f},{10.38f,22.15f,17.12f},73},
    {6.5f,{8.09f,22.4f,16.66f},{8.86f,22.27f,17.67f},63},
    {7.84f,{8.49f,22.4f,16.62f},{9.06f,22.19f,17.67f},54},
    {9.2f,{9.37f,22.4f,16.49f},{10.42f,21.99f,17.43f},64},
    {10.65f,{10.1f,22.4f,16.155f},{10.42f,21.86f,17.43f},55},
    {12.3f,{10.43f,22.4f,16.151f},{10.41f,21.78f,17.419f},44},
    {13.43f,{10.67f,22.4f,16.15f},{10.91f,21.97f,17.52f},52},
    {14.13f,{11.191f,22.4f,16.183f},{11.856f,22.20f,17.49f},60},
    {14.40f,{11.197f,22.4f,16.408f},{12.15f,22.21f,17.51f},63},
    {14.86f,{11.536f,22.4f,16.526f},{12.56f,22.19f,17.55f},64},
    {16.02f,{12.82f,22.4f,16.55f},{13.427f,22.34f,17.98f},70},
    {16.84f,{13.313f,22.4f,16.321f},{13.319f,22.23f,18.21f},71},
    {18.28f,{13.32f,22.4f,16.324f},{13.32f,22.35f,19.62f},71},
    {19.52f,{13.32f,22.4f,18.58f},{13.75f,22.43f,20.26f},71},
    {20.63f,{13.696f,22.4f,19.468f},{15.811f,22.37f,20.41f},70},
    {22.21f,{15.27f,22.4f,19.51f},{25.99f,22.36f,19.81f},61},
    {24,{17.59f,22.4f,19.5f},{31.22f,22.32f,19.48f},61}
};
inline Camera dutyCamera(float t){return teaCamera(dutyWalk,t);}
inline const Still dutyViews[]={
    {L"threshold",{2.58f,22.4f,15.91f},{6,22.28f,16.75f},64,beforeDawn},
    {L"welcome",{2.58f,22.4f,15.91f},{6,22.28f,16.75f},64,beforeDawn},
    {L"watch",{7.476f,22.39f,16.446f},{10.66f,22.13f,17.48f},72,beforeDawn},
    {L"day",{7.476f,22.39f,16.446f},{10.66f,22.13f,17.48f},72,10.25},
    {L"keys",{8.31f,22.47f,16.47f},{8.65f,22.28f,17.729f},45,beforeDawn},
    {L"desk",{9.861f,22.23f,16.16f},{10.503f,21.92f,17.475f},60,beforeDawn},
    {L"letter",{10.168f,22.423f,16.865f},{10.365f,21.718f,17.402f},41,beforeDawn},
    {L"lamp",{11.59f,22.17f,16.48f},{10.7f,21.955f,17.486f},43,18.48},
    {L"rear",{12.36f,22.4f,16.61f},{13.32f,22.287f,18.22f},73,beforeDawn},
    {L"window",{11.16f,22.41f,19.76f},{10.485f,22.242f,17.88f},69,beforeDawn},
    {L"return",{13.49f,22.4f,19.635f},{13.32f,22.13f,17.65f},71,beforeDawn},
    {L"mail",{8.974f,22.4f,17.148f},{8.443f,22.117f,15.826f},61,9.5},
    {L"hall",{3.58f,22.4f,16.554f},{-4.17f,22.54f,18.32f},66,beforeDawn},
    {L"wing",{13.69f,22.4f,19.42f},{29,22.42f,19.58f},62,beforeDawn}
};
inline Camera dutyStill(int i){
    auto &v=dutyViews[i];return fixedOut(v.eye,v.look,v.lens);
}
inline void dutyFilm(int w,int spp,const std::filesystem::path& dir,bool film){
    avenue::output(w,spp,dir);
    int count=film?int(dutyTime*24):int(std::size(dutyViews));
    std::ofstream route;
    if(!film){
        route.exceptions(std::ios::failbit|std::ios::badbit);
        route.open(dir/"route.js");
        route<<"window.rounds=[";
        for(int i=0;i<=int(dutyTime*10);i++){
            float t=i*.1f;Camera c=dutyCamera(t);
            V p=local(c.eye),v=unit(flat(local(c.look)-p));
            route<<(i?",\n":"")<<"["<<p.x<<","<<p.z<<","<<v.x<<","<<v.z<<","<<dutyOpening(officeEntry,t)<<","<<dutyOpening(officeExit,t)<<"]";
        }
        route<<"];\n";
    }
    for(int i=0;i<count;i++){
        float t=film?i/24.f:0;
        auto a=take(t,film?beforeDawn:dutyViews[i].hour);
        a.camera=film?dutyCamera(t):dutyStill(i);
        if(!film||!i)daybook::prepare(a);
        rain::skyClock=a.observation;
        float front=film?dutyOpening(officeEntry,t):float(i==1);
        float rear=film?dutyOpening(officeExit,t):float(i==8||i==10);
        if(!i||front!=open[officeEntry]||rear!=open[officeExit]){
            open[officeEntry]=front;open[officeExit]=rear;refreshDoors();
        }
        std::wstring name=film?std::to_wstring(i):std::wstring(dutyViews[i].name);
        if(!film&&!front&&!rear)a.write(dir/(name+L".rain"));
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(name+L".png")).wstring());
    }
}
inline void checkOffice(const Mesh& mesh){
    int errs=0,rays=0;
    auto bad=[&](const char* what,V p){
        if(errs++<48)printf("DUTY failed %s %.4f %.4f %.4f\n",what,p.x,p.y,p.z);
    };
    auto reaches=[&](V a,V b){
        return len(flat(local(glide(world(a),world(b)-world(a)))-b))<.03f;
    };
    for(int i:{officeEntry,officeExit}){
        V c=officePivot(i)+officeDir(i,0)*.62f,v=officeDir(i,1)*.93f;
        if(reaches(c-v,c+v)||reaches(c+v,c-v))bad("shut",c);
        if(officeClear(c,i,0)||!officeClear(c,i,1))bad("hinge",c);
    }
    V prev{},dir{};float length=0,delta=0;
    for(int i=0;i<=int(dutyTime*60);i++){
        float t=i/60.f;auto cam=dutyCamera(t);
        for(int j:{officeEntry,officeExit})open[j]=dutyOpening(j,t);
        V p=local(cam.eye),v=unit(cam.look-cam.eye);
        if(!inside(p)||fabsf(p.y-floorY(p)-1.6f)>.002f)bad("route",p);
        if(i){
            if(len(p-prev)>.043f||!reaches(prev,p))bad("step",p);
            length+=len(p-prev);delta=fmaxf(delta,len(v-dir));
        }
        prev=p;dir=v;
        if((fabsf(p.x-officeX)<.17f&&fabsf(p.z-officeZ)<.7f)||
           (fabsf(p.z-staffZ)<.17f&&fabsf(p.x-staffX)<.7f))continue;
        float hit=0;
        if(mesh.clear(cam.eye,cam.eye-up(2),hit)||fabsf(hit-1.6f)>.075f)bad("floor",p);
        if(!mesh.clear(cam.eye-up(1.1f),cam.eye+up(.24f),hit))bad("head",p);
        ++rays;
    }
    for(int i:{0,2,3,4,5,7,8,9,10,11,12,13})if(!inside(dutyViews[i].eye))bad("view",dutyViews[i].eye);
    for(float& a:open)a=1;
    const V path[]={{0,0,5},{0,0,16.72f},{9.673f,0,16.72f},{9.673f,0,16.17f},
        {11.18f,0,16.17f},{11.18f,0,16.56f},{staffX,0,16.56f},{staffX,0,19.5f},{55,0,19.5f}};
    for(int i=1;i<int(std::size(path));i++)
        if(!reaches(path[i-1],path[i])||!reaches(path[i],path[i-1]))bad("sweep",path[i]);
    if(reaches({10.5f,0,16.15f},{10.5f,0,19.3f}))bad("desk",prev);
    for(float& a:open)a=0;
    printf("DUTY %.2fs %.3fm %.4f heading delta, %d floor/head pairs, %d errors\n",dutyTime,length,delta,rays,errs);
    if(errs||delta>.075f)throw std::runtime_error("Night route");
    printf("DUTY doors, clearances, camera and reverse PASS\n");
}
