#include "core.hpp"
#include <cuda_runtime.h>
#include <stdexcept>
#include <string>
#define D __device__ __forceinline__
D float fl(float a){return floorf(a);}
D float fract(float a){return a-fl(a);}
D float hash(int a,int b){return (scramble(uint32_t(a)*1327217885u+uint32_t(b)*475782917u)>>8)*5.96046448e-8f;}
D float noise(float x,float y){
    int a=int(fl(x)),b=int(fl(y));float u=fract(x),v=fract(y);u*=u*(3-2*u);v*=v*(3-2*v);
    return (hash(a,b)*(1-u)+hash(a+1,b)*u)*(1-v)+(hash(a,b+1)*(1-u)+hash(a+1,b+1)*u)*v;
}
D float fbm(float x,float y){
    return noise(x,y)*.52f+noise(x*2.1f-y*.4f,y*2.f+x*.4f)*.27f+noise(x*4.6f+y,y*4.9f-x)*.14f+noise(x*10,y*10)*.07f;
}
D float bound(const Node& b,V a,V inv,float limit){
    V v=(b.low-a)*inv,w=(b.high-a)*inv,l=lo(v,w),h=hi(v,w);
    float s=fmaxf(fmaxf(l.x,l.y),fmaxf(l.z,0)),e=fminf(fminf(h.x,h.y),fminf(h.z,limit));
    return s<=e?s:1e10f;
}

