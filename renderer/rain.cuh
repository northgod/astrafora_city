#pragma once
#include "rain.hpp"
__constant__ rain::Field storm;
D rain::Tile weather(V p){return rain::skyCell(storm.air,p);}
D float cover(V p){return sat(weather(p).a*.8f);}
__device__ __noinline__ V overcast(V clear,V d,const Film& f,float twilight){
    float h=fmaxf(.02f,d.y);
    V p=f.eye+d*(fmaxf(80.f,440.f-f.eye.y)/(.10f+h));
    float density=weather(p).a;
    float x=(p.x-storm.drift)*.0038f,z=p.z*.0054f+float(storm.seed%1079);
    float structure=fbm(x,z)+.23f*noise(x*13,z*16);
    float depth=density*(.47f+structure);
    float mask=smooth(.14f,.92f,depth);
    float fringe=(1-smooth(.47f,1.27f,depth))*sat(dot(f.sun,d)*.75f+.29f);
    V silver=mix(V(.70f,.82f,.97f),V(.145f,.138f,.24f),twilight);
    V ink=mix(V(.114f,.165f,.24f),V(.025f,.039f,.10f),twilight);
    V cloud=mix(silver,ink,sat(depth*.39f+.26f*structure));
    cloud+=V(1.0f,.60f,.34f)*(fringe*.74f*(1-.6f*twilight));
    return mix(clear,cloud,mask*smooth(0,.13f,h));
}

// The angle of the free surface follows a travelling drop ring, never the
// bevel of a submerged cobble. Two interleaved populations hide tile borders.
__device__ __noinline__ V dropSlope(V p,float t,float rate,float distance){
    if(rate<.04f||distance>23)return V();
    V grad;
    for(int k=0;k<2;k++){
        float x=p.x*2.12f+k*.47f,z=p.z*2.12f+k*.55f;
        int i=int(fl(x)),j=int(fl(z));
        float h=hash(i+int(storm.seed%1799),j+43*k);
        float age=fract(t*(1.19f+.57f*h)+hash(j,i)*13.24f+k*.37f);
        float a=fract(x)-.33f-.34f*hash(i,j+12),b=fract(z)-.33f-.34f*hash(j,i+5);
        float r=sqrtf(a*a+b*b);
        float delta=r-age*.298f;
        float ring=cosf(123*delta)*expf(-564*delta*delta);
        grad+=V(a,0,b)*(ring*(1-age)*smooth(.02f,.08f,age)*smooth(h-.12f,h+.1f,rate*.071f)/(.016f+r));
    }
    return grad*(.084f*(1-smooth(7,23,distance)));
}
// Relief in metres relative to the original terrain. Keep the geometric
// hit for occlusion and apply parallax only to near surface coordinates.
__device__ __noinline__ V roadRelief(V p,V d,float t,float& wear){
    float u=rain::across(p),v=rain::alongStreet(p);
    if(fabsf(u)>7.23f||v<-5.4f||v>36.4f)return p;
    auto bed=rain::at(storm.relief,rain::W,rain::H,u/rain::cell+.5f*(rain::W-1),(v-rain::start)/rain::cell-.5f);
    float scale=(1-smooth(6.64f,7.22f,fabsf(u)))*smooth(-5.4f,-4,v)*(1-smooth(34,36.4f,v))*(1-smooth(13,35,t));
    wear=bed.pores*scale;
    return p-d*(bed.water*scale/fmaxf(.13f,-d.y));
}

