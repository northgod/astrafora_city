#pragma once
// Optical surface only. No water grid or new triangles. The pose buffer is
// already on the GPU for moving hulls. Read the very same frame in the shader.
constexpr int MaxKeels=12;
struct WaterPlan {
    float cx,cz,radius,edge;
    int mode,count,index[MaxKeels],floatRig,guestRig;
    const Pose *pose;
};
__constant__ WaterPlan river;
__constant__ oldChannel::Chart oldCourse;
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
    if(river.mode==0||t>64||y>5.8f||y<-.15f)return color;
    float b=canalBank(p);
    if(fabsf(b)>12.4f){
        auto loc=oldCourse.locate(p);
        if(loc.reach<=0)return color;
        b=loc.halfWidth()-fabsf(loc.z);
        y-=.21f-loc.s*.000106f;
    }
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
// Streaks travel along the winding centreline. Inner lines crowd at the
// narrowing, then peel away from the measured ends of the two bridge piers.
D void cutWaves(V p,float depth,float t,Wash& wash,float& bankDist){
    auto q=oldCourse.locate(p);
    if(q.reach<=0)return;
    float edge=q.halfWidth()-fabsf(q.z);
    if(edge< -1.5f)return;
    float fade=q.reach*smooth(115,49,depth);
    bankDist=edge;
    float bend=smooth(10,0,edge),neck=q.opening();
    float phase=q.phase()-t;
    float drift=phase*.43f;
    float z=q.z*(.46f+.54f*neck);
    float trace=z+.16f*sinf(phase*.61f+z*.47f)+.41f*sinf(phase*.18f+z*1.3f);
    float streak=smooth(.57f,.88f,noise(trace*3.8f,drift*.83f));
    float strength=(.29f+.71f*neck)*(1-.73f*bend);
    float wake=0,eddy=0;
    if(fabsf(q.s-115)<47||fabsf(q.s-765.4f)<51){
        bool first=q.s<400;
        float side=q.z<0?-1.f:1.f;
        // BR05 is oblique. Its two downstream noses are at different stations.
        float u=q.s-(first?115.f:765.4f)-(first?-.03f:.42f)*q.z;
        float v=fabsf(q.z)-(first?6.67f:6.62f);
        float len=first?5.f:8.7f;
        float out=fmaxf(0,u-len);
        float feather=smooth(29,1,out)*smooth(-len-4,-len,u);
        float lane=fabsf(v+.46f*sinf(out*1.18f-t*1.54f)*smooth(0,4,out));
        float bow=smooth(2.14f,1.27f,sqrtf(v*v+(u+len)*(u+len)));
        float fan=lane-1.72f-out*.18f;
        wake=feather*(.33f*bow+smooth(.64f,.02f,fabsf(fan))*(.24f+.73f*streak));
        eddy=feather*smooth(3.1f,.55f,lane)*smooth(len-1,len+3,u);
        wash.slope+=q.across*((v<0?-side:side)*fade*(.067f*wake+.043f*eddy*cosf(fan*4-t*2)));
    }
    float roll=sinf(phase*3.15f+.76f*sinf(trace*1.45f+phase*.41f));
    float vein=sinf(phase*.94f+trace*8.5f);
    float gust=.79f+.25f*cosf(.091f*q.s+.39f*t);
    wash.slope+=(q.down*(roll*.019f+streak*.031f)+q.across*(vein*.016f))*
        (fade*strength*gust*(1+.63f*q.jet()));
    float white=.039f*streak*strength*(.83f+q.jet())+.051f*eddy+.38f*wake;
    wash.crest+=fade*white*smooth(75,12,depth);
    wash.shade+=fade*(.14f*eddy+.28f*smooth(2.1f,.05f,edge));
}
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
    float a=.036f*cosf(rippleField::primary(p,t));
    float b=.022f*cosf(rippleField::secondary(p,t));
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
// Read the moving triangle's own UVs, never its world coordinate. The
// dorsal and ventral seams stay inside the same strip at every mip level.
__device__ __noinline__ V scaleColour(const Tri& a,V at,float pixel){
    int kind=baseMode(a.mat.mode);
    V data=visitorSkin(kind)?a.mat.albedo:loom::decode(a.mat.albedo);
    V u=loom::unpack(data.x),s=loom::unpack(data.y)-u,t=loom::unpack(data.z)-u;
    V n=cross(a.e,a.f);
    n=n/fmaxf(dot(n,n),1e-22f);
    V d=cross(a.f,n),e=cross(n,a.e);
    V uv=u+s*dot(at-a.a,d)+t*dot(at-a.a,e);
    float x=.028f+.944f*sat(uv.x),v=sat(uv.y);
    if(visitorSkin(kind)){
        // Measured strip edges in the 2048 master. Inset each edge by
        // more than a texel at the last sampled mip (including preload).
        bool big=kind==WelsHide,small=kind==StickleHide;
        float start=big?0.f:small?1596.f:1119.f;
        float span=big?1119.f:small?452.f:477.f;
        float height=(span-80.f)/2048.f;
        V back=rgb(big?0x383a2f:small?0x35635f:0x335961);
        V flank=rgb(big?0x71664e:small?0x7d9a89:0xb8cbd1);
        V base=mix(back,flank,smooth(.14f,.52f,v));
        base=mix(base,rgb(big?0xd5c192:small?0xe0c5a0:0xe6e6ce),smooth(.58f,.92f,v));
        auto sheet=loom::library[sw::visitor_skins];
        if(!sw::active||!sheet.handle)return base;
        float footprint=pixel*fmaxf(.944f*len(d*s.x+e*t.x),height*len(d*s.y+e*t.y));
        float lod=fminf(4.f,log2f(fmaxf(1.f,sheet.w*footprint))-.25f);
        auto sample=tex2DLod<float4>(sheet.handle,x,(start+40.f)/2048.f+height*v,lod-sheet.first);
        float dye=(.32f+.61f*smooth(.026f,.205f,x))*(1-smooth(.042f,.185f,footprint));
        V c=mix(base,V(sample.x,sample.y,sample.z),dye);
        float gill=x-.199f-.032f*sinf(v*5.48f);
        return c*(1-.32f*smooth(.009f,.001f,fabsf(gill))*smooth(.26f,.44f,v)*smooth(.85f,.56f,v));
    }
    const int row=loom::index(a.mat.albedo)-loom::fishFirst;
    V back=row==0?rgb(0x554630):row==1?rgb(0x354e59):row==2?rgb(0x40472a):rgb(0x706053);
    V flank=row==0?rgb(0xd69b51):row==1?rgb(0xb7c9d4):row==2?rgb(0xa5a33c):rgb(0xaca087);
    V base=mix(back,flank,smooth(0,.56f,v));
    base=mix(base,rgb(0xe5dac0),smooth(.58f,1,v));
    auto sheet=loom::library[sw::river_scales];
    if(!sw::active||!sheet.handle)return base;
    float footprint=pixel*fmaxf(.944f*len(d*s.x+e*t.x),.215f*len(d*s.y+e*t.y));
    float lod=fminf(4.f,log2f(fmaxf(1.f,sheet.w*footprint))-.28f);
    float y=(row+.07f+.86f*v)*.25f;
    auto c=tex2DLod<float4>(sheet.handle,x,y,lod-sheet.first);
    // The bony operculum and muzzle have finer markings than the flank.
    float pattern=smooth(.015f,.255f,x)*(1-smooth(.039f,.19f,footprint));
    return mix(base,V(c.x,c.y,c.z),.76f*pattern+.24f*(1-smooth(.039f,.19f,footprint)));
}
namespace shoal {
__device__ __noinline__ V matter(const Geo&,const Film&,int,V,V,float,float,float);
}
D V shallowLight(const Geo& g,const Film& f,V p,V d,V n,float dist,float bank,float light,float pool,float lee,float bar,float bedWeight,float opacity){
    // Shallow shelf near masonry and a darker navigable channel. A proxy bed
    // supplies colour where the survey has no submerged terrain.
    float shallow=1-smooth(.12f,4.95f,bank);
    if(bank<-.60f||fabsf(p.y)>.1f)shallow=.06f;
    // Only the near reach by the fishing platform has a mapped shelf at
    // the elevated water level. Fade the extra ray before the far LOD.
    if(pool>0)shallow+=pool*(.31f+.59f*lee-shallow);
    float depth=2.96f-2.42f*shallow;
    depth+=pool*bar*(riverLife::gravelDepth-depth);
    float cosine=sat(dot(-d,n)),r=.7501875f;
    V ray=d*r+n*(r*cosine-sqrtf(1-r*r*(1-cosine*cosine)));
    float path=depth/fmaxf(.45f,-ray.y); // metres through water
    V bottom(0.223f,.278f,.226f);
    bool full=river.mode==2&&dist<38&&p.y>-.12f&&p.y<.12f;
    bool local=pool>0;
    full=full||local;
    bool object=false;
    V submerged;float mask=0;
    if(full||bedWeight>0){
        float limit=bedWeight>0?6.f:path;
        V entry=p-up(.006f);
        int hit=trace(g,entry,ray,limit,false);
        if(hit>=0){
            const Tri& a=g.tris[hit];
            int mode=baseMode(a.mat.mode);
            if(bedWeight>0&&(mode==RiverBed||mode==RiverRock||mode==CanalSilt)){
                V h=entry+ray*limit;
                // As attenuation and lens footprint hide individual grains,
                // retain the substrate's average colour. No grit or shadow
                // ray for a swath of deep water beyond the transition.
                float detail=smooth(1.68f,.86f,limit)*smooth(12.f,4.f,dist);
                V col=a.mat.albedo*a.mat.albedo*((.22f+.40f*light)*(1-.91f*smooth(.53f,.94f,f.dusk)));
                if(detail>0)col=mix(col,shoal::matter(g,f,hit,h,ray,dist+limit,p.y-h.y,light),detail);
                float optical=limit*opacity;
                V lightThrough(expf(-1.15f*optical),expf(-.64f*optical),expf(-.62f*optical));
                V ambient=mix(V(.009f,.126f,.146f),V(.005f,.013f,.036f),smooth(.52f,.94f,f.dusk));
                V actual=col*lightThrough+ambient*(V(1)-lightThrough)*(.45f+.55f*light);
                if(bedWeight>=1)return actual;
                V before=bottom*V(expf(-1.38f*path),expf(-.68f*path),expf(-.58f*path));
                return mix((before+ambient*(1-expf(-.58f*path)))*(.45f+.55f*light),actual,bedWeight);
            }
            if((full||bedWeight>0)&&mode!=Stream&&mode>=0&&mode<Card){
                V al=a.mat.albedo;
                if(local){
                    // Fish, weed and piles refract through the same interface.
                    // Keep the dark back and the fine silver line on each flank.
                    V face=unit(cross(a.e,a.f));if(dot(face,ray)>0)face=-face;
                    float key=sat(dot(f.sun,face)),rim=1-sat(dot(face,-ray));
                    V h=entry+ray*limit;
                    float lightNet=waterLace(h.x,h.z,f.time,dist*len(f.vertical)/f.h);
                    float sky=.62f+.26f*face.y+.66f*key;
                    if(visitorSkin(mode)||(mode==IgnisSilk&&loom::scales(loom::index(al)))){
                        float pixel=(dist+limit)*len(f.vertical)/(f.h*fmaxf(.32f,fabsf(dot(face,ray))));
                        al=scaleColour(a,h,pixel);mode=Plain;
                    }
                    submerged=al*al*sky*(.84f+lightNet*(.32f+.76f*light));
                    if(mode==Plain){
                        float gleam=powf(sat(dot(face,unit(f.sun-ray))),34)*light;
                        submerged+=al*(.095f*rim+.35f*gleam);
                    }
                    // The blue-green veil thickens with the optical path.
                    // A fish breaking the film regains its warm colour.
                    float veil=smooth(0,.47f,limit);
                    submerged=mix(submerged,submerged*V(.51f,.72f,.83f)+V(.004f,.028f,.042f),veil);
                    // limit is along the refracted ray, as is path. Using
                    // vertical depth here made bottom feeders vanish at an angle.
                    mask=pool*smooth(path,path*.87f,limit);
                    path+=mask*(limit-path);
                }else{
                    object=true;path=limit;
                    // Beyond the fishing platform the fish payload is still
                    // encoded UV data. Never square it as a colour.
                    if(visitorSkin(mode)||(mode==IgnisSilk&&loom::scales(loom::index(al)))){
                        V normal=unit(cross(a.e,a.f));
                        float pixel=(dist+limit)*len(f.vertical)/(f.h*fmaxf(.32f,fabsf(dot(normal,ray))));
                        al=scaleColour(a,entry+ray*limit,pixel);
                    }
                    bottom=al*al*.52f;
                }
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
    if(local){
        float silt=fbm(q.x*2.9f,q.z*2.9f);
        float sand=noise(q.x*63,q.z*63);
        float grit=noise(q.x*22+1.31f*silt,q.z*22);
        float chips=smooth(.51f,.73f,grit)*smooth(.24f,.55f,silt);
        V gravel=mix(V(.046f,.084f,.058f),V(.253f,.30f,.156f),silt);
        gravel=gravel*(.79f+.37f*sand+chips*.79f)*mix(V(1),V(1.22f,1.06f,.87f),bar);
        if(mask<.998f&&light>0&&lee>.15f&&f.sun.y>.18f){
            // The surface is transparent to sunlight up to the next crest.
            float stop=(depth-.025f)/f.sun.y;
            if(trace(g,q,f.sun,stop,true)>=0)gravel=gravel*(1-.65f*lee);
        }
        bottom=mix(bottom,gravel,pool*.79f);
        bottom=mix(bottom,submerged,mask);
    }
    float optical=path*opacity;
    V transmission(expf(-1.38f*optical),expf(-.68f*optical),expf(-.58f*optical));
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
        if(full&&!local&&!object&&bank>.55f&&f.dusk<.94f){
            V offset=V(-f.sun.x,.01f,-f.sun.z);
            float shadow=20.f;
            float sky=trace(g,p+offset*(.36f+.17f*pattern)+up(.008f),f.sun,shadow,true)<0?1.f:0.f;
            light+=fade*.27f*(sky*(1-smooth(.65f,.94f,f.dusk))-light);
        }
    }
    float fill=.45f+.55f*light;
    if(local)fill+=pool*(.17f*(1-light)*(1-dark)-.071f*light);
    return (bed*transmission+scatter*(V(1)-transmission))*fill;
}
