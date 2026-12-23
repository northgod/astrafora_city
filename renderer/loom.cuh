#pragma once
#include "ignis_age.cuh"
namespace loom {


// Screen footprint in real metres. Projecting the pixel onto the UV
// gradients keeps folds and diagonal book covers stable at grazing angles.
__device__ __noinline__ Paint pigment(const Tri &tri,V p,V n,V ray,float pixel,bool age){
    int id=index(tri.mat.albedo);
    if(scales(id))return Paint(scaleColour(tri,p,pixel/fmaxf(.32f,fabsf(dot(n,ray)))),Plain);
    Map tex=library[id];
    V data=decode(tri.mat.albedo);
    V coord,q,normal;
    ignisAge::Face face{};
    int room=0;
    float size;
    if(mapped(id)){
        V a=unpack(data.x),b=unpack(data.y)-a,c=unpack(data.z)-a;
        V plane=cross(tri.e,tri.f);
        plane=plane/fmaxf(1.e-22f,dot(plane,plane));
        V du=cross(tri.f,plane),dv=cross(plane,tri.e);
        coord=a+b*dot(p-tri.a,du)+c*dot(p-tri.a,dv);
        size=fmaxf(tex.w*len(b.x*du+c.x*dv),tex.h*len(b.y*du+c.y*dv));
    }else{
        q=lodgePoint(p);
        normal=V(n.x*lodgeFrame.z+n.z*lodgeFrame.w,n.y,n.z*lodgeFrame.z-n.x*lodgeFrame.w);
        coord=project(id,q,normal);
        size=tex.w*density(id);
        bool wood=id==Oak||id==Walnut||id==Boards;
        if(age&&(wood||id==Lime||id==Limestone||id==Brickwork)){
            room=lodgeZone(q);
            if(room&&wood){
                face=ignisAge::frame(tri,p);
                if((room==2||room==3)&&normal.y>.96f&&fabsf(q.y-24.4f)<.001f){
                    // Grain and joints change direction at the bedroom threshold.
                    float u=room==2?q.x:q.z,v=room==2?q.z:q.x;
                    float seed=hash(int(fl(v/.204f)),61);
                    coord=V(.69f*u+seed,1.24f*v+.78f*seed,0);
                    size=tex.w*1.24f;
                }else if(id!=Boards&&face.length>.21f&&face.length>face.width*1.34f){
                    coord=V(.726f*face.u+face.seed,1.17f*face.v+.37f*face.seed,0);
                    size=tex.w*1.17f;
                }
            }
        }
    }
    float span=size*pixel/fmaxf(.2f,fabsf(dot(n,ray)));
    float lod=log2f(fmaxf(span,.65f))-(mapped(id)?.65f:.22f);
    // The grazing angle stretches a pixel in just one direction. Keep the
    // short axis sharp on the paving and grass with a second along-ray tap.
    bool ground=id==Windrose||id==Clover;
    if(ground)lod-=.99f;
    if(id==FieldMap)lod-=.55f;
    // The gutter is 11 texels. Keep the last levels from sampling the
    // adjacent recipe on the atlas when the prop is only a few pixels wide.
    if(id==Pantry||id==Broth||id==HallCycle)lod=fminf(lod,4.f);
    float4 v=tex2DLod<float4>(tex.handle,coord.x,coord.y,lod-tex.first);
    V tint(v.x,v.y,v.z);
    if(ground&&span>1.f){
        V r(ray.x*lodgeFrame.z+ray.z*lodgeFrame.w,0,ray.z*lodgeFrame.z-ray.x*lodgeFrame.w);
        V offset=(id==Windrose?V(r.x,-r.z,0):project(Clover,r,up())/density(Clover))
            *(.24f*span/tex.w);
        auto a=tex2DLod<float4>(tex.handle,coord.x-offset.x,coord.y-offset.y,lod-tex.first);
        auto b=tex2DLod<float4>(tex.handle,coord.x+offset.x,coord.y+offset.y,lod-tex.first);
        tint=(tint+V(a.x,a.y,a.z)+V(b.x,b.y,b.z))/3;
    }
    if(id==FieldMap&&len(tri.e)<.08f){
        float light=sat(.35f+dot(n,ray)*.18f+n.z);
        tint=mix(tint*V(.87f,.95f,.95f),V(.67f,.9f,.94f),.24f*light);
    }
    if(!mapped(id)){
        // Preserve the established palette and grain variation on every
        // panel, including dye variations between adjacent spines.
        V dye=V(data.x/fmaxf(tex.mean.x,.09f),data.y/fmaxf(tex.mean.y,.09f),data.z/fmaxf(tex.mean.z,.09f));
        float strength=id==Wool?.84f:id==Lime?1.24f:id==Boards?.68f:id==Oak?.58f:id==Walnut?.48f:.8f;
        tint=lo(hi(mix(data,tint*dye,strength),V(.012f)),V(1));
        if(id==Clover){
            // A scuffed path through clover. Use the same centreline for
            // walking, the breaks in the edging and the worn grass.
            float x=fabsf(q.x),z=q.z;
            float streak=noise(x*.81f,z*1.91f),wear=noise(q.x*6.f,z*9.f);
            float d=fabsf(z-arcade::shortcut(x)+.24f*(streak-.5f));
            float earth=smooth(.78f,.21f,d+.26f*(wear-.5f));
            V base=V(.59f,.465f,.307f)*(.66f+.4f*wear+.16f*streak);
            tint=tint*(.79f+.32f*noise(q.x*.49f,z*.42f));
            tint=mix(tint,V(.57f,.554f,.247f),.42f*smooth(1.06f,.34f,d));
            tint=mix(tint,base,.91f*earth);
        }else if(id==Limestone&&fabsf(q.z+8.42f)<2.21f&&fabsf(q.x+5.15f)<2.21f){
            // Copper runoff and algae collect below the lip, leaving the
            // upper arris clean where people sit.
            float radius=len(V(q.x+5.15f,0,q.z+8.42f));
            float line=noise(q.x*14,q.z*14),fleck=noise(q.x*39+q.y*6,q.z*23);
            float stain=smooth(.27f,.78f,line+.39f*fleck)*smooth(1.57f,1.72f,radius);
            tint=mix(tint,V(.156f,.278f,.189f)*(.73f+.53f*fleck),.52f*stain);
        }
        if(room&&span<size*.064f){
            if(room==3||room==12){
                int i=waterworks::nearestWing(q.x);
                q=waterworks::drawing(q,i);
                normal.x*=waterworks::hand(i);
            }
            tint=ignisAge::finish(q,normal,tint,face,room,id,span/size);
        }
    }
    if(id==Broth)return Paint(tint,Plain);
    if(id==Pantry){
        if(sw::active&&coord.y>.5f){
            float u=(fract(coord.x*3)-.018f)/.964f,v=(coord.y*2-1.018f)/.964f;
            float dx=span/596.f,w=smooth(.03f,.008f,dx);
            if(coord.x>.667f)tint=sw::paint(sw::plate,tint,u,v,dx,w*.92f);
            else if(coord.x<.333f&&lodgePoint(p).x>34.f){
                // Flour is a scattering of pale particles. The dark carrier
                // in the artwork must never be printed onto the board.
                float4 dust=sw::fetch(sw::breadflour,u,v,dx);
                tint=mix(tint,V(.996f,.959f,.872f),w*.58f*sat(dust.x));
            }
            else if(coord.x>.334f&&coord.x<.666f&&lodgePoint(p).x>34.f)
                tint=sw::paint(sw::banneton,tint,u,v,dx,w*.39f);
        }
        if(coord.x>.668f&&coord.y<.5f)return Paint(tint,Metal);
        return Paint(tint,coord.y>.5f&&coord.x<.33f?Wood:Plain);
    }
    return Paint(tint,response(id));
}
}
