#pragma once
// World-space capillary wake and airborne fragments. No atlas animation,
// simulation buffers, or update pass when nobody is near a feeding site.
namespace feedingRun {
struct Scatter {float mask,shadow,light;};
D V flank(V d){return {-d.z,0,d.x};}
D float sq2(float x,float z){return x*x+z*z;}
D float ring(V delta,float age,float speed,float weight,V& slope){
    if(age<0||age>=4.28f)return 0;
    float r=sqrtf(sq2(delta.x,delta.z));
    float offset=r-(.034f+speed*age);
    float band=.083f+.045f*age;
    if(fabsf(offset)>band*2.7f)return 0;
    float envelope=weight*smooth(0,.075f,age)*smooth(4.28f,.25f,age)/(1+.49f*age);
    float wave=offset/band;
    float s=envelope*expf(-wave*wave*.72f)*sinf(4.6f*wave);
    slope+=delta*(s*.38f/fmaxf(.025f,r));
    return fabsf(s);
}
__device__ __noinline__ Scatter surfaceWake(const Frame& frame,V p,V& n){
    Scatter a{};
    for(int i=0;i<frame.count;i++){
        const Strike& e=frame.events[i];
        V q=p-e.p;
        bool great=e.power>2;
        if(fabsf(q.y)>.12f||sq2(q.x,q.z)>(great?60.f:19.f))continue;
        a.mask=1;
        q.y=0;
        float t=great?e.age*.73f:e.age;
        if(great)q=q*.58f;
        V axis=e.forward,sideways=flank(axis),slope{};
        V r=q-e.current*fmaxf(0,t);
        float x=dot(r,axis),z=dot(r,sideways);
        if(great&&t>-.38f&&t<.29f){
            // The broad forehead displaces the film of water just before
            // breaking through. Both sides see the same moving slope.
            float u=x-.37f*t;
            float lift=smooth(-.37f,-.065f,t)*smooth(.29f,.015f,t);
            float crown=expf(-sq2(u*4.7f,z*6.4f));
            slope+=(axis*(u*3.9f)+sideways*(z*6.3f))*(lift*crown);
            a.shadow=fmaxf(a.shadow,.37f*lift*crown);
        }
        if(!great&&t<.48f&&dot(r,r)<4.3f){
            // An olive back tracking the shoal, curving out of sight.
            float shift=x-t*2.43f+.18f;
            float bow=z+.041f*sinf(12*shift-22*t);
            float show=smooth(-.57f,-.09f,t)*smooth(.39f,.045f,t);
            a.shadow=.78f*show*smooth(1,.1f,sq2(shift*2.82f,bow*10.4f));
            float wake=smooth(-.62f,-.15f,t)*smooth(.24f,0,t)*smooth(-.92f,0,shift)*smooth(.09f,-.1f,shift);
            float w=12.f*(fabsf(bow)+shift*.38f-.063f);
            slope+=sideways*(wake*copysignf(1.f,bow)*.19f*sinf(4*w)*expf(-w*w));
        }
        // A split of silver sides just below the film. Three outside
        // fish leave the water, returning at the same points as the 3D arcs.
        if(!great&&t<.74f&&dot(r,r)<5.1f){
            uint32_t s=e.seed;
            for(int j=0;j<14;j++){
                float split=j%2?1.f:-1.f,advance=fmaxf(0,t+.22f+.09f*rnd(s));
                float h=x-(.14f+.57f*rnd(s)+1.39f*t);
                float k=z-split*(.18f*rnd(s)+advance*(.82f+1.54f*rnd(s)));
                float side=k-.78f*split*h;
                float fall=smooth(-.58f,-.285f,t)*smooth(.71f,.09f,t);
                float fish=fall*smooth(1,0,sq2(h*13,side*49));
                a.light+=fish*(.04f+.83f*powf(sat(cosf(j*31.f+23.f*t)),4.f));
                a.shadow=fmaxf(a.shadow,.52f*fish);
                slope+=sideways*(.114f*fall*split*smooth(1,0,sq2((h+.052f)*6.4f,side*21)));
            }
        }
        if(t>=0){
            float noise1=noise(8.f*x+e.p.x,8.f*z+e.p.z);
            // Ripples cross the existing chop, breaking the regularity
            // of the outer crests and pulling them out along the strike.
            float chop=noise(3.4f*x+e.p.x,3.4f*z+e.p.z)-.5f;
            float intensity=(great?1.38f:e.power)*(.83f+.53f*chop);
            V rip=r-axis*(x*.058f)+sideways*(.063f*chop)+axis*(.031f*(noise1-.5f));
            float front=ring(rip,t,.844f,intensity,slope);
            front+=ring(rip-axis*.148f,t-.108f,.717f,.58f*intensity,slope);
            front+=ring(rip+axis*.21f+sideways*.121f,t-.171f,.658f,.37f*intensity,slope);
            a.light+=front*(.035f+.126f*noise1);
            float churn=smooth(1.43f,.05f,t)*smooth(0,.058f,t);
            float eddy=sqrtf(sq2((x-.2f*t)*.78f,z*1.19f))+.169f*(noise1-.5f);
            float foam=churn*smooth(.25f+.34f*t,.031f,eddy);
            if(great&&t<1.64f){
                float ridge=smooth(1.63f,.18f,t)*smooth(0,.074f,t);
                float m=noise(x*28+3*t,z*28+e.p.x);
                float lane=sqrtf(sq2((x-.37f*t)*.57f,z+.048f*sinf(x*18+3*t)))+.135f*(noise1-.5f);
                float froth=ridge*smooth(.175f+.19f*t,0,lane)*smooth(.27f,.68f,m);
                a.light+=froth*.99f;
                slope+=axis*(froth*(m-.54f)*.93f);
            }
            if(foam>0){
                float bead=noise(x*44.f+e.p.x-t*3,z*44.f+e.p.z+2*t);
                a.light+=foam*(.19f+1.32f*smooth(.36f,.88f,bead));
                slope+=sideways*(foam*.78f*(bead-.5f));
            }
        }
        if(t<1.45f){
            for(int j=0;j<3;j++){
                float side=j%2?1.f:-1.f;
                float at=-.164f+.073f*j;
                V start=axis*(.04f+.119f*j)+sideways*(side*.062f);
                V v=axis*(1.21f+j*.163f)+sideways*(side*(1.43f+.15f*j));
                float arc=(1.04f+.135f*j)*2/9.81f;
                float echo=t-at-arc;
                V after=q-start-v*arc-e.current*fmaxf(echo,0.f);
                a.light+=.083f*ring(after,echo,.52f,.32f*smooth(1.22f,.29f,t),slope);
                if(echo>0)a.light+=.29f*smooth(.23f,0,echo)*smooth(.093f,.019f,len(after));
            }
        }
        n=unit(n+slope);
    }
    return a;
}
// Project a wet, stretched bead on its trajectory. Depth is clipped by the
// actual first ray hit (including a boat, rail or bridge in the foreground).
D float streak(V centre,V halfAxis,float size,V ray,float limit,float pixel){
    float depth=dot(centre,ray);
    if(depth<=0||depth>limit+.002f)return 0;
    V q=centre-ray*depth,b=halfAxis-ray*dot(halfAxis,ray);
    q=q-b*fminf(1,fmaxf(-1,dot(q,b)/fmaxf(1.e-9f,dot(b,b))));
    float w=fmaxf(size*.21f,pixel*depth);
    return smooth(size+w,size-w,len(q))*sat(size/w);
}
// Air entrained by the plunge. Only the city-wide breach can occupy
// slot zero with this power. Stop at the first visible fish or branch.
__device__ __noinline__ float entrained(const Strike& e,V eye,V d,float limit,float pixel){
    V side=flank(e.forward);
    V base=e.p-eye;
    float t=e.age;
    V focus=base+e.forward*.39f+e.current*t-up(.23f);
    float along=dot(focus,d);
    if(along< -1.2f||along>limit+1.2f||along>13.f)return 0;
    V gap=focus-d*along;
    if(dot(gap,gap)>1.68f)return 0;
    float air=0;
    // Each group enters a little farther along the descending head's
    // path. Downward momentum decays, then buoyancy separates the sizes.
    uint32_t seed=e.seed^0x1c73b0u;
    for(int j=0;j<112;j++){
        float release=.025f+.49f*rnd(seed),age=t-release;
        float angle=tau*rnd(seed);
        float width=.027f+.27f*sqrtf(rnd(seed));
        float size=rnd(seed);
        float plunge=.22f+.48f*rnd(seed);
        if(age<=0)continue;
        float depth=plunge*(1-expf(-6.8f*age))-(.178f+.215f*size)*age;
        if(depth<=0)continue;
        float radius=width*(.48f+.75f*smooth(0,1.08f,age));
        V offset=side*(radius*cosf(angle)+.018f*sinf(11*age+angle))
                +e.forward*(1.41f*release+.175f*depth+radius*sinf(angle));
        V p=base+offset+e.current*age-up(depth);
        float visible=smooth(0,.036f,depth)*smooth(2.12f,.71f,age);
        float r=.0026f+.0088f*size*size;
        air+=visible*streak(p,up(r*.41f),r,d,limit,pixel)*(.59f+.32f*cosf(angle+8*age));
    }
    return air*smooth(13,5,along);
}
__device__ __noinline__ bool spray(const Film& f,V d,float limit,V& colour){
    float opacity=0;
    float pixel=.76f*len(f.vertical)/f.h;
    V tint{};
    for(int i=0;i<f.strikes.count;i++){
        const Strike& e=f.strikes.events[i];
        bool great=e.power>2;
        float t=great?e.age*.73f:e.age;
        if(t<-.17f||t>(great?1.02f:.68f))continue;
        V centre=e.p-f.eye;
        float depth=dot(centre,d);
        V gap=centre-d*depth;
        if(depth< -1||depth>limit+(great?3.f:1.5f)||dot(gap,gap)>(great?7.f:1.85f))continue;
        V axis=e.forward,sideways=flank(axis);
        float light=.095f+.905f*(1-smooth(.55f,.96f,f.dusk));
        // Small fish travel in two directions on ballistic arcs. The tail
        // forks trail the motion, silver flank twisting in the light.
        for(int j=0;j<3;j++){
            float age=t+.164f-.073f*j,side=j%2?1.f:-1.f;
            float speed=1.04f+.135f*j;
            float y=age*(speed-4.905f*age);
            if(age<=0||y<=0)continue;
            V v=axis*(1.21f+j*.163f)+sideways*(side*(1.43f+.15f*j));
            V c=centre+axis*(.04f+.119f*j)+sideways*(side*.062f)+v*age+up(y);
            V spine=unit(v+up(speed-9.81f*age));
            if(great)c=centre+(c-centre)*1.725f;
            float body=streak(c,spine*.043f,.012f,d,limit,pixel);
            float fin=streak(c-spine*.063f,up(.011f),.004f,d,limit,pixel);
            float flash=powf(sat(sinf(32*age+j*7.f)),5);
            float alpha=fmaxf(body,fin);
            if(alpha>opacity){opacity=alpha;tint=V(.56f,.82f,.91f)*(light*(.26f+1.64f*flash));}
        }
        if(t<0)continue;
        uint32_t seed=e.seed^418921u;
        // Ejected fan, short torn sheets at the base, fine droplets above.
        float density=0;
        int count=great?(depth<18?148:76):depth<16?94:depth<29?46:20;
        for(int j=0;j<count;j++){
            float age=(great?e.age:t)-(great?.147f:.085f)*rnd(seed),a=rnd(seed)*tau;
            float speed=(.68f+2.03f*rnd(seed))*sqrtf(e.power);
            float off=.34f+1.46f*rnd(seed);
            float size=.0024f+.0081f*rnd(seed);
            float height=age*(speed-4.905f*age);
            if(age<0||height<=0)continue;
            V lateral=sideways*sinf(a)+axis*(1.27f*cosf(a));
            V velocity=lateral*off+axis*.396f;
            if(great){velocity=velocity*1.43f;size*=1.18f;}
            V c=centre+lateral*(great?.127f:.044f)+velocity*age+up(height);
            V drag=velocity+up(speed-9.81f*age);
            float base=smooth(.175f,.01f,age);
            float w=streak(c,drag*(.004f+(great?.011f:.021f)*base*base),size*(1+base*.55f),d,limit,pixel);
            density+=w*(.51f+.34f*sinf(j*7.31f)+.12f*base);
        }
        if(density>.001f){
            float coverage=1-expf(-1.39f*density);
            V gleam=mix(V(.66f,.914f,1.09f),V(1.7f,1.29f,.88f),.62f*evening(f.dusk));
            tint=mix(tint,gleam*(light*(.71f+.48f*sat(density))),coverage/fmaxf(coverage,opacity));
            opacity=fmaxf(coverage,opacity);
        }
    }
    if(opacity<=0)return false;
    colour=mix(colour,tint,opacity);
    return true;
}
}