// A short arc just outside the copper spout. Its diameter follows the
// delayed roof discharge. The wet patch itself comes from the solver.
__device__ __noinline__ V runoff(V o,V d,float limit,float time,V color,bool mouthOnly,bool paintedLip){
    for(int j=0;j<storm.count;j++){
        const auto& sp=storm.pipe[j];
        V start(sp.x,sp.y+.152f,sp.z),r=start-o;
        float distance=dot(d,r);
        if(distance<-.2f||distance>limit+.26f||dot(r,r)>30.f||dot(r,r)-distance*distance>.085f)continue;
        V axis(sp.dx,0,sp.dz);
        float flow=sat(sp.flow);
        // Inset mouth on the existing end cap.
        V lip=unit(axis-up(.73f));float facing=dot(lip,d);
        if(facing<-.07f){
            float hit=dot(r,lip)/facing;
            if(hit>0&&hit<limit+.005f){
                float radius=len(r-d*hit);
                color=mix(color,V(.017f,.012f,.023f),(.86f*(paintedLip?smooth(4.f,5.32f,hit):1.f))*(1-smooth(.038f,.044f,radius)));
            }
        }
        if(mouthOnly||flow<.008f)continue;
        float speed=.054f+.139f*flow;
        V prev=r;
        for(int l=1;l<=5;l++){
            float u=l*.2f;
            V next=r+axis*(speed*u)-up(.011f+.056f*u+.12f*u*u);
            V ab=next-prev;
            V sideways=ab-d*dot(ab,d);
            float f=sat(-dot(prev,sideways)/fmaxf(1.e-7f,dot(sideways,sideways)));
            V location=prev+ab*f;
            float hit=dot(location,d);
            if(hit>0&&hit<limit+.0012f){
                float k=(l-1+f)*.2f;
                float stream=fract(k*1.83f-time*6.1f);
                float width=.0018f+.014f*sqrtf(flow)*(1-.46f*k)*(.92f+.17f*sinf(19*k-time*36));
                float rad=len(location-d*hit)/width;
                float strength=smooth(.01f,.28f,flow)*(1-smooth(.72f,1.24f,rad));
                strength*=smooth(.1f,.56f,flow)+(1-smooth(.1f,.56f,flow))*(1-smooth(.16f,.32f,fabsf(stream-.5f)));
                float sideLight=sat(.5f+dot(location-d*hit,unit(cross(axis,d)))/width);
                float shine=.26f*smooth(.48f,.82f,sideLight)+.37f*powf(sat(cosf(stream*tau)),7);
                V ribbon=mix(color,V(.057f,.129f,.193f),.56f)+V(.84f,.96f,1)*shine;
                color=mix(color,ribbon,strength*.78f);
            }
            prev=next;
        }
    }
    return color;
}
// The fall from the curved outlet hits a small moving patch. Let the crest
// break up the reflection only where enough free water survived absorption.
__device__ __noinline__ V impact(V p,float time){
    V result;
    for(int i=0;i<storm.count;i++){
        auto sp=storm.pipe[i];
        V delta=p-V(sp.x,p.y,sp.z);
        if(dot(delta,delta)>.29f||sp.flow<.01f)continue;
        float strength=sat(sp.flow);
        V centre=delta-V(sp.dx,0,sp.dz)*(.047f+.119f*strength);
        float r=len(centre);
        float pulse=cosf(124*r-time*24+sinpif(4*time)*.33f);
        float fall=1-smooth(.014f,.236f,r);
        result+=centre*(pulse*strength*fall*.138f/(.014f+r));
    }
    return result;
}
struct FilmWater {float wet,pool;};
__device__ __noinline__ FilmWater waterOnRoad(V p,V& n,float t){
    auto air=weather(p);
    float u=rain::across(p),v=rain::alongStreet(p);
    float blend=(1-smooth(6.82f,7.23f,fabsf(u)))*smooth(-5.45f,-3.9f,v)*(1-smooth(34.9f,36.44f,v));
    float low=fbm(p.x*.77f,p.z*.64f);
    float depth=fmaxf(0,air.water-(1-low)*6.6f),damp=air.pores;
    if(blend>0){
        auto local=rain::at(storm.road,rain::W,rain::H,u/rain::cell+.5f*(rain::W-1),(v-rain::start)/rain::cell-.5f);
        depth+=(local.water-depth)*blend;damp+=(local.pores-damp)*blend;
        V slope(.962689f*local.a+.270610f*local.b,0,.962689f*local.b-.270610f*local.a);
        n=unit(n-slope*(blend*(1-smooth(11,33,t))));
    }
    // Pores darken first. Only free water high enough to fill sub-cell
    // roughness can mirror a window. No test on instantaneous rain here.
    float grain=noise(p.x*8.7f,p.z*8.7f);
    float wet=sat(damp*.86f+depth*1.52f);
    float edge=.26f+.79f*grain+.69f*low;
    float pool=smooth(edge*.38f,edge*1.59f,depth)*(1-smooth(19,48,t));
    return {wet,pool};
}

// World-space rain columns. Traverse the horizontal cells along the ray
// sheared by the wind. Clip to the first surface, with shelter at shop eaves.
// Composite after preview history to prevent frozen white trails.
__device__ __noinline__ V rainfall(V o,V d,float limit,const Film& f){
    float rate=weather(o).b;
    if(rate<.05f||o.y>440)return V();
    float factor=sat(rate/26),light=0;
    float lean=.136f,sideways=.032f;
    if(gusts.mode!=squall::Repeat){
        // Local parallel columns over the 16 m visible segment. Anchor at
        // street height to keep the foot of each streak stable as it leans.
        float w=gusts.power(o,f.time,.19f);
        lean=.012f+.52f*w*w;
        sideways=lean*gusts.crosswind;
    }
    float sx=o.x+lean*o.y,sz=o.z+sideways*o.y;
    float dx=d.x+lean*d.y,dz=d.z+sideways*d.y;
    float dr=dx*dx+dz*dz;
    if(dr<.003f)return V();
    int x=int(fl(sx)),z=int(fl(sz));
    int kx=dx>0?1:-1,kz=dz>0?1:-1;
    float stepx=1/fmaxf(.00001f,fabsf(dx)),stepz=1/fmaxf(.00001f,fabsf(dz));
    float nx=(dx>0?1-fract(sx):fract(sx))*stepx,nz=(dz>0?1-fract(sz):fract(sz))*stepz;
    float last=fminf(limit,16);
    for(int i=0;i<22;i++){
        float h=hash(x+int(storm.seed%1867),z);
        float ax=x+hash(x,z+167)-sx,az=z+hash(z+513,x)-sz;
        float s=(ax*dx+az*dz)/dr;
        float width=.00225f+.00095f*s;
        float off=fabsf(ax*dz-az*dx)*rsqrtf(dr);
        if(s>.65f&&s<last&&off<width){
            float y=o.y+d.y*s;
            float a=fract((y+f.time*(5.2f+1.42f*h))*.586f+h*46.5f);
            float q=fabsf(a-.5f);
            if(q<.082f){
                V p=o+d*s;float v=rain::alongStreet(p);
                float roof=v>-5&&v<36&&p.y<9.4f&&fabsf(rain::across(p))<7.4f?rain::awning(rain::across(p),v):0;
                if(underArcade(p,lean,sideways))roof=1;
                light+=(1-roof)*(1-smooth(.012f,.082f,q))*(1-smooth(.12f,1,off/width))*(.42f+.58f*h)*(1-smooth(7,16,s));
            }
        }
        if(fminf(nx,nz)>last)break;
        if(nx<nz){nx+=stepx;x+=kx;}else{nz+=stepz;z+=kz;}
    }
    return V(.67f,.81f,1)*(light*sqrtf(factor)*(.46f-.21f*f.dusk));
}
