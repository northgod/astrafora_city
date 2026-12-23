#pragma once
#include "rain.hpp"
#include "sidereal.hpp"
#include <iomanip>
#include "windfall.hpp"
#include "showers.hpp"
#include <chrono>
namespace nocturne {void prepare(const Upkeep*,int,const Lamp*,int);}

// One seed yields a whole shower, including the rain that fell *before* a cut.
// Only this host solver changes water stores. The GPU samples immutable fields.
namespace rain {
constexpr float dt=.25f,duration=120.f;
constexpr int ticks=int(duration/dt),interval=16;
struct Parcel {
    float x,z,v,w,span,vapour,cloud,phase,lift;
};
struct State {
    int tick=0;
    std::array<Parcel,9> sky{};
    std::vector<Tile> road=std::vector<Tile>(N),air=std::vector<Tile>(M);
    double sunMinutes=0; // effective minutes of full sun, averaged over the road
    double incoming=0,lost=0;
    double roof[8]{};
    drift::Litter litter;
};
struct Stone {
    float elevation,edge,outlet,roof,receive,track,gutter;
    int shop;
    V p;
};
inline float bell(float x){return expf(-x*x);}
inline float uneven(float x,float y,int seed){
    int a=int(floorf(x)),b=int(floorf(y));
    auto roll=[&](int i,int j){return (scramble(unsigned(i)+537u*unsigned(j)+seed)>>8)*(2.f/16777216)-1;};
    float u=smooth(0,1,x-a),v=smooth(0,1,y-b);
    return (roll(a,b)*(1-u)+roll(a+1,b)*u)*(1-v)+(roll(a,b+1)*(1-u)+roll(a+1,b+1)*u)*v;
}
struct Solver {
    unsigned seed=1450;
    int vapour=100;
    float wind=0,crosswind=0,phase=0;
    bool leaves=false;
    std::vector<Stone> stone;
    std::vector<Tile> relief;
    std::vector<float> flux;
    State low,high,view;
    std::vector<State> keys;
    float sampled=-1;
    bool solar=false,paint=false;
    float cue=-1,power=0;
    V sun;
    struct Receiver {int index;float x,z,open;};
    std::vector<Receiver> receivers;
    std::array<float,probes> light{};
    void surveySun(float dusk){
        if(!receivers.empty()&&cue==dusk)return;
        cue=dusk;sun=solarVector(cue);V origin=anchor(sun);
        power=sat(sun.y/.82f)*(1-smooth(.78f,.98f,cue));
        receivers.resize(N);
        std::vector<float> visible(N);
        for(int k=0;k<N;k++){
            V p=city::on(stone[k].p)+up(.055f);
            float hitDistance=0;
            visible[k]=street->clear(p,p+sun*430,hitDistance)?1.f:0.f;
            V uv=(p-sun*(p.y/sun.y)-origin)/sunStep;
            if(!(uv.x>=0&&uv.x<patch-1&&uv.z>=0&&uv.z<patch-1))
                throw std::runtime_error("Solar patch outside street");
            receivers[k]={M+int(uv.z)*patch+int(uv.x),uv.x-int(uv.x),uv.z-int(uv.z),0};
        }
        // Soft penumbra from the static silhouettes. Avoid baking a particular
        // wind pose into the evaporation of the entire shower.
        for(int k=0;k<N;k++){
            float total=0;
            for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
                int x=std::clamp(k%W+i,0,W-1),z=std::clamp(k/W+j,0,H-1);
                total+=visible[z*W+x]*(i?1:2)*(j?1:2);
            }
            receivers[k].open=total/16;
        }
    }
    float through(int k)const{
        auto r=receivers[k];auto p=light.data()+r.index;
        return (p[0]*(1-r.x)+p[1]*r.x)*(1-r.z)+(p[patch]*(1-r.x)+p[patch+1]*r.x)*r.z;
    }
    // Artistic millimetres per weather minute. Diffuse drying continues
    // in shade. Direct drying is limited by clouds, obstructions and altitude.
    static float loss(float cloud,float direct){
        return dt*(.008f+.006f*(1-sat(cloud*.8f))+.062f*direct);
    }

