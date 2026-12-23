#pragma once
// White clock tower: metres east, above the civic terrace and north.
// Keep the survey origin under the crossing, including in the mesh export.
namespace meridian {
constexpr float dialHeight=105,top=218,bellHeight=135,gate=5.6f;
constexpr int clapper=-67,beatTicks=181; // hundredths of a second at real time
constexpr float beat=beatTicks*.01f,stroke=.479f;
inline int chimes(int hour){return hour%12?hour%12:12;}
inline float swing(float hour){
    if(hour<0)return 0;
    int h=int(floorf(hour));
    float t=(hour-h)*3600;
    // The rope takes the tongue up to the lip before the hour. Subsequent
    // strokes alternate sides. The last return settles without striking.
    if(t>3599.08f)return stroke*smooth(3599.08f,3600.f,t);
    int last=chimes(h)-1;
    float tail=t-beat*last;
    if(tail>2.63f)return 0;
    if(tail<=0)return stroke*cosf(pi*t/beat);
    return (last%2?-stroke:stroke)*cosf(pi*tail/beat)*expf(-1.61f*tail)*smooth(2.63f,1.84f,tail);
}
inline Pose strike(V pivot,float hour){
    float a=swing(hour);
    return {pivot,V(),turn(side(),N,a),turn(up(),N,a),turn(along(),N,a)};
}
inline V vec(V p){return E*p.x+up(p.y)+N*p.z;}
inline V world(V p){return S::clock+vec(p);}
inline V local(V p){V d=p-S::clock;return {dot(d,E),d.y,dot(d,N)};}
inline float grade(V p){return terrain.floor(world(flat(p)))-S::clock.y;}
inline V foot(float x,float z){V p(x,0,z);return p+up(grade(p));}
inline V hallSite(){return local(S::civic)-along(10);}
inline bool hallLot(V p){
    V a=local(p)-hallSite();
    return a.x> -52&&a.x<34&&a.z> -7&&a.z<48;
}
inline const V faces[]={-along(),side(),along(),-side()};
inline const V seats[]={{-26,0,-32},{26,0,-32},{-26,0,32},{26,0,32},
                        {-32,0,-26},{32,0,-26},{-32,0,26},{32,0,26}};
inline const V lamps[]={{-10,0,-23},{10,0,-23},{-10,0,23},{10,0,23},
                        {-23,0,-10},{23,0,-10},{-23,0,10},{23,0,10}};
inline float paving(V p){
    float g=grade(p),r=sqrtf(sq(p));
    float floor=g+(.072f-g)*smooth(12.32f,11.97f,r);
    float t=sat((p.z-48.4f)/3.96f);
    if(fabsf(p.x-hallSite().x)<5.44f&&p.z>=48.4f)floor+=(1.64f-floor)*t;
    return floor;
}
#include "noon.hpp"
inline bool inside(V p,float hour=12,bool show=true){
    float x=fabsf(p.x),z=fabsf(p.z);
    if(p.z< -96||p.z>52.7f||p.x< -96||p.x>98)return false;
    if(p.x< -56&&z>3.06f)return false;
    if(p.z< -56&&x>16)return false;
    if(p.x>56&&p.z< -10)return false;
    // The four clustered piers support the entire shaft. Cross underneath
    // on either axis. Leave the diagonal paths between the paired benches.
    if(x<19.51f&&z<19.51f&&x>gate-.81f&&z>gate-.81f)return false;
    if(x>21.18f&&x<30.39f&&z>33.16f&&z<42.37f)return false;
    if(z>21.18f&&z<30.39f&&x>33.16f&&x<42.37f)return false;
    for(V a:seats){
        V d=p-a;
        if(fabsf(a.x)>30)std::swap(d.x,d.z);
        if(fabsf(d.x)<2.88f&&fabsf(d.z)<.96f)return false;
    }
    for(V a:lamps)if(sq(p-a)<.68f)return false;
    if(p.x< -43.3f&&z<31){
        if(p.x< -51.6f&&z>3.06f)return false;
        if(fabsf(p.x+45.4f)<1.2f&&fabsf(remainderf(z-4.125f,8.25f))<1.28f)return false;
    }
    if(p.x>33.74f&&p.z>47.67f){
        float a=fabsf(p.x-hallSite().x);
        if(a>5.25f&&a<7.18f)return false;
        if(a>=7.18f&&p.z>50.91f)return false;
    }
    return noon::clear(p,hour,show);
}
inline V glide(V eye,V delta,float hour=12,bool show=true){
    V p=flat(local(eye)),d(dot(delta,E),0,dot(delta,N));
    // A time jump or a cast toggle can bring a stall or a shopper back
    // around a stationary camera. Step onto the closest free paving.
    if(!noon::clear(p,hour,show)){
        bool found=false;
        for(int r=1;r<=48&&!found;r++)for(int i=0;i<32;i++){
            V q=p+disk(i*tau/32)*(.107f*r);
            if(inside(q,hour,show)){p=q;found=true;break;}
        }
    }
    int n=std::max(1,int(ceilf(len(d)/.08f)));
    d=d/float(n);
    for(int i=0;i<n;i++){
        if(inside(p+d,hour,show))p+=d;
        else{
            if(inside(p+side(d.x),hour,show))p.x+=d.x;
            if(inside(p+along(d.z),hour,show))p.z+=d.z;
        }
    }
    return world(p+up(paving(p)+1.61f));
}
template<class Block> struct Close {
    Block& m;
    const Paint white{0xf2e8d5,CivicCarving},milk{0xffefd0,CivicCarving},ash{0xdbcdb9,CivicBlock},
        ledge{0xb69e84,CivicBlock},grey{0x87796c,CivicBlock},recess{0x4a4244,CivicBlock},
        patina{0x348083,Metal},lapis{0x183661,Plain},ink{0x101b30,Plain},
        roof{0x253958,Shingle},ridge{0x527394,Metal},verdigris{0x195363,Metal},
        bronze{0x955325,Metal},gilt{0xe4a749,Gilt},leaf{0xffcf6e,Gilt},
        door{0x482e25,Wood},honey{0x99562c,Wood};
    // Keep the day colours in the portable mesh. Only the renderer treats
    // leadlight and the opal dial as lit surfaces at night.
    Paint enamel(int code,unsigned fallback)const{
        return m.staticExport?Paint(fallback,Plain):Paint(unsigned(code<<16)|0x91b2u,LeadLight);
    }
    void face(V a,V b,V c,V d,Paint mat){m.quad(world(a),world(b),world(c),world(d),mat);}
    void tri(V a,V b,V c,Paint mat){m.triangle(world(a),world(b),world(c),mat);}
    void box(V p,float w,float h,float d,Paint mat){m.box(world(p),E*(w/2),up(h/2),N*(d/2),mat);}
    void slab(V p,V f,float w,float h,float d,Paint mat){m.rect(world(p),vec(f),w,h,d,mat);}
    void rail(V a,V b,float w,Paint mat){m.beam(world(a),world(b),w,w,mat);}
    void bar(V a,V b,V f,float w,float t,Paint mat){m.beam(world(a),world(b),w,t,mat,vec(f));}
    void ball(V p,float r,Paint mat,int n=8){m.globe(world(p),V(r),mat,n,n/2);}
    void pillar(V a,float h,float r,float end,Paint mat,int n=8){
        m.rod(world(a),world(a+up(h)),r,mat,n,end);
    }
    // The narrow stone mouldings have a lit front, a return and a shadow.
    // Do not emit hidden end caps for every segment.
    void mould(V a,V b,V h,V k,V f,float d,Paint mat){
        V n=f*d;
        face(a-h,a+h,b+k,b-k,mat);
        face(a-h-n,a-h,b-k,b-k-n,mat);
        face(a+h-n,a+h,b+k,b+k-n,mat);
    }
    void ring(V p,V f,float r,float w,float d,Paint mat,int count=32){
        V u=rightOf(f);
        auto at=[&](int i){float a=tau*i/count;return p+(u*sinf(a)+up(cosf(a)))*r;};
        for(int i=0;i<count;i++){
            V a=at(i),b=at((i+1)%count);
            mould(a,b,(a-p)*(w*.5f/r),(b-p)*(w*.5f/r),f,d,mat);
        }
    }
    void disc(V p,V f,float r,float depth,Paint paint,int count=40){
        m.rod(world(p-f*depth),world(p),r,paint,count);
    }
    void star(V o,V u,V v,float radius,Paint a,Paint b){
        auto at=[&](float i,float r){
            float t=tau*i/8;
            return o+(u*sinf(t)+v*cosf(t))*(radius*r);
        };
        for(int i=0;i<8;i++){
            V p=at(float(i),i%2?.67f:1);
            tri(o,at(i-.5f,.267f),p,a);
            tri(o,p,at(i+.5f,.267f),b);
        }
    }
    // Each lobe is one half-circle, tangent to its neighbours.
    void flower(V p,V f,float r,float w,float depth,Paint mat){
        V x=rightOf(f);
        for(V a:{x,up(),-x,-up()}){
            V b=cross(a,f);
            auto at=[&](int i){float t=pi*(i/8.f-.5f);return p+(a*(1+cosf(t))+b*sinf(t))*(r*.5f);};
            V center=p+a*(r*.5f);
            for(int i=0;i<8;i++){
                V q=at(i),t=at(i+1);
                mould(q,t,(q-center)*(w/r),(t-center)*(w/r),f,depth,mat);
            }
        }
    }
    // Each pointed arch can either close a spandrel over an actual opening
    // or sit in relief over a field of coloured glass or unbroken masonry.
    void point(V spring,V f,float r,float rise,float width,float depth,Paint paint,
               float fillHeight=0,float wall=0,const Paint* field=nullptr){
        V x=rightOf(f);
        for(float s:{-1.f,1.f}){
            auto at=[&](float t){return spring+x*(s*r*(1-t*t))+up(t*rise);};
            for(int i=0;i<8;i++){
                V a=at(i*.125f),b=at((i+1)*.125f);
                if(field)tri(spring-f*depth,a-f*depth,b-f*depth,*field);
                if(wall>0){
                    V q=flat(a)+up(spring.y+fillHeight),t=flat(b)+up(spring.y+fillHeight);
                    V d=f*depth,e=f*(depth+wall);
                    face(a-d,b-d,t-d,q-d,ash);
                    face(a-e,b-e,t-e,q-e,ash);
                    face(a-d,a-e,b-e,b-d,white);
                }
                auto normal=[&](float t){return unit(x*(s*rise)+up(2*r*t))*(width*.5f);};
                mould(a,b,normal(i*.125f),normal((i+1)*.125f),f,depth+.028f,paint);
            }
        }
    }
    void window(V base,V f,float r,float h,bool blind,bool rich){
        V x=rightOf(f);
        float top=1.24f*r,sill=h-top,w=.081f*r;
        V b=base+f*(.046f*r),p=b+up(sill);
        Paint glass=blind?ledge:enamel(34,0x336278);
        slab(b+up(sill*.5f),f,r*2,sill,.052f*r,glass);
        point(p+f*(.14f*r),f,r,top,.128f*r,.115f*r,white,0,0,&glass);
        for(float s:{-1.f,1.f}){
            slab(b+x*(s*r)+up(sill*.5f)+f*w,f,w*1.62f,sill,.19f*r,white);
            V v=b+x*(s*r*.485f)+f*(r*.117f);
            float rise=sill-.53f*r;
            point(v+up(rise),f,.462f*r,.51f*r,.069f*r,.08f*r,milk);
            if(blind){
                for(int i=1;i<7;i++)slab(v+up(i*rise/7)-f*(.079f*r),f,.86f*r,.014f*r,.009f*r,grey);
            }else if(rich){
                slab(v+up(.48f*rise),f,.025f*r,.963f*rise,.038f*r,iron);
                for(int i=1;i<6;i++)slab(v+up(i*rise/6),f,.88f*r,.022f*r,.041f*r,verdigris);
            }
        }
        slab(b+up(sill*.5f)+f*(r*.097f),f,.103f*r,sill,.148f*r,white);
        V o=p+up(.462f*r)+f*(.134f*r);
        ring(o,f,r*.427f,w,.09f*r,white,24);
        flower(o+f*(r*.016f),f,.345f*r,r*.052f,.133f*r,blind?white:milk);
        if(!blind&&rich)disc(o+f*(.02f*r),f,.084f*r,.16f*r,gilt,12);
        slab(b,f,r*2.26f,.104f*r,.39f*r,white);
    }
    #include "meridian_clock.hpp"
    #include "meridian_square.hpp"
    #include "noon_stalls.hpp"
    #include "noon_residents.hpp"
    void build(){
        size_t start=m.tris.size();
        auto state=m.seed;
        m.seed=185731u;
        crossing();shaft();crown();
        size_t middle=m.tris.size();
        hall();garden();colonnade();
        size_t street=m.tris.size();
        marketDay();
        printf("NOON %zu triangles, %zu background residents, %d pitches\n",m.tris.size()-street,
               m.staticExport?size_t(0):noon::residents.size(),noon::count);
        m.seed=state;
        printf("MERIDIAN white tower %zu triangles, square and town hall %zu triangles\n",
               middle-start,street-middle);
    }
};
}
