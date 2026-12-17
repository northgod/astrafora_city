#pragma once
// From a single front plane, continue the ray in the house's room coordinates.
// One shared room per trade, plus one apartment. All adjacent windows on one
// floor sample the same furniture. No secondary glass ray can recurse.
// Window light and pavement pigment share spillBins in market.cuh.
D float squarePane(float a){return a*a;}
// Preserve the historical house-wide night light for v028 stills.
D float awake(float lot,int trade){
    const auto& a=nocturne::clockFace.sky;
    if(!a.enabled)return 1;
    if(a.enabled==2)return astro::occupied(a.hour,a.house,lot,trade,lot);
    float rise=trade==0?3.72f:trade==4?5.38f:5.25f+2.17f*lot;
    float rest=trade==0?19.82f:trade==4?23.49f:20.03f+3.35f*lot;
    float shift=.21f*(a.house-.5f);
    float on=smooth(rise+shift,rise+.42f+shift,a.hour)*(1-smooth(rest+shift,rest+.34f+shift,a.hour));
    float vigil=lot>.935f?.78f:.047f;
    return vigil+(1-vigil)*on;
}
D float shiftLight(const Upkeep& h,float slot,float floor){
    const auto& a=nocturne::clockFace.sky;
    if(a.enabled!=2)return awake(h.lot,h.trade);
    float offset=hash(int(h.lot*32768)+int(slot),int(floor));
    return astro::occupied(a.hour,a.house,h.lot,floor>=1?-1:h.trade,offset);
}
D float fromWindow(int address,V p){
    if(address>=0){
        const auto& h=houseData[address];
        V q=localHouse(h,p);
        float slot=fl((q.x/h.width+.5f)*(h.width>7.7f?4.f:3.f));
        return shiftLight(h,slot,fl(q.y/3.32f));
    }
    if(storm.onWatch(p))return 1.f;
    float room=hash(int(fl(p.x*.17f))+int(fl(p.y*.31f))*31,int(fl(p.z*.17f)));
    return awake(room,-1);
}
D float innerLight(const Film& f,const Upkeep& h,float slot,float floor){
    float hour=smooth(.42f+.107f*h.lot,.76f+.058f*h.lot,f.dusk);
    return hour*(.76f+.22f*h.care)*shiftLight(h,slot,floor);
}
D float paneGrid(float u,float v,float aa){
    float vertical=inkLine(u,.024f,aa);
    float crossbar=inkLine(v-.116f,.018f,aa);
    float fine=inkLine(fabsf(u)-.25f,.014f,aa);
    float split=inkLine(fabsf(v)-.304f,.012f,aa);
    float arch=inkLine(fabsf(fabsf(u)-.25f)-.226f*fabsf(v-.304f)/.18f,.011f,aa);
    return 1.f-sat(vertical+crossbar+fine+split+arch*smooth(.10f,.14f,v));
}
__device__ __noinline__ V windowSpill(const Geo& g,const Film& f,V pigment,V p,float range){
    int cell=contactBin(contactCell(p.x),contactCell(p.z));
    float sum=0;
    for(int k=spillBins[cell];k<spillBins[cell+1];k++){
        const auto& h=houseData[spillBins[k]];
        V q=localHouse(h,p);
        if(q.z<.22f||q.z>4.65f||fabsf(q.y)>.41f||fabsf(q.x)>.58f*h.width)continue;
        float span=h.width/(h.width>7.7f?4:3);
        float reach=q.z-.1725f;
        // Oblique light from just inside the window, projected across the paving.
        float u=q.x-.24f*reach;
        float slot=fl((u+.5f*h.width)/span);
        if(slot<1||slot>=(h.width>7.7f?4:3))continue;
        float centre=(slot+.5f)*span-.5f*h.width;
        float x=(u-centre)/(.83f*span),y=(q.y+.595f*reach-1.58f)/1.99f;
        float aa=.013f+.017f*reach;
        float open=(1-smooth(.5f-aa,.5f+aa,fabsf(x)))*(1-smooth(.5f-aa,.5f+aa,fabsf(y)));
        if(open<=0)continue;
        float shape=paneGrid(x,y,aa);
        float weight=innerLight(f,h,slot,0)*open*(.23f+.77f*shape)*(1-smooth(1.15f,4.56f,reach));
        if(weight<.001f)continue;
        // Stop just outside the sash. A stall, a sill or a pot can mask
        // the projection without tracing a ray through a solid house wall.
        V dir=unit(-h.f-V(-h.f.z,0,h.f.x)*.24f+up(.595f));
        float limit=(q.z-.223f)/dot(-dir,h.f);
        if(trace(g,p+up(.007f),dir,limit,true)<0)sum+=weight;
    }
    return (pigment+V(.065f))*V(1.08f,.366f,.077f)*(sum*(1-smooth(15,24,range)));
}

