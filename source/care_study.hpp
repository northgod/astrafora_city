#pragma once
namespace city::care {
inline void check(Mesh& mesh){
    int probes=0,faults=0,staff=0,sets[Count]{};
    for(auto& h:mesh.hands)if(h.door==shiftTag||h.door==staffTag){
        int k=int(h.initial);
        if(!h.visibilityOnly||h.first>=h.end||k<0||k>=Count)throw std::runtime_error("Care duty rig");
        ++sets[k];staff+=h.door==staffTag;
        for(int j=0;j<1440;j++){
            bool expected[]={j>=420&&j<1020,j>=1140||j<420,j>=720&&j<780,j>=420&&j<1140,
                j>=780&&j<1020,j>=420&&j<780,j>=480&&j<660,j>=1020||j<420};
            if(state(h,j/60.f,true).hidden==expected[k]||
               state(h,j/60.f,false).hidden!=(!expected[k]||h.door==staffTag))
                throw std::runtime_error("Care duty schedule");
        }
    }
    if(staff!=9)throw std::runtime_error("Care staffing");
    for(int count:sets)if(!count)throw std::runtime_error("Care shift missing");
    auto bad=[&](const char* what,V p,float t){
        if(++faults<19)printf("CARE %s E%.2f N%.2f y%.2f t%.3f\n",what,dot(p-S::clock,E),dot(p-S::clock,N),p.y,t);
    };
    auto clear=[&](V p,V q){float t=0;if(!mesh.clear(p,q,t))bad("blocked",p,t);};
    auto doors=[&](){
        for(int i=0;i<Outside;i++){
            float t=0,x=i==Watch?2.58f:.654f;
            V p=at(i,{x,1.59f,-.46f});
            if(mesh.clear(p,p+axisZ(i),t)==(i==Home))bad("night entry",p,t);
        }
    };
    doors();
    struct Mask {
        Mesh& mesh;std::vector<std::pair<int,V>> hidden;
        ~Mask(){for(auto& q:hidden)mesh.tris[q.first].e=q.second;}
    };
    auto mask=[&](Mask& hide,float h){
        for(auto& part:mesh.parts)if(part.rig>=int(mesh.rigs.size())){
            const auto& hand=mesh.hands.at(part.rig-mesh.rigs.size());
            if((hand.door==shiftTag||hand.door==staffTag)&&state(hand,h,true).hidden){
                auto& e=mesh.tris.at(part.index).e;hide.hidden.emplace_back(part.index,e);e=V();
            }
        }
    };
    auto walk=[&](int i,float x,float z,float u,float v,float w,float head=2.03f){
        int steps=1+int((fabsf(u-x)+fabsf(v-z))*11);int prior=faults;
        for(int k=-3;k<=3;k++){
            V prev;
            for(int j=0;j<=steps;j++){
                float a=x+(u-x)*j/steps+(x==u?k*w/3:0);
                float b=z+(v-z)*j/steps+(z==v?k*w/3:0);
                V p=i==Outside?on(world(a,b)):approach(i,a,b);
                float t=0;
                if(mesh.clear(p+up(.217f),p-up(.232f),t)||fabsf(t-.217f)>.056f)bad("floor",p,t);
                clear(p+up(.078f),p+up(head));++probes;
                if(j)for(float y:{.108f,.843f,1.731f})clear(prev+up(y),p+up(y));
                prev=p;
            }
        }
        if(faults!=prior)printf("CARE path %d %.2f %.2f -> %.2f %.2f faults %d\n",i,x,z,u,v,faults-prior);
    };
    for(int i=0;i<Outside;i++)printf("CARE floor %d height %.3f rise %.3f m\n",i,base[i].y,base[i].y-approach(i,0,toe).y);
    {
        Mask day{mesh,{}};mask(day,12.33f);
        walk(Outside,-160,-420,-160,-458,.73f);
        walk(Outside,-160,-445,-168.3f,-445,.73f);
        walk(Outside,-160,-458,-151.7f,-458,.88f);
        walk(Home,0,toe,0,12.83f,.63f);
        walk(Home,0,2.464f,5.21f,2.464f,.454f);
        walk(Home,0,2.464f,-5.292f,2.464f,.454f);
        walk(Home,-8.315f,11.131f,8.311f,11.131f,.427f);
    }
    {
        Mask day{mesh,{}};mask(day,14.2f);
        walk(Clinic,0,toe,0,5.19f,1.039f);
        walk(Clinic,0,4.557f,3.132f,4.557f,.503f);
        walk(Clinic,3.132f,4.557f,3.132f,8.99f,.46f);
        walk(Clinic,3.132f,8.99f,-7.588f,8.99f,.381f);
    }
    {
        Mask day{mesh,{}};mask(day,9.33f);
        for(float t:{-1.f,1.f})walk(Watch,2.58f*t,-16.26f,2.58f*t,1.273f,1.084f,2.466f);
        walk(Watch,0,1.733f,0,8.587f,.571f);
        // Follow the bends as well as the two straight exits. Sample the
        // whole lane across the width of a cart plus room for hands.
        for(int i=0;i+1<int(std::size(bellWay));++i){
            int n=1+int(len(bellWay[i+1]-bellWay[i])*12),before=faults;
            for(int k=-5;k<=5;k++){
                V prev;
                for(int j=0;j<=n;++j){
                    V p=path(i,float(j)/n,k*.253f);
                    float t=0;
                    if(mesh.clear(p+up(.217f),p-up(.232f),t)||fabsf(t-.217f)>.056f)bad("street floor",p,t);
                    clear(p+up(.078f),p+up(2.466f));++probes;
                    if(j)for(float y:{.108f,.843f,1.731f,2.406f})clear(prev+up(y),p+up(y));
                    prev=p;
                }
            }
            if(faults!=before)printf("CARE lane %d faults %d\n",i,faults-before);
        }
    }
    for(int i=estuary::firstCare;i<estuary::firstDistrict;i++){
        Mask now{mesh,{}};mask(now,float(estuary::stop(i).hour));
        auto c=estuary::take(i).camera;
        clear(c.eye,c.eye+unit(c.look-c.eye)*.55f);
        for(V d:{side(),up(),along()})for(float t:{-.154f,.154f})clear(c.eye,c.eye+d*t);
    }
    doors();
    lane::Sounds samples;
    for(int i=0;i<Outside;i++)for(int j=0;j<4;j++){
        auto mixer=std::make_unique<lane::Mixer>(samples);
        lane::Listener q{};q.citySound=j!=3;q.hour=j==1?2:9.5;
        q.camera.eye=at(i,j==2?V(0,1,-1):i==Watch?V(5.99f,1.19f,4.43f):i==Home?V(-5.39f,.96f,4.9f):V(-3.24f,1.01f,3.47f));
        mixer->tick=231;mixer->careRoom(q);
        int heard=0;
        for(auto& v:mixer->voices)if(v.clip){
            if(v.clip->wave.empty()||len(v.pos-q.camera.eye)>.015f||v.level<=0)throw std::runtime_error("Care sound");
            ++heard;
        }
        if(heard!=int(j==0))throw std::runtime_error("Care sound schedule");
    }
    printf("CARE %d clearance probes, %zu views, %d figures, 1440 minutes, 12 sounds, %d faults\n",
        probes,std::size(estuary::careStops),staff,faults);
    if(faults)throw std::runtime_error("Care geometry");
    if(welfare::enabled()){
        int total[3]={1,1,1},areas[5][3]={{1,1,1}};
        for(int j=0;j<welfare::n;j++){
            auto spec=welfare::plots[j];
            int start=faults;
            if(welfare::built[j]!=1)bad("district missing",welfare::frames[j].door,0);
            ++total[spec.kind];++areas[spec.area][spec.kind];
            auto cam=estuary::take(estuary::firstDistrict+j).camera;
            clear(cam.eye,cam.eye+unit(cam.look-cam.eye)*.64f);
            for(V v:{side(),up(),along()})for(float t:{-.18f,.18f})clear(cam.eye,cam.eye+v*t);
            auto loc=welfare::frames[j];
            clear(cam.eye,loc.at({0,6.45f,-1.333f}));
            for(int i=-3;i<=3;i++){
                float u=i*(spec.kind==1?1.14f:.272f);
                for(float v:{-.73f,-1.22f,-1.82f,-2.27f}){
                    V p=on(loc.at({u,0,v}));
                    clear(p+up(.356f),p+up(spec.kind==1?2.49f:2.07f));
                }
            }
            if(start!=faults)printf("SERVICE check %d plot %d faults %d\n",j+estuary::firstDistrict,spec.plot,faults-start);
        }
        for(auto& a:areas)for(int v:a)if(!v)throw std::runtime_error("An island has no service");
        printf("SERVICE %d clinics %d watch %d homes, %d views, %d faults\n",total[0],total[1],total[2],welfare::n,faults);
        if(faults)throw std::runtime_error("District geometry");
    }
}
}
