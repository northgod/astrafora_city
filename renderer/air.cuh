#pragma once
// The three residences share a sampler. Atmospheric light masks only need
// one byte per texel, except for the three-colour dust in the galactic band.
namespace loom {
struct Map {cudaTextureObject_t handle;float w,h;float3 mean;int first;int opaque;};
__constant__ Map library[sw::End];
__constant__ int glaze;
D float level(Map m,float du,float dv){
    return log2f(fmaxf(1,fmaxf(m.w*du,m.h*dv)));
}
D float ink(int id,float u,float v,float footprint){
    Map m=library[id];
    return tex2DLod<float>(m.handle,u,v,level(m,footprint,footprint)-m.first);
}
D V galactic(float u,float v,float pixel){
    Map m=library[Nebula];
    float4 q=tex2DLod<float4>(m.handle,u,v,level(m,pixel*.46f,pixel*1.74f));
    return hi(V(q.x,q.y,q.z)-V(.041f,.044f,.057f),V(0));
}
}
