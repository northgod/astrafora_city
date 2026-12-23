#pragma once
// Additional sheets are independent of the six bits stored in a Tri.
// Pixels from cutout images are premultiplied before making the mip chain.
namespace sw {
__constant__ int active;
D float4 fetch(int id,float u,float v,float dx){
    auto m=loom::library[id];
    if(!m.handle)return make_float4(0,0,0,0);
    float4 c=tex2DLod<float4>(m.handle,u,v,loom::level(m,dx,dx)-m.first);
    if(m.opaque)c.w=1.f; // BC7 endpoint quantization can otherwise turn 255 into 254.
    return c;
}
D V rgbAt(float4 c){return V(c.x,c.y,c.z);}
D V paint(int id,V base,float u,float v,float dx,float amount){
    float4 c=fetch(id,u,v,dx);
    return base*(1.f-c.w*amount)+rgbAt(c)*amount;
}
// Retain the art-directed value and local changes in dye colour. The
// material shader already squared its albedo for lighting at this stage.
D V grain(int id,V linear,float u,float v,float dx,float amount){
    auto m=loom::library[id];if(!m.handle)return linear;
    V c=rgbAt(fetch(id,u,v,dx));
    V q=V(c.x/fmaxf(.1f,m.mean.x),c.y/fmaxf(.1f,m.mean.y),c.z/fmaxf(.1f,m.mean.z));
    return linear*mix(V(1),lo(hi(q*q,V(.23f)),V(2.2f)),amount);
}
D V enamel(int id,V linear,float u,float v,float dx,float amount){
    float4 c=fetch(id,u,v,dx);
    return mix(linear,rgbAt(c)*rgbAt(c),amount*c.w);
}
D float fade(float distance,float fp){
    return smooth(12.f,4.f,distance)*smooth(.023f,.006f,fp);
}
__device__ __noinline__ V signFace(int tile,V base,float u,float v,float dx,float distance){
    // Raised lips narrow the usable print area. Leave a quiet enamel margin.
    float scale=tile==6?1.33f:tile==0||tile==4?1.22f:tile==1||tile==7?1.25f:1.185f;
    return paint(sign_loaf+tile,base,.5f+(u-.5f)*scale,.5f+(v-.5f)*scale,dx*scale,
                 smooth(11.f,5.f,distance)*smooth(.022f,.006f,dx));
}
}
