#pragma once
// Optical surface only. No water grid or new triangles. The pose buffer is
// already on the GPU for moving hulls. Read the very same frame in the shader.
constexpr int MaxKeels=12;
struct WaterPlan {
    float cx,cz,radius,edge;
    int mode,count,index[MaxKeels];
    const Pose *pose;
};
__constant__ WaterPlan river;
static WaterPlan plan{};
static int historyStep=-1,lastOptics=-1;
void waterSettings(int optics,int historyFrame){
    plan.mode=optics;historyStep=historyFrame;
}
void setWaterSources(V center,float radius,float halfWidth,const int *keels,int count){
    if(count>MaxKeels)throw std::runtime_error("Too many waterline sources");
    plan.cx=center.x;plan.cz=center.z;plan.radius=radius;plan.edge=halfWidth;
    plan.count=count;lastOptics=-1;
    for(int i=0;i<count;i++)plan.index[i]=keels[i];
}
D float canalBank(V p){
    float a=p.x-river.cx,b=p.z-river.cz;
    return river.edge-fabsf(sqrtf(a*a+b*b)-river.radius);
}
D float sheenPattern(float a,float b,float t){
    // Distorted crossings of two wave fronts, anchored in world space.
    float u=a*5.7f+b*3.1f+1.35f*sinf(b*3.7f+.76f*t);
    float v=b*7.1f-a*2.1f+1.54f*cosf(a*4.35f-.94f*t);
    float m=sinf(u+t*.74f)+.68f*sinf(v-t*.68f)+.35f*sinf(u+v+t*1.69f);
    float j=sinf(v*.68f-u*.91f-t*1.04f)+.63f*cosf(u*.94f+t);
    return .76f/(1+54*m*m)+.41f/(1+66*j*j);
}
D float waterLace(float x,float z,float time,float footprint){
    float base=sheenPattern(x,z,time);
    if(!loom::glaze)return base;
    float a=tau*time/6;
    float ripple=loom::ink(loom::Lace,.227f*x+.043f*sinf(z*1.38f+a),
        .233f*z+.041f*cosf(x*1.51f-a),footprint*.27f);
    return .51f*base+.78f*smooth(.26f,.96f,ripple);
}
D V wetEdge(V color,V p,V n,float t,const Film& f){
    // Wet stone by the pool and a very soft upward glimmer on the arch.
    float y=p.y;
    if(river.mode==0||t>64||y>5.8f||y<-.15f||fabsf(canalBank(p))>12.4f)return color;
    float b=canalBank(p);
    if(b<-.45f||fabsf(b)>11.6f)return color;
    float u=p.x-n.x*p.z;
    float stain=1-smooth(.1f,.66f+.19f*noise(u*2,0),y);
    color=color*(1-.29f*stain);
    if(river.mode==2&&f.dusk<.94f&&n.y<.62f){
        float area=(1-smooth(2.3f,5.8f,y))*(1-smooth(28,64,t));
        float ripple=waterLace(p.x+.35f*y,p.z+.7f*y,f.time,t*len(f.vertical)/f.h);
        float v=area*(.012f+.065f*ripple)*(1-f.dusk)*(1-smooth(.74f,.94f,f.dusk))*(.55f+.45f*sat(-n.y));
        color+=V(.39f,.86f,.97f)*v;
    }
    return color;
}
struct Wash{V slope;float shade,crest;};
D Wash displaced(V p,float dist,float t){
    Wash w{V(),0,0};
    if(dist>58)return w;
    for(int j=0;j<river.count;j++){
        const Pose& boat=river.pose[river.index[j]];
        V q=p-boat.pivot-boat.offset;
        if(dot(q,q)>46)continue;
        // Analytic waterline of the eight-metre barge from boat(). Use the
        // hull's local frame so roll and pitch displace each side differently.
        float x=dot(q,boat.x),z=dot(q,boat.z),height=dot(q,boat.y)+.52f;
        float edge=height-.16f-.02375f*x*x;
        float width=(1-.0625f*x*x)*(.66f+.4f*sat(edge));
        float a=fabsf(z)-width,b=-edge*2.32f;
        float radial=sqrtf(fmaxf(0,a)*fmaxf(0,a)+fmaxf(0,b)*fmaxf(0,b))+fminf(fmaxf(a,b),0.f);
        if(radial>2.84f)continue;
        float at=fmaxf(0,radial),mask=1-smooth(1.85f,2.84f,at);
        float push=sat(.32f+fabsf(boat.offset.y)*5.5f+fabsf(boat.z.y)*4.2f+fabsf(boat.x.y)*7);
        float carrier=tau*t/6;
        float phase=at*16.6f-6*carrier+.8f*sinf(x*2.03f+2*carrier)+j*1.51f;
        float envelope=mask*expf(-at*1.47f)*push*(1-smooth(28,58,dist));
        V outward=unit(boat.x*(.19f*x)+boat.z*(z*1.87f));
        w.slope+=outward*((.074f*cosf(phase)+.046f*cosf(10.2f*at-4*carrier-.79f*x))*envelope);
        w.shade=fmaxf(w.shade,mask*expf(-at*4.5f));
        float lace=smooth(.49f,.81f,noise(x*5+t,z*15+t*.4f));
        float arc=smooth(.72f,1,sinf(phase));
        float fringe=smooth(.45f,.81f,noise(x*11.1f+t*.77f,z*30-t*.65f));
        w.crest+=envelope*(lace*(.24f+.77f*arc)*expf(-at*3.27f)
                         +fringe*arc*.27f*expf(-at*.75f));
    }
    return w;
}
D V ripples(V p,float dist,float t,V bow,float phase){
    // Slopes from crossing wave trains. Distant views progressively lose
    // frequencies that would be smaller than the pixel footprint.
    float x=p.x,z=p.z;
    float mid=1-smooth(20,114,dist),fine=1-smooth(5,37,dist);
    float a=.036f*cosf(x*1.93f+z*3.76f-2.094395f*t);
    float b=.022f*cosf(z*5.72f-x*3.23f+3.141593f*t+.78f*sinf(x*.74f+t));
    float c=.021f*mid*cosf(x*6.9f+z*13.31f-5.23599f*t+sinf(z*3.39f+t));
    float v=mid*(noise(x*2.2f+.32f*t,z*7.2f-t)-.5f);
    float u=fine*(noise(x*8.1f-t,z*19.3f+t*.64f)-.5f);
    float f=(1-.84f*smooth(15,270,dist))*(.48f+.51f*smooth(.02f,.26f,phase)-.62f*smooth(.52f,.91f,phase));
    if(gusts.mode!=squall::Repeat){
        // Residual swell outlives the ripples. Wind catches the capillary
        // waves first, while the heavier rolling surface builds up behind it.
        float swell=gusts.wave(p,t),chop=.09f+1.69f*gusts.power(p,t,.33f);
        a*=swell;b*=swell;c*=chop;u*=chop;v*=chop;
        bow=bow*(.39f+.61f*swell);
        float crest=mid*sat(chop-.64f)*.034f*cosf((x+gusts.crosswind*z)*10.2f-6.52f*t+2.2f*v);
        bow+=V(crest,0,crest*gusts.crosswind);
    }
    return unit(up()+bow+V(.46f*a-.56f*b+.45f*c+.055f*v+.038f*u,0,a+b+c+.103f*v+.056f*u)*f);
}
D float fresnelWater(float c){
    // Air to water, unpolarised. Cosine of the transmitted ray via Snell.
    const float eta=1.333f;
    float b=sqrtf(1-(1-c*c)/(eta*eta));
    float s=(c-eta*b)/(c+eta*b),p=(eta*c-b)/(eta*c+b);
    return .5f*(s*s+p*p);
}
D V shallowLight(const Geo& g,const Film& f,V p,V d,V n,float dist,float bank,float light){
    // Shallow shelf near masonry and a darker navigable channel. A proxy bed
    // supplies colour where the survey has no submerged terrain.
    float shallow=1-smooth(.12f,4.95f,bank);
    if(bank<-.60f||fabsf(p.y)>.1f)shallow=.06f;
    float depth=2.96f-2.42f*shallow;
    float cosine=sat(dot(-d,n)),r=.7501875f;
    V ray=d*r+n*(r*cosine-sqrtf(1-r*r*(1-cosine*cosine)));
    float path=depth/fmaxf(.45f,-ray.y); // metres through water
    V bottom(0.223f,.278f,.226f);
    bool full=river.mode==2&&dist<38&&p.y>-.12f&&p.y<.12f;
    bool object=false;
    if(full){
        float limit=path;
        int hit=trace(g,p-up(.006f),ray,limit,false);
        if(hit>=0){
            const Tri& a=g.tris[hit];
            int mode=baseMode(a.mat.mode);
            if(mode!=Stream&&mode>=0&&mode<Card){
                object=true;path=limit;
                V al=a.mat.albedo;
                bottom=al*al*.52f;
            }
        }
    }
    V q=p+ray*path;
    if(!object&&shallow>.015f&&dist<32){
        float s=1-smooth(14,32,dist);
        float detail=.61f*noise(q.x*3.4f,q.z*3.4f)+.39f*noise(q.x*8,q.z*8);
        bottom=bottom*(1+s*(detail-.5f)*.94f);
        if(full&&light>0)bottom=bottom*(1+light*(1.61f*waterLace(q.x,q.z,f.time,dist*len(f.vertical)/f.h)-.16f));
    }
    V transmission(expf(-1.38f*path),expf(-.68f*path),expf(-.58f*path));
    float dark=smooth(.52f,.94f,f.dusk);
    V scatter=mix(V(.009f,.126f,.146f),V(.005f,.013f,.036f),dark);
    V bed=bottom*mix(V(1.26f,1.17f,.84f),V(.083f,.092f,.205f),dark);
    if(dist<48){
        // On a steep view the sky reflection almost disappears. Keep a little
        // texture in the sunlit water and soften the edges of projected shade.
        float fade=1-smooth(23,48,dist);
        float pattern=noise(p.x*.67f-f.time*.17f+n.z,p.z*1.8f+n.x*3);
        float glimmer=full?waterLace(p.x+n.x*1.4f,p.z+n.z*.75f,f.time,dist*len(f.vertical)/f.h):.16f;
        scatter=scatter*(1+fade*((pattern-.5f)*.29f+(.32f*glimmer-.04f)*light));
        if(full&&!object&&bank>.55f&&f.dusk<.94f){
            V offset=V(-f.sun.x,.01f,-f.sun.z);
            float shadow=20.f;
            float sky=trace(g,p+offset*(.36f+.17f*pattern)+up(.008f),f.sun,shadow,true)<0?1.f:0.f;
            light+=fade*.27f*(sky*(1-smooth(.65f,.94f,f.dusk))-light);
        }
    }
    return (bed*transmission+scatter*(V(1)-transmission))*(.45f+.55f*light);
}
