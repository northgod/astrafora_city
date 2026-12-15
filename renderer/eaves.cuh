#pragma once
#include "eaves.hpp"
namespace eaves {
__constant__ Frame frame;

// Each impact stamps the buckets touched by its wave packet. No screen
// coordinates or feedback texture, so every angle sees the same instant.
__device__ __noinline__ V slope(V p,float distance){
    int x=column(p),z=row(p);
    if(!frame.first||x<0||x>=cols||z<0||z>=rows)return V();
    V sum;
    for(int i=frame.first[z*cols+x];i>=0;){
        Crest w=frame.waves[i];i=w.next;
        V q=p-w.origin;q.y=0;
        float r=len(q);
        float dr=r-w.age*(.59f-.15f*w.age);
        float width=.012f+w.age*.036f;
        if(fabsf(dr)>width*3.1f)continue;
        float u=dr/width;
        float wave=expf(-.42f*u*u)*sinf(u*3.f);
        float fade=smooth(0,.042f,w.age)*(1-smooth(.10f,.69f,w.age));
        sum+=q*(wave*fade*w.energy*.146f/(r+.025f));
    }
    return sum*(1-smooth(4.5f,10.f,distance));
}

// Closest visible part of a short swept sphere. The highlights and dark
// underside are a painted approximation, with no new secondary rays.
__device__ __noinline__ V glass(V o,V d,float limit,const Film& f,V colour,bool& moving){
    V inv(1.f/(fabsf(d.x)<1.e-9f?1.e-9f:d.x),1.f/(fabsf(d.y)<1.e-9f?1.e-9f:d.y),1.f/(fabsf(d.z)<1.e-9f?1.e-9f:d.z));
    float nearT=fminf(limit,10);
    V normal;
    float transverse=0;
    int found=-1;
    float coverage=0;
    for(int i=0;i<frame.count;){
        auto node=frame.tree[i];
        V a=(node.low-o)*inv,b=(node.high-o)*inv,mn=lo(a,b),mx=hi(a,b);
        if(fmaxf(0,fmaxf(mn.x,fmaxf(mn.y,mn.z)))>fminf(nearT,fminf(mx.x,fminf(mx.y,mx.z)))){
            i=node.next;continue;
        }
        i++;
        if(node.first<0)continue;
        auto bead=frame.beads[node.first];
        V line=bead.b-bead.a,base=bead.a-o;
        V side=line-d*dot(d,line);
        float u=sat(-dot(base,side)/fmaxf(dot(side,side),1.e-12f));
        V rel=base+line*u;
        float hit=dot(rel,d);
        if(hit<=0||hit>=nearT+bead.radius)continue;
        V offset=d*hit-rel;
        float radius=bead.radius;
        if(!(bead.key>>31))radius*=1-.66f*u*u*smooth(.006f,.036f,len(line));
        float margin=fminf(.002f,.56f*hit/f.h);
        float span=len(offset);
        if(span>radius+margin)continue;
        float depth=sqrtf(fmaxf(0,radius*radius-span*span));
        if(hit-depth>=nearT)continue;
        float alpha=(1-smooth(radius-margin,radius+margin,span))*bead.opacity;
        if(alpha<.018f)continue;
        nearT=hit-depth;found=node.first;coverage=alpha;
        normal=unit(offset-d*fmaxf(depth,radius*.12f));
        if(bead.key>>31)transverse=dot(offset,unit(cross(line,d)))/radius;
    }
    if(found<0)return colour;
    float dusk=evening(f.dusk),glow=lampsOn(f.dusk);
    // The jet is continuous. Colour by the cross-section of the stream
    // rather than the round caps used for visibility.
    if(frame.beads[found].key>>31){
        float p=(o.y+nearT*d.y)*127.f+f.time*38.f;
        float k=transverse+.119f*sinf(p*.72f)+.052f*sinf(1.64f*p+transverse);
        float edge=smooth(.64f,1.f,fabsf(k));
        float inner=k-.28f-.17f*sinf(p*.65f);
        float streak=expf(-185*inner*inner)*(.44f+.43f*sinf(1.12f*p));
        float band=expf(-70.f*(k+.62f)*(k+.62f))*(.50f+.47f*sinf(.74f*p));
        V blue=mix(V(.48f,.74f,.98f),V(.32f,.50f,.84f),dusk);
        V ribbon=colour*V(.49f,.62f,.74f)+blue*(.029f+.071f*(1-k*k));
        ribbon+=V(.73f,.89f,1.06f)*(streak+.79f*band+.098f*edge);
        ribbon+=V(.87f,.39f,.097f)*(glow*edge*(.20f+.18f*sinf(p)));
        ribbon+=V(.37f,.41f,.45f)*powf(sat(cosf(.94f*p-3.7f*k)),13);
        moving=true;
        return mix(colour,ribbon,coverage*(1-smooth(4.f,9.f,nearT)));
    }
    V r=reflected(d,normal);
    float rim=1-sat(-dot(normal,d));
    float h=sat(.56f+.58f*r.y);
    V skyTone=mix(V(.69f,.87f,1.14f),V(.24f,.369f,.66f),dusk);
    V cool=skyTone*(.19f+1.05f*h);
    float line=smooth(.46f,.93f,r.y)*.58f+.37f*smooth(.53f,.95f,-normal.y);
    V lamp=V(1,.52f,.148f)*glow;
    float stripe=powf(sat(dot(r,unit(V(.57f,.46f,-.67f)))),5);
    float spot=powf(sat(dot(normal,unit(up(.78f)-d+side(.38f)))),17);
    float sparkle=.85f+.30f*hash(int(frame.beads[found].key),29);
    V silver=cool*(.11f+.50f*rim)+lamp*(.09f+.85f*stripe)*(.31f+rim);
    silver+=(skyTone*(line*.47f)+V(1.6f,1.64f,1.57f)*spot)*sparkle;
    V deep=colour*V(.50f,.64f,.73f)+silver;
    moving=true;
    return mix(colour,deep,coverage*(1-smooth(5.f,10.f,nearT)));
}
} // namespace eaves
