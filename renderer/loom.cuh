#pragma once
namespace loom {
struct Map {cudaTextureObject_t handle;float w,h;float3 mean;};
__constant__ Map library[Count];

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
        float scale=id==Wool?2.4f:id==Hide?2.1f:id==Lime||id==Boards?.36f:id==Brickwork?.72f:.98f;
        size=tex.w*scale;
    }
    float span=size*pixel/fmaxf(.2f,fabsf(dot(n,ray)));
    float lod=log2f(fmaxf(span,.65f))-(mapped(id)?.65f:.22f);
    float4 v=tex2DLod<float4>(tex.handle,coord.x,coord.y,lod);
    V tint(v.x,v.y,v.z);
    if(!mapped(id)){
        // Preserve the established palette and grain variation on every
        // panel, including dye variations between adjacent spines.
        V dye=V(data.x/fmaxf(tex.mean.x,.09f),data.y/fmaxf(tex.mean.y,.09f),data.z/fmaxf(tex.mean.z,.09f));
        float strength=id==Wool?.84f:id==Lime?1.24f:id==Boards?.68f:id==Oak?.58f:id==Walnut?.48f:.8f;
        tint=lo(hi(mix(data,tint*dye,strength),V(.012f)),V(1));
    }
    return Paint(tint,response(id));
}
}
