#pragma once
namespace city::housing {
// Yards and props use ground heights. A full-height eye need not be
// on the same vertical datum as the floor of a raised house.
struct YardShot {int address;V eye,aim;float fov;};
const YardShot yardShots[]={
    {5419,{.94f,1.56f,-8.03f},{3.67f,.751f,-5.25f},46},
    {5430,{.093f,1.777f,-9.587f},{3.512f,1.036f,-5.15f},49},
    {5428,{-1.909f,1.15f,-7.669f},{-4.02f,.823f,-4.973f},47},
    {5431,{-.531f,1.686f,-8.767f},{3.533f,.875f,-5.496f},47},
    {5424,{-.937f,1.614f,-8.512f},{-3.64f,1.228f,-5.308f},48},
    {5425,{.856f,1.561f,-8.012f},{3.429f,.794f,-4.885f},47},
    {5426,{-.951f,1.431f,-8.231f},{-3.21f,.75f,-5.639f},48},
    {5065,{-.812f,1.586f,-8.1f},{-3.917f,.896f,-5.156f},50},
    {5430,{6.94f,1.56f,-2.086f},{5.798f,.92f,4.83f},54},
    {5431,{5.921f,1.79f,17.383f},{-.274f,1.02f,15.74f},53},
    {5430,{8.53f,5.02f,17.86f},{-.264f,.694f,17.984f},55},
    {5430,{-1.33f,1.56f,-8.148f},{-3.42f,.883f,-4.654f},45},
    {5430,{7.61f,1.47f,17.917f},{.261f,1.07f,17.91f},54},
    {5430,{4.177f,1.69f,-10.27f},{10.563f,1.128f,-5.524f},52},
};
int yardLot(int address){
    for(int k=0;k<n;k++)if(sites[k].type==Cottage&&sites[k].plot+1==address)return k;
    throw std::runtime_error("Expected a Weavers' Quarter house");
}
Camera court(int i){
    auto& shot=yardShots[i];auto& house=homes[yardLot(shot.address)];
    auto place=[&](V p){return on(house.at(p))+up(p.y);};
    return {place(shot.eye),place(shot.aim),shot.fov};
}
inline void check(Mesh& mesh){
    int probes=0,faults=0,doors=0,treads=0;
    for(int k=0;k<n;k++){
        auto& r=homes[k];
        if(r.built!=1||r.address<0)throw std::runtime_error("Residential lot");
        int prev=faults;
        auto bad=[&](const char* why,V p,float d){
            V a=p-r.room({});
            if(faults++-prev<6)printf("DWELLING %d %s x%.3f y%.3f z%.3f t%.3f\n",k,why,dot(a,r.x),a.y,dot(a,r.z),d);
        };
        auto clear=[&](V a,V b){float t=0;if(!mesh.clear(a,b,t))bad("wall",a,t);};
        auto floor=[&](V p){
            float t=0;
            if(mesh.clear(p+up(.211f),p-up(.21f),t)||fabsf(t-.211f)>.055f)bad("floor",p,t);
            clear(p+up(.08f),p+up(2.018f));++probes;
        };
        auto pass=[&](float x,float z,float u,float v,float y,float radius){
            int m=int((fabsf(x-u)+fabsf(z-v))/.16f)+1;
            for(int i=-2;i<=2;i++){
                V last{};
                for(int j=0;j<=m;j++){
                    float a=x+(u-x)*j/m+(x==u?radius*i*.5f:0),b=z+(v-z)*j/m+(v==z?radius*i*.5f:0);
                    V q=y>0?r.room({a,y,b}):r.path(a,b);
                    floor(q);
                    if(j)for(float b:{.096f,1.1f,1.946f})clear(last+up(b),q+up(b));
                    last=q;
                }
            }
        };
        float x=r.axis(),h=r.storey(),end=r.end()+.691f;
        pass(0,-3.366f,0,2.136f,0,.472f);
        // Follow the stone walk to the street, including the school run
        // from the opposite doorstep all the way to the spool-boat bench.
        for(float offset:{-.481f,0.f,.481f}){
            V last=r.path(offset,-3.366f);
            float length=k==2&&welfare::enabled()?19.613f:k==2?12.07f:(k==4?9.66f:10.33f);
            if(k>=6){
                auto& ref=homes[0];
                V axis=street(k)==WestBend?ref.x:ref.z;
                float target=street(k)==WestBend?-59.5f:street(k)==SouthLane?47.964f:-12.594f;
                length=(dot(r.at({offset,0,0})-ref.door,axis)-target)/dot(r.z,axis);
                if(length<5||length>23)throw std::runtime_error("Invalid lane connection");
            }
            for(float z=-3.517f;z>-length;z-=.159f){
                V q=on(r.at({offset,0,z}))+up(.052f);
                floor(q);
                clear(last+up(.14f),q+up(.14f));clear(last+up(1.591f),q+up(1.591f));last=q;
            }
        }
        if(r.type!=Flats)pass(0,2.123f,x,2.123f,0,.324f);
        pass(x,2.123f,x,r.start()-.035f,0,.348f);
        for(int i=-2;i<=2;i++){
            V prev=r.room({x+.181f*i,0,r.start()-.086f});
            for(int j=0;j<r.steps();j++){
                V p=r.room({x+.181f*i,(j+1)*h/r.steps(),r.start()+(j+.5f)*.266f});
                floor(p);
                for(float u:{.315f,1.14f,1.914f})clear(prev+up(u),p+up(u));
                prev=p;
            }
        }
        treads+=r.steps();
        pass(x,r.end()+.044f,x,end,h,.321f);
        if(r.type!=Cottage)pass(0,1.943f,0,-.737f,h,.381f);
        if(r.type==Flats){
            for(float t:{-1.f,1.f}){
                float u=t*1.431f;
                pass(0,end,u,end,h,.253f);
                pass(u,end,u,1.817f,h,.253f);
                for(float y:{0.f,h}){
                    pass(y>0?u:0,1.818f,3.148f*t,1.818f,y,.283f);
                    ++doors;
                }
            }
        }else{
            float u=r.type==Manor?-4.821f:0.f;
            pass(x,end,u,end,h,.31f);
            if(r.type==Manor){
                pass(u,end,u,1.922f,h,.315f);
                pass(u,1.922f,0,1.922f,h,.321f);
            }
            pass(0,2.171f,0,6.427f,0,.326f);
            ++doors;
        }
        for(int i=estuary::firstHousing;i<estuary::count;i++){
            if(estuary::residences[i-estuary::firstHousing].lot!=k)continue;
            auto cam=estuary::take(i).camera;
            int start=faults;
            clear(cam.eye,cam.eye+unit(cam.look-cam.eye)*.55f);
            for(V axis:{side(),up(),along()})for(float s:{-.149f,.149f})clear(cam.eye,cam.eye+axis*s);
            if(start!=faults)printf("DWELLING camera %d\n",i);
        }
        printf("DWELLING %d delta %.3f faults %d\n",k,r.rise,faults-prev);
    }
    // Check the shared rear cut-through and the return between the
    // gardener and the reader. Keep a clear walking strip in both.
    // The GPU bins contacts in city coordinates. A local point would
    // otherwise leave a trace beneath an unrelated building near the origin.
    int yardMarks[ContactKinds]={};
    for(auto& mark:streetContacts)if(mark.kind>=YardSweep){
        ++yardMarks[mark.kind];
        bool nearHome=false;
        for(int i=0;i<n;i++)if(sites[i].type==Cottage&&sq(mark.p-homes[i].at({0,0,0}))<24*24)
            nearHome=true;
        if(!nearHome||fabsf(mark.p.y-on(mark.p).y)>.02f)++faults;
    }
    if(!yardMarks[YardSweep]||!yardMarks[YardSoil]||!yardMarks[YardRut])++faults;
    printf("YARD ground %d swept, %d soil, %d tracks\n",yardMarks[YardSweep],yardMarks[YardSoil],yardMarks[YardRut]);
    int yardProbes=0;
    auto passage=[&](float x,float z,float u,float v){
        auto& base=homes[0];
        for(float sideOffset:{-.43f,0.f,.43f})for(float y:{.109f,1.04f,1.825f}){
            V last{};
            int count=int((fabsf(x-u)+fabsf(z-v))/.18f)+1;
            for(int j=0;j<=count;j++){
                float s=float(j)/count;
                V rel(x+(u-x)*s+(x==u?sideOffset:0),0,z+(v-z)*s+(z==v?sideOffset:0));
                V q=on(base.at(rel))+up(y);float t=0;
                if(j&&!mesh.clear(last,q,t)){
                    if(faults<6)printf("YARD path x%.2f z%.2f h%.2f blocked\n",rel.x,rel.z,y);
                    ++faults;
                }
                ++yardProbes;last=q;
            }
        }
    };
    passage(-43.4f,17.65f,6.47f,17.65f);
    passage(-23.295f,-3.47f,-23.295f,17.65f);
    for(int i=0;i<int(std::size(yardShots));i++){
        auto cam=court(i);float t=0;
        if(!mesh.clear(cam.eye,cam.eye+unit(cam.look-cam.eye)*.56f,t)){
            ++faults;printf("YARD shot %d blocked\n",i);
        }
    }
    printf("YARD %d clearance probes, %zu camera starts\n",yardProbes,std::size(yardShots));
    printf("HOUSING %d homes %d stairs %d probes %d cameras %d faults\n",doors,treads,probes,estuary::count-estuary::firstHousing,faults);
    if(faults||doors!=n+6)throw std::runtime_error("Residential routes");
}
}