// A single street hit, shaded with a small palette. No AO, additional
// shadows or reflections in the mirror. Its direction is camera-dependent.
__device__ __noinline__ V streetImage(const Geo& g,const Film& f,V p,V n,V ray){
    V origin=p+n*.003f;
    unsigned image=0;
    float m=42;
    int id=trace(g,origin,ray,m,false,&image);
    if(id<0)return skyAt(ray,f,p);
    Tri t=g.tris[id];V normal=unit(cross(t.e,t.f));
    if(dot(normal,ray)>0)normal=-normal;
    int mode=baseMode(t.mat.mode);
    V c=t.mat.albedo;
    if(mode>=PlantCode&&image&&!(image>>24)){
        const auto& a=gardenPlants[plantIndex(mode)];
        c=catalog[a.frame.mat.mode-Panel].tri[image-1].mat.albedo*a.tint;
    }else if(mode>=Panel&&mode<PlantCode){
        const auto& carved=catalog[mode-Panel].tri[image-1];
        c=carved.mat.mode>=InkBase?V(.34f,.22f,.14f):carved.mat.albedo;
    }else if(mode>=Card){
        c=V(.36f,.53f,.19f)*c;
    }else if(mode==Bulb)return c*V(3.2f,1.84f,.59f)*(.19f+lampsOn(f.dusk));
    else if(mode==Glass){
        float lit=lampsOn(f.dusk);
        if(nocturne::clockFace.sky.enabled==2){
            int tag=t.mat.mode;
            lit*=fromWindow(readHouse(tag),origin+ray*m);
            return mix(V(.028f,.047f,.091f),c*V(1.35f,.67f,.296f),lit);
        }
        return mix(V(.12f,.20f,.29f),c*V(1.35f,.67f,.296f),lit);
    }
    else if(mode==Stream)return V(.18f,.31f,.37f);
    V daylight=V(.48f,.61f,.78f)+V(1.22f,.98f,.66f)*sat(dot(normal,f.sun))*(storm.clearing?breaks::sunAt(origin+ray*m,f):1.f);
    V result=c*c*mix(daylight,V(.15f,.17f,.30f),evening(f.dusk));
    return mix(result,skyAt(ray,f,p),.028f+.115f*smooth(6,42,m));
}