    // Survey once, independent of the weather. Repeated passes compress the
    // bed in two soft bands. Small shifts in steering and old repairs break
    // up the tracks. The same height field controls flow and dry shading.
    void survey(){
        stone.resize(N);flux.resize(N);relief.resize(N);
        float drains[8]{};
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            int k=j*W+i;
            float u=(i+.5f-W*.5f)*cell,v=start+(j+.5f)*cell;
            V p=world(u,v);
            int bay=std::clamp(int(floorf(v/10.4f+.5f)),0,3);
            int shop=bay*2+(u>0);
            float r=fabsf(u),shoulder=r-4.02f;
            float steering=.16f*sinf(v*.313f)+.21f*uneven(v*.18f,1,122);
            float repair=smooth(.16f,.68f,uneven(v*.71f,u*1.3f,72));
            float track=0;
            for(int trip=0;trip<11;trip++){
                float shift=.135f*uneven(v*.32f,float(trip),16);
                float travel=fabsf(u-steering-shift)-.766f-.044f*sinf(float(trip));
                track+=bell(travel/.186f)/11.f;
            }
            track*=fmaxf(.12f,.97f+.35f*uneven(v*.5f,u*.65f,87)-.88f*repair);
            float gutter=bell(shoulder/.264f);
            float crown=3.4f*fmaxf(0,1-r*.25f)+fmaxf(0,shoulder)*2.3f;
            float edge=.5f+.5f*uneven(u*4.7f,v*5.7f,141);
            float patch=4.15f*uneven(u*.78f,v*.617f,64)+1.4f*uneven(u*2.1f,v*1.64f,77);
            // Keep the longitudinal grade of the terrain in millimetres.
            // Remove its smooth crossfall where the two kerbs are levelled.
            V centre=world(0,v);
            float grade=1000*(city::height(centre.x,centre.z)-6);
            float bed=grade+patch+crown-6.5f*track-4.6f*gutter-1.12f*edge;
            relief[k]={(bed-grade)*.001f,track,0,0};
            float outlet=(i==0||i==W-1||j==0||j==H-1)?6.f:0;
            outlet+=gutter*(.085f+1.27f*bell((v-bay*10.4f-2.1f)/.28f));
            float receive=0;
            for(const auto& mark:city::streetContacts)if(mark.kind==Drain){
                V diff=p-mark.p-mark.out*.21f;
                float dist=diff.x*diff.x+diff.z*diff.z;
                if(dist<.55f)receive+=expf(-22*dist);
            }
            // A little water also falls directly from the awning lip.
            receive+=.043f*bell((r-5.246f)/.113f)*(1-smooth(3.28f,3.72f,fabsf(v-bay*10.4f)));
            drains[shop]+=receive;
            stone[k]={bed,edge,outlet,awning(u,v),receive,track,gutter,shop,p};
        }
        for(int k=0;k<N;k++){
            auto& b=stone[k];
            if(!(drains[b.shop]>0))throw std::runtime_error("Roof has no outlet");
            b.receive/=drains[b.shop];
        }
    }
    void startSky(State& s){
        unsigned state=seed;
        auto uniform=[&](){state=1664525u*state+1013904223u;state^=state>>16;return state*(1.f/4294967296.f);};
        wind=10+7*uniform();crosswind=(uniform()-.5f)*1.7f;phase=tau*uniform();
        for(int i=0;i<9;i++){
            auto& p=s.sky[i];
            p.x=124-(i<4?0:i<7?1:2)*288+(uniform()-.5f)*207;
            p.z=(uniform()-.5f)*270;
            float total=vapour*.01f*(4+12*uniform());
            p.v=wind*(.91f+.17f*uniform());p.w=61+84*uniform();p.span=64+66*uniform();
            uniform(); // vertical offset reserved in the concept study
            p.vapour=total*.63f;p.cloud=total*.37f;p.phase=uniform()*tau;
            uniform(); // reserved detail key
            p.lift=.038f+.037f*uniform();
        }
    }
    static float rainRate(const Parcel& p){return fmaxf(0,p.cloud-4.15f)*6.4f;}
    void airMap(State& s){
        for(auto& a:s.air)a.a=a.b=0;
        for(auto& p:s.sky){
            float wx[A],wz[A];
            for(int i=0;i<A;i++){
                float coord=(i-.5f*(A-1))*spacing;
                wx[i]=bell((431+coord*.267f-p.x)*1.157584f/p.w);
                wz[i]=bell((-.263f*(coord+1008)-p.z)*.707107f/p.span);
            }
            float rate=rainRate(p),cloud=sat(p.cloud/9.2f);
            for(int j=0;j<A;j++)for(int i=0;i<A;i++){
                Tile& a=s.air[j*A+i];
                a.a+=cloud*wx[i]*(.42f+.58f*wz[j]);
                a.b+=rate*wz[j]*wx[i]*wx[i];
            }
        }
    }
    void advanceSky(State& s){
        float t=dt*s.tick;
        for(auto& p:s.sky){
            float cooling=p.lift*(.67f+.33f*cosf(.13f*t+p.phase));
            float condense=p.vapour*(1-expf(-cooling*dt))-.0055f*p.cloud*dt;
            p.vapour-=condense;
            p.cloud=fmaxf(0,p.cloud+condense-rainRate(p)*dt/60);
            p.x+=(p.v+1.15f*sinf(.20f*t+phase)+.5f*sinf(.15f*t+p.phase))*dt;
            p.z+=(crosswind+1.95f*cosf(t*.121f+p.phase))*dt;
            p.w+=dt*.25f;
        }
        ++s.tick;airMap(s);
    }
    // Each edge is visited once. At most .244 of the donor can leave on
    // each of its four edges, so parallel updates cannot exhaust a cell.
    template<bool leavesOn>
    void flow(State& s){
        if constexpr(leavesOn)std::fill(drift::lane.flux.begin(),drift::lane.flux.end(),drift::Current{});
        auto link=[&](int i,int j){
            float a=s.road[i].water,b=s.road[j].water;
            if constexpr(!leavesOn)if(a==0&&b==0)return;
            float diff=stone[i].elevation+a-stone[j].elevation-b;
            float h=diff>0?std::min(.244f*a,.205f*diff):-std::min(.244f*b,-.205f*diff);
            flux[i]-=h;flux[j]+=h;
            if constexpr(leavesOn)drift::lane.transfer(i,j,h,j==i+1);
        };
        for(int pass=0;pass<4;pass++){
            std::fill(flux.begin(),flux.end(),0.f);
            for(int j=0;j<H;j++)for(int i=0;i<W;i++){
                int k=j*W+i;
                if(i+1<W)link(k,k+1);
                if(j+1<H)link(k,k+W);
            }
            for(int k=0;k<N;k++)s.road[k].water+=flux[k];
        }
    }
    static float soak(Tile& b,float edge,float dry,float outlet){
        float intake=fminf(b.water,fminf(fmaxf(0,1.10f+.89f*edge-b.pores),(.136f+.21f*edge)*dt));
        b.water-=intake;
        float sink=fminf(b.water,dt*(.012f+.018f*edge+outlet)+dry);
        b.water-=sink;
        float evap=fminf(b.pores+intake,dry*(b.water>.001f?.34f:1.14f));
        // Subtracting a fully emptied store in a different order can leave
        // a negative fraction of an ulp on sheltered stones.
        b.pores=fmaxf(0.f,b.pores+(intake-evap));
        return sink+evap;
    }
    void step(State& s){
        // Coarse reservoirs cover the city. Only the hero street additionally
        // resolves lateral flow, roof catchments and individual drain outlets.
        if(solar){
            float t=s.tick*dt;
            Field front{s.air.data(),nullptr,nullptr,t*wind/.267f,t,seed};
            front.clearing=true;front.painted=paint;front.humidity=vapour*.01f;
            irradiance(front,sun,light.data());
        }
        for(int k=0;k<M;k++){
            auto& b=s.air[k];
            b.water+=b.b*(dt/60);
            float dry=solar?loss(b.a,power*light[k]):dt*(.009f+.026f*(1-sat(b.a*.8f)));
            soak(b,.31f,dry,0);
        }
        for(int k=0;k<N;k++){
            const auto& b=stone[k];
            Tile a=skyCell(s.air.data(),b.p);
            float r=a.b*(dt/60);
            if(solar){
                float direct=power*through(k)*receivers[k].open;
                s.sunMinutes+=direct*(dt/N);
                flux[k]=loss(a.a,direct)*(1-.45f*b.roof);
            }else flux[k]=dt*(.009f+.026f*(1-sat(a.a*.8f)))*(1-.45f*b.roof);
            s.incoming+=r;s.roof[b.shop]+=r*b.roof;
            s.road[k].water+=r*(1-b.roof);
        }
        double out[8];
        for(int i=0;i<8;i++){
            double volume=s.roof[i]*(1-exp(-dt/1.58));
            s.roof[i]-=volume;s.lost+=.57*volume;out[i]=.43*volume;
        }
        for(int k=0;k<N;k++){
            const auto& b=stone[k];auto& q=s.road[k];
            q.water+=float(out[b.shop]*b.receive);
            float outlet=b.outlet;
            if(leaves&&outlet>.10f&&outlet<2.f)
                outlet*=1-.78f*sat(s.litter.trapped[b.shop]);
            s.lost+=soak(q,b.edge,flux[k],outlet);
        }
        if(leaves){
            flow<true>(s);
            drift::lane.move(s.litter,s.road.data(),s.air.data(),s.tick*dt,dt,wind);
        }else flow<false>(s);
        advanceSky(s);
    }
    void reset(unsigned number,int moisture,bool fallen,bool dry=false,bool painted=false,float dusk=0){
        if(number>999999||!number||moisture<0||moisture>160)throw std::runtime_error("Use sky 1..999999, vapour 0..160");
        if(!keys.empty()&&seed==number&&vapour==moisture&&leaves==fallen&&solar==dry&&
           (!dry||(paint==painted&&cue==dusk)))return;
        solar=dry;paint=painted;
        leaves=fallen;
        seed=number;vapour=moisture;sampled=-1;
        if(stone.empty())survey();
        if(solar)surveySun(dusk);
        low=State{};
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            int k=j*W+i;
            low.road[k].a=(stone[k+(i<W-1)].elevation-stone[k-(i>0)].elevation)/250;
            low.road[k].b=(stone[k+(j<H-1)*W].elevation-stone[k-(j>0)*W].elevation)/250;
        }
        if(leaves)drift::lane.scatter(low.litter,seed);
        startSky(low);airMap(low);keys.clear();keys.push_back(low);
        high=low;step(high);
    }
    void seek(float minute){
        float target=std::clamp(minute,0.f,duration);
        if(sampled==target)return;
        int tick=std::min(ticks-1,int(target/dt));
        int saved=std::min(tick/interval,int(keys.size())-1);
        if(low.tick>tick||keys[saved].tick>low.tick){
            low=keys[saved];high=low;step(high);
        }
        while(low.tick<tick){
            low=high;
            if(low.tick==int(keys.size())*interval)keys.push_back(low);
            step(high);
        }
        float frac=target/dt-tick;
        for(int k=0;k<M;k++)view.air[k]=blend(low.air[k],high.air[k],frac);
        for(int k=0;k<N;k++)view.road[k]=blend(low.road[k],high.road[k],frac);
        for(int i=0;i<8;i++)view.roof[i]=low.roof[i]+(high.roof[i]-low.roof[i])*frac;
        sampled=target;
    }
};
inline Solver model;
} // namespace rain
#include "forecast.hpp"
namespace rain {

inline bool active=false,bound=false;
inline float fixedMinute=-1;
inline bool detailed=false;
inline float uploadedMinute=-1;
inline bool clearing=false,painted=false;
inline int night=0;
inline int cloudLight=2;
inline astro::Epoch skyClock{};
inline bool seasonal(){return skyClock.living&&!skyClock.hold;}
inline int windMode=squall::Natural;
inline squall::Flow windField(){
    if(previousTown||windMode==squall::Repeat)return squall::loop;
    if(!active)return {nullptr,windMode,.86f,14.f,.18f};
    const auto& air=seasonal()?forecast::sky.exposed.water.air:model.view.air;
    return {air.data(),windMode,model.phase,model.wind,.14f-model.crosswind/model.wind};
}
inline void setWind(int mode){
    if(windMode==mode)return;
    windMode=mode;uploadedMinute=-1;
}
inline void enable(unsigned seed=1450,int moisture=100,bool fallen=false,bool spray=false,bool light=false,
                   bool art=false,bool dry=false,float dusk=0,int stars=0,int clouds=2,astro::Epoch observation={}){
    if(stars<0||stars>3||(stars&&!light))throw std::runtime_error("Invalid stellar mode");
    if(clouds<0||clouds>2)throw std::runtime_error("Invalid night cloud lighting");
    if(observation.era&&!observation.valid())throw std::runtime_error("Invalid observing time");
    if((art||dry)&&!light)throw std::runtime_error("Solar weather requires the volume");
    model.reset(seed,moisture,fallen,dry,art,observation.cycle?1.f:dusk);
    night=stars;cloudLight=clouds;active=true;clearing=light;painted=art;detailed=spray;uploadedMinute=-1;
    skyClock=observation;
}
inline void upload(float clock,float dusk=0,FocusFrame* focus=nullptr){
    static float lastExposure=-1;
    static Field scene{};
    if(active){
        astro::setDial(night&&skyClock.era?astro::dial(skyClock):astro::Dial{});
        if(skyClock.cycle)dusk=1; // v028 cue for the optional short exposure and leaf positions.
        // A cue is held for the whole take. Lighting changes invalidate the
        // stored history, while camera changes and repeated samples do not.
        if(model.solar&&model.cue!=dusk){
            model.reset(model.seed,model.vapour,model.leaves,true,painted,dusk);
            uploadedMinute=-1;
        }
        float t=std::clamp(fixedMinute>=0?fixedMinute:clock,0.f,duration);
        const bool days=seasonal();
        static bool lastDays=false;
        bool update=!bound||uploadedMinute!=t||model.sampled!=t||days!=lastDays||
            (days&&(forecast::sky.pending()||forecast::sky.sample!=forecast::time(skyClock)));
        if(!update&&(!detailed||lastExposure==clock))return;
        if(update){
            model.seek(t);
            const auto* series=days?&forecast::sky.seek(skyClock,
                {model.seed,model.vapour,t,painted,model.solar,t*model.wind/.267f},focus):nullptr;
            const auto& water=series?series->water:model.view;
            scene={water.air.data(),water.road.data(),model.relief.data(),t*model.wind/.267f,t,model.seed};
            V post=city::infirmaryLamp;
            scene.postX=post.x;scene.postY=post.y;scene.postZ=post.z;scene.mist=series?series->mist:.78f;
            scene.calendar=days;
            lastDays=days;
            for(const auto& mark:city::streetContacts)if(mark.kind==Drain){
                V p=mark.p;
                float u=across(p),v=alongStreet(p);
                if(v<start||v>start+cell*H||fabsf(u)>7.25f)continue;
                int shop=std::clamp(int(floorf(v/10.4f+.5f)),0,3)*2+(u>0);
                if(scene.count>=int(std::size(scene.pipe)))throw std::runtime_error("More outlets than the hero block");
                scene.pipe[scene.count++]={p.x,p.y,p.z,mark.out.x,mark.out.z,float(water.roof[shop])*.0041f};
            }
            scene.clearing=clearing;scene.painted=painted;scene.humidity=series?series->humidity:model.vapour*.01f;
            scene.night=night;scene.cloudLight=cloudLight;
            if(night)nocturne::prepare(city::properties.data(),int(city::properties.size()),
                                       street->lamps.data(),int(street->lamps.size()));
            setStorm(scene);
            if(model.leaves)drift::lane.draw(model.low.litter,model.high.litter,t/dt-model.low.tick,t,water.road.data(),days);
            else setDrift(nullptr,0,nullptr,0);
            uploadedMinute=t;
        }
        squall::current=windField();
        if(detailed)eaves::shower.expose(scene,days?forecast::sky.exposed.water.roof:model.view.roof,clock);
        else setDrops({},0,0);
        lastExposure=clock;
    }else if(bound){astro::setDial({});setStorm({});setDrift(nullptr,0,nullptr,0);setDrops({},0,0);}
    if(!active)squall::current=windField();
    bound=active;
}

// A favourite is a versioned replay recipe. Decimal precision round-trips
// the camera, the weather clock and the independent wind/water clock.
struct Take {
    unsigned seed;
    int moisture;
    float minute,time,dusk;
    Camera camera;
    bool leaves=false;
    bool spray=false;
    bool light=false;
    bool art=false,dry=false;
    int stars=0;
    int clouds=2; // v024 sky, moonless silhouette, light from the town
    astro::Epoch observation{};
    int wind=squall::Natural;
    void start()const{setWind(wind);enable(seed,moisture,leaves,spray,light,art,dry,dusk,stars,clouds,observation);}
    void write(const std::filesystem::path& path)const{
        if(std::filesystem::exists(path))throw std::runtime_error("Choose a new weather file");
        std::ofstream out(path);
        // Keep the original take payload, including all its optional sky
        // fields. Unwrapped files retain their original six-second motion.
        if(wind!=squall::Repeat)out<<"ASTRAFORA_RAIN_033 "<<wind<<" ";
        out<<std::setprecision(9)<<(stars&&observation.era?observation.bakery?"ASTRAFORA_RAIN_030 ":observation.living?"ASTRAFORA_RAIN_029 ":observation.cycle?"ASTRAFORA_RAIN_028 ":(observation.fine?"ASTRAFORA_RAIN_027 ":"ASTRAFORA_RAIN_026 "):stars&&clouds?"ASTRAFORA_RAIN_025 ":stars?"ASTRAFORA_RAIN_024 ":art||dry?"ASTRAFORA_RAIN_023 ":light?"ASTRAFORA_RAIN_022 ":spray?"ASTRAFORA_RAIN_021 ":leaves?"ASTRAFORA_RAIN_020 ":"ASTRAFORA_RAIN_019 ")<<seed<<" "<<moisture<<" "<<minute<<" "<<time<<" "<<dusk;
        for(V p:{camera.eye,camera.look})out<<" "<<p.x<<" "<<p.y<<" "<<p.z;
        out<<" "<<camera.fov;
        if(light)out<<" "<<int(leaves)<<" "<<int(spray);
        else if(spray)out<<" "<<int(leaves);
        if(stars||art||dry)out<<" "<<int(art)<<" "<<int(dry);
        if(stars)out<<" "<<stars;
        if(stars&&(clouds||observation.era))out<<" "<<clouds;
        if(stars&&observation.era)out<<std::setprecision(17)<<" "<<observation.day<<" "<<observation.hour<<" "<<observation.era<<" "<<observation.guide;
        if(observation.living)out<<" "<<int(observation.hold);
        out<<"\n";out.close();
        if(!out)throw std::runtime_error("Could not save weather");
    }
    static Take read(const std::filesystem::path& path){
        Take t{};std::ifstream in(path);std::string version,extra;
        in>>version;
        if(version=="ASTRAFORA_RAIN_033"){
            if(!(in>>t.wind>>version)||t.wind<0||t.wind>=squall::Repeat)
                throw std::runtime_error("Invalid wind mode");
        }else t.wind=squall::Repeat;
        in>>t.seed>>t.moisture>>t.minute>>t.time>>t.dusk;
        auto& c=t.camera;
        in>>c.eye.x>>c.eye.y>>c.eye.z>>c.look.x>>c.look.y>>c.look.z>>c.fov;
        t.leaves=version=="ASTRAFORA_RAIN_020";
        t.spray=version=="ASTRAFORA_RAIN_021";
        t.observation.bakery=version=="ASTRAFORA_RAIN_030";
        t.observation.living=t.observation.bakery||version=="ASTRAFORA_RAIN_029";
        t.observation.cycle=t.observation.living||version=="ASTRAFORA_RAIN_028";
        bool fine=t.observation.cycle||version=="ASTRAFORA_RAIN_027";
        bool dated=fine||version=="ASTRAFORA_RAIN_026";
        bool nightCloud=dated||version=="ASTRAFORA_RAIN_025";
        bool stellar=nightCloud||version=="ASTRAFORA_RAIN_024";
        bool latest=stellar||version=="ASTRAFORA_RAIN_023";
        t.light=latest||version=="ASTRAFORA_RAIN_022";
        if(t.light)in>>t.leaves>>t.spray;
        else if(t.spray)in>>t.leaves;
        if(latest)in>>t.art>>t.dry;
        if(stellar&&(!(in>>t.stars)||t.stars<1||t.stars>3))throw std::runtime_error("Invalid stellar take");
        if(stellar&&!nightCloud)t.clouds=0;
        if(nightCloud&&(!(in>>t.clouds)||t.clouds<(dated?0:1)||t.clouds>2))throw std::runtime_error("Invalid night cloud take");
        auto& a=t.observation;
        if(dated)a.fine=fine;
        if(dated&&(!(in>>a.day>>a.hour>>a.era>>a.guide)||!a.valid()))throw std::runtime_error("Invalid sky date");
        if(a.living&&(!(in>>a.hold)||!a.valid()))throw std::runtime_error("Invalid weather calendar");
        if(!in||(!t.light&&!t.spray&&!t.leaves&&version!="ASTRAFORA_RAIN_019")||!t.seed||t.seed>999999||t.moisture<0||t.moisture>160||
           !(t.minute>=0&&t.minute<=duration&&t.time>=0&&t.time<1.e6f&&t.dusk>=0&&t.dusk<=1&&
             c.fov>=10&&c.fov<=100&&len(c.eye)<1.e5f&&len(c.look)<1.e5f&&len(c.eye-c.look)>.001f)||(in>>extra))
            throw std::runtime_error("Invalid Astrafora weather file");
        return t;
    }
};
} // namespace rain
#include "baking.hpp"
squall::Flow weatherAt(float time,float dusk,FocusFrame* focus){
    rain::upload(time,dusk,focus);
    const auto& t=rain::skyClock;
    auto& flow=squall::current;
    float breeze=flow.mode==squall::Repeat?rain::model.wind/14.f:
        .12f+1.14f*flow.power(city::S::bakery,time,1.35f);
    bake::publish(rain::active&&rain::night&&t.bakery?
        bake::sample(t.day,t.hour,breeze):bake::Frame{});
    return flow;
}
