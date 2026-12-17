#pragma once
// In city::ignis. Continue the welcome walk to the lobby, then leave
// from the other end of the runner. Interpolate in horizontal metres.
inline const V wayOut[]={
    path[0],path[1],path[2],path[3],{0,0,4},{-1.24f,0,-8.42f},{0,0,-21},
    flat(local(S::stairTop)),flat(local(S::stairFoot)),flat(local(S::stairFoot+unit(flat(S::lane-S::stairFoot))*5.f))};
inline float lengthTo(size_t n){
    float d=0;
    for(size_t j=1;j<=n;j++)d+=len(wayOut[j]-wayOut[j-1]);
    return d;
}
inline const float threshold=lengthTo(3)+wayOut[3].z-12,basin=lengthTo(5),
    crest=lengthTo(7),bottom=lengthTo(8),walkLength=lengthTo(std::size(wayOut)-1);
inline float timeAt(float d){return start+d/pace;}
inline float morningTime(){return timeAt(walkLength)+3;}
inline float gateAt(float t){
    float d=(t-start)*pace-threshold;
    return smooth(-4.1f,-1.12f,d)*(1-smooth(1.67f,4.79f,d));
}
inline V outdoor(float d){
    for(size_t j=1;j<std::size(wayOut);j++){
        float l=len(wayOut[j]-wayOut[j-1]);
        if(d<l)return mix(wayOut[j-1],wayOut[j],sat(d/l));
        d-=l;
    }
    return wayOut[std::size(wayOut)-1];
}
inline V walkPosition(float d){
    float h=std::clamp(fminf(d,walkLength-d),0.f,.49f);
    V p=(outdoor(d-h)+outdoor(d)*2+outdoor(d+h))*.25f;
    p.y=floorY(p)+1.6f;
    return p;
}
inline Camera morning(float t){
    float d=(t-start)*pace;
    if(d<lengthTo(3)-4)return tour(t);
    V p=walkPosition(d);
    V a=walkPosition(fminf(walkLength,d+1.88f))-walkPosition(fminf(walkLength-1,d-.66f));
    V v=unit(a);
    float look=smooth(basin-10,basin-2,d)*(1-smooth(basin-1,basin+4,d));
    V fountain=spring+up(terrain.floor(world(spring))+1.56f);
    v=unit(mix(v,unit(fountain-p),look*.79f));
    v+=up(.12f*smooth(basin+5,basin+19,d)*(1-smooth(crest-12,crest-3,d)));
    return {world(p),world(p+unit(v)),68};
}
inline Camera gaze(int n=0){
    V eye=post-rail*(n==0?1.15f:n==1?2.31f:n==2?1.03f:.845f)+down*(n==0?.411f:n==1?1.822f:n==2?-.72f:.307f);
    eye.y=routeFloor(eye)+1.6f;
    return {eye,post+up(n==1?.16f:n==3?.359f:.231f),n==0?28.f:n==1?49.f:n==2?34.f:19.f};
}
inline void checkDeparture(const Mesh& mesh){
    auto require=[](bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);};
    int rays=0,errors=0;
    V prev=morning(0).eye;
    for(int i=0;i<=int(morningTime()*60);i++){
        float t=i/60.f;
        open[0]=opening(t);open[entrance]=gateAt(t);
        auto c=morning(t);
        V p=local(c.eye);
        if(!inside(p)||len(c.eye-prev)>.089f||len(c.look-c.eye)<.95f||fabsf(p.y-floorY(p)-1.6f)>.001f){
            if(errors++<6)printf("Blocked %.3f at %.3f %.3f %.3f delta %.4f\n",t,p.x,p.y,p.z,len(c.eye-prev));
        }
        prev=c.eye;
    }
    open[0]=open[entrance]=0;
    V hall=world({0,22.4f,15.5f}),yard=world({0,21.6f,5.5f});
    require(local(glide(hall,-axis*10)).z>12.28f&&local(glide(yard,axis*10)).z<11.72f,"Closed gate");
    require(!inside(spring)&&!inside({-5.86f,0,-17})&&!inside({5.86f,0,-2}),"Court furniture");
    open[0]=open[entrance]=1;
    std::vector<V> route(std::begin(wayOut),std::end(wayOut)-1);
    for(V stop:{S::lane,S::shop,S::bakery})route.push_back(flat(local(stop)));
    for(int s:{1,-1}){
        V eye=world(s>0?route.front():route.back());
        for(size_t j=1;j<route.size();j++){
            int i=int(s>0?j:route.size()-1-j);
            eye=glide(eye,world(route[i])-world(route[i-s]));
            float err=len(flat(local(eye))-route[i]);
            if(err>.025f&&errors++<9)printf("Return %d stop %d gap %.4f\n",s,i,err);
        }
    }
    open[0]=open[entrance]=0;
    float worst=0;
    // The host mesh has closed leaves. Check those separately using the
    // two-way sweep above. Trace down and through the body along the route.
    for(float d=0;d<walkLength;d+=.125f){
        V p=walkPosition(d),a=world(p);
        if((fabsf(p.x-56.4f)<.24f&&p.z>41)||fabsf(d-threshold)<.33f)continue;
        float hit=0;
        bool floor=!mesh.clear(a,a-up(2.15f),hit);
        float err=fabsf(hit-1.60f);
        worst=fmaxf(worst,err);
        bool head=mesh.clear(a-up(1.13f),a+up(.224f),hit);
        if(!floor||err>.236f||!head){
            if(errors++<18)printf("Obstruction %.2f at %.2f %.2f %.2f floor %.3f clear %d\n",d,p.x,p.y,p.z,err,int(head));
        }
        rays++;
    }
    int extra=0;
    for(size_t j=8;j+1<route.size();j++){
        V a=route[j],b=route[j+1];
        for(float d=0;d<len(b-a);d+=.25f){
            V p=a+unit(b-a)*d;
            p.y=floorY(p)+1.6f;
            V eye=world(p);
            float hit=0;
            if(mesh.clear(eye,eye-up(2.15f),hit)||fabsf(hit-1.6f)>.236f||
               !mesh.clear(eye-up(1.13f),eye+up(.224f),hit)){
                if(errors++<8)printf("Obstruction lane %zu d %.2f at %.2f %.2f %.2f hit %.3f\n",j,d,p.x,p.y,p.z,hit);
            }
            extra++;
        }
    }
    printf("DEPARTURE %d more probes to bakery\n",extra);
    printf("DEPARTURE %.2f m, %.2f s, gate %.2f s, %d probes, worst step %.4f m, %d errors\n",
        walkLength,morningTime(),timeAt(threshold),rays,worst,errors);
    require(!errors,"Departure path");
    printf("DEPARTURE door to bakery and back PASS\n");
}
struct ViewOut{const wchar_t* name;Camera camera;float gap;double hour;int cat=0;};
inline Camera fixedOut(V p,V q,float angle){return {world(p),world(q),angle};}
inline void filmDeparture(int w,int spp,const std::filesystem::path& dir,bool quick,int fps){
    // The terrain used by the stone-step cameras exists only after construct().
    const ViewOut outViews[]={
        {L"shut",fixedOut({.36f,22.4f,16.63f},{0,22.137f,11.31f},63),0,7.35},
        {L"opening",fixedOut({.36f,22.4f,16.63f},{0,22.137f,11.31f},63),.51f,7.35},
        {L"open",fixedOut({.36f,22.4f,16.63f},{0,22.137f,11.31f},63),1,7.35},
        {L"register",fixedOut({-2.344f,23.16f,17.115f},{-3.938f,22.094f,16.328f},53),1,7.35},
        {L"steps",fixedOut({-3.18f,21.61f,4.31f},{.36f,22.71f,12.4f},62),1,7.35},
        {L"meeting",fixedOut({3.81f,21.67f,-14.8f},{-1.62f,26.75f,11.46f},70),1,7.35},
        {L"basin",fixedOut({-1.32f,21.63f,-11.33f},{-5.13f,21.74f,-8.42f},55),0,8.3},
        {L"dusk",fixedOut({-5.74f,21.62f,-13.87f},{-2.26f,25.8f,11.46f},70),0,18.55},
        {L"road",morning(timeAt(basin+16)),0,7.35},
        {L"town",morning(timeAt(crest+2)),0,7.35},
        {L"stone",gaze(1),0,7.35},
        {L"seen",gaze(1),0,7.35,1},
        {L"eyes",gaze(),0,7.35,1},
        {L"profile",gaze(2),0,7.35,1},
        {L"bell",gaze(3),0,7.35,1}
    };
    avenue::output(w,spp,dir);
    int n=quick?int(std::size(outViews)):int(ceilf(morningTime()*fps));
    for(int i=0;i<n;i++){
        float t=quick?0.f:i/float(fps);
        auto a=take(t,quick?outViews[i].hour:7.35);
        a.camera=quick?outViews[i].camera:morning(t);
        if(quick||i==0)daybook::prepare(a);
        rain::skyClock=a.observation;
        open[0]=opening(t);
        float gap=quick?outViews[i].gap:gateAt(t);
        encounter=quick&&outViews[i].cat;
        if(quick||i==0||open[entrance]!=gap)setPortal(gap);
        open[entrance]=gap;
        std::wstring name=quick?outViews[i].name:std::to_wstring(i);
        if(quick&&!gap&&!encounter)a.write(dir/(name+L".rain"));
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(name+L".png")).wstring());
    }
}