__constant__ Pattern catalog[MaxForms];
// Intersect an upright master in its own unit box. The instance, projection
// and falloff are independent of the order in which pixels are visited.
__device__ __noinline__ unsigned ornament(const Tri& panel,V a,V d,float limit,const Geo& geo,float &where,bool any){
    V o=toLocal(panel,a-panel.a),r=toLocal(panel,d);
    V inv(1.f/(fabsf(r.x)<1e-12f?1e-12f:r.x),1.f/(fabsf(r.y)<1e-12f?1e-12f:r.y),1.f/(fabsf(r.z)<1e-12f?1e-12f:r.z));
    V a1=(V(-.5001f)-o)*inv,a2=(V(.5001f)-o)*inv,L=lo(a1,a2),H=hi(a1,a2);
    float nearT=fmaxf(L.x,fmaxf(L.y,L.z)),farT=fminf(H.x,fminf(H.y,H.z));
    if(farT<.00045f||nearT>=limit||nearT>farT)return 0;
    const Pattern book=catalog[panel.mat.mode-Panel];
    V v=geo.eye-panel.a;
    const float dist2=dot(v,v),depth=panel.f.z;
    // Use a fixed reference raster for LOD. Moving and settled frames agree.
    // Slightly stagger the switches of adjacent frames without temporal noise.
    float jitter=.91f+.18f*hash(int(panel.a.x*73),int(panel.a.z*69+panel.a.y*17));
    float gap=fmaxf(depth*.080f,fminf(panel.f.x,panel.f.y)*.0056f)*geo.lens*jitter;
    // Longer range on oblique surfaces. A fixed pattern on the master
    // spreads the switch over a band, without a clock or a frame counter.
    float cosine=fabsf(r.z)*depth;
    gap*=1.f+.76f*(1.f-cosine);
    bool coarse=geo.quality==Flat||(geo.quality==Adaptive&&dist2>gap*gap);
    if(coarse&&geo.quality==Adaptive&&cosine>.245f&&dist2<gap*gap*1.69f){
        float mid=-o.z*inv.z;
        float z=hash(__float2int_rd((o.x+mid*r.x)*256),__float2int_rd((o.y+mid*r.y)*256));
        coarse=dist2>gap*gap*(1.f+.69f*z);
    }
    if(coarse&&cosine>.245f){
        // A two-sided cutout. The depth and the surface normal come from
        // the same source face, including in canal reflections and shadows.
        if(nearT<0)return 0;
        const float probe=((r.z<0?.215f:-.215f)-o.z)*inv.z;
        const int size=book.size,grid=size/Cell;
        int x=__float2int_rd((o.x+probe*r.x+.5f)*size);
        int y=__float2int_rd((o.y+probe*r.y+.5f)*size);
        if(unsigned(x)>=unsigned(size)||unsigned(y)>=unsigned(size))return 0;
        const unsigned base=book.index[(r.z<0?grid*grid:0)+(y/Cell)*grid+x/Cell];
        if(!base)return 0;
        unsigned q=book.samples[base+(y%Cell)*Cell+(x%Cell)];
        if(!q)return 0;
        float t=(((q>>16)*(1.f/65535)-.5f)-o.z)*inv.z;
        if(t>.00045f&&t<limit){where=t;return q&65535;}
        return 0;
    }
    // Close and glancing views use the complete bevels and side walls.
    int todo[48],sp=0,id=0;
    unsigned best=0;
    for(;;){
        Node node=book.bvh[id];
        if(node.count){
            for(int k=node.start;k<node.start+node.count;k++){
                const Tri& b=book.tri[k];
                V q=cross(r,b.f);float det=dot(q,b.e);
                if(fabsf(det)<1e-12f)continue;
                V delta=o-b.a;
                float u=dot(q,delta)/det;if(u<0||u>1)continue;
                V p=cross(delta,b.e);float v=dot(p,r)/det;
                if(v>=0&&v+u<=1){
                    float t=dot(p,b.f)/det;
                    if(t>.00045f&&t<limit){
                        limit=t;best=k+1;if(any){where=t;return best;}
                    }
                }
            }
        }else{
            int k=node.start;
            float x=bound(book.bvh[k],o,inv,limit),y=bound(book.bvh[k+1],o,inv,limit);
            if(x<limit||y<limit){
                id=k+(y<x);
                if(x<limit&&y<limit)todo[sp++]=k+(y>=x);
                continue;
            }
        }
        if(!sp)break;
        id=todo[--sp];
    }
    where=limit;return best;
}
D void carved(Tri &p,V d,unsigned face,V &n){
    const Tri &s=catalog[p.mat.mode-Panel].tri[face-1];
    V q=cross(s.e,s.f)*p.mat.albedo;
    n=unit(p.e*q.x+up(q.y)+facing(p)*q.z);
    if(dot(n,d)>0)n=-n;
    p.mat=s.mat;
}
D int trace(const Geo& geo,V a,V d,float& t,bool any=false,unsigned *botany=nullptr){
    V inv(1.f/(fabsf(d.x)<1e-11f?1e-11f:d.x),1.f/(fabsf(d.y)<1e-11f?1e-11f:d.y),1.f/(fabsf(d.z)<1e-11f?1e-11f:d.z));
    int stack[48],sp=0,id=0,hit=-1;
    for(;;){
        Node n=geo.tree[id];
        if(n.count){
            for(int k=n.start;k<n.start+n.count;k++){
                const Tri& b=geo.tris[k];
                if(b.mat.mode>=Panel){
                    float where;
                    unsigned face=ornament(b,a,d,t,geo,where,any);
                    if(face){
                        if(botany)*botany=face;
                        hit=k;t=where;if(any)return hit;
                    }
                    continue;
                }
                V q=cross(d,b.f);float det=dot(q,b.e);
                if(fabsf(det)<1e-10f)continue;
                V r=a-b.a;
                float u=dot(q,r)/det;if(u<0||u>1)continue;
                V p=cross(r,b.e);float v=dot(p,d)/det;
                if(v>=0&&(b.mat.mode>=Card?v:v+u)<=1){
                    float dist=dot(p,b.f)/det;
                    if(dist>.00045f&&dist<t){
                        unsigned texel=0;
                        if(b.mat.mode>=Card){
                            texel=atlasSample(geo.atlas,b.mat.mode,u,v);
                            if(!texel)continue;
                        }
                        if(botany)*botany=texel;
                        t=dist;hit=k;if(any)return k;
                    }
                }
            }
        }else{
            int left=n.start;
            float x=bound(geo.tree[left],a,inv,t),y=bound(geo.tree[left+1],a,inv,t);
            if(x<t||y<t){
                id=left+(y<x);
                if(x<t&&y<t)stack[sp++]=left+(y>=x);
                continue;
            }
        }
        if(!sp)break;
        id=stack[--sp];
    }
    return hit;
}
D V sky(V d,const Film& f){
    float h=sat(d.y),tw=f.dusk,l=sat(dot(d,f.sun));
    V horizon=mix(V(.96f,1.21f,1.38f),V(1.11f,.51f,.52f),tw);
    V top=mix(V(.041f,.239f,.65f),V(.034f,.06f,.23f),tw);
    V color=mix(horizon,top,1-expf(-4.5f*h));
    float ax=d.x/(.115f+h),az=d.z/(.115f+h);
    float clouds=fbm(ax*2.1f,az*2.7f)+.31f*fbm(ax*11,az*19)+.12f*noise(ax*45,az*58);
    float edge=smooth(.667f,.834f,clouds);
    V cloud=mix(V(1.8f,1.64f,1.41f),V(.62f,.29f,.39f),tw)*(.67f+.42f*smooth(.64f,.76f,clouds));
    color=mix(color,cloud,edge*smooth(.01f,.1f,h)*.86f);
    V light=mix(V(1,.81f,.56f),V(1,.37f,.115f),tw);
    return color+light*((.19f+.61f*tw)*powf(l,12)+1.7f*powf(l,170)+10*smooth(.99983f,.999965f,l));
}
D V reflected(V d,V n){return d-n*(dot(d,n)*2);}
D float grid(float a){return .5f-fabsf(fract(a)-.5f);}
D V textureAt(Paint p,V a,V &n,float dist){
    V diffuse=p.albedo*p.albedo;int k=p.mode;
    if(k==Bulb||k==Glass||k==Metal||k==Gilt||k==Foam||k==Plain)return diffuse;
    bool horiz=fabsf(n.y)>.8f&&k!=Shingle;
    float x=horiz?a.x:dot(a,unit(V(n.z,0,-n.x))),y=horiz?a.z:a.y;
    float broad=fbm(x*.46f,y*.46f),grain=noise(x*72,y*72);
    float tint=.72f+.42f*broad+.134f*grain;
    if(k==Wood||k==Fabric){
        float sw=k==Fabric?140:62;
        tint*=.73f+.37f*noise(sw*x+1.8f*noise(x*3,y*2),y*2.4f)+.11f*noise(x*7,y*.7f);
    }
    if(k==Shingle||k==Street||k==Stone||k==Brick){
        float dx=.66f,dy=.315f,w=.019f;
        if(k==Street){dx=.36f;dy=.225f;w=.014f;}
        if(k==Brick){dx=.29f;dy=.137f;w=.011f;}
        if(k==Shingle){dx=.245f;dy=.176f;w=.011f;}
        float v=(y+.018f*noise(2*x,2*y)+.009f*grain)/dy;
        float u=x/dx+.5f*(int(fl(v))&1)+.034f*(broad-.5f)+.012f*grain;
        if(k==Street||k==Stone)u+=.53f*hash(16,int(fl(v)))+.07f*noise(x*2,y*4);
        float g=fminf(grid(u)*dx,grid(v)*dy);
        float value=hash(int(fl(u)),int(fl(v)));
        float edge=smooth(.001f,w,g);
        float weight=1-.86f*smooth(32,115,dist);
        tint*=1+weight*((value-.5f)*(k==Shingle?.63f:.37f)-(.95f-.15f*grain)*(1-edge)*.45f);
        if(k==Shingle)tint*=.73f+.39f*fract(v);
        if(k==Street)tint*=.73f+.33f*noise(x*5,y*5)+.16f*noise(x*.4f,y*.45f);
        if(g<w*1.5f){
            V t=horiz?side():unit(V(n.z,0,-n.x));
            V b=horiz?along():unit(cross(t,n));
            n=unit(n+(t*sinf(tau*u)+b*sinf(tau*v))*weight*.19f);
        }
    }
    if(k==Wall||k==Stone||k==Brick)tint*=.73f+.44f*broad+.15f*noise(12*x,12*y);
    if(k==Leaf)tint*=.74f+.56f*noise(x*9,y*7);
    if(k==Marble)tint*=.91f+.14f*noise(x*15+broad*15,y*2);
    if(k==Stone&&a.y<2.f){
        float damp=smooth(1.8f,-.26f,a.y-.85f*broad);
        diffuse=mix(diffuse,V(.041f,.115f,.084f),damp*.89f);
    }
    if(k==Street){
        float stain=smooth(.55f,.85f,fbm(x*.24f,y*.23f));
        diffuse=mix(diffuse,V(.121f,.159f,.068f),stain*.35f);
    }
    return diffuse*tint;
}
D V fog(V color,float dist,V d,const Film& f){
    float m=f.dusk;
    V haze=mix(V(.48f,.73f,.99f),V(.19f,.181f,.434f),m);
    haze+=mix(V(.55f,.34f,.17f),V(1,.335f,.096f),m)*powf(sat(dot(d,f.sun)),6);
    float skyView=smooth(40,400,f.eye.y);
    float a=expf(-dist*mix(V(.00044f+.00017f*m),V(.000016f+.000009f*m),skyView).x
                 -(.079f+.101f*m)*(1-expf(-dist*.006f))*(1.f-skyView));
    return color*a+haze*(1-a);
}
// The same world-space cutout and normal field are used in primary and reflected rays.
D void botanical(const Tri& tri,unsigned value,V& n,Paint& mat){
    const float a=(((value>>24)&15)-8.f)*.122f,b=((value>>28)-8.f)*.122f;
    V tilt=unit(tri.e)*a+unit(tri.f)*b;
    n=unit(n*.62f+up(.36f)+tilt);
    mat.albedo=mat.albedo*V(value&255,(value>>8)&255,(value>>16)&255)/255.f;
    mat.mode=Botanical;
}
D V surface(const Geo& g,const Film& f,V d,V pos,V n,Paint mat,float t,uint32_t& seed,bool secondary){
    float dusk=f.dusk;int k=mat.mode;
    const bool sprig=k==Botanical;
    V color=sprig?mat.albedo*mat.albedo:textureAt(mat,pos,n,t);
    if(k==Town&&fabsf(n.y)<.16f){
        // Timber frames and glazed bays on the simple houses outside the hero streets.
        float x=dot(pos,V(n.z,0,-n.x)), y=pos.y;
        float u=grid(x/2.84f),v=grid(y/3.3f);
        float fade=smooth(380,1250,t);
        if(u<.034f||v<.036f)color=color*(.23f+.77f*fade);
        else if(u>.243f&&v>.216f){
            float g=noise(fl(x/2.84f),fl(y/3.3f));
            if(g>.23f){
                color=color*(.18f+.69f*fade);
                if(dusk>.02f&&g>.54f)return color*.3f+V(1.16f,.59f,.146f)*dusk*(.29f+g);
            }
        }
    }
    if(k==Bulb)return color*(1.15f+9*dusk);
    if(k==Foam)return V(.83f,1.25f,1.57f)*(.78f+.4f*rnd(seed));
    if(k==Glass){
        V env=sky(reflected(d,n),f);
        float light=sat((mat.albedo.x-.39f)*1.9f);
        float u=dot(pos,V(n.z,0,-n.x));
        float variation=.24f+.64f*noise(u*.96f,pos.y*.73f)+.13f*noise(u*6,pos.y*1.9f);
        if(grid(3.5f*(u+pos.y*.67f))<.025f||grid(3.5f*(u-pos.y*.67f))<.025f)variation*=.6f;
        float facing=1-sat(dot(-d,n));
        V glass=env*(.057f+.092f*powf(facing,3))*(.68f+.52f*noise(u*1.8f,pos.y));
        V behind=V(1.94f,.802f,.241f)*(.081f+1.24f*dusk)*variation;
        return glass+mix(color*.31f,behind,light);
    }
    bool leaf=k==Leaf||sprig;
    V sun=unit(f.sun+V(rnd(seed)-.5f,rnd(seed)-.5f,rnd(seed)-.5f)*.027f);
    float incidence=dot(n,sun),lit=leaf?fabsf(incidence)*.85f+.12f:sat(incidence);
    V origin=pos+n*.0021f;
    if(sprig)origin=pos+sun*.006f;
    if(lit>.001f){
        float maxT=1400;
        if(trace(g,origin,sun,maxT,true)>=0)lit=0;
        else if(sprig)lit+=.37f*sat(dot(d,sun));
    }
    float vis=1;
    V bounce=0;
    if(!secondary&&!f.live){
        float a=tau*rnd(seed),r=rnd(seed);
        V s=tangent(n),w=cross(n,s);
        V ambientDir=unit(n*sqrtf(1-r)+(s*cosf(a)+w*sinf(a))*sqrtf(r));
        float distance=10;
        int q=trace(g,sprig?pos+ambientDir*.006f:origin,ambientDir,distance,false);
        if(q>=0){
            Paint contact=g.tris[q].mat;
            vis=.11f+.89f*(1-expf(-distance*.44f));
            bounce=(contact.mode>=Panel?V(.44f,.32f,.2f):contact.mode>=Card?V(.24f,.41f,.13f):contact.albedo)*(.136f*(1-distance*.098f));
            if(contact.mode==Bulb)bounce+=V(1,.44f,.11f)*2;
        }
    }
    float hemi=.5f+.5f*n.y;
    V ambient=mix(mix(V(.215f,.143f,.124f),V(.295f,.421f,.663f),hemi),
        mix(V(.062f,.039f,.068f),V(.149f,.158f,.337f),hemi),dusk);
    V direct=mix(V(1.97f,1.48f,.894f),V(2.02f,.85f,.314f),dusk)*lit;

    if(sprig){
        // Thin leaves transmit light and keep a green underside in a dense crown.
        vis=.44f+.56f*vis;
        ambient=ambient*V(1.25f,1.26f,1.05f);
        direct=direct*V(1.12f,1.11f,.88f);
    }
    V light=ambient*vis+bounce+direct;
    if(!secondary&&dusk>.05f){
        for(int i=0;i<g.lightCount;i++){
            V l=g.lights[i].p-pos;float d2=dot(l,l);
            if(d2<70)light+=V(1,.48f,.14f)*(2.24f*g.lights[i].power*dusk*(.1f+sat(dot(n,unit(l))))/(1+d2));
        }
    }
    float sheen=k==Gilt?.67f:k==Metal?.33f:k==Street?.065f:.012f;
    float spec=powf(sat(dot(n,unit(sun-d))),k==Gilt?64.f:26.f);
    V result=light*color+direct*sheen*spec;
    if(k==Gilt||k==Metal)result+=color*sky(reflected(d,n),f)*.32f;
    return result;
}

