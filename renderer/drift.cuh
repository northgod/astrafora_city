#pragma once
#include "drift.hpp"
namespace drift {
__constant__ Grove grove;
struct Hit {V normal;float u,v;int i;};
// Point in a lobed half-outline. As on the street trees, the lower
// points and the gaps between lobes must cast their own silhouettes.
__constant__ float2 maple[]={{0,0},{.23f,-.047f},{.212f,.026f},{.36f,-.008f},
    {.316f,.08f},{.548f,.176f},{.369f,.222f},{.414f,.302f},{.209f,.276f},
    {.504f,.438f},{.416f,.448f},{.602f,.672f},{.429f,.584f},{.42f,.667f},
    {.183f,.432f},{.16f,.685f},{.115f,.636f},{.092f,.812f},{.066f,.779f},{0,1}};
D float edge(unsigned kind,float x,float t){
    if(t<0&&t>-.28f&&x<.012f+.013f*(-t))return 1;
    if(kind==0){
        bool inside=false;
        float2 a=maple[19];
        #pragma unroll 1
        for(int i=0;i<20;i++){
            float2 b=maple[i];
            if((b.y>t)!=(a.y>t)&&x<(a.x-b.x)*(t-b.y)/(a.y-b.y)+b.x)inside=!inside;
            a=b;
        }
        return inside?1:0;
    }
    if(t<=0||t>=1)return 0;
    float span=sqrtf(t*(1-t));
    float width=kind==1?span*(1.32f-1.06f*t)*(.971f+.029f*sinf(107*t)):
                kind==2?span*(.48f-.13f*cosf(t*32)):.229f*span;
    return width>x;
}
// Two planes meet at a raised fold. A leaf can roll all the way over;
// the same intersection is used for the primary, shadow and reflected rays.
__device__ __noinline__ bool cast(V o,V d,float& limit,Hit& hit,bool any){
    V inv(1.f/(fabsf(d.x)<1.e-9f?1.e-9f:d.x),1.f/(fabsf(d.y)<1.e-9f?1.e-9f:d.y),1.f/(fabsf(d.z)<1.e-9f?1.e-9f:d.z));
    bool found=false;
    for(int i=0;i<grove.count;){
        auto box=grove.nodes[i];
        V a=(box.low-o)*inv,b=(box.high-o)*inv,mn=lo(a,b),mx=hi(a,b);
        if(fmaxf(0,fmaxf(mn.x,fmaxf(mn.y,mn.z)))>fminf(limit,fminf(mx.x,fminf(mx.y,mx.z)))){
            i=box.next;continue;
        }
        ++i;
        if(box.first<0)continue;
        const Blade& leaf=grove.blades[box.first];
        V r=leaf.mid-o,n=cross(leaf.side,leaf.tip);
        for(int sign=-1;sign<=1;sign+=2){
            V normal=n-leaf.side*(sign*leaf.fold);
            float facing=dot(normal,d);
            if(fabsf(facing)<1.e-6f)continue;
            float t=dot(r,normal)/facing;
            if(t<=.00035f||t>=limit)continue;
            V q=(d*t-r)/leaf.size;
            float u=dot(q,leaf.side),v=.5f+dot(q,leaf.tip);
            if(u*sign<0||fabsf(u)>.61f||v>1||v<-.28f)continue;
            float y=v+u*(.06f*leaf.shade-.03f);
            if(!edge(leaf.kind,fabsf(u),y))continue;
            limit=t;
            if(any)return true;
            normal+=leaf.tip*((v-.42f)*(.17f+.29f*leaf.shade))+leaf.side*(.09f*sinf(14*v+2*u));
            hit={unit(facing<0?normal:-normal),u,y,box.first};found=true;
        }
    }
    return found;
}
__device__ __noinline__ V colour(const Geo& g,const Film& f,V p,V d,Hit h,float t,bool mirror){
    auto& blade=grove.blades[h.i];
    float x=fabsf(h.u),v=h.v,seed=blade.shade,wet=blade.wet;
    float id=float(blade.key%571);
    float dye=noise(h.u*6.8f+id,v*7.52f)+.21f*noise(v*23.7f,h.u*17.f+id);
    V pigment=blade.kind==0?mix(V(.47f,.023f,.006f),V(1.06f,.245f,.019f),seed):
        blade.kind==1?mix(V(.66f,.251f,.008f),V(1.12f,.736f,.053f),seed):
        blade.kind==2?mix(V(.225f,.045f,.017f),V(.72f,.206f,.037f),seed):
        mix(V(.238f,.233f,.027f),V(.865f,.63f,.146f),seed);
    if(sw::active&&t<6&&v>0){
        float u=.25f+(blade.key&1)*.5f+h.u*.39f;
        float y=.42f+((blade.key>>1)&1)*.5f-v*.35f;
        float4 c=sw::fetch(sw::fall,u,y,t*len(f.vertical)/(f.h*.21f));
        pigment=mix(pigment,sw::rgbAt(c)*sw::rgbAt(c),.52f*c.w*smooth(6,2,t));
    }
    float spots=smooth(.73f,.974f,dye);
    pigment=mix(pigment,V(.167f,.043f,.013f),spots*.79f);
    float mid=1-smooth(.003f,.013f,x);
    float vein=blade.kind==0?fminf(fabsf(x*.90f+.123f-v),fabsf(x*.11f+.116f-v)):
        fabsf(fract(6.8f*(v-.67f*x)+.5f)-.5f)*.147f;
    float lace=(1-smooth(.001f,.010f,vein))*(1-smooth(.1f,.46f,x));
    pigment=mix(pigment,V(1.16f,.702f,.172f),sat(.67f*mid+.52f*lace)*(1-smooth(3,7,t)));
    pigment=pigment*((.67f+.53f*dye)*(.87f+.26f*v)*(1-.32f*wet));
    if(v<0&&x<.017f)pigment=V(.44f,.179f,.044f);
    float night=evening(f.dusk);
    V light=mix(V(.44f,.516f,.657f),V(.165f,.157f,.233f),night);
    float sun=sat(dot(h.normal,f.sun));
    if(!mirror&&sun>.02f&&night<.94f){
        float distance=185;
        if(trace(g,p+h.normal*.0021f,f.sun,distance,true)<0)
            light+=V(1.53f,1.06f,.55f)*(sun*(1-night)*(storm.clearing?breaks::sunAt(p,f):(1-.84f*cover(p))));
    }
    float glow=lampsOn(f.dusk);
    if(glow>0)for(int i=0;i<g.lightCount;i++){
        V l=g.lights[i].p-p;float l2=dot(l,l);
        if(l2<56)light+=V(1,.482f,.148f)*(glow*3.75f*g.lights[i].power*(.18f+sat(dot(unit(l),h.normal)))/(1+l2));
    }
    float sparkle=powf(1-sat(dot(-d,h.normal)),3);
    V result=pigment*light;
    if(!mirror)result+=skyAt(reflected(d,h.normal),f,p)*((.022f+.24f*sparkle)*wet);
    return result;
}
__device__ __noinline__ V contact(V result,V p,V sun){
    Hit hit;float dist=.205f;
    if(cast(p+up(.0003f),up(),dist,hit,true))result=result*(.51f+.49f*smooth(.004f,.133f,dist));
    dist=.64f;
    if(cast(p+up(.0004f),sun,dist,hit,true))result=result*(.66f+.34f*smooth(.064f,.64f,dist));
    return result;
}
} // namespace drift
