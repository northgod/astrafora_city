#pragma once
// In city::ignis. Distances measured on the plan, not along the stair slope.
// The camera, binaural recording and floor diagram share one clock.
inline const V toPractice[]={
    path[0],path[1],path[2],path[3],{0,0,14.45f},{practiceX,0,14.45f},
    {practiceX,0,8},firstMark,farMark,{-36.12f,0,-11.36f},{-36.12f,0,-15.46f},
    {-37.69f,0,-15.46f},{-37.69f,0,-18.48f},{-33.12f,0,-18.48f},{-33.12f,0,-22.24f}};
inline float studioAt(size_t n){
    float d=0;
    for(size_t j=1;j<=n;j++)d+=len(toPractice[j]-toPractice[j-1]);
    return d;
}
constexpr float turnTime=10.f;
inline const float studioDoor=studioAt(5)+toPractice[5].z-12,stop=studioAt(8),
    course=studioAt(std::size(toPractice)-1);
inline float practiceTime(){return timeAt(course)+turnTime+4.f;}
inline float studioOpening(float t){
    float d=(t-start)*pace-studioDoor;
    return smooth(-4.7f,-1.18f,d)*(1-smooth(1.6f,4.55f,d));
}
inline V practicePoint(float d){
    for(size_t j=1;j<std::size(toPractice);j++){
        float l=len(toPractice[j]-toPractice[j-1]);
        if(d<=l)return mix(toPractice[j-1],toPractice[j],sat(d/l));
        d-=l;
    }
    return toPractice[std::size(toPractice)-1];
}
inline V onCourse(float d){
    float h=std::clamp(fminf(d,course-d),0.f,.41f);
    V p=(practicePoint(d-h)+practicePoint(d)*2+practicePoint(d+h))*.25f;
    p.y=floorY(p)+1.6f;
    return p;
}
inline Camera practiceCamera(float t){
    float step=(t-start)*pace;
    if(step<studioAt(3)-4)return tour(t);
    float d=step-std::clamp(step-stop,0.f,turnTime*pace);
    V p=onCourse(d);
    V v=unit(onCourse(d+1.88f)-onCourse(fminf(course-1,d-.66f)));
    // Let the reflected doorway settle before turning round at the far mark.
    float time=t-timeAt(stop);
    float a=pi*(smooth(1,4.7f,time)+.745f*smooth(6.6f,9.9f,time));
    V turn=side(sinf(a))-along(cosf(a))+up(.105f-.078f*smooth(1,4,time));
    v=unit(mix(v,turn,smooth(stop-4,stop-2,d)*(1-smooth(stop+.16f,stop+1.97f,d))));
    float g=smooth(studioDoor+1,studioDoor+7,d)*(1-smooth(stop-6,stop-2,d));
    v=unit(v+up(.172f*g));
    v=unit(mix(v,V(.815f,-.067f,-.58f),smooth(course-.9f,course+3,d)));
    return {world(p),world(p+v),68};
}
inline void routeData(const std::filesystem::path& dir){
    std::ofstream f(dir/"route.js");
    f.exceptions(std::ios::failbit|std::ios::badbit);
    f<<"window.walk={step:0.1,length:"<<course<<",seconds:"<<practiceTime()<<",at:[";
    for(size_t i=0;i<std::size(toPractice);i++)
        f<<(i?",":"")<<timeAt(studioAt(i))+(i>8?turnTime:0);
    f<<"],door:"<<timeAt(studioDoor)<<",points:[";
    for(int i=0;i<=int(ceilf(10*practiceTime()));i++){
        auto c=practiceCamera(i*.1f);V p=local(c.eye),v=unit(flat(local(c.look)-p));
        f<<(i?",\n":"")<<"["<<p.x<<","<<p.z<<","<<p.y-1.6f<<","<<v.x<<","<<v.z<<","<<studioOpening(i*.1f)<<"]";
    }
    f<<"]};\n";
}
inline void filmPractice(int w,int spp,const std::filesystem::path& dir,int fps){
    avenue::output(w,spp,dir);
    borrowed=true;
    for(int i=0;i<int(ceilf(practiceTime()*fps));i++){
        float t=i/float(fps);
        auto a=take(t,17.85);
        a.camera=practiceCamera(t);
        if(!i)daybook::prepare(a);
        rain::skyClock=a.observation;
        float door=opening(t),leaf=studioOpening(t);
        if(!i||door!=open[0]||leaf!=open[studio]){
            open[0]=door;open[studio]=leaf;refreshDoors();
        }
        shoot(a.camera,w,w*9/16,spp,a.dusk,a.time,(dir/(std::to_wstring(i)+L".png")).wstring());
    }
}
inline void checkPractice(const Mesh& mesh){
    int errors=0,rays=0;
    V prev=practiceCamera(0).eye,front{};
    float peak=0,worst=0;
    for(int i=0;i<=int(practiceTime()*60);i++){
        float t=i/60.f;open[0]=opening(t);open[studio]=studioOpening(t);
        auto c=practiceCamera(t);V p=local(c.eye),v=c.look-c.eye;
        if(i)peak=fmaxf(peak,len(front-v));
        if(!inside(p)||len(c.eye-prev)>.089f||len(v)<.95f||fabsf(p.y-floorY(p)-1.6f)>.001f){
            if(errors++<5)printf("PRACTICE BLOCK %.3f at %.3f %.3f %.3f delta %.4f\n",t,p.x,p.y,p.z,len(c.eye-prev));
        }
        prev=c.eye;front=v;
    }
    open[0]=open[studio]=0;
    if(local(glide(world({-31,22.4f,14.45f}),-axis*5)).z<12.28f||
       local(glide(world({-31,22.4f,10}),axis*5)).z>11.72f)throw std::runtime_error("Training door");
    // Leave the main gate fully open during the lateral sweep. Its leaves
    // project 1.90 m into the lobby, plus the camera shoulder clearance.
    for(auto& a:open)a=1;
    auto sweep=[&](const std::vector<V>& r){
        for(int s:{1,-1}){
            V eye=world(s>0?r.front():r.back());
            for(int j=1;j<int(r.size());j++){
                int i=s>0?j:int(r.size())-1-j;
                eye=glide(eye,world(r[i])-world(r[i-s]));
                float err=len(flat(local(eye))-r[i]);
                if(err>.025f&&errors++<12)printf("PRACTICE MISS %d stop %d %.2f %.2f err %.4f\n",s,i,r[i].x,r[i].z,err);
            }
        }
    };
    sweep(std::vector<V>(std::begin(toPractice),std::end(toPractice)));
    sweep({{59,0,bedroom(1)-.2f},{55,0,bedroom(1)-.2f},path[1]});
    // Lucia's mark to the books, then back across the late light.
    sweep({farMark,{-24.25f,0,1.4f},firstMark});
    sweep({{0,0,5},toPractice[4],toPractice[5],firstMark});
    sweep({{31,0,9.46f},{31,0,14.45f},toPractice[4]});
    for(auto& a:open)a=0;
    for(float d=0;d<course;d+=.125f){
        V p=onCourse(d),a=world(p);
        if((fabsf(p.x-56.4f)<.24f&&p.z>41)||fabsf(d-studioDoor)<.33f)continue;
        float hit=0;
        bool floor=!mesh.clear(a,a-up(2.15f),hit);
        float err=fabsf(hit-1.6f);
        worst=fmaxf(worst,err);
        bool head=mesh.clear(a-up(1.13f),a+up(.224f),hit);
        if(!floor||err>.236f||!head){
            if(errors++<17)printf("PRACTICE BLOCK %.2f at %.2f %.2f %.2f floor %.3f clear %d\n",d,p.x,p.y,p.z,err,int(head));
        }
        rays++;
    }
    V eye=farMark+up(22.48f),guest{-31.65f,22.39f,11.29f},reflect=guest;
    reflect.z=2*mirrorZ-guest.z;
    V bounce=mix(eye,reflect,(mirrorZ-eye.z)/(reflect.z-eye.z));
    auto clear=[&](V a,V b){float hit=0;return mesh.clear(world(a),world(b),hit);};
    if(!clear(eye,guest)||!clear(eye,bounce+along(.03f))||!clear(guest,bounce+along(.03f))||
       clear(eye,bounce-along(.09f)))throw std::runtime_error("Door sightlines");
    for(float x=-38;x<=-37.1f;x+=.15f)
        for(float j=-38;j<=-24;j+=.17f)
            if(clear({x,22.4f,-16.f},{j,22.4f,-26.2f})){
                if(errors++<20)printf("PRACTICE screen gap %.2f to %.2f\n",x,j);
            }
    printf("PRACTICE %.2f m, %.2f s, door %.2f m at %.2f s, mark %.2f s, %d probes, max floor diff %.4f m, max look delta %.4f, %d errors\n",
        course,practiceTime(),studioDoor,timeAt(studioDoor),timeAt(stop),rays,worst,peak,errors);
    if(errors||peak>.085f)throw std::runtime_error("Training walk");
    printf("PRACTICE rooms, dining, grounds, mat and return PASS\n");
}
