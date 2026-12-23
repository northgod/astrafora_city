#pragma once
// Astrafora  |  an art-directed cycle from the first light to blue hour.
// 'dusk' is a normalized cue, not a civil time or a weather forecast.
D float lampsOn(float t){return smooth(.52f,.84f,t);}
D float evening(float t){return smooth(.54f,.94f,t);}
D float seaMist(float t){return nocturne::clockFace.sky.enabled?(nocturne::clockFace.sky.enabled==2?storm.mist:.78f)*nocturne::clockFace.sky.dawn:1-smooth(.025f,.24f,t);}
#include "breaks.cuh"
D V skyAt(V d,const Film& f,V o,bool reflection=true){
    if(storm.clearing)return breaks::skyLight(o,d,f,reflection);
    float h=sat(d.y),t=f.dusk,tw=evening(t),fog=seaMist(t);
    float west=sat(-d.x*.97f-d.z*.24f),l=sat(dot(d,f.sun));
    V day=mix(V(.90f,1.18f,1.47f),V(.064f,.267f,.65f),1-expf(-4.8f*h));
    day=mix(day,V(1.76f,1.14f,.80f),fog*expf(-4*h)*(.28f+.64f*l*l));
    float band=expf(-h*8.1f);
    V horizon=mix(V(.34f,.194f,.36f),V(2.18f,.49f,.122f),west*west);
    V blue=mix(V(.018f,.039f,.132f),V(.128f,.118f,.406f),expf(-h*2.25f));
    V penumbra=mix(blue,horizon,band)+V(.44f,.058f,.071f)*(west*expf(-76*(h-.124f)*(h-.124f)));
    V color=mix(day,penumbra,tw);
    // Advection on the sky plane is evaluated identically for direct rays,
    // windows and reflections. Preserve the painted sky at the proof pose.
    float dt=f.time-.75f;
    float x=d.x/(.155f+h)+dt*.0036f,z=d.z/(.155f+h)-dt*.0011f;
    float mass=fbm(x*3.95f,z*2.2f)+.29f*fbm(x*15,z*7)+.135f*noise(x*56,z*18);
    float veil=smooth(.556f,.796f,mass),rim=smooth(.531f,.683f,mass)*(1-smooth(.66f,.82f,mass));
    V shore=mix(V(.114f,.082f,.21f),V(.056f,.081f,.187f),sat(h*2.6f));
    V edge=V(1.25f,.312f,.121f)*(rim*expf(-h*3.4f)*(.22f+.78f*west));
    V clouds=mix(V(1.72f,1.67f,1.60f)*(.84f+.18f*veil),shore+edge,tw);
    color=mix(color,clouds,veil*smooth(.02f,.13f,h)*.82f)+edge*(tw*.62f);
    V light=mix(V(1,.81f,.56f),V(1,.324f,.123f),t);
    float flare=tw*powf(sat(-d.x*.9942f+d.y*.10f+d.z*.039f),205.f);
    V clear=color+V(1.7f,.535f,.121f)*flare+light*((.25f+.18f*t)*powf(l,12)+(1-tw)*(1.7f*powf(l,170)+10*smooth(.99983f,.999965f,l)));
    return storm.air?overcast(clear,d,f,tw):clear;
}
// Continuous, water-level mist. The dense layer pools near the canal. The
// upper bank receives a weaker wash. A slower, finer veil shears along it.
D float density(V p,float time){
    float bank=canalBank(p),canal=smooth(-16.f,4.f,bank);
    float depth=.54f+.8f*noise(.068f*p.x+.031f*time,.11f*p.z);
    float shear=noise(.118f*p.x+.078f*time,.37f*p.z-.023f*time+.35f*p.y);
    float layer=1-smooth(.42f,3.83f*depth+.37f+1.19f*shear,p.y);
    float thread=1-smooth(.38f,1.49f,p.y);
    float street=1-smooth(3.85f,16.5f,p.y);
    return ((.0175f*layer+.0051f*street+.008f*thread*shear)*canal+.00242f*street)*depth;
}
D V fog(V color,float dist,V d,const Film& f,V origin){
    float t=f.dusk,tw=evening(t),mist=seaMist(t),alignment=powf(sat(dot(d,f.sun)),6);
    V haze=mix(V(.49f,.71f,.98f),V(.092f,.107f,.243f),tw);
    haze+=mix(V(.51f,.29f,.136f),V(.412f,.108f,.061f),tw)*alignment;
    if(storm.night)haze=mix(haze,V(.021f,.035f,.085f)+V(.053f,.023f,.014f)*(storm.night>=2?nocturne::ground(origin):0),nocturne::amount(t));
    float skyView=smooth(40,400,origin.y);
    float a=expf(-dist*(.00049f-.00047f*skyView)-.098f*(1-expf(-dist*.006f))*(1-skyView));
    // Aerial shots retain the colour of the ground below the lens, while
    // distant ridges recede through several kilometres of humid air.
    float horizon=smooth(1350,6100,dist*sqrtf(fmaxf(0,1-d.y*d.y)));
    a*=1-.57f*skyView*horizon*horizon;
    V base=mix(haze,color,a);
    if(storm.clearing)base=breaks::airLight(base,origin,d,dist,f);
    if(mist<=0)return base;
    float low=fminf(origin.y,origin.y+d.y*dist);
    float ceiling=1-smooth(13,40,low);
    if(ceiling<=0)return base;
    // Clip the optical segment before sampling. From a tower looking down
    // it is the final metres of the ray that see the water-level haze.
    float start=origin.y>17.f&&d.y<0?fminf(dist,(origin.y-17.f)/(-d.y)):0.f;
    float span=fminf(dist-start,186.f),optical=0;
    if(low<17.f){
        V q=origin+d*start,step=d*(span/4);
        optical=density(q+step*.5f,f.time)+density(q+step*1.5f,f.time)
               +density(q+step*2.5f,f.time)+density(q+step*3.5f,f.time);
    }
    float air=.00165f*fminf(dist,630.f)*(1-skyView)*ceiling;
    float tr=expf(-mist*(optical*span*.25f+air)*(.31f+.69f*smooth(3,36,dist)));
    float warmth=alignment*(.76f+.24f*smooth(-.21f,.25f,d.y));
    V milk=mix(V(.469f,.644f,.825f),V(1.04f,.813f,.609f),warmth);
    return mix(milk,base,tr);
}