// Primary emission integrated in the actual furnace, clipped by the first
// solid hit, so the foreground ledge, iron and individual coals occlude it.
__device__ __noinline__ V hotAir(V a,V d,float limit,const Geo& g,const Film& film){
    V n=g.hearthFacing,u=V(-n.z,0,n.x);
    V o(dot(a,u),a.y,dot(a,n)),v(dot(d,u),d.y,dot(d,n));
    V inv(1/fmaf(v.x,1.f,1.e-16f),1/fmaf(v.y,1.f,1.e-16f),1/fmaf(v.z,1.f,1.e-16f));
    V b=V(.987f,.577f,.271f);
    V l=(-b-o)*inv,h=(b-o)*inv,mn=lo(l,h),mx=hi(l,h);
    float enter=fmaxf(0.f,fmaxf(mn.x,fmaxf(mn.y,mn.z))),end=fminf(limit,fminf(mx.x,fminf(mx.y,mx.z)));
    if(end<=enter)return V(0);
    int steps=film.live?7:16;
    float delta=(end-enter)/steps,sec=film.time;
    float fire=0,core=0;
    V q=o+v*(enter+.5f*delta);
    for(int i=0;i<steps;i++,q+=v*delta){
        float z=q.y+.577f;
        float flow=sec*2.23f-z*3.5f;
        float jitter=noise(q.x*4+z*.6f,q.z*3+flow)-.5f;
        float drift=q.x+jitter*(.082f+.35f*z)+.077f*sinf(sec*3.54f+z*6);
        float gas=fbm(drift*6.f+.51f*flow,q.z*6+flow*1.43f);
        float envelope=sat(1-q.z*q.z*14.f-drift*drift*.78f);
        float temperature=1.27f*gas+envelope*.475f-.51f-z*.85f;
        float fade=smooth(.018f,.297f,envelope)*(.63f+.37f*smooth(.0f,.5f,envelope));
        fire+=fade*smooth(-.085f,.193f,temperature);
        core+=fade*smooth(.15f,.543f,temperature);
    }
    return V(5.8f,.59f,.042f)*(fire*delta)+V(7.82f,4.91f,.657f)*(core*delta);
}
D V pixel(const Geo& g,const Film& f,V origin,V d,uint32_t& seed){
    unsigned foliage=0;
    float t=13500;int hit=trace(g,origin,d,t,false,&foliage);
    V result;
    if(hit<0)result=sky(d,f);
    else{
        Tri tri=g.tris[hit];V pos=origin+d*t,n=unit(cross(tri.e,tri.f));if(dot(n,d)>0)n=-n;
        if(tri.mat.mode>=Panel)carved(tri,d,foliage,n);
        else if(foliage)botanical(tri,foliage,n,tri.mat);
        if(tri.mat.mode==Stream){
            float x=pos.x,z=pos.z,tick=f.time;
            float ax=.048f*(fbm(x*4+tick*.7f,z*13)-.5f)+.014f*sinf(5*x+z*9+tick);
            float az=.26f*(fbm(x*1.6f,z*10+tick)-.52f)+.02f*sinf(z*17-x*2+tick*1.7f);
            n=unit(V(ax,1,az));V rd=reflected(d,n);rd.y=fabsf(rd.y);
            V o=pos+up(.009f);
            float length=3700;int ref=trace(g,o,rd,length,false,&foliage);
            V image=sky(rd,f);
            if(ref>=0){
                Tri m=g.tris[ref];V rn=unit(cross(m.e,m.f));if(dot(rd,rn)>0)rn=-rn;
                if(m.mat.mode>=Panel)carved(m,rd,foliage,rn);
                else if(foliage)botanical(m,foliage,rn,m.mat);
                image=fog(surface(g,f,rd,o+rd*length,rn,m.mat,length,seed,true),length,rd,f);
            }
            float fresnel=.34f+.65f*powf(1-sat(dot(-d,n)),2.15f);
            float l=1400;bool direct=trace(g,o,f.sun,l,true)<0;
            V water=V(.005f,.074f,.11f)*(direct?1.35f:.54f);
            result=mix(water,image,fresnel);
            if(direct)result+=V(9,6,3)*powf(sat(dot(rd,f.sun)),650);
            if(f.dusk>.1f)for(int j=0;j<g.lightCount;j++){
                V l=unit(g.lights[j].p-pos);
                float ax=(rd.x*l.z-l.x*rd.z),ay=l.y-rd.y;
                result+=V(1.66f,.667f,.148f)*f.dusk*expf(-2640*ax*ax-45*ay*ay)*sat(dot(l,rd));
            }
        }else result=surface(g,f,d,pos,n,tri.mat,t,seed,false);
        result=fog(result,t,d,f);
    }
    if(!f.live||f.dusk>.1f)for(int j=0;j<g.lightCount;j++){
        V dif=g.lights[j].p-origin;float a=dot(dif,d);if(a<0||a>t+.16f)continue;
        V off=dif-d*a;float q=dot(off,off);
        if(q<3)result+=V(1,.52f,.137f)*((.016f+.6f*f.dusk)*g.lights[j].power*.004f/(.012f+q)*(1-.33f*q));
    }
    V hearth=origin-g.hearth;
    float r2=dot(hearth,hearth),ahead=-dot(hearth,d);
    if(r2<2500&&ahead>-.98f&&ahead<t+1.29f&&r2-ahead*ahead<1.65f&&dot(g.hearthFacing,g.hearthFacing)>.5f)
        result+=hotAir(hearth,d,t,g,f);
    return result;
}
__global__ void renderSamples(Geo g,Film f,V *acc,int y0){
    int x=blockIdx.x*blockDim.x+threadIdx.x,y=blockIdx.y*blockDim.y+threadIdx.y+y0;
    if(x>=f.w||y>=f.h)return;
    int id=y*f.w+x;uint32_t seed=scramble(id)^scramble(f.sample*131+70843);
    float jx=fract(.754877666f*f.sample+hash(x,y)),jy=fract(.569840296f*f.sample+hash(y+17,x+19));
    V d=unit(f.forward+f.right*((x+jx-f.w*.5f)/f.h)+f.vertical*((f.h*.5f-y-jy)/f.h));
    V sample=pixel(g,f,f.eye,d,seed);
    if(!f.sample)acc[id]=sample;
    else acc[id]=mix(acc[id],sample,1.f/(f.sample+1));
}
__global__ void blur(V* src,V* dst,int w,int h,bool vertical,int size){
    int x=blockIdx.x*blockDim.x+threadIdx.x,y=blockIdx.y*blockDim.y+threadIdx.y;
    if(x>=w||y>=h)return;
    V sum=0;float weight=0;
    for(int i=-size;i<=size;i++){
        int j=vertical?min(h-1,max(0,y+i))*w+x:y*w+min(w-1,max(0,x+i));
        V v=src[j];if(!vertical)v=hi(v-V(.93f),0);
        float k=1.f-abs(i)/(size+1.f);sum+=v*k;weight+=k;
    }
    dst[y*w+x]=sum/weight;
}
D unsigned grade(float a,float grain){
    a=fmaxf(.00001f,a);
    a=(a*(2.51f*a+.03f))/(a*(2.43f*a+.59f)+.14f);
    return (unsigned)(sat(powf(a,.474f)+grain)*255+.5f);
}
__global__ void finish(V *acc,V *bloom,unsigned *out,Film f){
    int x=blockIdx.x*blockDim.x+threadIdx.x,y=blockIdx.y*blockDim.y+threadIdx.y;
    if(x>=f.w||y>=f.h)return;
    int i=y*f.w+x;float u=x/(float)f.w-.5f,v=y/(float)f.h-.5f;
    V color=acc[i];if(!f.live)color+=bloom[i]*(.18f+.23f*f.dusk);
    float gray=dot(color,V(.26f,.63f,.11f));
    color=mix(V(gray),color,1.115f)*(.84f+.04f*f.dusk)*(1-.43f*(u*u+v*v));
    float grain=(hash(y,x)-.5f)*.012f;
    out[i]=0xff000000u|(grade(color.x,grain)<<16)|(grade(color.y,grain)<<8)|grade(color.z,grain);
}
namespace {
Geo gpu{};
Pattern books[MaxForms]{};
V *acc=nullptr,*tmp=nullptr,*glow=nullptr;unsigned* out=nullptr;int capacity=0;
void check(cudaError_t code){if(code!=cudaSuccess)throw std::runtime_error(cudaGetErrorString(code));}
template<class T> T* device(int n,const T* src=nullptr){
    T* p=nullptr;if(n>0){check(cudaMalloc((void**)&p,sizeof(T)*n));if(src)check(cudaMemcpy(p,src,n*sizeof(T),cudaMemcpyHostToDevice));}return p;
}
void freeFilm(){cudaFree(acc);cudaFree(tmp);cudaFree(glow);cudaFree(out);capacity=0;acc=tmp=glow=nullptr;out=nullptr;}
}
extern "C" void upload(const Tri* triangles,int tris,const Node* nodes,int count,const Lamp* lights,int lamps,const unsigned* atlas){
    int deviceId=0;check(cudaGetDevice(&deviceId));cudaDeviceProp p;check(cudaGetDeviceProperties(&p,deviceId));
    printf("CUDA %s\n",p.name);
    gpu={device(tris,triangles),device(count,nodes),device(lamps,lights),lamps,device(AtlasWidth*AtlasWidth,atlas)};
}
extern "C" void bindHearth(V c,V n){gpu.hearth=c;gpu.hearthFacing=n;}
extern "C" void sendForm(int id,const Tri *tris,int count,const Node *nodes,int n,const unsigned *grid,const unsigned *pixels,int amount,int size){
    int rows=size/Cell;
    books[id]={device(count,tris),device(n,nodes),device(rows*rows*2,grid),device(amount,pixels),size};
    check(cudaMemcpyToSymbol(catalog,&books[id],sizeof(Pattern),sizeof(Pattern)*id));
}
void release(){
    for(auto& b:books)if(b.tri){
        cudaFree((void*)b.tri);cudaFree((void*)b.bvh);cudaFree((void*)b.index);cudaFree((void*)b.samples);b={};
    }
    cudaFree((void*)gpu.tris);cudaFree((void*)gpu.tree);cudaFree((void*)gpu.lights);cudaFree((void*)gpu.atlas);
    gpu={};freeFilm();
}
void draw(Camera camera,int w,int h,float dusk,float time,int sample,bool live,unsigned* bgra,int quality){
    if(w*h>capacity){
        freeFilm();capacity=w*h;acc=device<V>(capacity);tmp=device<V>(capacity);
        glow=device<V>(capacity);out=device<unsigned>(capacity);
    }
    V f=unit(camera.look-camera.eye),r=unit(cross(up(),f)),u=cross(f,r);
    float s=2*tanf(camera.fov*pi/360);
    V sun=unit(mix(V(.73f,.60f,-.46f),V(-.96f,.195f,.29f),dusk));
    gpu.eye=camera.eye;gpu.lens=900.f/s;gpu.quality=quality;
    Film film{camera.eye,f,r*s,u*s,sun,dusk,time,w,h,sample,(int)live};
    dim3 tile(16,8),grid((w+15)/16,(h+7)/8);
    for(int i=0;i<h;i+=256)
        renderSamples<<<dim3(grid.x,min(32,(h-i+7)/8)),tile>>>(gpu,film,acc,i);
    check(cudaGetLastError());
    if(!bgra)return;
    if(!live){
        int radius=min(34,max(5,h/46));
        blur<<<grid,tile>>>(acc,tmp,w,h,false,radius);
        blur<<<grid,tile>>>(tmp,glow,w,h,true,radius);
    }
    finish<<<grid,tile>>>(acc,glow,out,film);
    check(cudaGetLastError());check(cudaMemcpy(bgra,out,w*h*sizeof(unsigned),cudaMemcpyDeviceToHost));
}