__device__ __noinline__ V inRoom(const Geo& g,const Film& f,V o,V r,int room,float glow,float seed){
    V dim(10,3.32f,5.6f);
    Tri frame{V(0,1.66f,2.8f),side(),dim,Paint(V(.1f,1/3.32f,1/5.6f),Panel+RoomFirst+room)};
    float farT=48;
    unsigned face=ornament(frame,o,r,farT,g,farT,false);
    if(!face)return V(.039f,.027f,.023f);
    Tri t=catalog[RoomFirst+room].tri[face-1];
    V q=o+r*farT,n=unit(cross(t.e*dim,t.f*dim));
    if(dot(n,r)>0)n=-n;
    int k=t.mat.mode;
    if(room==BakeRoom&&k==bake::mouth)return bake::coals(q,f.time);
    V pigment=t.mat.albedo*t.mat.albedo;
    float bay=fminf(3,fl((q.x+4.84f)/2.42f));
    bay=fmaxf(0,bay);
    float x=(bay-1.5f)*2.42f;
    V pendant(x+.37f,2.063f+.12f*fmodf(bay,2.f),1.18f+.38f*fmodf(bay,2.f));
    V rear(x-.21f,2.25f,3.66f);
    V v=q.z>2.68f?rear-q:pendant-q;
    float d2=dot(v,v),cosine=sat(dot(n,unit(v)));
    float day=1-evening(f.dusk);
    float early=seaMist(f.dusk);
    float window=(.34f+.66f*sat(-n.z+.36f*n.y))*expf(-.49f*q.z);
    V cool=mix(V(.49f,.62f,.78f),V(.91f,.555f,.35f),smooth(.42f,.8f,f.dusk));
    V ambient=mix(V(.045f,.037f,.076f),V(.114f,.108f,.155f),day);
    V illumination=ambient+cool*(day*(.19f+window*(.96f-.21f*early)));
    V lamp=V(1.86f,.806f,.249f);
    float fall=(.28f+1.97f*cosine)/(.62f+d2);
    float mask=1;
    if(k!=Bulb&&cosine>.015f&&glow>.06f&&q.y<2.05f){
        float distance=len(v)-.106f;
        if(distance>.02f&&ornament(frame,q+n*.003f,unit(v),distance,g,distance,true))mask=.38f;
    }
    float patch=.72f+.28f*noise(q.x*.55f+seed*6,q.y*.4f+q.z*.3f);
    illumination+=lamp*((.12f+glow)*(.235f+patch*fall*mask));
    if(room==BakeRoom){
        V flame=V(-1.21f,1.32f,3.86f)-q;
        float heat=bake::now.flame*(.94f+.06f*sinf(f.time*6))+.26f*bake::now.heat;
        illumination+=V(4.6f,1.3f,.25f)*(heat*(.33f+sat(dot(n,unit(flame))))/(.47f+dot(flame,flame)));
    }
    // Leave amber pools on the table, cooler half-light between them.
    float edgeOfPool=smooth(.31f,1.31f,fabsf(q.x-x));
    float back=smooth(2.47f,5.16f,q.z);
    float lower=smooth(.08f,1.02f,q.y);
    illumination=illumination*mix(V(1),V(.36f,.42f,.66f),back)*(.69f+.31f*lower)*(1-.26f*edgeOfPool);
    if(k==Wood){
        float grain=noise(q.x*3+q.z*3,52*q.y+noise(q.z*5,q.x*3));
        pigment=pigment*(.74f+.42f*grain);
        if(q.y<.06f)pigment=pigment*mix(V(.57f),V(1),smooth(.006f,.036f,grid(q.x*2.75f)));
    }
    if(k==Wall)pigment=pigment*(.83f+.27f*noise(q.x*3+q.z*4,q.y*2));
    if(k==Fabric)pigment=pigment*(.77f+.22f*smooth(.02f,.25f,grid(q.x*8.2f)));
    // Small pockets of shade anchor the saucers and flowers to the runner.
    float zTable=1.41f+.18f*fmodf(bay,2.f);
    if(k==Fabric&&q.y>.869f&&q.y<.90f&&n.y>.98f){
        float dx=q.x-x,dz=q.z-zTable;
        float dish=squarePane(fabsf(dx)-.481f)+squarePane(dz-copysignf(.044f,dx));
        float contact=squarePane(dx-.06f)+squarePane(dz-.14f);
        float holder=squarePane(dx-.068f)+squarePane(dz+.243f);
        pigment=pigment*(1-.6f*expf(-dish*26)-.48f*expf(-fminf(holder,contact)*58));
        pigment=pigment*(.95f+.05f*smooth(.011f,.022f,grid((dx+.16f)*5.5f)));
    }
    float edge=1-sat(-dot(n,unit(r)));
    V col=pigment*illumination;
    if(k==Gilt||k==Marble||k==Metal){
        float spec=powf(sat(dot(unit(unit(v)-unit(r)),n)),34.f);
        col+=lamp*((.055f+.4f*glow)*(spec+.26f*edge*edge)*mask);
    }
    if(k==Bulb)return pigment*V(1.13f,.82f,.43f)*(.416f+6.67f*glow);
    // Keep the highlights of a hanging lamp local to its shade, even with
    // the preview bloom turned off. Objects in front occlude the halo.
    for(int i=0;i<2;i++){
        V delta=(i?rear:pendant)+up(.17f)-o;
        float alongRay=dot(delta,r)/dot(r,r);
        V gap=delta-r*alongRay;
        if(alongRay>0&&alongRay<farT+.2f)
            col+=V(.418f,.144f,.019f)*(glow*expf(-dot(gap,gap)*9.8f));
    }
    // Two thin curls of vapour above the soup. Evaluate only where a ray
    // crosses the table before hitting anything, in the room's own coordinates.
    if(room==SupperRoom&&r.z>.16f){
        float s=(1.47f-o.z)/r.z;
        V a=o+r*s;
        if(a.y>.94f&&a.y<1.85f&&s<farT+.27f){
            float j=fminf(3,fmaxf(0,fl((a.x+4.84f)/2.42f)));
            float offset=(j-1.5f)*2.42f;
            float hand=copysignf(1.f,a.x-offset);
            s=(1.41f+.18f*fmodf(j,2.f)+.044f*hand-o.z)/r.z;
            a=o+r*s;
            float h=a.y-1.041f;
            float dx=a.x-offset-.481f*hand;
            if(fabsf(dx)<.23f&&h>0&&h<.53f&&s<farT){
                float phase=f.time*(6.283185f/3.f)+seed*24+j*2+hand;
                float fold=sinf(25*h-phase)+.44f*sinf(17*h-phase*2);
                float radial=fabsf(dx+(.009f+.079f*h)*fold);
                float mist=(1-smooth(.004f,.046f+.12f*h,radial))*(1-smooth(.08f,.52f,h));
                col+=V(.23f,.176f,.13f)*(mist*(.44f+.29f*cosf(h*16-phase))*(.52f+glow));
            }
        }
    }
    return col*(.93f+.14f*seed);
}

