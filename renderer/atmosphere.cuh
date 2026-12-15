#pragma once
// Astrafora  |  an art-directed cycle from the first light to blue hour.
// 'dusk' is a normalized cue, not a civil time or a weather forecast.
D float lampsOn(float t){return smooth(.52f,.84f,t);}
D float evening(float t){return smooth(.54f,.94f,t);}
D float seaMist(float t){return 1-smooth(.025f,.24f,t);}
D V sky(V d,const Film& f){
    float h=sat(d.y),t=f.dusk,tw=evening(t),fog=seaMist(t);
    float west=sat(-d.x*.97f-d.z*.24f),l=sat(dot(d,f.sun));
    V day=mix(V(.90f,1.18f,1.47f),V(.064f,.267f,.65f),1-expf(-4.8f*h));
    day=mix(day,V(1.76f,1.14f,.80f),fog*expf(-4*h)*(.28f+.64f*l*l));
    float band=expf(-h*8.1f);
    V horizon=mix(V(.34f,.194f,.36f),V(2.18f,.49f,.122f),west*west);
    V blue=mix(V(.018f,.039f,.132f),V(.128f,.118f,.406f),expf(-h*2.25f));
    V penumbra=mix(blue,horizon,band)+V(.44f,.058f,.071f)*(west*expf(-76*(h-.124f)*(h-.124f)));
    V color=mix(day,penumbra,tw);
    float x=d.x/(.155f+h),z=d.z/(.155f+h);
    float mass=fbm(x*3.95f,z*2.2f)+.29f*fbm(x*15,z*7)+.135f*noise(x*56,z*18);
    float veil=smooth(.556f,.796f,mass),rim=smooth(.531f,.683f,mass)*(1-smooth(.66f,.82f,mass));
    V shore=mix(V(.114f,.082f,.21f),V(.056f,.081f,.187f),sat(h*2.6f));
    V edge=V(1.25f,.312f,.121f)*(rim*expf(-h*3.4f)*(.22f+.78f*west));
    V clouds=mix(V(1.72f,1.67f,1.60f)*(.84f+.18f*veil),shore+edge,tw);
    color=mix(color,clouds,veil*smooth(.02f,.13f,h)*.82f)+edge*(tw*.62f);
    V light=mix(V(1,.81f,.56f),V(1,.324f,.123f),t);
    float flare=tw*powf(sat(-d.x*.9942f+d.y*.10f+d.z*.039f),205.f);
    return color+V(1.7f,.535f,.121f)*flare+light*((.25f+.18f*t)*powf(l,12)+(1-tw)*(1.7f*powf(l,170)+10*smooth(.99983f,.999965f,l)));
}
// Midpoints of three short intervals sample the same continuous density field
// for the direct and mirror paths. Noise advects in world space along the quay.
D float density(V p,float time){
    float bank=canalBank(p),canal=smooth(-16.f,4.f,bank);
    float depth=.52f+.85f*noise(.068f*p.x+.031f*time,.11f*p.z);
    float layer=1-smooth(.6f,4.6f*depth+.85f,p.y);
    float street=1-smooth(4.f,17.f,p.y);
    return ((.021f*layer+.0041f*street)*canal+.00265f*street)*depth;
}
D V fog(V color,float dist,V d,const Film& f,V origin){
    float t=f.dusk,tw=evening(t),mist=seaMist(t),alignment=powf(sat(dot(d,f.sun)),6);
    V haze=mix(V(.49f,.71f,.98f),V(.092f,.107f,.243f),tw);
    haze+=mix(V(.51f,.29f,.136f),V(.412f,.108f,.061f),tw)*alignment;
    float skyView=smooth(40,400,origin.y);
    float a=expf(-dist*(.00049f-.00047f*skyView)-.098f*(1-expf(-dist*.006f))*(1-skyView));
    V base=mix(haze,color,a);
    if(mist<=0||fminf(origin.y,origin.y+d.y*dist)>28)return base;
    float span=fminf(dist,186.f);
    V delta=d*(span/3);
    float optical=density(origin+delta*.5f,f.time)+density(origin+delta*1.5f,f.time)+density(origin+delta*2.5f,f.time);
    float tr=expf(-mist*(optical*span*.333333f+.00173f*fminf(dist,630.f)*(1-skyView))*(.37f+.63f*smooth(3,36,dist)));
    V milk=mix(V( .521f,.691f,.859f),V(1.01f,.816f,.659f),alignment);
    return mix(milk,base,tr);
}
