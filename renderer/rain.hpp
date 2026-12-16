#pragma once
// World coordinates, never screen or camera coordinates. u spans the carriageway,
// v runs from the bakery to the south bridge. Surface and pore stores use mm.
namespace rain {
constexpr int W=116,H=336,N=W*H,A=96,M=A*A;
constexpr float cell=.125f,start=-5.5f,spacing=50.f;
HD float across(V p){return p.x*.962689f-p.z*.270610f-4.20f;}
HD float alongStreet(V p){return p.z*.962689f+p.x*.270610f+76.66f;}
HD V world(float u,float v){
    return { .962689f*(u+4.20f)+.270610f*(v-76.66f),0,
            -.270610f*(u+4.20f)+.962689f*(v-76.66f)};
}
HD float airX(V p){return (p.x+16.f)/spacing+.5f*(A-1);}
HD float airZ(V p){return (p.z-944.f)/spacing+.5f*(A-1);}
// Same four-float layout for the large-scale forecast and high-resolution street.
struct alignas(16) Tile {float water,pores,a,b;}; // a,b = cloud/rate or bed derivatives
HD Tile blend(Tile a,Tile b,float t){
    return {a.water+(b.water-a.water)*t,a.pores+(b.pores-a.pores)*t,
            a.a+(b.a-a.a)*t,a.b+(b.b-a.b)*t};
}
HD Tile at(const Tile* grid,int w,int h,float x,float y){
    x=fminf(w-1.001f,fmaxf(0,x));y=fminf(h-1.001f,fmaxf(0,y));
    int i=int(y)*w+int(x);
    return blend(blend(grid[i],grid[i+1],x-int(x)),blend(grid[i+w],grid[i+w+1],x-int(x)),y-int(y));
}
HD Tile skyCell(const Tile* map,V p){return at(map,A,A,airX(p),airZ(p));}
HD float awning(float u,float v){
    float bay=v-10.4f*floorf(v/10.4f+.5f);
    float lip=.75f+1.19f*(1-smooth(3.4f,4.3f,fabsf(bay)));
    return smooth(7.28f-lip,7.48f-lip,fabsf(u))*(1-smooth(4.78f,5.06f,fabsf(bay)));
}
struct Outlet {float x,y,z,dx,dz,flow;};
struct Field {
    const Tile *air,*road,*relief;
    float drift,minute;
    unsigned seed;
    int count;
    Outlet pipe[16];
    bool clearing,painted;
    float humidity;
    int night; // 0 legacy, 1 clear field, 2 town glow, 3 omen
    int cloudLight; // 0 v024, 1 moonless, 2 moonless + city uplight
    float mist,postX,postY,postZ;
    bool calendar;
    HD bool onWatch(V p)const{
        float x=p.x-postX,z=p.z-postZ;
        return x*x+z*z<1.55f*1.55f&&fabsf(p.y-postY)<2.32f;
    }
};
HD V solarVector(float dusk){
    return unit(mix(V(.96f,.18f,-.46f),V(-1,.055f,-.26f),dusk)+up(.435f*sinf(3.14159265f*dusk)));
}
// The local patch is aligned to the same texel centres as the full solar map.
constexpr float sunStep=10;
constexpr int patch=16,probes=M+patch*patch;
inline V anchor(V sun){
    V p=world(0,start+.5f*H*cell)-sun*(6/sun.y);
    return {(floorf((p.x+16)/sunStep)-patch/2+.5f)*sunStep-16,0,
            (floorf((p.z-944)/sunStep)-patch/2+.5f)*sunStep+944};
}
void irradiance(const Field& front,V sun,float* out);
}
extern "C" void setStorm(rain::Field);
