#pragma once
// Material response is owned by the actor pass. Visibility, direction of the
// sun, local lights, atmospheric perspective and final grade come from the city.
namespace scarlet_actor {
__device__ __noinline__ V shade(const Geo& g,const Film& f,V o,V d,float t,Hit hit){
    Material m=material(hit,d);
    V n=m.normal,p=o+d*t;
    const bool face=m.style==1,ink=m.style==2;
    const float normalLight=dot(n,f.sun);
    const float day=1-smooth(.42f,.98f,f.dusk);
    float limit=1400;
    float lit=day>0&&normalLight>.01f&&trace(g,p+n*.0015f,f.sun,limit,true)<0?1.f:0.f;
    V env=mix(V(.19f,.23f,.38f),V(.91f,.935f,1.f),day);
    V daylight=V(1.f,.88f,.72f)*(lit*day*smooth(.02f,.53f,normalLight));
    float sky=.5f+.5f*dot(n,unit(V(.15f,1,.33f)));
    float facing=.5f+.5f*normalLight;
    V light=env*((face?.60f:.35f)+(face?.12f:.31f)*sky+.14f*facing)+daylight*(face?.31f:.55f);
    if(!ink&&!f.live){
        // Short-range shading anchors the collar, hair roots and pleats.
        float a=tau*fract(.754877666f*f.sample+hash(int(p.x*405),int(p.y*523)));
        float r=fract(.569840296f*f.sample+hash(int(p.y*393),int(p.z*481)));
        V x=tangent(n),y=cross(n,x);
        V ray=unit(n*sqrtf(1-r)+(x*cosf(a)+y*sinf(a))*sqrtf(r));
        float farT=.20f;
        Hit h;
        if(cast(p+n*.0012f,ray,farT,h))
            light=light*(1.f-(face?.115f:.28f)*expf(-farT*13.f));
    }
    const float lamps=lampsOn(f.dusk);
    if(lamps>.02f)for(int i=0;i<g.lightCount;i++){
        V w=g.lights[i].p-p;float r2=dot(w,w);
        if(r2>64.f||r2<.0001f)continue;
        float stop=sqrtf(r2)-.08f;V ray=unit(w);
        float u=fmaxf(0,dot(n,ray));
        if(u>0&&trace(g,p+n*.002f,ray,stop,true)<0)
            light+=V(1,.58f,.31f)*(lamps*u*g.lights[i].power/(1+2*r2));
    }
    // Unlit vertex pigments are in display RGB. Keep drawn lines and iris
    // details through the host's film response, without specular skin.
    V reflectance=m.color*m.color*(V(.34f)+m.color*m.color*.74f)+m.color*.069f;
    V result=reflectance*light;
    float outline=ink?0.f:1-smooth(.015f,face?.10f:.18f,fabsf(dot(n,d)));
    result=mix(result,result*.36f+V(.02f,.009f,.016f),outline*.84f);
    return fog(result,t,d,f,o);
}
}
