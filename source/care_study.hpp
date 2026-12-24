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
    if(hasBower()){
        int first=probes,initial=faults;
        auto p=[](float x,float y,float z){return gardenPoint({x,y,z});};
        for(int i=estuary::firstBower;i<estuary::firstRooms;++i){
            Mask now{mesh,{}};mask(now,float(estuary::stop(i).hour));
            auto c=estuary::take(i).camera;
            clear(c.eye,c.eye+unit(c.look-c.eye)*.55f);
            for(V d:{side(),up(),along()})for(float t:{-.154f,.154f})clear(c.eye,c.eye+d*t);
        }
        for(float h:{6.98f,7.f,12.98f,13.f,16.98f,17.f,22.f}){
            Mask now{mesh,{}};mask(now,h);
            bool play=h>=7&&h<17;
            // Probe the actual silhouettes under the same masks used by the viewer.
            auto piece=[&](float x,float z,bool expected){
                float t=0;
                V a=p(x,1.437f,z);
                if(mesh.clear(a,p(x,.732f,z),t)==expected)bad("play pieces",a,t);
            };
            piece(-.224f,.26f,play);
            piece(.045f,.111f,play);
            piece(-.835f,-.393f,play&&h<13);
            piece(.045f,-.211f,play&&h>=13);
            if(!play)continue;
            auto floor=[&](float x,float z){
                V q=p(x,0,z);
                float t=0;
                if(mesh.clear(q+up(.24f),q-up(.34f),t)||fabsf(t-.24f)>.032f)bad("bower floor",q,t);
                clear(q+up(.065f),q+up(2.03f));++probes;
            };
            for(int k=-5;k<=5;k++){
                float x=-2.176f+.111f*k,z=.11f*k;
                for(int j=-21;j<=21;j++)floor(x,.084f*j);
                for(int j=0;j<=20;j++)floor(-3.194f+.071f*j,z);
                for(float y:{.11f,.85f,1.95f}){
                    clear(p(x,y,-2.806f),p(x,y,2.806f));
                    clear(p(-4.83f,y,z),p(-1.76f,y,z));
                }
            }
            // Sight just above the top surface of the arch (0.958 m).
            clear(on(at(Home,{8.68f,0,-8.041f}))+up(1.312f),p(.045f,.97f,-.06f));
        }
        // Sample the external paving at actual foot height, including both steps.
        for(int k=-5;k<=5;k++)for(int entry=0;entry<3;++entry){
            V last;
            for(int j=0;j<=24;j++){
                float u=j/24.f;
                V q=entry==0?p(-3.121f-1.861f*u,0,k*.11f):
                             p(-2.176f+k*.111f,0,(entry==1?1:-1)*(1.66f+1.401f*u));
                float t=0;
                if(mesh.clear(q+up(.526f),q-up(.84f),t))bad("entry floor",q,t);
                V foot=q+up(.526f-t);
                if(j&&fabsf(foot.y-last.y)>.18f)bad("step",q,foot.y-last.y);
                clear(foot+up(.064f),foot+up(2.03f));
                last=foot;++probes;
            }
        }
        // Walk around the bend, up the nine risers and across the porch threshold.
        for(int k=-4;k<=4;k++){
            float y=0;
            int risers=0;
            for(int j=0;j<=112;j++){
                V q=j<=88?p(-2.18f+j*.04f,0,2.9f+k*.089f):
                          p(1.34f+k*.089f,0,2.9f+.05f*(j-88));
                float t=0;
                if(mesh.clear(q+up(y+.282f),q+up(y-.261f),t))bad("stair floor",q,t);
                float delta=.282f-t;
                if(fabsf(delta)>.18f)bad("stair rise",q,delta);
                if(delta>.08f)++risers;
                y+=delta;
                clear(q+up(y+.065f),q+up(y+2.03f));++probes;
            }
            if(risers!=9||fabsf(bowerOrigin.y+y-base[Home].y)>.03f)bad("porch stair",bowerOrigin,y);
        }
        {
            Mask day{mesh,{}};mask(day,14.82f);
            walk(Home,8.8f,-1.344f,2.816f,-1.344f,.296f);
            walk(Home,2.816f,-1.344f,2.816f,-.989f,.30f);
            walk(Home,2.816f,-.989f,0,-.989f,.30f);
        }
        printf("BOWER %d floor probes, %zu views, 7 time samples, %d faults\n",
               probes-first,std::size(estuary::bowerStops),faults-initial);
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
        int visited=0;
        float steepest=0;
        if(welfare::outfitted)for(int id=estuary::firstRooms;id<estuary::firstHousing;++id){
            Mask time{mesh,{}};mask(time,float(estuary::stop(id).hour));
            auto c=estuary::take(id).camera;
            int start=faults;
            clear(c.eye,c.eye+unit(c.look-c.eye)*.55f);
            for(V v:{side(),up(),along()})for(float t:{-.154f,.154f})clear(c.eye,c.eye+v*t);
            if(start!=faults)printf("SERVICE camera %d blocked\n",id);
        }
        if(welfare::outfitted)for(float h:{6.99f,7.f,14.f,17.f,19.f}){
            Mask time{mesh,{}};mask(time,h);
            for(int j=0;j<welfare::n;++j)if(welfare::plots[j].kind==2){
                auto loc=welfare::frames[j];
                auto hit=[&](V a,V b){
                    float dist=0;
                    return !mesh.clear(loc.room(a),loc.room(b),dist);
                };
                if(hit({.51f,1.38f,-.491f},{.51f,1.38f,.491f})!=visible(HomeNight,h))
                    bad("district door",loc.door,h);
                if(hit({-1.047f,.94f,3.178f},{-1.047f,.757f,3.178f})!=visible(Evening,h))
                    bad("district supper",loc.door,h);
                for(float t:{-1.f,1.f})for(int k=0;k<4;k++){
                    float x=t*(.967f+(loc.half-2.114f)*k/3);
                    V bed(x,.901f,loc.depth-1.655f);
                    if(!hit(bed,bed-up(.39f)))bad("district bed",loc.room(bed),h);
                    for(float u:{-.83f,0.f,.83f})
                        if(!hit({u,1.624f,-1.65f},bed))bad("bed visible from entry",loc.room(bed),h);
                }
            }
        }
        Mask day{mesh,{}};mask(day,14.33f);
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
                    V p=welfare::outfitted?loc.path(u,v):on(loc.at({u,0,v}));
                    clear(p+up(.356f),p+up(spec.kind==1?2.49f:2.07f));
                }
            }
            if(welfare::outfitted){
                auto passage=[&](float x,float z,float u,float v,float half,float head){
                    int steps=1+int((fabsf(u-x)+fabsf(v-z))/.21f);
                    for(int k=-2;k<=2;k++){
                        if(z<0){
                            auto h=loc.path(x+k*half*.5f,loc.toe);
                            steepest=fmaxf(steepest,fabsf((loc.room({}).y-h.y)/loc.toe));
                        }
                        V prev{};
                        for(int i=0;i<=steps;i++){
                            V p=loc.path(x+(u-x)*i/steps+(x==u?k*half*.5f:0),z+(v-z)*i/steps+(z==v?k*half*.5f:0));
                            float t=0;
                            if(mesh.clear(p+up(.217f),p-up(.232f),t)||fabsf(t-.217f)>.056f)bad("district floor",p,t);
                            clear(p+up(.078f),p+up(head));
                            if(i)for(float y:{.108f,.843f,1.731f,head})clear(prev+up(y),p+up(y));
                            prev=p;++visited;
                        }
                    }
                };
                if(spec.kind==1){
                    for(float t:{-1.f,1.f})passage(t*2.243f,-3.38f,t*2.243f,1.47f,1.08f,2.93f);
                    passage(0,.69f,0,loc.depth-4,.686f,2.1f);
                }else if(spec.kind==0){
                    passage(0,-3.38f,0,loc.depth*.515f-1.68f,.837f,2.15f);
                    for(float t:{-1.f,1.f})passage(t*1.823f,loc.depth*.515f-1.66f,t*1.823f,loc.depth-3.94f,.338f,2.07f);
                }else{
                    float z=loc.depth-6.66f;
                    passage(.188f,-3.38f,.188f,z,.534f,2.028f);
                    for(float t:{-1.f,1.f}){
                        float x=t*(loc.half-1.605f);
                        passage(.188f,z,x,z,.332f,2.028f);
                        passage(x,z,x,loc.depth-4.14f,.397f,2.028f);
                        passage(x,loc.depth-4.14f,t*.784f,loc.depth-4.14f,.332f,2.028f);
                    }
                }
            }
            if(start!=faults)printf("SERVICE check %d plot %d faults %d rise %.3f\n",j+estuary::firstDistrict,spec.plot,faults-start,loc.rise);
        }
        for(auto& a:areas)for(int v:a)if(!v)throw std::runtime_error("An island has no service");
        if(welfare::outfitted)printf("SERVICE rooms %d route probes, %d interior and detail views, peak lane grade %.3f\n",visited,estuary::firstHousing-estuary::firstRooms,steepest);
        printf("SERVICE %d clinics %d watch %d homes, %d views, %d faults\n",total[0],total[1],total[2],welfare::n,faults);
        if(faults)throw std::runtime_error("District geometry");
    }
}
}