#include "parlour.cuh"

// Droplets are attached to each pane in metric coordinates. Keep the central
// wipe clear. Condensation grows on the cold perimeter, especially at dawn.
__device__ __noinline__ V windowPane(const Geo& g,const Film& f,V original,V tint,int lot,
                                    V p,V n,V d,float t,bool secondary){
    const auto& h=houseData[lot];
    if(h.trade< -1||h.trade>=RoomForms-1||dot(n,h.f)<.985f)return original;
    V a=localHouse(h,p);
    bool lower=fabsf(a.z-.1725f)<.009f;
    if(!lower&&fabsf(a.z-.3735f)>.009f)return original;
    float bays=h.width>7.7f?4.f:3.f,span=h.width/bays;
    float slot=fl((a.x+.5f*h.width)/span),floor=lower?0.f:fl(a.y/3.32f);
    float x=a.x+.5f*h.width-(slot+.5f)*span;
    float y=a.y-3.32f*floor;
    float width=lower?.83f*span:fminf(1.24f,.59f*span);
    float height=lower?1.99f:1.68f;
    float v=y-(lower?1.58f:1.6932f);
    float rim=fminf(.5f*width-fabsf(x),.5f*height-fabsf(v));
    if(rim<-.004f||(!lower&&floor<1))return original;
    V u=V(-h.f.z,0,h.f.x);
    int room=lower&&h.trade>=0?h.trade:RoomForms-1;
    if(lower&&bake::now.enabled&&lot==bake::site.address)room=BakeRoom;
    float open=room==RoomForms-1?.12f+.86f*smooth(.22f,.92f,tint.x):1;
    float glow=innerLight(f,h,slot,floor)*open;
    float seed=fract(h.lot+floor*.43f);
    float blend=1-smooth(29,64,t);
    float near=1-smooth(9,24,t);
    V glassSky=skyAt(reflected(d,n),f,p);
    float asleep=nocturne::clockFace.sky.enabled==2?evening(f.dusk)*(1-smooth(.001f,.38f,glow)):0;
    V cheap=mix(mix(V(.068f,.082f,.123f),V(.008f,.015f,.034f),asleep),V(.82f,.335f,.088f),glow);
    cheap=cheap*(.62f+.38f*noise(a.x*1.79f,y*2.11f))+.06f*glassSky;
    if(secondary||near<=0)return mix(original,cheap,blend);
    float mist=seaMist(f.dusk);
    float frost=1-smooth(.01f,.226f,rim+.052f*noise(a.x*8,a.y*8)-.027f);
    float fp=t*len(f.vertical)/f.h;
    float grain=(1-smooth(.003f,.018f,fp))*(1-smooth(5,15,t));
    float warp=.0057f+.009f*h.age;
    float ax=noise(x*3.38f+seed*32,y*1.94f)-.5f;
    float ay=noise(x*1.36f+seed*32,y*3.81f)-.5f;
    float water=0,shine=0;
    if(grain>0){
        float a0=fl(x*18),b0=fl(v*9);
        float drop=hash(int(a0),int(b0+seed*77));
        float dx=fract(x*18)-.25f-.5f*drop;
        float dy=fract(v*9)-.28f-.44f*hash(int(a0+37),int(b0));
        float r=sqrtf(dx*dx+dy*dy*2.17f);
        float edge=.048f+.116f*drop;
        float amount=grain*smooth(.52f,.79f,drop)*(.16f+.84f*frost)*(.31f+.69f*mist);
        water=amount*(1-smooth(edge-.026f,edge+.023f,r));
        shine=water*(.11f+.54f*smooth(-.01f,.06f,dy-dx*.21f));
        ax+=water*dx*43;ay+=water*dy*43;
    }
    if(guild::enabled&&f.finish&&f.upkeep&&f.weathered&&grain>0&&t<13&&storm.air)
        guild::rainGlass(p,a.x,v,fp,t,lower,seed,f.time,ax,ay,water,shine);
    V perturbed=unit(n+(u*ax+up(ay))*warp);
    V rd=reflected(d,perturbed);
    V street=streetImage(g,f,p,n,rd);
    float graze=1-sat(dot(n,-d));
    float daylight=1-evening(f.dusk);
    float ratio=.107f+.211f*daylight+.47f*powf(graze,3.1f);
    float view=smooth(.045f,.29f,dot(n,-d));
    float scale=10/h.width;
    V origin(a.x*scale,y,0);
    V ray=V(dot(u,d)*scale,d.y,-dot(n,d));
    V inside;
    if(lower&&cafeDoor.fitted&&lot==cafeDoor.lot){
        if(!parlour::shade(g,f,parlour::point(h,p),ray,inside))inside=cheap;
    }else inside=inRoom(g,f,origin,ray,room,glow,seed);
    if(asleep>0)inside=mix(inside,inside*V(.014f,.031f,.078f)+V(.002f,.005f,.012f),asleep);
    float chamois=1-smooth(.018f,.066f,fabsf(sqrtf(x*x+squarePane(v+.24f))-.58f));
    float wipe=chamois*grain*(.021f+.018f*noise(x*33,v*33));
    float veil=sat((.02f+.082f*mist)+frost*(.055f+.42f*mist)+wipe+.086f*water);
    V wash=mix(V(.286f,.391f,.472f),V(.296f,.156f,.088f),glow);
    if(guild::enabled&&f.finish&&f.upkeep&&f.weathered&&!lower&&floor==1&&t<13)
        guild::lights(h,slot,x,v,width,glow,daylight,fp,t,inside,ratio);
    V result=mix(inside*(.88f-.34f*(1-open)),street*1.46f,sat(ratio+.18f*water+.17f*(1-view)));
    result=mix(result,wash,veil)+V(.74f,.87f,1)*shine;
    result=result*(.83f+.17f*smooth(.002f,.063f,rim));
    return mix(cheap,result,near);
}
