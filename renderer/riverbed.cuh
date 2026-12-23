#pragma once
// The triangle BVH supplies the opaque hull and visibility. Fine sediment is
// evaluated on that surface only, including through a refracted camera ray.
// No per-pebble allocations, temporal seeds, or changes to the city's BVH at
// LOD boundaries. Coordinates are relative to the gate, not the moving eye.
namespace shoal {
__constant__ float4 stores;
__constant__ float4 suspension;
__constant__ float returnCloud;
D V local(V p){
    V q=p-V(westFrame.x,0,westFrame.y);
    return {q.x*westFrame.z+q.z*westFrame.w,p.y,q.z*westFrame.z-q.x*westFrame.w};
}
D V landing(V p){
    V d=p-V(loftFrame.x,0,loftFrame.y);
    return {d.x*loftFrame.z+d.z*loftFrame.w,p.y,d.z*loftFrame.z-d.x*loftFrame.w};
}
D float returnFlow(V p){
    return raceFrame.w?raceFrame.z*riverLife::outfall(p.x,p.z):0.f;
}
D float turbid(V p){
    // Keep old bed pigment separate from the much shorter-lived plume.
    float4 a=suspension;
    float u=p.x;
    float cloud=a.x+(a.y-a.x)*smooth(18,87,u)+(a.z-a.y)*smooth(87,225,u)+(a.w-a.z)*smooth(225,265,u);
    float main=.28f*smooth(200,258,u)+.71f*cloud;
    // This pocket still holds its own suspended material when the gate is
    // shut. Only the additional flushing of the bed depends on the jet.
    if(raceFrame.w&&u>314&&u<340){
        float branch=.28f-.24f*raceFrame.z+.71f*returnCloud;
        main+=(branch-main)*riverLife::outfall(u,p.z);
    }
    return 1+main*smooth(391,351,u);
}
D V atten(float t){
    return {expf(-.45f*t),expf(-.248f*t),expf(-.268f*t)};
}
// A cell contains an oriented elliptical Gaussian on the ground. Its tangent
// gradient shades the curved cap, a smaller offset lobe darkens the contact.
// Neighbouring cells overlap. Filter unresolved layers into the parent tint.
D void grit(V a,float footprint,float sand,V light,V& albedo){
    float scale=8.f;
    a.x+=.18f*noise(a.x*1.91f,a.z*2.72f);
    a.z+=.16f*noise(a.z*2.307f,a.x*3.42f);
    // Footprints and the water column limit the useful detail. Each level
    // halves the spacing while preserving the coarser layer underneath.
    float scatter=noise(a.x*1.85f,a.z*2.71f);
    #pragma unroll 1
    for(int k=0;k<8;k++,scale*=2){
        float size=footprint*scale;
        if(size>=.54f)break;
        float fade=smooth(.54f,.135f,size);
        float x=(a.x-.42f*a.z)*scale+1.71f*k,z=(a.z+.42f*a.x)*scale+4.37f*k;
        int i=int(fl(x)),j=int(fl(z));
        float coverage=0,shade=0;
        V stone;
        // Only the two closest centres per axis can contribute appreciably.
        #pragma unroll
        for(int b=0;b<4;b++){
            int u=i+(b&1),v=j+(b>>1);
            float r=hash(u+113*k,v-7*k),s=hash(u+31,v+243*k),h=hash(u-41,v+27);
            float dx=x-u+.38f*(r-.5f),dz=z-v+.34f*(s-.5f);
            float lean=(s-.5f)*1.48f;
            float rad=.128f+.302f*h;
            float px=(dx+lean*dz)/rad,py=(dz-lean*dx)/(rad*(.57f+.37f*r));
            float d2=px*px+py*py;
            if(d2>5.f)continue;
            float g=expf(-1.42f*d2);
            float alpha=smooth(.179f,.316f,g);
            float key=sat(.46f+.32f*g+.71f*((px-lean*py)*light.x+(py+lean*px)*light.z));
            float warm=hash(u-37*k,v+29);
            V tint=mix(V(.75f,.83f,.915f),V(1.193f,1.06f,.84f),warm);
            stone+=tint*(alpha*(.475f+.71f*key+.29f*s));
            coverage+=alpha;
            shade+=g*(1-alpha);
        }
        float gain=fade*(k<2?(1-.91f*sand)*(.14f+.86f*smooth(.14f,.63f,scatter)):k<4?.62f-.41f*sand:.38f);
        float strength=gain*(k==0?.87f:k<3?.77f:.67f);
        V delta=(stone-V(coverage))*(1/fmaxf(1,coverage))-V(.81f*shade);
        albedo=albedo*hi(V(.21f),V(1)+delta*strength);
    }
}
D float strata(float x,float y,float width){
    float h=fract(y),u=fract(x+.49f*fl(y));
    return smooth(.006f,.031f+width,fminf(h,1-h))*smooth(.005f,.016f+.53f*width,fminf(u,1-u));
}
D float noon(const Film& f){
    const auto& cycle=nocturne::clockFace.sky;
    return cycle.enabled?sat(cycle.beam+.36f*cycle.silver):1-smooth(.50f,.94f,f.dusk);
}
D V sunAxis(const Film& f){return unit(V(f.sun.x*.751f,sqrtf(.436f+.564f*f.sun.y*f.sun.y),f.sun.z*.751f));}
// Two banks of refracted light ride the same moving lace used by the surface.
D float lace(V p,const Film& f,float footprint){
    float a=waterLace(p.x+.11f*f.time,p.z,f.time,footprint);
    float b=waterLace(.61f*p.x+.91f*p.z,.91f*p.x-.71f*p.z,f.time+1.3f,footprint);
    return .26f*a+.54f*b+1.65f*smooth(.57f,.98f,a+b*.56f);
}
__device__ __noinline__ V matter(const Geo& g,const Film& f,int hit,V p,V d,float dist,float height,float lit){
    const Tri& face=g.tris[hit];
    V n=unit(cross(face.e,face.f));if(dot(d,n)>0)n=-n;
    int mode=baseMode(face.mat.mode);
    V albedo=face.mat.albedo;
    V q=local(p),sun=sunAxis(f);
    float footprint=dist*len(f.vertical)/(f.h*fmaxf(.23f,fabsf(dot(d,n))));
    bool fish=visitorSkin(mode)||(mode==IgnisSilk&&loom::scales(loom::index(albedo)));
    bool bed=mode==RiverBed,rock=mode==RiverRock;
    float cloud=noon(f);
    if(fish)albedo=scaleColour(face,p,footprint);
    else if(bed){
        float u=q.x,v=q.z;
        float pond=smooth(200,238,u)*smooth(388,354,u);
        float delta=riverLife::dredgeOffset(u,v),cut=riverLife::dredged(u,delta);
        float flow=fbm(u*.84f,v*1.53f);
        float mottled=noise(u*3.27f,v*3.63f);
        float fill=dot(riverLife::siltWeights(u,v,raceFrame.w?raceFrame.z:0),V(stores.x,stores.y,stores.z));
        float veil=smooth(.015f,.30f,fill*(.47f+1.13f*flow+.18f*mottled));
        float track=cut*(1-veil);
        float sand=sat(.14f+.77f*pond+.56f*(flow-.52f)+.09f*mottled-.14f*track);
        // Surface colour varies continuously across neighbouring triangles.
        // Keep the baked colour only for export and the cheapest fallback.
        albedo=mix(V(.528f,.505f,.415f),V(.516f,.408f,.289f),sand);
        float streak=sinf(v*29+flow*6.1f+u*1.8f);
        albedo=albedo*(.65f+.49f*flow+.26f*mottled+.048f*streak*sand);
        float teeth=.42f*sinf(delta*17+.68f*flow)+.26f*sinf(delta*34+flow);
        float pass=smooth(.05f,.55f,fract(.46f*u+.04f*delta+.056f*flow));
        albedo=mix(albedo,V(.747f,.612f,.431f)*(.87f+.24f*pass+.31f*teeth),.84f*track);
        // Pale repaired courses show through scour. Silt covers them in lobes.
        float apron=smooth(17,25,u)*smooth(193,168,u)*smooth(.56f,.27f,flow+.24f*mottled)*(1-veil);
        if(apron>0){
            float seam=strata(u*1.34f,v*2.27f,footprint*2);
            albedo=mix(albedo,V(.61f,.566f,.465f)*(.54f+.54f*seam),apron);
        }
        // Pale tongues of new sand bury the teeth. Older fines darken in
        // irregular banks; the ripples are tied to the bed, never the lens.
        V fines=mix(V(.68f,.548f,.37f),V(.325f,.303f,.18f),
                    smooth(.12f,.85f,fill+.33f*stores.w*pond+.42f*(flow-.52f)));
        albedo=mix(albedo,fines*(.64f+.43f*flow+.28f*mottled+.074f*streak),.91f*veil);
        sand+=(1.f-sand)*veil;
        float jet=returnFlow(q);
        albedo=mix(albedo,V(.475f,.497f,.412f)*(.73f+.42f*mottled),.56f*jet);
        sand*=1-.84f*jet;
        V localSun(sun.x*westFrame.z+sun.z*westFrame.w,sun.y,sun.z*westFrame.z-sun.x*westFrame.w);
        // Unroll the two opposite slopes continuously in survey space.
        // The keeper's bar rises towards +z, the near dredge bank falls.
        q.z+=q.y*(.78f*smooth(23,17,u)*smooth(4,8,v)-.46f*pond);
        n=unit(mix(n,up(),.19f+.34f*pond)+V((mottled-.5f)*.23f,0,(flow-.5f)*.22f));
        float footprintInWater=footprint*(1+.058f*height*dist);
        if(f.immersion<=0)footprintInWater=fmaxf(footprintInWater,height*.0078f);
        grit(q,footprintInWater,fmaxf(apron,sand),localSun,albedo);
    }else if(mode==CanalSilt){
        // Sediment in the lee of nine piles. Water passes towards -X.
        // Use the landing's frame for both the noise and sunlight, never
        // the western basin's dredging history or the wall masonry courses.
        V a=landing(p);
        float s=loftPosts.y;
        float nearest=s*fminf(4.f,fmaxf(-4.f,roundf((a.x+.48f)/s)));
        float dx=a.x-nearest,dz=a.z-loftPosts.x;
        float mottled=fbm(a.x*2.91f,a.z*4.83f);
        float flow=fbm(a.x*.69f,a.z*2.71f);
        float lee=expf(-1.14f*(dx+.88f)*(dx+.88f)-3.21f*(dz-.11f)*(dz-.11f));
        float scour=expf(-4.9f*(dx-.2f)*(dx-.2f)-6.11f*dz*dz);
        float bank=smooth(3.71f,7.67f,fabsf(a.z)+flow-.41f);
        float fines=sat(.07f+.72f*bank+.76f*lee-.74f*scour+.76f*(flow-.5f)+.3f*(mottled-.5f));
        float ripple=sinf(19.f*a.x+6.5f*flow+1.7f*a.z);
        albedo=mix(V(.641f,.597f,.473f),V(.399f,.341f,.201f),fines)*
               (.61f+.41f*flow+.42f*mottled+.061f*ripple*(1-fines));
        V key(sun.x*loftFrame.z+sun.z*loftFrame.w,sun.y,sun.z*loftFrame.z-sun.x*loftFrame.w);
        grit(a,footprint*(1+.058f*height*dist),fines,key,albedo);
    }else if(rock||mode==Stone||mode==Wood){
        float grain=fbm(q.x*8.2f+q.y*13,q.z*11.3f-.38f*q.y);
        float moss=smooth(.40f,.72f,grain+.17f*n.y);
        albedo=mix(albedo*(.62f+.89f*grain),V(.26f,.36f,.145f),moss*.37f);
        if(rock)albedo=albedo*(.86f+.31f*noise(q.x*97+q.y*134,q.z*88+q.y*99));
        if(mode==Stone)albedo=albedo*(.66f+.34f*strata((q.x+q.z)*1.83f,q.y*3.8f,footprint*3));
    }else if(mode==Foam||mode==JetWater)albedo=V(.72f,.88f,.85f);
    else if(mode>=Card||mode<0||mode==IgnisSilk)albedo=V(.27f,.32f,.18f);
    float daylight=lit*expf(-.29f*height*turbid(local(p)));
    if(daylight>.022f&&dist<13.f&&(f.immersion>0||height<.89f)){
        float stop=fmaxf(.006f,(height-.015f)/sun.y);
        int id=trace(g,p+n*.0018f,sun,stop,false);
        if(id>=0&&g.tris[id].mat.mode!=Stream)daylight*=.15f;
    }
    float beam=lace(p-sun*(height/sun.y),f,footprint);
    float facing=sat(dot(n,sun));
    float rim=1-sat(dot(n,-d));
    fish=fish||mode==RiverFlank;
    float body=fish?.47f:mode==Leaf?.41f:.205f;
    V fill=V(.74f,1.02f,.97f)*((body+.14f*sat(n.y))*(.062f+.938f*cloud));
    V key=V(1.22f,1.05f,.84f)*(daylight*(.13f+.82f*facing)*(.27f+.95f*beam));
    V col=albedo*albedo*(fill+key);
    if(fish||mode==Plain){
        float gleam=powf(sat(dot(n,unit(sun-d))),38.f);
        col+=albedo*V(.84f,1.12f,1.17f)*(.141f*rim*cloud+gleam*.39f*daylight);
        if(fish)col+=V(.19f,.17f,.095f)*albedo*(.56f*rim+sat(-n.y)*.4f)*daylight;
    }
    return col;
}
// The same medium on both sides of a cut. Beyond the visible bed the
// background converges to the local colour of suspended material.
D V medium(V c,V p,V d,float t,float depth,const Film& f){
    V a=local(p);
    float muddy=turbid(a),sunlight=noon(f);
    // Looking across the return, also sample the water the ray passes into.
    if(fabsf(a.x-riverLife::outletX)<25&&a.z<15)
        muddy=.54f*muddy+.46f*turbid(local(p+d*fminf(.65f*t,5.f)));
    V pass=atten(t*muddy);
    float light=(.057f+.943f*sunlight)*expf(-.31f*depth);
    float plume=smooth(.59f,.93f,muddy-1)*(1-stores.w);
    V blue=mix(V(.009f,.113f,.149f),V(.107f,.181f,.104f),muddy-1);
    blue=mix(blue,V(.214f,.185f,.113f),.73f*plume);
    blue=blue*(1+.58f*d.y)*light;
    return c*pass+blue*(V(1)-pass);
}
// A short reflected ray can see a second fish, a stone, or the dark of the
// channel. Do not recurse through a second wave at grazing incidence.
__device__ __noinline__ V bounce(const Geo& g,const Film& f,V p,V d){
    float t=19.f;
    int id=trace(g,p,d,t,false);
    V c;
    if(id>=0&&g.tris[id].mat.mode!=Stream)c=matter(g,f,id,p+d*t,d,t,fmaxf(.01f,-t*d.y),noon(f));
    else t=19;
    return medium(c,p,d,t,0,f);
}
__device__ __noinline__ V window(const Geo& g,const Film& f,V p,V d,float dist){
    V a=local(p);
    float lee=riverLife::shelter(a.x,a.z)*smooth(22,16,a.x);
    V n=ripples(p,dist,f.time,displaced(p,dist,f.time).slope,f.dusk);
    n=unit(mix(n,up(),.23f+.52f*lee));
    float foam=0;
    if(f.strikes.count&&river.mode!=0){
        auto wake=feedingRun::surfaceWake(f.strikes,p,n);
        foam=sat(.71f*wake.light);
    }
    float ci=sat(dot(d,n));
    V reflected=d-n*(2*ci);reflected.y=-fabsf(reflected.y);
    constexpr float eta=1.333f;
    float ct2=1-eta*eta*(1-ci*ci);
    float ct=sqrtf(fmaxf(0,ct2));
    float R=ct2<=0?1.f:fresnelWater(ct);
    V water;
    // In the middle of the window only ~2% reflects. Spend a second ray
    // towards the rim, where the moving reflection is actually legible.
    water=V(.024f,.094f,.101f)*noon(f);
    if(R>.055f){
        V c=bounce(g,f,p-up(.002f),reflected)*V(.62f,.74f,.86f)+V(.008f,.031f,.045f)*noon(f);
        water=mix(water,c,smooth(.055f,.113f,R));
    }
    V white=V(.52f,.81f,.84f)*noon(f);
    if(ct2<=0)return mix(water,white,foam);
    V ray=d*eta+n*(ct-eta*ci);
    V o=p+up(.003f);
    float t=640;
    int id=trace(g,o,ray,t,false);
    V air;
    if(id<0)air=skyAt(ray,f,o,true);
    else{
        const Tri& a=g.tris[id];
        V al=a.mat.albedo;
        int mode=baseMode(a.mat.mode);
        if(visitorSkin(mode))al=scaleColour(a,o+ray*t,t*len(f.vertical)/f.h);
        // Negative material IDs are cloth stitches. Keep the panel tint
        // when looking up through the surface, even without a fabric atlas.
        if(mode>=Card||mode==IgnisSilk)al=V(.23f,.325f,.17f);
        if(mode==Stream)al=V(.135f,.29f,.32f);
        V normal=unit(cross(a.e,a.f));if(dot(normal,ray)>0)normal=-normal;
        air=al*al*(V(.52f,.63f,.83f)*(.33f+.28f*normal.y)+V(1.15f,.94f,.79f)*sat(dot(normal,f.sun)))*(.09f+.91f*noon(f));
        air=fog(air,t,ray,f,o);
    }
    return mix(mix(air*V(.76f,.93f,.92f),water,R),white,foam);
}
// Soft particles anchored in the water. A blend across all three axes
// avoids a change of particle field when the camera turns through 45 degrees.
D float flecks(V p,V d,float limit,float time){
    float sum=0;
    p.x-=.061f*time;p.y-=.014f*time;
    for(int axis=0;axis<3;axis++){
    float dir=d[axis],u=p[axis];
    if(fabsf(dir)<.12f)continue;
    for(int i=0;i<5;i++){
        float w=fl(u*.97f)+(dir>0?1+i:-i);
        float t=(w/.97f-u)/dir;
        if(t>limit)break;
        V h=p+d*t;
        float x=h[(axis+1)%3]*9.17f,y=h[(axis+2)%3]*9.17f;
        float s=hash(int(fl(x)),int(fl(y))+int(w)*23);
        float r=fract(x)-.13f-.74f*fract(s*29),z=fract(y)-.13f-.74f*fract(s*41);
        sum+=dir*dir*expf(-610.f*(r*r+z*z))*smooth(.72f,.98f,s)*smooth(.16f,.65f,t)*smooth(5,.9f,t);
    }
    }
    return sum;
}
__device__ __noinline__ V underwater(const Geo& g,const Film& f,V d,int hit,float t){
    V o=f.eye,c;
    if(hit>=0&&t<24.f){
        V p=o+d*t;
        if(g.tris[hit].mat.mode==Stream)c=window(g,f,p,d,t);
        else c=matter(g,f,hit,p,d,t,fmaxf(.003f,f.immersion-d.y*t),noon(f));
    }else t=24;
    c=medium(c,o,d,t,f.immersion,f);
    float scatter=fminf(5.f,t);
    V sun=sunAxis(f),a=local(o);
    V ray=V(d.x*westFrame.z+d.z*westFrame.w,d.y,d.z*westFrame.z-d.x*westFrame.w);
    float shaft=0;
    #pragma unroll
    for(int i=0;i<4;i++){
        V q=o+d*((i+.5f)*scatter*.25f);
        q+=sun*((o.y+f.immersion-q.y)/sun.y);
        float h=noise(q.x*2.44f+f.time*.17f,q.z*2.44f+.15f*sinf(f.time+q.x));
        shaft+=smooth(.56f,.84f,h);
    }
    float glow=noon(f)*expf(-.28f*f.immersion);
    float haze=turbid(a)-1;
    float particles=flecks(a,ray,scatter,f.time);
    float jet=returnFlow(a);
    if(jet>0){
        // Advect the second field along +L in fixed coordinates. Never
        // multiply elapsed time by a weight that follows a moving camera.
        float fromRace=flecks(V(a.z,a.y,-a.x),V(ray.z,ray.y,-ray.x),scatter,f.time*(1+1.8f*raceFrame.z));
        particles+=jet*(fromRace*1.23f-particles);
    }
    if(f.strikes.count&&river.mode!=0){
        const auto& e=f.strikes.events[0];
        if(e.power>2&&e.age>0&&e.age<2.64f){
            float air=feedingRun::entrained(e,o,d,t,len(f.vertical)/f.h);
            c+=V(.57f,.83f,.81f)*(glow*sat(air));
        }
    }
    return c+V(.85f,.93f,.86f)*glow*(shaft*scatter*.0033f+(.145f+.13f*haze)*particles);
}
} // namespace shoal
