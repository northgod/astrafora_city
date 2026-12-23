#pragma once
// E1730 N-508 is the meeting of the commercial cut and the reedy creek.
// Set the chamber well out of that junction. +x is seaward, +z the watch bank.
namespace eastlock {
inline bool bare=false;
const V X=unit(E*119-N*30),Z=rightOf(X),o=world(1730,-508)+X*48+Z*1.45f;
inline V point(V p){return o+X*p.x+up(p.y)+Z*p.z;}
inline V local(V p){V q=p-o;return {dot(q,X),q.y,dot(q,Z)};}
using lockWater::half;using lockWater::start;using lockWater::end;
using lockWater::inlet;using lockWater::outlet;
constexpr float cityLevel=-.23f,datum=-.65f,heel=17.5f,mitre=2.10f;
constexpr float apron=10.3f,bed=-4.10f;
inline float seam(float z){return -mitre*sat(1-fabsf(z)/half);}
inline bool channel(V p){return p.x>=start&&p.x<=end&&fabsf(p.z)<=half;}
inline bool beside(V p){return !bare&&sq(p-o)<85*85;}
struct State {
    float sea,level,inGate,outGate,boat,velocity,flow,lift,roll;
    bool outward;
    float surface(V p)const{
        float x=p.x-seam(p.z);
        if(x< -heel)return cityLevel;
        if(x<=heel)return level;
        return sea;
    }
    V jet(float s)const{return {outward?outlet:inlet,outward?sea:level,s*(half-.38f)};}
};
// Art direction: a replayable two-way lighter service. Clock time sets the
// tidal head independently of film time. Both gates interlock for each lift.
inline State sample(float t,float hour){
    float phase=fmodf(t,120.f);if(phase<0)phase+=120;
    bool out=phase<=60;
    float u=out?phase:120-phase,fill=smooth(24,35,u);
    float sea=datum+.28f*cosf((hour-14)*(tau/12));
    float a=sat(u/16),b=sat((u-42)/16);
    float v=12*(a*(1-a)+b*(1-b))*(out?1:-1);
    float lift=smooth(23.3f,25.5f,u)*(1-smooth(33.5f,35.7f,u));
    return {sea,cityLevel+(sea-cityLevel)*fill,1-smooth(18,23,u),smooth(36,41,u),
        32*(smooth(0,16,u)+smooth(42,58,u)-1),v,
        4*fill*(1-fill)*sqrtf((cityLevel-sea)/.70f),lift,.009f*sinf(41*tau*phase/120),out};
}
inline State live=sample(0,8);
enum Drive {innerDoor=-4710,outerDoor,barge,basin,tide,paddle,windlass};
inline bool active(int id){return id>=innerDoor&&id<=windlass;}
inline Pose motion(const Mesh::Hand& h,const State& s){
    Pose p{h.hub,{},side(),up(),along()};
    float angle=0;
    switch(h.door){
    case innerDoor:case outerDoor:
        angle=h.initial*atan2f(half,mitre)*(h.door==innerDoor?s.inGate:s.outGate);break;
    case barge:
        p.offset=X*s.boat+up(s.level+s.roll*1.65f);angle=s.roll;break;
    case basin:p.offset=up(s.level-cityLevel);break;
    case tide:{
        // Fade the tidal excursion into the surveyed reach over the last 20 m.
        float x=local(h.hub).x,d=s.sea-datum;
        p.offset=up(d*sat((end-x)/20));
        if(x>40){p.x.y=-X.x*d/20;p.z.y=-X.z*d/20;}
        break;}
    case paddle:case windlass:
        if((h.initial>0)==s.outward){
            if(h.door==paddle)p.offset=up(.73f*s.lift);
            else angle=s.lift*tau*1.24f;
        }
        break;
    }
    if(angle!=0){p.x=turn(p.x,h.normal,angle);p.y=turn(p.y,h.normal,angle);p.z=turn(p.z,h.normal,angle);}
    return p;
}
// Clip only the water skin. Keep the original height survey available for
// shoreline queries and splice the two approach ends back into that survey.
inline bool carve(Mesh& mesh,V a,V b,V c,Paint m){
    if(sq(a-o)>130*130&&sq(b-o)>130*130&&sq(c-o)>130*130)return false;
    V in[8]={a,b,c},keep[8],outside[8];
    int n=3;
    V axes[]={X,-X,Z,-Z};float limits[]={end,-start,apron,apron};
    for(int j=0;j<4;j++)
        if(dot(a-o,axes[j])>limits[j]&&dot(b-o,axes[j])>limits[j]&&dot(c-o,axes[j])>limits[j])return false;
    for(int j=0;j<4&&n>=3;j++){
        int k=0,d=0;
        for(int i=0;i<n;i++){
            V p=in[i],q=in[(i+1)%n];
            float f=dot(p-o,axes[j])-limits[j],g=dot(q-o,axes[j])-limits[j];
            if(f<=0)keep[k++]=p;
            if(f>=0)outside[d++]=p;
            if(f*g<0)keep[k++]=outside[d++]=mix(p,q,f/(f-g));
        }
        for(int i=2;i<d;i++)
            if(len(cross(outside[i-1]-outside[0],outside[i]-outside[0]))>1e-5f)
                mesh.triangle(outside[0],outside[i-1],outside[i],m);
        n=k;for(int i=0;i<n;i++)in[i]=keep[i];
    }
    return true;
}
inline float immersion(V p){
    float h=live.surface(p);
    if(p.x< -39||p.x>40){
        float original;
        if(island.surface(point(p),original)>=256){
            float w=p.x< -39?sat((-39-p.x)/3):sat((p.x-40)/20);
            h+=(original-h)*w;
        }
    }
    return p.y>=bed&&p.y<h?h-p.y:0;
}
}
