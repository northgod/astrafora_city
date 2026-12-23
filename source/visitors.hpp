#pragma once
// The date decides the one breach in the city. Camera motion, the animation
// clock, and changes to the keeper's monthly ledger cannot draw another lot.
namespace city::visitors {
enum Kind {Stickle,Bleak,Wels};
struct Pool {
    V p,d;
    int gauge;
    float depth,rest;
    V at(float x,float y,float z)const{return p+d*x+up(y)+rightOf(d)*z;}
};
struct Animal {
    Kind kind;
    int site,rank;
    float size;
    V home;
};
inline std::vector<Pool> pools;
inline std::vector<Animal> animals;
inline bool bare=false;
inline void appendCentres(std::vector<V>& centres){
    if(!bare)for(const auto& pool:pools)centres.push_back(pool.p);
}
constexpr int muscles=8;
constexpr float joint[muscles+1]={0,.098f,.191f,.34f,.497f,.65f,.768f,.86f,1};
struct Draw {int site;int second;unsigned seed;};
struct Moment {int site=-1,day=0;float age=-72000;};
inline double speed=1;
inline Draw drawFor(int day){
    unsigned key=scramble(unsigned(day)*0x87071u+0xab84c5u);
    int n=int(pools.size());
    // A morning or evening excursion. Longer summer days shift both ends.
    float sunset=18+2.21f*sinf(float(fmod(day,365.2422)*6.283185307/365.2422));
    float prime=(key>>14)%4==1?24-sunset:sunset;
    float hour=prime+1.38f*(rnd(key)-.5f);
    return {n?int(key%unsigned(n)):-1,int(hour*3600+.5f),key};
}
inline Moment phase(double date,double hour,double scale){
    int day=int(floor(date));
    auto cue=drawFor(day);
    return {cue.site,day,float((hour*3600.-cue.second)/scale)};
}
inline Moment now(){
    auto& e=rain::skyClock;
    return bare||!rain::active||!e.cycle||!rain::night||pools.empty()?Moment{}:phase(e.day,e.hour,speed);
}
inline feedingRun::Strike strike(Moment a){
    auto& site=pools[a.site];
    return {site.p,-site.d,site.d*.19f,a.age,2.58f,drawFor(a.day).seed};
}
inline float oxygen(int gauge){
    auto& book=riverbed::fishery::logbook;
    return gauge<0||book.empty()?1.f:book[riverbed::page.load()][gauge].water.upper;
}
struct Bend {
    Pose link[muscles];
    void swim(const Animal& a,float time,Moment hunt){
        auto& b=pools[a.site];
        V D=b.d,L=rightOf(D);
        int k=a.rank;
        float s=float(k)*2.39996f+.73f*a.site;
        float age=hunt.site==a.site?hunt.age:-999;
        float yaw=0,pitch=0,roll=0,beat=0,swing=0,curve=0,pitchTip=0;
        V nose=a.home;
        bool absent=false;
        if(a.kind==Wels){
            // A broad, still head precedes a long supple tail. The nose
            // runs forward out of cover before rising, then circles back
            // below the surface. Delay both bends down the spine.
            float t=age;
            float surge=smooth(-2.55f,-.17f,t)*smooth(2.37f,.32f,t);
            float upstroke=smooth(-1.56f,.018f,t)*smooth(.97f,.025f,t);
            float dash=smooth(-2.79f,-.41f,t)*smooth(1.61f,.32f,t);
            float turn=smooth(.51f,4.84f,t);
            float run=smooth(-2.78f,-.07f,t);
            float coast=smooth(-.14f,.86f,t);
            float back=smooth(3.58f,6.3f,t);
            float x=.97f*(1-run)-.91f*coast+2.47f*smooth(1.58f,3.78f,t)-.59f*back;
            float z=-1.22f*smooth(.51f,2.26f,t)*smooth(4.84f,3.17f,t);
            float quiet=1-smooth(-3.f,-2.36f,t)*smooth(6.83f,5.09f,t);
            float y=-b.rest+upstroke*(b.rest+.041f)+.31f*surge*(1-upstroke)+.26f*(1-quiet)*(1-upstroke);
            nose=b.at(x+.044f*quiet*sinf(.58f*time+s),y+.018f*quiet*sinf(1.22f*time),z+.035f*quiet*sinf(.67f*time+s));
            auto spin=[](float u){
                return .5f*pi*(smooth(.55f,1.36f,u)+smooth(1.68f,2.3f,u)+
                              smooth(3.05f,3.92f,u)+smooth(4.03f,4.88f,u));
            };
            yaw=spin(t)+.069f*quiet*sinf(.93f*time+s);
            curve=spin(t-.48f)-spin(t);
            pitch=-.92f*smooth(-1.88f,-.29f,t)*smooth(.38f,.02f,t)
                  +.74f*smooth(.04f,.41f,t)*smooth(1.05f,.53f,t);
            pitchTip=-.68f*smooth(-.98f,-.27f,t)*smooth(.60f,.19f,t)-pitch*.72f;
            roll=.38f*dash*sinf(t*5.2f+.63f)-.18f*sinf(tau*turn);
            beat=2.17f*time+s+8.34f*smooth(-1.86f,.42f,t)+7.56f*turn;
            swing=.147f+.33f*dash+.093f*sinf(pi*turn);
        }else if(a.kind==Bleak){
            float activity=oxygen(b.gauge);
            absent=k>3+int(7*activity);
            // Each file turns slightly after its leader. There is no
            // per-frame random walk: the same overhead cut can be repeated.
            float at=time-.074f*k;
            float orbit=.93f*at+.235f*sinf(at*1.83f)+.49f*a.site;
            float scatter=smooth(-.42f-.019f*k,.064f,age)*smooth(3.74f,.47f,age);
            float split=k%2?1.f:-1.f;
            float spread=split*(.84f+.39f*cosf(1.32f*k));
            float x=-.078f+.54f*sinf(orbit)+.179f*(k/3-1)+.044f*sinf(3.73f*time+s);
            float z=.22f*cosf(orbit)+.129f*(k%3-1)+.028f*cosf(2.19f*time+s);
            float y=-.158f-.041f*(k%4)+.035f*sinf(time*2.23f+s);
            nose=b.at(x-.43f*scatter,y+.065f*scatter,z+spread*scatter);
            float shift=smooth(-1.17f,-.4f,age)*smooth(3.93f,1.2f,age);
            nose=mix(nose,b.at(-.37f*scatter-.12f*(k/3),y+.075f*scatter,
                       split*(.11f+.09f*(k%3))+spread*scatter),shift);
            yaw=atan2f(.22f*sinf(orbit),-.54f*cosf(orbit));
            float bolt=smooth(-.48f,-.24f,age)*smooth(.48f,.11f,age);
            yaw+=atan2f(sinf(-split*1.09f-yaw),cosf(-split*1.09f-yaw))*bolt;
            pitch=.12f*cosf(2*time+s);
            roll=.42f*sinf(orbit*2.1f+.11f*k)+bolt*.44f*split;
            beat=16.7f*time+s+5*scatter;
            swing=.22f+.11f*bolt+.1f*sinf(time*3+s);
        }else{
            float at=time*1.17f+s;
            float dart=smooth(-.81f,.14f,sinf(at));
            float drift=sinf(at*.69f);
            nose=a.home+D*(.11f*(dart-.5f)+.018f*drift)+L*(.038f*drift)+up(.023f*cosf(at*1.9f));
            yaw=.21f+.5f*drift+.58f*dart;
            pitch=.24f*sinf(at*1.25f);
            roll=.19f*sinf(2*at);
            beat=25*time+s+2*dart;
            swing=.128f+.27f*(1-fabsf(2*dart-1));
        }
        V A=D*cosf(yaw)+L*sinf(yaw),B=rightOf(A);
        V across=B*cosf(roll)+up(sinf(roll)),rise=up(cosf(roll))-B*sinf(roll);
        V dorsal=rise*cosf(pitch)-A*sinf(pitch);
        V last=nose;
        for(int j=0;j<muscles;j++){
            float u=.5f*(joint[j]+joint[j+1]);
            float h=pitch+u*pitchTip;
            float y=curve*u+swing*u*u*sinf(beat-5.72f*u);
            V dir=(A*cosf(y)+across*sinf(y))*cosf(h)+rise*sinf(h);
            V pivot=a.home+D*(joint[j]*a.size);
            link[j]={pivot,last-pivot,dir*D.x+across*L.x,dorsal,dir*D.z+across*L.z};
            link[j].hidden=absent;
            last+=dir*((joint[j+1]-joint[j])*a.size);
        }
    }
};
inline Pose motion(const Mesh::Hand& h,float t){
    static Bend fish;
    if(int(h.period)==0)fish.swim(animals[int(h.initial)],t,now());
    return fish.link[int(h.period)];
}
}
extern "C" double fishMoment(){
    auto a=city::visitors::now();
    return a.site<0?-1.:double(a.day)*100000.+a.age;
}
