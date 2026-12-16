#pragma once
// The long exposure advances on the same unwrapped calendar as the moon.
// Six-minute knots keep runoff independent of the viewer's playback speed.
// Atmospheric cells, rain shadows and the surveyed road are in world space.
namespace rain {
namespace forecast {
using Tick=long long;
constexpr int stride=110; // eleven hours, deliberately out of step with the civil day
constexpr float minutes=6, hours=.1f;
inline Tick divide(Tick n,Tick by){return n/by-(n%by<0);}
inline double time(const astro::Epoch& sky){
    return ((sky.day-astro::fullDate)*24.+sky.hour+1.25)*10.;
}
inline astro::Epoch date(Tick k){
    astro::Epoch sky{astro::fullDate,0,1,0,true,true,true};
    sky.advance(k/10.-1.25);
    return sky;
}
inline float roll(unsigned seed,Tick n,unsigned salt){
    return (scramble(seed*0x2c1b3c6du^unsigned(n)*0x9e3779b9u^salt)>>8)*5.96046448e-8f;
}
inline bool clear(unsigned seed,Tick n){
    // One guaranteed long dry interval in every three, with a different
    // position in each group. Other passages may also be dry.
    Tick group=divide(n,3);
    return n-3*group==scramble(seed^unsigned(group))%3||roll(seed,n,7)<.35f;
}
struct Snapshot {
    State water;
    float humidity=0,mist=0;
    bool wet=false;
};
struct Passage {
    unsigned seed;
    int moisture;
    float minute;
    bool painted,solar;
    float drift;
    bool operator==(const Passage& b)const{
        return seed==b.seed&&moisture==b.moisture&&minute==b.minute&&
               painted==b.painted&&solar==b.solar&&drift==b.drift;
    }
    void clouds(Snapshot& f,Tick k)const{
        Tick n=divide(k,stride);
        float t=float(k-n*stride)*hours;
        auto random=[&](unsigned key){return roll(seed,n,key);};
        auto ambient=[&](unsigned key){
            float u=t/11.f;
            return random(key)+(roll(seed,n+1,key)-random(key))*smooth(0,1,u);
        };
        float vapour=moisture/64.f;
        float centre=5.5f+4*(random(8)-.5f);
        float width=.94f+.83f*random(9);
        float load=clear(seed,n)?0.f:(4.7f+6.6f*random(10))*vapour;
        float cloud=load>0?1.82f:.22f*random(12);
        float base=(.035f+.39f*ambient(13))*vapour;
        // The front reaches the west bank first. Both tails vanish before
        // the next slot even at the far corners of the forecast grid.
        float skew=(random(11)-.5f)*.46f;
        float centreSpan=t-centre;
        float surge=1-smooth(.12f,3.08f,fabsf(centreSpan));
        f.humidity=moisture*.01f*(.64f+.71f*ambient(15)+.43f*cloud*surge);
        f.mist=.24f+.42f*ambient(19);
        for(int j=0;j<A;j++){
            float z=(j-.5f*(A-1))/A;
            float band=skew*z+.095f*sinf(z*9+random(17)*6);
            float weight=.82f+.18f*cosf(z*6+random(18)*6);
            for(int i=0;i<A;i++){
                float x=(i-.5f*(A-1))/A;
                float d=fabsf(centreSpan-1.35f*x-band);
                auto& tile=f.water.air[j*A+i];
                tile.a=base+cloud*vapour*(1-smooth(.23f,width+.68f,d));
                tile.b=load*weight*(1-smooth(.03f,width,d));
            }
        }
    }
};
// A roof retains part of each six-minute fall. Only water that actually
// reached a drain reappears at its foot. Excess above the basin lip runs off.
inline void store(Tile& q,float rain,float edge,float evaporation,float drain,float cap){
    float water=q.water+rain;
    float uptake=fminf(water,fminf(.69f+.32f*edge,fmaxf(0,1.1f+.89f*edge-q.pores)));
    water-=uptake;
    q.water=fminf(cap,fmaxf(0,water-minutes*(drain+evaporation)));
    q.pores=fmaxf(0,q.pores+uptake-minutes*evaporation*(q.water>.001f?.35f:1.f));
}
struct Calendar {
    Passage recipe{};
    Tick index=0;
    Snapshot lower,upper,exposed;
    bool ready=false;
    double sample=-1.e30;
    static float direct(const Passage& key,Snapshot& frame,Tick k,astro::Orbit& sky){
        sky=astro::orbit(date(k));
        if(!key.solar||sky.sun.y<.055f)return 0;
        Field scene{frame.water.air.data(),nullptr,nullptr,key.drift+sky.drift,key.minute,key.seed};
        scene.clearing=true;scene.calendar=true;scene.painted=key.painted;
        scene.humidity=frame.humidity*(1+sky.weather);
        irradiance(scene,sky.source(),model.light.data());
        return sat(sky.sun.y/.73f)*sky.beam;
    }
    void step(){
        auto& a=lower.water;
        auto& b=upper.water;
        recipe.clouds(upper,index+1);
        // A completely dry interval needs no rays, runoff or leaf simulation.
        if(!lower.wet&&
            std::none_of(a.air.begin(),a.air.end(),[](Tile q){return q.b>0;})){
            upper.wet=false;
            for(auto& q:b.air)q.pores=q.water=0;
            b.road=model.keys.front().road; // retain both derivatives even when jumping into dry weather
            std::fill_n(b.roof,8,0.);
            return;
        }
        astro::Orbit sun{};
        float power=direct(recipe,lower,index,sun);
        auto evaporation=[&](float cloud,float light){
            return .0051f+.002f*(1-sat(cloud))+.014f*sat(sun.sun.y)*(1-sat(cloud*.42f))+.053f*power*light;
        };
        float maxWet=0;
        for(int k=0;k<M;k++){
            const auto& q=a.air[k];auto& r=b.air[k];
            r.pores=q.pores;r.water=q.water;
            store(r,q.b*hours,.31f,evaporation(q.a,power>0?model.light[k]:0),.043f,5.8f);
            maxWet=fmaxf(maxWet,r.water+r.pores);
        }
        Tile air=skyCell(a.air.data(),world(0,14));
        float rain=air.b*hours;
        double collected[8]={},out[8];
        for(int k=0;k<N;k++)collected[model.stone[k].shop]+=model.stone[k].roof*rain;
        for(int j=0;j<8;j++){
            double water=a.roof[j]+collected[j];
            b.roof[j]=water*.13;
            if(b.roof[j]<.0001)b.roof[j]=0;
            out[j]=(water-b.roof[j])*.43;
            if(b.roof[j]>0)maxWet=1;
        }
        // Sub-cell evaporation uses the actual volume's projected sunlight.
        // Two rows of facades form a cheap directional horizon for the canyon.
        float slope=dot(sun.sun.vector(),V(.962689f,0,-.270610f))/fmaxf(.055f,sun.sun.y);
        V beam=sun.source(),anchorPoint=anchor(beam);
        for(int k=0;k<N;k++){
            const auto& st=model.stone[k];auto& q=b.road[k];
            q=a.road[k];
            float directLight=0;
            if(power>0){
                V p=st.p-beam*(6.f/beam.y)-anchorPoint;
                float u=(k%W+.5f-W*.5f)*cell;
                float open=1-smooth(6.7f,7.65f,fabsf(u+5.3f*slope));
                int x=std::clamp(int(p.x/sunStep+.5f),0,patch-1);
                int z=std::clamp(int(p.z/sunStep+.5f),0,patch-1);
                directLight=open*model.light[M+z*patch+x];
            }
            float dry=evaporation(air.a,directLight);
            dry=.0051f+(dry-.0051f)*(1-.82f*st.roof);
            float feed=rain*(1-st.roof)+float(out[st.shop]*st.receive);
            // Below the lip of a compacted wheel rut only slow seepage
            // remains. Above it loose stones drain at the usual rate.
            float pocket=smooth(.19f,.78f,st.track);
            float leak=.043f-.037f*pocket;
            store(q,feed,st.edge,dry,.32f*st.outlet+leak,1.8f+3.1f*st.track+.88f*st.gutter);
            q.water-=fminf(fmaxf(0,q.water-1.95f),minutes*.037f*pocket);
            maxWet=fmaxf(maxWet,q.water+q.pores);
        }
        // In settled pools the remaining water is below the outlet lip.
        // Resolve lateral flow only while the roofs or the sky feed the ruts.
        if(rain>0||*std::max_element(out,out+8)>.0001){
            model.flow<false>(b);
            for(auto& q:b.road)q.water=fminf(q.water,5.8f);
        }
        upper.wet=maxWet>0;
    }
    void begin(Tick next){
        index=next;lower.wet=false;
        for(auto& q:lower.water.air)q={};
        const auto& bed=model.keys.front().road;
        lower.water.road=bed;
        std::fill_n(lower.water.roof,8,0.);
        recipe.clouds(lower,index);
        step();ready=true;
    }
    const Snapshot& seek(const astro::Epoch& epoch,const Passage& key){
        double t=time(epoch);
        Tick now=Tick(std::floor(t));
        if(!ready||!(recipe==key)||now<index||now>index+stride){
            recipe=key;
            // In shade allow 3.85/.0481 + 1.95/.0111 minutes for the
            // deepest rut, then 1.99/.0051 for pores. The front has a dry
            // tail before the next 660-minute break, even with roof runoff.
            Tick n=divide(now,stride);
            while(key.moisture&&!clear(key.seed,n-1))--n;
            begin(n*stride);
        }
        while(index<now){std::swap(lower,upper);++index;step();}
        float f=float(t-now);
        auto& a=lower.water;auto& b=upper.water;auto& v=exposed.water;
        for(int k=0;k<M;k++)v.air[k]=blend(a.air[k],b.air[k],f);
        for(int k=0;k<N;k++)v.road[k]=blend(a.road[k],b.road[k],f);
        for(int i=0;i<8;i++)v.roof[i]=a.roof[i]+(b.roof[i]-a.roof[i])*f;
        exposed.humidity=lower.humidity+(upper.humidity-lower.humidity)*f;
        auto canal=skyCell(v.air.data(),V(-44,0,-5));
        exposed.mist=lower.mist+(upper.mist-lower.mist)*f+.80f*sat(canal.pores*.8f+canal.water*.5f);
        sample=t;
        return exposed;
    }
};
inline Calendar sky;
} // namespace forecast
} // namespace rain
