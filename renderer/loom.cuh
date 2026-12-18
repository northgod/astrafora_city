#pragma once
namespace loom {


// Screen footprint in real metres. Projecting the pixel onto the UV
// gradients keeps folds and diagonal book covers stable at grazing angles.
__device__ __noinline__ Paint pigment(const Tri &tri,V p,V n,V ray,float pixel){
    int id=index(tri.mat.albedo);
    Map tex=library[id];
    V data=decode(tri.mat.albedo);
    V coord;
    float size;
    if(mapped(id)){
        V a=unpack(data.x),b=unpack(data.y)-a,c=unpack(data.z)-a;
        V plane=cross(tri.e,tri.f);
        plane=plane/fmaxf(1.e-22f,dot(plane,plane));
        V du=cross(tri.f,plane),dv=cross(plane,tri.e);
        coord=a+b*dot(p-tri.a,du)+c*dot(p-tri.a,dv);
        size=fmaxf(tex.w*len(b.x*du+c.x*dv),tex.h*len(b.y*du+c.y*dv));
    }else{
        V q=lodgePoint(p);
        V normal(n.x*lodgeFrame.z+n.z*lodgeFrame.w,n.y,n.z*lodgeFrame.z-n.x*lodgeFrame.w);
        coord=project(id,q,normal);
        size=tex.w*density(id);
    }
    float span=size*pixel/fmaxf(.2f,fabsf(dot(n,ray)));
    float lod=log2f(fmaxf(span,.65f))-(mapped(id)?.65f:.22f);
    // The gutter is 11 texels. Keep the last levels from sampling the
    // adjacent recipe on the atlas when the prop is only a few pixels wide.
    if(id==Pantry||id==Broth)lod=fminf(lod,4.f);
    float4 v=tex2DLod<float4>(tex.handle,coord.x,coord.y,lod-tex.first);
    V tint(v.x,v.y,v.z);
    if(!mapped(id)){
        // Preserve the established palette and grain variation on every
        // panel, including dye variations between adjacent spines.
        V dye=V(data.x/fmaxf(tex.mean.x,.09f),data.y/fmaxf(tex.mean.y,.09f),data.z/fmaxf(tex.mean.z,.09f));
        float strength=id==Wool?.84f:id==Lime?1.24f:id==Boards?.68f:id==Oak?.58f:id==Walnut?.48f:.8f;
        tint=lo(hi(mix(data,tint*dye,strength),V(.012f)),V(1));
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
