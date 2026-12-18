#include "core.hpp"
#include "wear.hpp"
#include <cuda_runtime.h>
#include <stdexcept>
#include <string>
#include <vector>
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

__constant__ Pattern catalog[CatalogCount];
// Intersect an upright master in its own unit box. The instance, projection
// and falloff are independent of the order in which pixels are visited.
__device__ __noinline__ unsigned ornament(const Tri& panel,V a,V d,float limit,const Geo& geo,float &where,bool any){
    V o=toLocal(panel,a-panel.a),r=toLocal(panel,d);
    V inv(1.f/(fabsf(r.x)<1e-12f?1e-12f:r.x),1.f/(fabsf(r.y)<1e-12f?1e-12f:r.y),1.f/(fabsf(r.z)<1e-12f?1e-12f:r.z));
    float halfExtent=panel.mat.mode>=Panel+MaxForms?.54f:.5001f;
    V a1=(V(-halfExtent)-o)*inv,a2=(V(halfExtent)-o)*inv,L=lo(a1,a2),H=hi(a1,a2);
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
    bool coarse=panel.mat.mode<Panel+MaxForms&&(geo.quality==Flat||(geo.quality==Adaptive&&dist2>gap*gap));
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
// All UVs are material coordinates. Sample a single tile at a time even at
// coarse mip levels, to avoid pulling the neighbouring shop into an edge.
D V dyeBilinear(const unsigned short* tex,int tile,float u,float v,int level){
    int stride=InkSide>>level,n=stride/4;
    int offset=(InkSide*InkSide-stride*stride)*4/3;
    float x=sat(u)*(n-1),y=sat(v)*(n-1);
    int i=min(n-2,int(x)),j=min(n-2,int(y));
    auto p=tex+offset+(tile%4)*n+i+((tile/4)*n+j)*stride;
    return mix(mix(unpackInk(p[0]),unpackInk(p[1]),x-i),
               mix(unpackInk(p[stride]),unpackInk(p[stride+1]),x-i),y-j);
}
D V dye(const Geo &g,int tile,float u,float v,float footprint){
    float m=fminf(float(InkLevels-1),log2f(fmaxf(1,footprint*InkTile)));
    int level=int(m);
    V a=dyeBilinear(g.ink,tile,u,v,level);
    return level==0&&m==0?a:mix(a,dyeBilinear(g.ink,tile,u,v,min(level+1,InkLevels-1)),m-level);
}
#include "air.cuh"
#include "swatch.cuh"
#include "patina.cuh"
__device__ __noinline__ V boardInk(const Geo &g,const Tri& p,V pos,V ray,int tile){
    V local=toLocal(p,pos-p.a);
    float u=.5f+(local.z>0?local.x:-local.x);
    float angle=fmaxf(.18f,fabsf(dot(ray,facing(p))));
    float distance=len(pos-g.eye),dx=distance/(g.lens*p.f.x*angle);
    V base=dye(g,tile,u,.5f-local.y,dx);
    if(sw::active&&unsigned(tile)<BladeCount&&distance<11.f)
        base=sw::signFace(tile,base,u,.5f-local.y,dx,distance);
    return base;
}
D void carved(Tri &p,V d,unsigned face,V &n,const Geo& g,V pos,bool weathered){
    const Tri &s=catalog[p.mat.mode-Panel].tri[face-1];
    V q=cross(s.e,s.f)*p.mat.albedo;
    n=unit(panelX(p)*q.x+panelY(p)*q.y+facing(p)*q.z);
    if(dot(n,d)>0)n=-n;
    int sign=p.mat.mode-Panel-FirstBlade;
    bool ink=s.mat.mode>=InkBase;
    Paint mat=ink?Paint(boardInk(g,p,pos,d,s.mat.mode-InkBase),Plain):s.mat;
    if(weathered&&unsigned(sign)<BladeCount){
        V local=toLocal(p,pos-p.a),hinge=p.a+panelY(p)*1.012f;
        float fp=len(pos-g.eye)/(g.lens*p.f.x*fmaxf(.18f,fabsf(dot(n,d))));
        mat.albedo=wornBoard(mat.albedo,local,hinge,sign,fp,ink);
    }
    p.mat=mat;
}
__device__ __noinline__ void fabric(const Geo& g,Tri& t,V pos,V ray,V& n){
    const Stitch &s=g.seams[-1-t.mat.mode];
    const Thread &a=g.threads[s.a],&b=g.threads[s.b],&c=g.threads[s.c];
    V r=pos-t.a,q=cross(t.e,t.f);
    float inv=1.f/fmaxf(1.e-17f,dot(q,q));
    float y=dot(cross(r,t.f),q)*inv,z=dot(cross(t.e,r),q)*inv,x=1-y-z;
    V h=g.normals[s.a]*x+g.normals[s.b]*y+g.normals[s.c]*z;
    if(dot(h,h)>.02f)n=unit(h);
    if(dot(n,ray)>0)n=-n;
    if(s.tile>=IgnisCourt){
        // UVs belong to the threads, not the current wind pose.
        t.mat=loom::encode(loom::court(s.tile-IgnisCourt),{loom::pack(a.u,a.v),loom::pack(b.u,b.v),loom::pack(c.u,c.v)});
        return;
    }
    float u=sat(x*a.u+y*b.u+z*c.u),v=sat(x*a.v+y*b.v+z*c.v);
    float pixels=len(pos-g.eye)/g.lens;
    float du=fabsf(b.u-a.u)+fabsf(c.u-a.u),dv=fabsf(b.v-a.v)+fabsf(c.v-a.v);
    float footprint=pixels*fmaxf(du,dv)/fmaxf(.02f,fminf(len(t.e),len(t.f)));
    V dyeColor=dye(g,s.tile,u,v,footprint);
    // Yarn follows the moving UVs. Fade the fine weave before it can alias.
    float yarn=(.49f+.51f*sinf(u*232.f)*sinf(v*453.f));
    float close=1.f-smooth(.0015f,.0055f,footprint);
    float strand=.953f+close*(.023f-.06f*yarn)+.055f*(noise(u*66,v*99)-.5f);
    if(sw::active&&s.tile==Duck&&footprint<.012f){
        V c=sw::grain(sw::oilcloth,V(1),u,v,footprint,smooth(.012f,.002f,footprint)*.49f);
        dyeColor=dyeColor*c;
    }
    t.mat=Paint(t.mat.albedo*dyeColor*strand,Textile);
}
#include "plant_light.cuh"
D int trace(const Geo& geo,V a,V d,float& t,bool any=false,unsigned *botany=nullptr){
    V inv(1.f/(fabsf(d.x)<1e-11f?1e-11f:d.x),1.f/(fabsf(d.y)<1e-11f?1e-11f:d.y),1.f/(fabsf(d.z)<1e-11f?1e-11f:d.z));
    int stack[48],sp=0,id=0,hit=-1;
    for(;;){
        Node n=geo.tree[id];
        if(n.count){
            for(int k=n.start;k<n.start+n.count;k++){
                const Tri& b=geo.tris[k];
                int mode=b.mat.mode;
                if(mode>=PlantCode){
                    const Plant& plant=gardenPlants[plantIndex(mode)];
                    if(useModel(geo,plant)){
                        if(!plantRoot(mode))continue;
                        float where;
                        V eye=a,ray=d;
                        if(plant.rig>=0){
                            const Pose& pose=branchPoses[plant.rig];
                            eye=pose.unpose(a);ray=pose.unrotate(d);
                        }
                        unsigned face=ornament(plant.frame,eye,ray,t,geo,where,any);
                        if(face){
                            if(botany)*botany=face;
                            hit=k;t=where;if(any)return k;
                        }
                        continue;
                    }
                    mode=Card+(mode&15);
                }else if(mode>=Panel){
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
                            texel=atlasSample(geo.atlas,mode,u,v);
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
// Keep the strongest lamp at this point. Its emitter is inside a lantern,
// so stop before the glass and its frame. One ray at most, no recursion.
// The disk samples stay on the same 16-phase pattern as the locked preview.
__device__ __noinline__ float lampOcclusion(const Geo& g,const Film& f,V origin,V delta,float range){
    float dist=len(delta);
    if(dist<.52f||dist>=5.8f)return 0;
    V ray=delta/dist;
    if(!f.live){
        float t=fract((f.sample+.5f)*.61803399f);
        float radius=.099f*sqrtf(fract((f.sample+.5f)*.4375f));
        V x=tangent(ray),y=cross(ray,x);
        ray=unit(delta+(x*cosf(tau*t)+y*sinf(tau*t))*radius);
    }
    float limit=dist-.465f;
    if(trace(g,origin,ray,limit,true)<0)return 0;
    return .76f*(1-smooth(3.4f,5.8f,dist))*(1-smooth(6.f,12.f,range));
}
__constant__ squall::Flow gusts;
#include "water.cuh"
#include "rain.cuh"
#include "firmament.cuh"
#include "atmosphere.cuh"
// Reference count for a common patch of sky. No roofs / viewing angle
// clipping. Separate the veil from the loss through clouds at the same site.
namespace nocturne {
__global__ void measure(V p,float4* out,int n){
    int i=blockIdx.x*blockDim.x+threadIdx.x;
    if(i>=n)return;
    auto s=library.stars[i];
    V d=s.ray;
    if(d.y<.25881905f){out[i]=make_float4(-1,0,0,0);return;}
    float a=glow(p,d);
    float ext=.34f*expf(-8*d.y);
    float v=sat(a*(1.20f-.33f*d.y)+ext);
    float tau=0;
    for(int k=0;k<52;k++){
        float t=(breaks::floorY-p.y+breaks::thickness*(k+.5f)/52)/d.y;
        tau+=breaks::mass(p+d*t);
    }
    float tr=expf(-tau*(breaks::absorption*breaks::thickness/52)/d.y);
    V w(.26f,.63f,.11f);
    float clean=dot(w,pinpoint(d,s,.0016f,ext,0));
    float shining=dot(w,pinpoint(d,s,.0016f,v,0));
    out[i]=make_float4(a,clean,shining,tr);
}
void census(V p,float* values){
    if(!tex)throw std::runtime_error("Missing star chart");
    int n=originalCount; // v024 census always uses its own reference hemisphere
    float4 *dev=nullptr;
    check(cudaMalloc(&dev,n*sizeof(float4)));
    measure<<<(n+127)/128,128>>>(p,dev,n);check(cudaGetLastError());
    std::vector<float4> out(n);
    check(cudaMemcpy(out.data(),dev,n*sizeof(float4),cudaMemcpyDeviceToHost));check(cudaFree(dev));
    double veil=0,sky=0;int total=0,clear=0,city=0,visible=0;
    for(auto s:out)if(s.x>=0){
        total++;veil+=s.x;sky+=s.w;clear+=s.y>.045f;city+=s.z>.045f;visible+=s.z*s.w>.045f;
    }
    values[0]=float(veil/total);values[1]=float(clear);values[2]=float(city);values[3]=float(visible);
    values[4]=float(sky/total);values[5]=out[0].w;
}
} // namespace nocturne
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
// The same world-space cutout and normal field are used in primary and reflected rays.
D void botanical(const Tri& tri,unsigned value,V& n,Paint& mat){
    const float a=(((value>>24)&15)-8.f)*.122f,b=((value>>28)-8.f)*.122f;
    V tilt=unit(tri.e)*a+unit(tri.f)*b;
    n=unit(n*.62f+up(.36f)+tilt);
    mat.albedo=mat.albedo*V(value&255,(value>>8)&255,(value>>16)&255)/255.f;
    mat.mode=Botanical;
}
#include "upkeep.cuh"
#include "market.cuh"
#include "guild.cuh"
#include "materials.cuh"
#include "reflections.cuh"
#include "oven.cuh"
#include "window.cuh"
// Pass an exterior doorway ray into the same fitted room as the window rays.
__device__ __noinline__ bool swingDoor(const Geo& g,const Film& f,V d,V p,V& col){
    const auto& h=houseData[cafeDoor.lot];
    V q=parlour::point(h,p),r=parlour::ray(h,d);
    if(q.z<-.214f||q.z>.14f||r.z<.025f)return false;
    V a=q-r*(q.z/r.z);
    // Near the edge a grazing ray can hit the old static knob before
    // crossing the portal. Hide its silhouette behind the working handle.
    bool knob=len(localHouse(h,p)-V(-.328f*h.width+.525f,1.13f,.372f))<.089f;
    if(!knob&&(fabsf(a.x+3.28f)>.696f||a.y<.14f||a.y>2.53f))return false;
    // Begin on the outside of the leaf. Its knob and raised rails extend
    // in front of the hinge plane. Starting on the plane clipped the trim.
    return parlour::shade(g,f,parlour::point(h,f.eye),r,col);
}

#include "drift.cuh"
#include "eaves.cuh"
__device__ __noinline__ V poolImage(const Geo& g,const Film& f,V pos,V d,V result,V ground,float t,float pool){
    float rate=weather(pos).b;
    V slope=dropSlope(pos,f.time,rate,t);
    if(eaves::frame.enabled){
        if(t<10.f&&fabsf(rain::across(pos))>4.18f)slope+=eaves::slope(pos,t);
    }else if(t<8.f&&fabsf(rain::across(pos))>5.6f)slope+=impact(pos,f.time);
    V n=unit(mix(up(),ground,.038f)+slope);
    V ray=reflected(d,n);ray.y=fmaxf(.029f,ray.y);
    V image=streetImage(g,f,pos,up(),ray);
    if(drift::grove.count&&t<12){
        float reach=2.2f;drift::Hit leaf;
        if(drift::cast(pos+up(.001f),ray,reach,leaf,false))
            image=drift::colour(g,f,pos+ray*reach,ray,leaf,t+reach,true);
    }
    float fresnel=.16f+(.70f-.24f*(1-evening(f.dusk)))*powf(1-sat(dot(-d,n)),2.65f);
    V reflection=image*V(.89f,.936f,1);
    return mix(result,result*.42f+reflection*fresnel,pool);
}
// Ignis has many pendant lamps. Evaluate just the local pool of light and
// reflected skylight, not a city-wide list of lights per pixel.
__constant__ float portalGap;
__constant__ float4 lodgeFrame; // world origin XZ, transverse unit vector XZ
__constant__ float4 lodgeTables; // actual centres of the two standard benches
__device__ V lodgePoint(V w){
    float x=w.x-lodgeFrame.x,z=w.z-lodgeFrame.y;
    return {x*lodgeFrame.z+z*lodgeFrame.w,w.y,z*lodgeFrame.z-x*lodgeFrame.w};
}
// The three panes of the roof read as one long light well from the
// mat. Project the timber dividers in the same frame as the floor.
__device__ V roofSource(V p,V sun){
    V s=lodgePoint(sun+V(lodgeFrame.x,0,lodgeFrame.y));
    float h=fmaxf(0,34.9f-p.y);
    // The milk glass diffuses the low sun. Keep its azimuth, soften
    // the slope so the last light can still reach the rehearsal floor.
    return p+V(s.x*.4f+.031f*(p.z+2.5f)*s.z,0,s.z*.68f)*h;
}
__device__ float highLight(V q,float softness){
    float x=fabsf(q.x+31);
    float border=smooth(2.12f+softness,1.88f-softness,x)*
        smooth(-15.6f,-14.68f,q.z)*smooth(10.39f,9.67f,q.z);
    float bay=fabsf(q.z+14.f-5.5f*roundf((q.z+14.f)/5.5f));
    return border*(.26f+.74f*smooth(.055f,.28f+softness,bay))*
        (.45f+.55f*smooth(.015f,.115f+softness,x));
}
__device__ float amberHour(float dusk){return smooth(.32f,.68f,dusk);}
__device__ V reedMat(V p,float footprint){
    float u=p.x+31,v=p.z+2.5f;
    // Staggered bundles, turned at the seams. Fade the fibres at their
    // projected width so the weave cannot swim in the broad master shot.
    float a=u*19.6f,b=v*37.2f,j=fl(b);
    float fiber=sinpif(2*(b+.052f*noise(a*.21f,b*.44f)));
    float braid=sinpif(2*a+j)*fiber;
    float k=(.125f*fiber+.116f*braid)*smooth(.016f,.003f,footprint);
    k+=.093f*(hash(int(fl(a*.23f)),int(j))- .5f)*smooth(.041f,.007f,footprint);
    float worn=smooth(2.6f,.45f,fabsf(u))*smooth(6.9f,3.3f,fabsf(v));
    V tint=mix(V(.116f,.163f,.071f),V(.204f,.221f,.095f),worn);
    float seam=fabsf(v-1.5f*roundf(v/1.5f));
    float shade=1+k+.095f*noise(u*1.81f,v*2.28f)-.18f*smooth(.024f,.001f,seam);
    float ring=sqrtf(u*u+(fabsf(v)-3.9f)*(fabsf(v)-3.9f));
    float edge=fminf(6.3f-fabsf(u),9-fabsf(v));
    float paint=fmaxf(smooth(.055f,.021f,fabsf(ring-1.024f)),smooth(.154f,.107f,edge));
    paint=fmaxf(paint,smooth(.085f,.025f,fabsf(u)+fabsf(fabsf(v)-3.9f)));
    return mix(tint,V(.64f,.392f,.122f),paint*(.9f-.14f*worn))*shade;
}
#include "loom.cuh"
#include "swatch_surface.cuh"
// Integrate a soft oblique shaft only across the part of the ray inside
// the room. Small particles are fixed to world planes and drift with time.
__device__ V loftAir(V origin,V dir,float hit,V result,const Film& f){
    V o=lodgePoint(origin);
    if(o.x< -40||o.x> -22||o.z< -17||o.z>12.4f||o.y<20.7f||o.y>35)return result;
    float day=1-evening(f.dusk);
    if(day<.012f)return result;
    V d=lodgePoint(dir+V(lodgeFrame.x,0,lodgeFrame.y));
    float l=fminf(hit,31.f),dust=0,haze=0;
    V a=roofSource(o,f.sun),b=roofSource(o+d*l,f.sun);
    if(fminf(a.x,b.x)>-28.1f||fmaxf(a.x,b.x)<-33.9f)return result;
    for(int i=0;i<12;i++){
        float t=(i+.5f)/12.f;
        V q=mix(a,b,t);
        haze+=highLight(q,.39f)*smooth(20.8f,25,o.y+d.y*l*t);
    }
    if(fabsf(d.z)>.15f)for(int i=0;i<9;i++){
        float u=(11.2f-3.13f*i-o.z)/d.z;
        if(u<.13f||u>l)continue;
        V p=o+d*u,q=roofSource(p,f.sun);
        if(fabsf(q.x+31)>2.6f)continue;
        float s=p.x*1.57f+.058f*sinf(.86f*f.time+i),t=p.y*1.57f+.071f*f.time;
        int x=int(fl(s)),y=int(fl(t));
        float dx=fract(s)-.17f-.66f*hash(x+17*i,y),dy=fract(t)-.2f-.6f*hash(y,x+i*23);
        float r=.0048f+.00176f*u;
        dust+=highLight(q,.4f)*smooth(r*r,0,dx*dx+dy*dy)*smooth(.14f,.46f,fabsf(d.z));
    }
    float gold=amberHour(f.dusk);
    V tint=mix(V(1,.839f,.57f),V(1,.477f,.19f),gold);
    return result+tint*(day*(.00178f*l*haze+.82f*dust));
}
// Only the recessed back of the lounge grate carries this material. Its
// profile and its reflection on nearby brick follow the same two slow gusts.
__device__ float draught(float t){
    return .86f+.075f*sinf(t*7.19f)+.069f*sinf(t*11.77f);
}
__device__ V commonCoals(V p,float time){
    float v=p.y-21.075f,u=p.z-20.05f;
    float s=time*1.46f,h=fmaxf(0.f,v);
    float fuel=smooth(.812f,.453f,fabsf(u));
    float a=u+h*(.135f*sinf(11*u-4*h+s*2)+.082f*sinf(s*3.11f-6*h));
    float lick=noise(7*a+.29f*s,4*h-1.6f*s);
    float fine=noise(14*a,6*h-2.1f*s);
    float slope=2.22f*h/(.63f+.47f*draught(time));
    float heat=fuel*(.42f+lick*1.32f+fine*.46f)-slope;
    V ember=V(1.83f,.127f,.013f)*(fuel*smooth(1.16f,.014f,h));
    return V(.031f,.011f,.006f)+ember+
        V(3.38f,.359f,.018f)*smooth(-.126f,.11f,heat)+
        V(2.41f,1.42f,.103f)*smooth(.26f,.62f,heat)+
        V(1.19f,1.61f,.68f)*smooth(.78f,1.21f,heat);
}
// Restrict steam to the segment before the first hit. Integrate billows
// analytically along the ray, so the effect is independent of view angle.
__device__ __noinline__ V stockSteam(V eye,V dir,float end,V color,float seconds){
    float hot=loom::busy(nocturne::clockFace.sky.hour);
    if(hot<=.001f)return color;
    V d=lodgePoint(dir+V(lodgeFrame.x,0,lodgeFrame.y));
    float density=0;
    for(int j=0;j<2;j++){
        V base=V(30.32f+j*1.74f,loom::stockSurface,loom::hearthZ)-eye;
        V sep=base+V(0,.705f,0);
        float a=dot(sep,d);
        if(a< -1.13f||a>end+1.14f||dot(sep,sep)-a*a>1.39f)continue;
        float fade=smooth(10.f,4.f,a);
        if(fade<=0)continue;
        int strands=a>5.4f?1:3;
        for(int i=0;i<strands;i++){
            float seed=i*2.094f+4.13f*j;
            for(int k=0;k<6;k++){
                float phase=fract(k*.1666667f+.126f*seed+seconds*(.374f+.017f*i));
                float h=phase*1.48f;
                float t=seconds*2.f-6.19f*phase+seed;
                float r=.081f+.171f*phase;
                V b=base+V(.165f*cosf(seed)+.151f*phase+.139f*sinf(t*1.21f),
                         h,.164f*sinf(seed)+.131f*cosf(t*.89f));
                float depth=dot(b,d);
                float q=(dot(b,b)-depth*depth)/(r*r);
                if(q>=2.89f||depth<0||depth>end+r)continue;
                float profile=smooth(0,.095f,phase)*smooth(.93f,.17f,phase);
                float through=smooth(-r,r,end-depth)*smooth(0,.14f,depth);
                if(through>0){
                    V e=eye+d*depth;
                    float curl=noise(e.x*10.f+2.f*sinf(5*e.z+seconds),e.y*5.f-2.2f*seconds+1.6f*e.z);
                    density+=profile*through*fade*(expf(-1.45f*q)-.015f)*(j?.62f:1.f)*(.14f+1.74f*curl);
                }
            }
        }
    }
    return mix(color,V(1.24f,1.11f,.914f),sat(1-expf(-.131f*density*hot)));
}
__device__ int lodgeZone(V p){
    if(lodgeFrame.w!=0&&p.x>21.99f&&p.x<39.01f&&p.z>=-34&&p.z< -22&&p.y>=20.72f&&p.y<=26.32f)return 11;
    if(lodgeFrame.w!=0&&p.x<-5.99f&&p.x>=-39.92f&&p.y>=20.73f){
        if(p.x>=-22.89f&&p.z>15.95f&&p.z<=24.02f&&p.y<25.78f)return 9;
        if(p.z>=12&&p.z<=15.95f&&p.y<25.4f)return 7;
        if(p.x<-22.11f&&p.z>=-16.93f&&p.z<12&&p.y<36.36f)return 6;
        if(p.x<-22.11f&&p.z>=-28.88f&&p.z< -16.93f&&p.y<25.81f)return 8;
    }
    if(p.y<20.73f||p.y>32.12f||lodgeFrame.w==0)return 0;
    if(p.x>=21.97f&&p.x<=40.12f&&p.z>=-22&&p.z<12)return 1;
    if(p.y>=28.1f)return 0;
    if(p.x>6.01f&&p.x<15.58f&&p.z>15.54f&&p.z<17.995f&&p.y<24.39f)return 10;
    if(p.x>=53.54f&&p.x<=62&&p.z>=17.52f&&p.z<=53.65f){
        if(p.x>56.44f&&p.y>24.29f&&p.z>=41.15f&&p.z<=48.44f)return 2;
        return p.x<=56.55f?3:0;
    }
    if(p.x>=-6.04f&&p.x<=6.13f&&p.z>11.96f&&p.z<=24)return 4;
    if(p.x>6&&p.y<24.5f&&((p.x<53.72f&&p.z>17.88f&&p.z<21.16f)||
        (p.x<40&&p.z>11.98f&&p.z<15.65f)))return 5;
    return 0;
}
__device__ V lodgeLight(V pos,V normal,float night,float vis,V base,V direct,V sunDir,float dusk,float seconds){
    if(pos.y<20.73f||pos.y>36.36f||fabsf(pos.x-lodgeFrame.x)>87||fabsf(pos.z-lodgeFrame.y)>89)return base;
    V p=lodgePoint(pos);
    int zone=lodgeZone(p);
    if(!zone)return base;
    V n=lodgePoint(normal+V(lodgeFrame.x,0,lodgeFrame.y)),q;
    float k=2.72f,sky=0;
    if(zone==11){
        float heat=loom::busy(nocturne::clockFace.sky.hour);
        float depth=fminf(p.x-22,39-p.x);
        float w=p.z+28.f+.27f*depth;
        float u=fabsf(w-4.f*roundf(w*.25f));
        float slant=p.y-20.8f+depth*.47f;
        float skyStrip=smooth(1.42f,.88f,u)*smooth(.023f,.161f,u)*smooth(4.48f,3.81f,slant)*smooth(.81f,1.16f,slant);
        float high=smooth(7.8f,.22f,depth)*(.28f+.72f*sat(n.y+.43f));
        V blue=V(.54f,.746f,1.14f)*((.135f+.77f*(1-night))*(.21f+high*(.82f+1.68f*skyStrip)));
        V burn=V(35.57f,22.09f,-31.982f)-p;
        V range=V(p.x>31.19f?32.06f:30.32f,21.123f,loom::hearthZ+.777f)-p;
        V pendant=V(30.5f+5.17f*roundf((p.x-30.5f)/5.17f),24.10f,p.z< -27.5f?-30.53f:-24.48f)-p;
        float coal=2.79f*sat(.18f+dot(n,unit(burn)))/(.64f+dot(burn,burn))+
            .58f*sat(.28f+dot(n,unit(range)))/(.18f+dot(range,range));
        float pool=(.24f+.76f*sat(dot(n,unit(pendant))))/(1.5f+dot(pendant,pendant));
        V candle=V(1,.61f,.308f)*((.15f+3.52f*heat)*pool+.087f*heat);
        // Window light, counters and the two piers of the range break up
        // the floor. Falloff is measured from the actual footprints.
        float shadow=1.f;
        if(p.y<=20.815f){
            float x=p.x,z=p.z;
            float stove=fmaxf(fabsf(x-31.19f)-1.677f,fabsf(z-loom::hearthZ)-.702f);
            float table=fmaxf(fabsf(x-35.68f)-.98f,fabsf(z+27.89f)-1.12f);
            table=fminf(table,fmaxf(fabsf(x-lodgeTables.x)-loom::benchW*.5f,fabsf(z-lodgeTables.y)-loom::benchD*.5f));
            table=fminf(table,fmaxf(fabsf(x-lodgeTables.z)-loom::benchW*.5f,fabsf(z-lodgeTables.w)-loom::benchD*.5f));
            float c=fminf(depth-1.04f,fminf(-z-22.05f,z+33.27f));
            shadow=(.41f+.59f*smooth(-.58f,.72f,table))*(.26f+.74f*smooth(-.08f,.88f,fminf(stove,c)));
            if(loom::toGully(z)>.128f){
                float tile=fminf(grid(x*1.63f+floorf(z*2.12f)*.5f),grid(z*2.12f));
                shadow*=.72f+.28f*smooth(.002f,.034f,tile);
            }
        }
        float side=sat((p.x-22.42f)/15.75f);
        blue=blue*(.6f+.7f*side)+V(.038f,.058f,.117f)*heat*(1-.58f*sat(n.y));
        if(p.y<21.87f)candle=candle*.71f;
        if(p.y>23.7f)candle=candle*.68f;
        return shadow*((base-direct)*(.128f+.134f*heat)+direct+(.21f+.79f*vis)*(blue+candle+
            V(1,.286f,.077f)*(coal*heat*(.61f+.41f*draught(seconds)))+V(.129f,.11f,.092f)*(.04f+heat)));
    }
    if(zone==6){
        V source=roofSource(p,sunDir);
        float shaft=highLight(source,.175f);
        float edge=fabsf(p.z+10.75f-5.5f*roundf((p.z+10.75f)/5.5f));
        float windows=smooth(-33,-22,p.x)*smooth(2.35f,.45f,edge);
        float gold=amberHour(dusk),day=1-night;
        float floorLight=sat(.21f+.79f*n.y);
        V rim=mix(V(1.41f,1.193f,.796f),V(2.23f,.866f,.268f),gold);
        base+=rim*(day*(shaft*(2.1f*floorLight+.22f)+windows*(.32f+.72f*floorLight)));
        k=5.3f;
        q={p.x<-31?-35.8f:-26.2f,27.48f,-13.5f+5.5f*roundf((p.z+13.5f)/5.5f)};
        sky=day*(.54f+.86f*windows+.22f*sat(n.y));
    }else if(zone==9){
        // Project the three actual paired lancets onto the walls, furniture
        // and boards. The softened footprint widens away from the glass.
        float warm=amberHour(dusk),depth=fmaxf(0.f,23.81f-p.z);
        float u=p.x-depth*(.12f+.28f*warm);
        float h=p.y-20.8f+depth*(.81f-.51f*warm);
        float x=fabsf(u+13.45f-3.65f*fminf(1,fmaxf(-1,roundf((u+13.45f)/3.65f))));
        float e=.025f+depth*.026f;
        float patch=smooth(.98f-e,.98f+e,h)*smooth(4.f+e,4.f-e,h)*smooth(1.28f+e,1.28f-e,x);
        float bars=fminf(fabsf(h-1.89f),fabsf(h-3.17f));
        bars=fminf(bars,fabsf(x-.66f));
        bars=fminf(bars,fabsf(h+1.24f*fabsf(x-.66f)-3.957f));
        patch*=smooth(.046f-e,.064f+e,x)*(.14f+.86f*smooth(.035f-e,.047f+e,bars));
        float day=1-night;
        float angle=sat(.18f+.8f*n.y+.77f*n.z-.38f*n.x);
        V colour=mix(V(1.24f,1.127f,.92f),V(3.85f,1.285f,.299f),warm);
        base+=colour*(day*angle*patch*1.69f*(.38f+.62f*vis));
        V hearth=V(-7.12f,21.39f,20.05f)-p;
        float fire=draught(seconds);
        base+=V(1.f,.267f,.042f)*(fire*4.72f*sat(.42f+dot(n,unit(hearth)))/(1+dot(hearth,hearth)));
        q={p.x<-17.78f?-20.29f:p.x<-12.43f?-15.27f:-9.59f,24.422f,19.94f};
        sky=.12f+smooth(15.8f,24.f,p.z)*(.38f+.37f*sat(n.z+.22f));
        k=2.31f+.49f*night;
    }else if(zone==10){
        // The matron borrows daylight across the residential gallery.
        // Only the writing lamp is left on during the night watch.
        float depth=18.f-p.z,edge=.018f+.049f*depth;
        float offset=p.x-10.55f-depth*(.31f-.46f*amberHour(dusk));
        float h=p.y-20.8f+depth*.71f;
        float pool=smooth(.79f+edge,.79f-edge,fabsf(offset))*smooth(1.02f-edge,1.02f+edge,h)
                  *smooth(2.79f+edge,2.79f-edge,h);
        float bars=fminf(fabsf(offset),fabsf(h-2.18f));
        pool*=.21f+.79f*smooth(.025f-edge,.038f+edge,bars);
        float facing=sat(.32f+.8f*n.z+.61f*n.y);
        V lamplight=V(10.98f,22.015f,17.44f)-p;
        float d2=dot(lamplight,lamplight);
        float lambert=sat(.16f+.84f*dot(n,unit(lamplight)));
        V amber=V(1,.478f,.141f)*((.45f+night*.94f)*lambert/(.27f+2.4f*d2));
        V blue=V(.336f,.623f,1)*((.19f+.55f*(1-night))*facing*(.28f+pool*1.72f));
        float ambient=.14f+.31f*(1-night);
        return (base-direct)*ambient+direct+(.23f+.77f*vis)*
            (amber+blue+mix(V(.218f,.145f,.103f),V(.058f,.042f,.052f),night)+
             V(.29f,.49f,.91f)*(.084f+.21f*sat(n.y)));
    }else if(zone==7){
        q={-9-4*roundf((-p.x-9)/4),23.781f,14.03f};
        sky=.41f*sat(n.z+.5f);k=3.24f;
    }else if(zone==8){
        q={p.x<-31?-35.1f:-27.f,23.99f,-22.65f};
        sky=.24f;k=5.65f;
    }else if(zone==1){
        q={31,25.52f,-17.75f+8.5f*roundf((p.z+17.75f)/8.5f)};
        k=14.f;sky=smooth(23,40,p.x)*(.37f+.63f*sat(n.x+.3f));
        float u=31+5.4f*roundf((p.x-31)/5.4f),v=p.z< -4.1f?-10.5f:2.3f;
        V c=V(u,22.14f,v+3.24f*roundf((p.z-v)/3.24f))-p;
        if(fabsf(c.x)<1.52f&&fabsf(v-p.z)<5.3f)
            base+=V(.346f,.159f,.057f)*(sat(.22f+dot(n,unit(c)))/(1+dot(c,c)*3));
        V hearth=V(38.54f,21.48f,5.68f)-p;
        base+=V(1,.304f,.068f)*(2.42f*sat(.31f+dot(n,unit(hearth)))/(1+dot(hearth,hearth)));
    }else if(zone==2){
        q={59.12f,27.04f,p.z<44.8f?43.f:46.6f};
        sky=smooth(56,62,p.x)*(.26f+.74f*sat(.3f+n.x));
    }else if(zone==3){
        q={55,27.12f,28.6f+7.2f*roundf((p.z-28.6f)/7.2f)};
        if(p.z<25)q=V(55,25.62f,22.57f);
        sky=.85f*smooth(44,53,p.z);
    }else if(zone==4){
        q={p.x<0?-2.72f:2.72f,24.77f,p.z<17?14.f:20.f};k=6.2f;
        float depth=fmaxf(p.z-12,0.f);
        float gap=1.89f*(1-cosf(portalGap*pi*.5f));
        float edge=.06f+.18f*depth;
        float beam=1-smooth(gap-edge,gap+edge,fabsf(p.x-depth*.185f));
        float daylight=portalGap*beam*smooth(5.4f,0,depth)*smooth(24.65f,22.8f,p.y);
        sky=.18f*smooth(20,12,p.z)+daylight*(.45f+sat(n.y));
        base+=V(1,.79f,.5f)*(1.7f*daylight*sat(n.y)*(1-night));
    }else{
        bool back=p.z>17;float d=back?47.6f/13:34.f/9;
        q={6+d*(.5f+2*roundf(((p.x-6)/d-.5f)*.5f)),23.477f,back?19.5f:13.75f};
        sky=back?.65f*sat(n.z+.46f):.06f;
        if(back&&p.x<17.4f){
            // Leave the passage dim enough to find the single occupied window.
            float quiet=night*smooth(17.4f,14.f,p.x);
            k*=1-.83f*quiet;
            float spill=smooth(1.38f,.36f,fabsf(p.x-10.84f))*smooth(20.41f,17.95f,p.z);
            base+=quiet*(V(.13f,.31f,.72f)*sat(.26f+n.z)+V(1,.37f,.061f)*spill*sat(.38f+n.y));
        }
    }
    V d=q-p;
    float l=k*(.18f+.82f*sat(dot(n,unit(d))))/(1.25f+dot(d,d));
    return (base-direct)*.49f+direct+(.3f+.7f*vis)*
        (V(1,.49f,.203f)*(l+.142f)+V(.43f,.661f,1)*(.033f+sky*(.461f-.35f*night)));
}

D V surface(const Geo& g,const Film& f,V d,V pos,V n,const Tri& tri,float t,uint32_t& seed,bool secondary,int lot,bool cachedAO=false){
    Paint mat=tri.mat;
    if(mat.mode==IgnisSilk)mat=loom::pigment(tri,pos,n,d,t*len(f.vertical)/f.h);
    V geometric=n;float gloss=0;
    if(mat.mode==TreeBark){
        mat.mode=Wood;
        if(f.finish&&g.crownScale>0&&t<26){
            mat.albedo=barkTint(tri,pos,n,t,t*len(f.vertical)/f.h);
            mat.mode=Plain;
        }
    }
    float dusk=f.dusk,night=evening(dusk),lantern=lampsOn(dusk);int k=mat.mode;
    if(k==LeadLight){
        V p=lodgePoint(pos);
        if(p.z<-22&&p.z>=-34&&p.x>=21.9f&&p.x<=39.1f){
            float w=p.z+28,y=p.y-22;
            float mark=fminf(grid(w*2.071f+y*1.73f),grid(w*2.071f-y*1.73f));
            V glass=mix(V(1.57f,2.15f,2.763f),V(.041f,.124f,.293f),night);
            if(dot(d,V(lodgeFrame.z,0,lodgeFrame.w))*(p.x-30.5f)<0)
                glass=mix(glass*.39f,V(1.74f,.543f,.115f),loom::busy(nocturne::clockFace.sky.hour)*night);
            return glass*(.6f+.15f*y+.22f*noise(w*3,y*8))*(.17f+.83f*smooth(.008f,.031f,mark));
        }
        if(p.x>9.28f&&p.x<11.51f&&p.z>20.85f&&p.z<21.04f&&p.y>21.7f){
            float x=p.x-10.44f,h=p.y-21.74f;
            float g=noise(p.x*9,p.y*8);
            V pane=mix(V(1.72f,2.46f,3.1f),V(.069f,.181f,.44f),night)*(.7f+.29f*g+.28f*h);
            float line=fminf(grid(x*2.22f+h*1.77f),grid(x*2.22f-h*1.77f));
            return pane*(.16f+.84f*smooth(.006f,.024f,line));
        }
        if(p.z>23.75f&&p.x< -7.99f&&p.x> -18.69f&&p.y<25.02f){
            float u=p.x+13.45f-3.65f*roundf((p.x+13.45f)/3.65f);
            float y=p.y-21.71f;
            float sky=smooth(.22f,2.92f,y+.39f*noise(u+.2f,y*.9f));
            float west=amberHour(dusk);
            V cloud=mix(V(1.28f,.921f,.671f),V(.693f,1.207f,1.625f),sky);
            cloud=mix(cloud,mix(V(3.5f,1.24f,.251f),V(1.243f,.49f,.574f),sky),west);
            cloud=mix(cloud,mix(V(.028f,.058f,.112f),V(.075f,.173f,.308f),sky),night);
            if(y>2.255f){
                float g=fabsf(fabsf(u)-.66f)+fabsf(y-2.601f)*.74f;
                cloud=cloud*(g>.181f?V(.71f,.89f,1.1f):V(1.53f,.634f,.21f));
                cloud=cloud*(1-.81f*smooth(.023f,.009f,fabsf(g-.18f)));
            }
            return cloud*(.947f+.092f*noise(p.x*3,p.y*3));
        }
        float cloudy=.843f+.26f*noise(p.x*1.1f+p.z,p.y*.88f);
        return mix(mix(V(2.4f,1.916f,1.32f),V(3.24f,1.45f,.471f),amberHour(dusk)),
            V(.084f,.174f,.349f),night)*cloudy;
    }
    int textile=k;
    if(k==RushMat||k==LookingGlass||k==RegisterPage)k=mat.mode=Plain;
    const bool sprig=k==Botanical;
    bool coat=k==ShortFur,basin=k==JetWater;
    if(coat)k=mat.mode=Plain;
    if(basin)k=mat.mode=Metal;
    // Local waves on the upper and lower dishes. Eight impact points
    // share one radial wave, with a different phase at each spout.
    float shimmer=0;
    if(basin&&t<46){
        V a=lodgePoint(pos)-V(-5.15f,0,-8.42f);
        float r=sqrtf(a.x*a.x+a.z*a.z);
        if(mat.albedo.x>.59f){
            shimmer=.18f+.17f*sinf(29.f*a.y+f.time*16.f);
        }else if(fabsf(n.y)>.8f){
            float sector=floorf(atan2f(a.z,a.x)*8/tau);
            V delta=a-disk((sector+.5f)*tau/8)*1.35f;
            delta.y=0;
            float dist=len(delta);
            float wave=cosf(60.f*dist-11.f*f.time+sector)*smooth(.55f,.028f,dist);
            float fine=sinf(24*a.x+47*a.z+4.7f*f.time)+sinf(36*a.z-7.9f*f.time);
            float fade=smooth(46,10,t);
            n=unit(n+(unit(delta)*(.185f*wave)+V(.031f,0,.039f)*fine)*fade);
            shimmer=fade*(.13f*fine+.46f*wave+.84f*smooth(.16f,.045f,dist));
        }
    }
    int address=lot;
    if(k==Glass)lot=-1;
    if(!f.upkeep||!f.finish||t>=52.f)lot=-1;
    float response=0;
    if(f.materialLight&&f.finish&&!secondary&&t<32.f&&(dressed(k)||k==Gilt||k==Metal))
        response=1-smooth(10.f,32.f,t);
    V samplePos=pos;float wear=0;
    if(storm.air&&k==Street&&geometric.y>.82f&&!secondary&&t<35)
        samplePos=roadRelief(pos,d,t,wear);
    V color=(sprig||k==Textile)?mat.albedo*mat.albedo:streetFinish(tri,mat,samplePos,n,d,f,t,gloss,lot,response);
    if(textile==RushMat)color=reedMat(lodgePoint(pos),t*len(f.vertical)/(f.h*fmaxf(.19f,fabsf(dot(n,d)))));
    if(textile==RegisterPage){
        V p=lodgePoint(pos);
        float u=fabsf(p.x-10.38f),v=p.z-17.385f;
        float px=fmaxf(.00045f,t*len(f.vertical)/(f.h*fmaxf(.2f,fabsf(dot(n,d)))));
        float ink=0;
        if(u>.027f&&u<.257f&&fabsf(v)<.153f){
            float row=floorf((v+.15f)/.021f);
            float ruled=.021f*grid((v+.15f)/.021f);
            ink=.36f*(1-smooth(.00025f,px+.00053f,ruled));
            ink=fmaxf(ink,.57f*(1-smooth(.00035f,.00062f+px,fabsf(u-.071f))));
            float rndRow=noise(row,p.x>10.38f?9.f:2.f);
            float pen=u*52+row*3.24f,word=hash(int(floorf(pen)),int(row));
            float curl=.0021f*sinf(pen*(10+3*rndRow))+.0019f*sinf(pen*28)+.0033f*(word-.5f);
            float line=fabsf((v+.15f)-.021f*(row+.39f)-curl);
            if((p.x<10.38f||row>5)&&((u>.081f&&u<.149f+.097f*rndRow&&word>.13f)||(u>.037f&&u<.06f)))
                ink=fmaxf(ink,(.4f+.58f*word)*(1-smooth(.00071f,.0015f+px,line)));
            // When a pen stroke is subpixel keep the ink coverage of each
            // written row. Blend into a quiet wash before the rules alias.
            float band=smooth(.0021f,.0056f,px);
            float ruledRow=cosf(6.2831853f*((v+.15f)/.021f-.39f));
            float margin=1-smooth(.0013f,.0062f,fabsf(u-.071f));
            float listed=(p.x<10.38f?1.f:smooth(-.037f,-.011f,v));
            float span=smooth(.028f,.043f,u)*(1-smooth(.143f+.077f*rndRow,.174f+.077f*rndRow,u));
            float written=listed*span*(.17f+.13f*word);
            float contrast=1-smooth(.006f,.014f,px);
            float coverage=.026f+written*(1+.82f*ruledRow*contrast)+.18f*margin;
            ink=ink+(coverage-ink)*band;
            if(row>=14)ink=.76f;
        }
        color=color*mix(V(1,.98f,.98f),V(.154f,.093f,.094f),ink*smooth(.035f,.013f,px));
    }
    if(tri.mat.mode==IgnisSilk){
        // The map supplies the grain. Keep the material response, without
        // multiplying two differently oriented grain or mortar patterns.
        color=mat.albedo*mat.albedo;
        if(k==Wood)n=unit(mix(geometric,n,.26f));
    }
    if(k>=bake::crust&&k<bake::crust+bake::rolls)
        color=bake::honey(k-bake::crust,pos,n,gloss,t*len(f.vertical)/f.h);
    if(sw::active&&f.finish&&!secondary&&t<12.f&&!sprig){
        float fp=t*len(f.vertical)/(f.h*fmaxf(.2f,fabsf(dot(geometric,d))));
        int id=tri.mat.mode==IgnisSilk?loom::index(tri.mat.albedo):-1;
        color=sw::detail(tri,pos,geometric,color,k,textile,id,lot,fp,t);
    }
    FilmWater film{};
    if(storm.air&&k==Street&&geometric.y>.82f&&!secondary&&t<75.f){
        film=waterOnRoad(samplePos,n,t);
        color=color*mix(V(1),V(.78f,.795f,.816f),sat(wear));
        color=color*mix(V(1),V(.37f,.435f,.528f),film.wet);
        gloss=gloss*.48f+film.wet*.58f;
    }
    if(lot>=0&&k!=Shingle){
        float fp=t*len(f.vertical)/(f.h*sqrtf(fmaxf(.086f,fabsf(dot(geometric,d)))));
        color=housePaint(lot,k,color,pos,geometric,fp,t,n,gloss,response);
        if(market::enabled&&f.weathered&&!secondary&&t<13&&fp<.015f)
            color=market::frontage(lot,k,color,pos,geometric,fp,t,n,gloss);
    }
    if(bake::now.enabled&&address==bake::site.address&&k==Marble&&geometric.y>.99f){
        V offset=pos-bake::site.flue.at(),front=bake::site.front.at();
        float edge=fmaxf(fabsf(dot(offset,front))/.236f,fabsf(dot(offset,cross(front,up())))/.284f);
        if(fabsf(offset.y)<.01f)color=color*(.012f+.28f*smooth(.98f,1.02f,edge)+.708f*smooth(1,1.76f,edge));
    }
    if(bake::now.enabled&&address==bake::site.address&&t<12&&(k==Wood||k==Metal||k==Wall))
        color=bake::counter(color,localHouse(houseData[address],pos),k,geometric,t*len(f.vertical)/f.h);
    if(guild::enabled&&f.finish&&f.upkeep&&f.weathered&&!secondary&&t<13&&k!=Glass){
        float fp=t*len(f.vertical)/(f.h*sqrtf(fmaxf(.086f,fabsf(dot(geometric,d)))));
        if(fp<.015f){
            if(lot>=0&&houseData[lot].trade>=-1)
                color=guild::surface(lot,k,pos,geometric,color,n,gloss,fp,t);
            else if(k==Plain)color=guild::books(pos,geometric,color,gloss,fp,t);
        }
    }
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
                if(lantern>0&&g>.65f)return color*.17f+V(1.19f,.49f,.117f)*lantern*awake(g,-2)*(.19f+g);
            }
        }
    }
    if(k==Bulb){
        if(lodgeFrame.w!=0&&pos.y>20.82f&&pos.y<26.18f){
            V p=lodgePoint(pos);
            if(lodgeZone(p)==11){
                float heat=loom::busy(nocturne::clockFace.sky.hour);
                if(mat.albedo.y<.12f){
                    bool oven=p.x>33.6f;
                    float u=oven?p.x-35.57f:(p.x-(p.x>31.19f?32.06f:30.32f))*2.23f;
                    float v=(p.y-(oven?21.699f:20.908f))*(oven?1.97f:4.12f);
                    float m=noise(u*7+v*.23f,3*v-3.68f*f.time)+.41f*noise(u*21,8*v-4.91f*f.time)-v;
                    return V(.019f,.009f,.004f)+heat*(V(2.34f,.286f,.04f)*smooth(-.22f,.24f,m)+V(2.15f,1.21f,.15f)*smooth(.14f,.74f,m));
                }
                return color*(.14f+9.72f*heat);
            }
        }
        if(mat.albedo.y<.12f&&lodgeFrame.w!=0){
            V p=lodgePoint(pos);
            if(fabsf(p.z-20.05f)<.885f&&fabsf(p.x+7.155f)<.066f&&fabsf(p.y-21.584f)<.63f)
                return commonCoals(p,f.time);
        }
        // Forge coals are not a public street lantern.
        if(nocturne::clockFace.sky.enabled==2&&mat.albedo.y<.42f)
            return color*(.016f+(11.4f*lantern+.31f)*awake(.52f,2));
        return color*(.31f+11.4f*lantern);
    }
    if(k==Foam)return V(.83f,1.25f,1.57f)*(.78f+.4f*rnd(seed));
    if(k==Glass){
        V env=skyAt(reflected(d,n),f,pos);
        // Dim amber, open curtains and unlit panes have different transmittance.
        float light=sat((mat.albedo.x-.44f)*1.91f);light*=light;
        float u=dot(pos,V(n.z,0,-n.x));
        float variation=.24f+.64f*noise(u*.96f,pos.y*.73f)+.13f*noise(u*6,pos.y*1.9f);
        if(grid(3.5f*(u+pos.y*.67f))<.025f||grid(3.5f*(u-pos.y*.67f))<.025f)variation*=.6f;
        float facing=1-sat(dot(-d,n));
        V glass=env*(.047f+.106f*powf(facing,3))*(.68f+.52f*noise(u*1.8f,pos.y));
        float warmth=smooth(.22f,.94f,noise(u*.317f,fl(pos.y*.3012f)));
        float shade=.62f+.38f*smooth(.2f,.72f,noise(u*.46f,pos.y*.35f));
        float roomLamp=1;
        bool watch=nocturne::clockFace.sky.enabled==2;
        if(watch)roomLamp=fromWindow(address,pos);
        else if(nocturne::clockFace.sky.enabled)roomLamp=address>=0?awake(houseData[address].lot,houseData[address].trade)
            :awake(hash(int(fl(pos.x*.17f))+int(fl(pos.y*.31f))*31,int(fl(pos.z*.17f))),-1);
        V behind=mix(V(1.53f,.39f,.067f),V(2.22f,1.04f,.374f),warmth)*(.045f+1.17f*lantern*roomLamp)*variation*shade;
        if(watch){
            // At night unlit glass retains the reflected sky, not a floor of amber.
            behind=mix(behind,V(.005f,.012f,.027f),night*(1-roomLamp));
            if(address<0&&storm.onWatch(pos)){
                float dy=pos.y-storm.postY+.54f;
                float dx=u-dot(V(storm.postX,0,storm.postZ),V(n.z,0,-n.x))-.33f;
                behind+=V(2.25f,1.08f,.29f)*(lantern*(.28f+1.58f*expf(-2.35f*(dx*dx+dy*dy))));
            }
        }
        V flatPane=glass+mix(color*(.23f-.173f*night),behind,light);
        if(f.windows&&address>=0&&t<64&&fabsf(n.y)<.05f)
            return windowPane(g,f,flatPane,mat.albedo,address,pos,n,d,t,secondary);
        return flatPane;
    }
    bool leaf=k==Leaf||sprig;
    V sun=unit(f.sun+V(rnd(seed)-.5f,rnd(seed)-.5f,rnd(seed)-.5f)*.027f);
    float incidence=dot(n,sun),lit=leaf?fabsf(incidence)*.85f+.12f:sat(incidence);
    V origin=pos+(f.finish&&dressed(k)?geometric:n)*.0021f;
    if(sprig)origin=pos+sun*.006f;
    const auto& cycle=nocturne::clockFace.sky;
    if(cycle.enabled?(cycle.beam+cycle.silver<=0):night>=1)lit=0;
    if(lit>.001f){
        float maxT=1400;
        if(trace(g,origin,sun,maxT,true)>=0)lit=0;
        else if(sprig)lit+=.37f*sat(dot(d,sun));
    }
    float vis=1;
    V bounce=0;
    if(!secondary&&!f.live&&!cachedAO){
        // A low discrepancy hemisphere sequence with a shared octant inside
        // each wavefront. Slight per-ray jitter breaks up visible banding.
        // The same number of AO rays are cast as in the original integrator.
        float s0=fract(.754877666f*(f.sample+.5f)+.097f*n.y+.19f*d.x);
        float s1=fract(.569840296f*(f.sample+.5f)+.18f*d.y);
        float a=tau*fract(s0+.19f*(rnd(seed)-.5f)),r=fract(s1+.26f*(rnd(seed)-.5f));
        V s=tangent(n),w=cross(n,s);
        V ambientDir=unit(n*sqrtf(1-r)+(s*cosf(a)+w*sinf(a))*sqrtf(r));
        float distance=10;
        int q=trace(g,sprig?pos+ambientDir*.006f:origin,ambientDir,distance,false);
        if(q>=0){
            Paint contact=g.tris[q].mat;
            vis=.11f+.89f*(1-expf(-distance*.44f));
            bool carving=contact.mode>=Panel&&contact.mode<PlantCode;
            bounce=(carving?V(.44f,.32f,.2f):contact.mode>=Card?V(.24f,.41f,.13f):contact.albedo)*(.136f*(1-distance*.098f));
            // Lamp irradiance is evaluated analytically below. Injecting it a
            // second time via a random AO hit creates bright orange outliers.
        }
    }
    float hemi=.5f+.5f*n.y;
    V ambient=mix(mix(V(.218f,.15f,.119f),V(.30f,.438f,.66f),hemi),
        mix(V(.045f,.036f,.083f),V(.137f,.17f,.353f),hemi),night);
    V direct=mix(V(2.05f,1.54f,.966f),V(2.54f,.99f,.358f),smooth(.34f,.76f,dusk))*(lit*(1-night)*(1-.46f*seaMist(dusk)));
    if(cycle.enabled)direct=direct*cycle.beam+V(.124f,.21f,.39f)*(lit*cycle.silver);

    if(storm.clearing){
        float light=breaks::sunAt(pos,f),open=1-cover(pos);
        if(cycle.enabled)light=1-(1-light)*sat(cycle.beam+cycle.silver);
        direct=direct*(.04f+1.06f*light);
        ambient=ambient*mix(V(.68f,.785f,.96f),V(1.13f,1.02f,1.01f),.73f*open+.27f*light);
        if(film.wet>0)ambient=ambient*mix(V(1),V(.77f,.91f,1.10f),film.wet*(1-sat(lit*light*2)));
    }else if(storm.air){
        float clouds=cover(pos);
        direct=direct*(1-.91f*clouds);
        ambient=ambient*mix(V(1),V(.81f,.861f,.913f),clouds);
    }
    if(sprig){
        // Thin leaves transmit light and keep a green underside in a dense crown.
        vis=.44f+.56f*vis;
        ambient=ambient*V(1.25f,1.26f,1.05f);
        direct=direct*V(1.12f,1.11f,.88f);
    }
    if(k==Textile){
        // Transmitted sunlight softens the far side of a thin sail.
        ambient+=V(.155f,.112f,.067f)*sat(-dot(n,sun))*(1-dusk*.75f)*(cycle.enabled?cycle.beam+cycle.silver:1.f);
        vis=.25f+.75f*vis;
    }
    if(storm.night)ambient=ambient*mix(V(1),V(.41f,.52f,.68f),nocturne::amount(dusk));
    V light=ambient*vis+bounce*(1-.78f*night)+direct;
    light=lodgeLight(pos,n,night,vis,light,direct,f.sun,f.dusk,f.time);
    bool shadow=g.lampShadows&&!secondary&&t<12.f&&lantern>.01f;
    float best=0;
    V key=0,delta=0;
    V glints=0;
    if(lantern>0){
        for(int i=0;i<g.lightCount;i++){
            V l=g.lights[i].p-pos;float d2=dot(l,l);
            V diffuse=0,flash=0;
            if(d2<68){
                diffuse=V(1,.389f,.092f)*(3.85f*g.lights[i].power*lantern*(.096f+sat(dot(n,unit(l))))*(1-d2/68)/(1+d2));
                light+=diffuse;
            }
            if((gloss>.032f||(response>0&&(k==Gilt||k==Metal)))&&!secondary&&d2<160&&dot(geometric,l)>0){
                float spec=sat(dot(n,unit(unit(l)-d)));
                float cone=powf(spec,169.f)+.183f*powf(spec,35.f);
                float weight=g.lights[i].power*lantern*gloss*cone*(1-d2/160)/(1+d2*.058f);
                flash=V(1.f,.389f,.078f)*(weight*(k==Street?2.53f:.461f));
                if(response>0){
                    float strength=g.lights[i].power*lantern*(1-d2/160)/(1+d2*.058f);
                    flash=mix(flash,lampReflection(k,spec,gloss,gloss*cone*.461f)*strength,response);
                }
                glints+=flash;
            }
            if(shadow&&d2<33.64f){
                V part=diffuse*color+flash;
                float strength=dot(part,V(.64f,.3f,.06f));
                if(strength>best){best=strength;delta=l;key=part;}
            }
        }
    }
    float sheen=k==Gilt?.67f:k==Metal?.33f:k==Street?.065f:.012f;
    float spec=powf(sat(dot(n,unit(sun-d))),k==Gilt?64.f:26.f);
    V result=light*color+direct*sheen*spec;
    // Thin film left on scrubbed stone. It dies back from the drain lips,
    // and only the wet patches catch the narrow lights from the windows.
    if(lodgeFrame.w!=0&&pos.y<20.803f&&pos.y>20.75f&&n.y>.87f&&t<15){
        V p=lodgePoint(pos);
        if(p.x>22&&p.x<39&&p.z< -22&&p.z> -34){
            float distance=loom::toGully(p.z);
            float grain=noise(p.x*2.83f,p.z*3.81f)*.65f+noise(p.x*11,p.z*13)*.35f;
            float wet=smooth(.11f,.39f,grain-.49f*distance)*smooth(1.48f,.07f,distance);
            float heat=loom::busy(nocturne::clockFace.sky.hour);
            float edge=smooth(.157f,.12f,distance);
            float mask=smooth(15.f,7.f,t);
            V ray=lodgePoint(d+V(lodgeFrame.x,0,lodgeFrame.y));
            float reach=fminf(9.f,(ray.x>0?39-p.x:p.x-22)/fmaxf(.16f,fabsf(ray.x)));
            float win=grid((p.z+ray.z*reach+grain*.12f)*.25f);
            float sky=smooth(.31f,.16f,win)*smooth(.01f,.04f,win)*smooth(1.f,2.f,-ray.y*reach)*smooth(5.f,3.6f,-ray.y*reach);
            float gleam=smooth(1.9f,.23f,fabsf(p.x-31.19f+ray.x*2))*smooth(3.35f,.65f,p.z-loom::hearthZ);
            V lamp=V(.43f,.6f,.83f)*sky*(.09f+.39f*(1-night))+V(.51f,.207f,.054f)*heat*gleam;
            result=result*(1-mask*(.27f*wet+.06f*edge))+mask*(wet+.12f*edge)*(lamp+V(.029f,.024f,.019f)*heat);
        }
    }
    if(tri.mat.mode==IgnisSilk&&loom::index(tri.mat.albedo)==loom::Broth&&t<7.f){
        V p=lodgePoint(pos);
        float hot=loom::busy(nocturne::clockFace.sky.hour)*smooth(7,2,t);
        float x=(p.x-(p.x<31.19f?30.32f:32.06f)),z=p.z-loom::hearthZ;
        float radius=sqrtf(x*x+z*z);
        float ring=smooth(loom::stockRadius-.066f,loom::stockRadius,radius);
        float wave=noise(x*11+.614f*f.time,z*9+.021f*f.time);
        float b=x*11,c=z*11;
        int ix=int(fl(b)),iz=int(fl(c));
        float seedCell=hash(ix+182,iz);
        float age=fract(f.time*(.46f+seedCell*.78f)+seedCell*17);
        float du=fract(b)-.25f-.5f*hash(ix,iz+37),dv=fract(c)-.25f-.5f*hash(ix+45,iz);
        float r=sqrtf(du*du+dv*dv),arc=sat(.26f+(.7f*du+.73f*dv)/fmaxf(r,.001f));
        float edge=(.032f+.161f*age)*(.58f+.77f*hash(ix+4,iz+7));
        float ripple=fabsf(r-edge);
        float alive=smooth(0,.11f,age)*smooth(.81f,.26f,age)*smooth(.45f,.89f,seedCell);
        float bubble=alive*smooth(.038f,.008f,ripple)*arc;
        float liquid=p.x<31.19f?1.f:.45f;
        result=result*(1-.36f*ring+hot*(.164f*(wave-.5f)-liquid*alive*smooth(edge+.021f,edge,r)*.37f))+
            V(1,.812f,.536f)*hot*(liquid*(.62f*bubble+.23f*smooth(.698f,.912f,wave))+.066f*ring);
    }
    if(coat){
        // A cool, broken edge of sky, without a halo or emissive outline.
        float edge=1-sat(-dot(n,d));
        float hair=noise((pos.x+.32f*pos.z)*560,(pos.y-.12f*pos.z)*93);
        float shape=(.32f+.68f*vis)*(.56f+.44f*n.y)*(.62f+.47f*hair);
        result+=V(.019f,.024f,.042f)*(shape*(.25f+1.78f*edge*edge)*(1-.82f*night));
    }
    if(basin)result=result*(1+shimmer);
    if(storm.clearing&&k==Shingle&&geometric.y>.12f){
        // A narrow pearly band on damp roofs. Wetness is a proxy from the
        // local water stores, independent of the instantaneous rain rate.
        auto tile=weather(pos);
        float wet=sat(.61f*tile.water+.26f*tile.pores);
        float facing=1-sat(dot(-d,n));
        float skyward=smooth(-.2f,.4f,reflected(d,n).y);
        float glaze=wet*(.31f+.69f*skyward)*(.64f+.36f*noise(pos.x*2.2f,pos.z*2.2f));
        result=result*(1-.19f*wet)+ambient*(glaze*(.025f+.24f*facing*facing));
        result+=direct*(glaze*(.023f+.14f*spec+.87f*spec*spec*spec));
    }
    if(gloss>0||(response>0&&(k==Gilt||k==Metal))){
        result+=glints+direct*(gloss*.166f*spec*spec*spec);
        if(k==Street&&!secondary&&geometric.y>.82f&&film.pool<.995f)
            result+=wetPaving(g,f,pos,n,d,gloss,t,response)*(1-film.pool);
    }
    if(k==Gilt||k==Metal){
        // A downward-facing polished surface sees the darker street.
        V ray=reflected(d,n);
        float skyFactor=1-response*(.94f-.43f*smooth(.04f,.66f,ray.y));
        result+=color*skyAt(ray,f,pos)*((.31f-.15f*night)*skyFactor);
    }
    if(best>.004f){
        V offset=sprig?pos+unit(delta)*.0026f:pos+geometric*.0021f;
        result=result-key*(smooth(.004f,.026f,best)*lampOcclusion(g,f,offset,delta,t));
    }
    if(response>0)
        result+=surfaceReflection(f,k,n,d,color,gloss,vis,direct,geometric)*response;
    if(tri.mat.mode==IgnisSilk&&loom::index(tri.mat.albedo)==loom::Pantry&&t<14){
        V p=lodgePoint(pos);float heat=loom::busy(nocturne::clockFace.sky.hour);
        if(k==Metal){
            // Warm strips from the pendants and cool grazing window bars,
            // reflected along a continuous cylinder across the stockpot facets.
            V normal=n;
            if(p.y<22.14f&&fabsf(p.z-loom::hearthZ)<.51f){
                V xz=unit(V(p.x-(p.x<31.19f?30.32f:32.06f),0,p.z-loom::hearthZ));
                normal=V(xz.x*lodgeFrame.z-xz.z*lodgeFrame.w,xz.y,xz.x*lodgeFrame.w+xz.z*lodgeFrame.z);
            }
            V r=reflected(d,normal);
            float u=dot(r,V(lodgeFrame.z,0,lodgeFrame.w))+.055f*(noise(p.x*60,p.y*46)-.5f);
            float pan=p.y>22.14f?.43f:1.f;
            float f1=smooth(.18f,.027f,fabsf(u+.56f))+.25f*smooth(.31f,.063f,fabsf(u-.11f));
            float f2=smooth(.17f,.033f,fabsf(u-.844f));
            float soot=p.y>22.14f?1:smooth(21.30f,21.72f,p.y);
            result=result*V(.78f,.89f,.942f)*(.52f+.48f*soot)+
                (V(.546f,.271f,.088f)*f1+V(.145f,.238f,.39f)*f2)*pan*(.26f+.74f*soot)*(.14f+.86f*heat);
        }else if(p.x>34.56f&&p.x<36.29f&&p.z< -26.86f&&p.z> -28.48f){
            if(p.y<21.808f){
                int u=int(floorf((p.x-35.05f)/.401f+.5f)),v=int(floorf((p.z+28.156f)/.426f+.5f));
                int j=v*3+u;
                if(j!=2&&u>=0&&u<3&&v>=0&&v<3){
                    V off=p-loom::bunAt(j);
                    float l=off.x*off.x*31.6f+off.z*off.z*47.5f;
                    result=result*(.24f+.76f*smooth(.54f,1.58f,l));
                }
                result=result*V(.8f,.861f,.89f);
            }else{
                float top=smooth(21.811f,21.915f,p.y);
                result=result*mix(V(.36f,.208f,.163f),V(1.13f,.95f,.83f),top)+V(.097f,.052f,.018f)*top*heat;
            }
        }
    }
    if(cycle.enabled==2&&lantern>0&&fabsf(pos.z-storm.postZ)<4){
        V offset=pos-V(storm.postX,storm.postY-.32f,storm.postZ);
        offset.y*=.76f;
        float r2=dot(offset,offset);
        if(r2<12)result+=V(.081f,.032f,.006f)*(lantern*expf(-.59f*r2));
    }
    if(f.windows&&lantern>0&&!secondary&&t<24&&geometric.y>.82f&&(k==Street||k==Stone||k==Marble))
        result+=windowSpill(g,f,color,pos,t);
    if(!secondary&&(k==Stone||k==Wood||k==Marble))result=wetEdge(result,pos,n,t,f);
    if(film.pool>.005f)result=poolImage(g,f,pos,d,result,n,t,film.pool);
    if(drift::grove.count&&!secondary&&t<12&&k==Street&&geometric.y>.82f)
        result=drift::contact(result,pos,f.sun);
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
D V pixel(const Geo& g,const Film& f,V origin,V d,uint32_t& seed,
          const unsigned char* rigged,bool cachedAO,bool& movingHit,V& drops){
    V result;
    float glass=0;
    if(cafeDoor.fitted){
        V v=origin-houseData[cafeDoor.lot].p;
        if(dot(v,v)<75.f&&parlour::inside(g,f,origin,d,result,glass))return result;
    }
    unsigned foliage=0;
    float t=13500;int hit=trace(g,origin,d,t,false,&foliage);
    drift::Hit leaf;
    if(drift::grove.count&&drift::cast(origin,d,t,leaf,false)){
        movingHit=true;
        result=fog(drift::colour(g,f,origin+d*t,d,leaf,t,false),t,d,f,origin);
    }else if(hit<0){
        // No fixed history correction on drifting cloud edges.
        if(storm.clearing)movingHit=true;
        result=skyAt(d,f,origin,false);
    }
    else{
        Tri tri=g.tris[hit];V pos=origin+d*t,n=unit(cross(tri.e,tri.f));if(dot(n,d)>0)n=-n;
        int lot=readHouse(tri.mat.mode);
        if(rigged) movingHit=rigged[hit]||tri.mat.mode<0||tri.mat.mode==Stream||tri.mat.mode==Foam||tri.mat.mode==JetWater;
        if(storm.air&&rigged&&tri.mat.mode==Street&&t<25.f)movingHit=true;
        if(tri.mat.mode>=PlantCode){
            if(foliage>>24)botanical(tri,foliage,n,tri.mat);
            else {movingHit=true;plantColour(g,tri,foliage,pos,d,n,t);}
        }else if(tri.mat.mode>=Panel)carved(tri,d,foliage,n,g,pos,f.weathered);
        else if(tri.mat.mode<0)fabric(g,tri,pos,d,n);
        else if(foliage)botanical(tri,foliage,n,tri.mat);
        if(tri.mat.mode==Stream||tri.mat.mode==LookingGlass){
            const bool mirror=tri.mat.mode==LookingGlass;
            const bool modern=river.mode!=0;
            if(mirror)movingHit=true;
            Wash wash{V(),0,0};
            if(!mirror&&modern){
                wash=displaced(pos,t,f.time);
                n=ripples(pos,t,f.time,wash.slope,f.dusk);
            }else if(!mirror){
                float x=pos.x,z=pos.z,tick=f.time;
                float ax=.048f*(fbm(x*4+tick*.7f,z*13)-.5f)+.014f*sinf(5*x+z*9+tick);
                float az=.26f*(fbm(x*1.6f,z*10+tick)-.52f)+.02f*sinf(z*17-x*2+tick*1.7f);
                n=unit(V(ax,1,az));
            }
            if(!mirror&&storm.air&&t<23)n=unit(n+dropSlope(pos,f.time,weather(pos).b,t));
            V rd=reflected(d,n);
            if(!mirror)rd.y=fabsf(rd.y);
            V o=pos+(mirror?n*.006f:up(.009f));
            float length=3700;int ref=trace(g,o,rd,length,false,&foliage);
            V image;
            if(ref<0)image=skyAt(rd,f,o);
            if(ref>=0){
                Tri m=g.tris[ref];V rn=unit(cross(m.e,m.f));if(dot(rd,rn)>0)rn=-rn;
                int mirrorLot=readHouse(m.mat.mode);
                if(m.mat.mode>=PlantCode){
                    if(foliage>>24)botanical(m,foliage,rn,m.mat);
                    else plantColour(g,m,foliage,o+rd*length,rd,rn,t+length);
                }else if(m.mat.mode>=Panel)carved(m,rd,foliage,rn,g,o+rd*length,f.weathered);
                else if(m.mat.mode<0)fabric(g,m,o+rd*length,rd,rn);
                else if(foliage)botanical(m,foliage,rn,m.mat);
                image=fog(surface(g,f,rd,o+rd*length,rn,m,length,seed,true,mirrorLot),length,rd,f,o);
            }
            if(mirror){
                // A single specular bounce. Light retains its actual vertical
                // direction, including rays looking down into the mat.
                V a=lodgePoint(pos);
                float polish=.764f+.041f*noise(a.x*4,a.y*1.7f);
                result=image*V(.89f,.96f,1)*polish+V(.011f,.016f,.022f);
            }else{
                float c=sat(dot(-d,n));
                float fresnel=modern?fresnelWater(c):.34f+.65f*powf(1-c,2.15f);
                if(modern)fresnel+= .14f*evening(f.dusk)*(1-fresnel);
                const auto& cycle=nocturne::clockFace.sky;
                float l=1400;bool direct=(cycle.enabled?(cycle.beam+cycle.silver>0):f.dusk<.94f)&&trace(g,o,f.sun,l,true)<0;
                float daylight=1-smooth(.65f,.94f,f.dusk);
                float through=storm.clearing?breaks::sunAt(pos,f):1.f;
                daylight*=through;
                if(cycle.enabled)daylight*=cycle.beam;
                V water=modern?shallowLight(g,f,pos,d,n,t,canalBank(pos),direct?daylight:0.f):V(.005f,.074f,.11f)*(.54f+(direct?.81f*daylight:0.f));
                result=mix(water,image,fresnel);
                if(loom::glaze&&modern&&t<65.f){
                    // Broken strokes pick up the light of the actual reflected
                    // ray. Never pin a picture of the quay to the moving water.
                    float a=tau*f.time/6;
                    float x=.132f*pos.x+.037f*pos.z+.026f*sinf(a+pos.z*.74f);
                    float z=.21f*pos.z-.047f*pos.x+.034f*cosf(a-pos.x*.91f);
                    float width=t*len(f.vertical)/f.h*(.22f/fmaxf(.16f,c));
                    float q=loom::ink(loom::Ripple,x+n.x*.165f,z+n.z*.125f,width);
                    float wind=gusts.mode==squall::Repeat?1.f:.39f+.84f*gusts.power(pos,f.time,.33f);
                    float dab=smooth(.114f,.30f,q)*(1-smooth(18,65,t))*wind;
                    V lit=lo(image,V(1.85f));
                    V glint=lit*.81f+V(.11f,.334f,.414f)*daylight*(direct?.76f:.32f);
                    result+=glint*(dab*(.89f-.32f*c));
                }
                if(modern)result=result*(1-.43f*wash.shade)+V(.61f,.89f,1)*wash.crest*(.4f+(direct?.42f*daylight:0.f));
                if(direct&&!cycle.enabled)result+=V(9,6,3)*((1-evening(f.dusk))*powf(sat(dot(rd,f.sun)),650)*through);
                if(direct&&cycle.enabled){
                    V tint=V(9,6,3)*((1-evening(f.dusk))*cycle.beam)+V(.96f,1.64f,2.63f)*cycle.silver;
                    result+=tint*(powf(sat(dot(rd,f.sun)),650)*through);
                }
                float shine=lampsOn(f.dusk);
                if(shine>0)for(int j=0;j<g.lightCount;j++){
                    V rel=g.lights[j].p-pos;float d2=dot(rel,rel);
                    if(d2>9409||d2>(length+3.4f)*(length+3.4f)||dot(rel,rd)<=0)continue;
                    V l=unit(rel);float ax=rd.x*l.z-l.x*rd.z,ay=l.y-rd.y;
                    // Feather the end of a light path at occluding pilings.
                    float gate=1-smooth(length+.72f,length+3.4f,sqrtf(d2));
                    float stroke=expf(-7580*ax*ax-147*ay*ay)*gate*(1-smooth(78.f,97.f,sqrtf(d2)));
                    result+=V(1.77f,.627f,.116f)*(shine*stroke*g.lights[j].power/(1+.0015f*d2));
                }
            }
        }else{
            bool interior=cafeDoor.fitted&&lot==cafeDoor.lot&&t<30&&swingDoor(g,f,d,pos,result);
            if(interior)movingHit=cafeDoor.sine>0;
            else result=surface(g,f,d,pos,n,tri,t,seed,false,lot,cachedAO&&!movingHit);
        }
        result=fog(result,t,d,f,origin);
        if(storm.air){
            float rain=sat(weather(origin).b/25);
            V veil=mix(V(.43f,.519f,.665f),V(.125f,.155f,.274f),evening(f.dusk));
            result=mix(result,veil,rain*.75f*(1-expf(-.018f*t)));
        }
    }
    if(lampsOn(f.dusk)>0)for(int j=0;j<g.lightCount;j++){
        V dif=g.lights[j].p-origin;float a=dot(dif,d);if(a<0||a>t+.16f)continue;
        V off=dif-d*a;float q=dot(off,off);
        if(q<4){
            float halo=sat((t+.16f-a)/.28f);
            result+=V(1,.411f,.079f)*(lampsOn(f.dusk)*g.lights[j].power*.0116f/(.023f+q)*(1-.25f*q)*(.53f+.47f*halo));
        }
    }
    V hearth=origin-g.hearth;
    float r2=dot(hearth,hearth),ahead=-dot(hearth,d);
    if(r2<2500&&ahead>-.98f&&ahead<t+1.29f&&r2-ahead*ahead<1.65f&&dot(g.hearthFacing,g.hearthFacing)>.5f)
        result+=hotAir(hearth,d,t,g,f)*(nocturne::clockFace.sky.enabled==2?awake(.52f,2):1.f);
    if(bake::now.enabled)result=bake::air(origin,d,t,f,result,movingHit);
    if(storm.air&&origin.y<10.f&&fabsf(rain::across(origin))>1.f)
        result=runoff(origin,d,t,f.time,result,eaves::frame.enabled,market::enabled&&f.finish&&f.upkeep&&f.weathered);
    if(eaves::frame.count)result=eaves::glass(origin,d,t,f,result,movingHit);
    if(storm.air&&!lodgeZone(lodgePoint(origin)))drops=rainfall(origin,d,t,f);
    if(lodgeFrame.w!=0&&fabsf(origin.x-lodgeFrame.x)<40&&fabsf(origin.z-lodgeFrame.y)<50)
        result=loftAir(origin,d,t,result,f);
    if(lodgeFrame.w!=0&&origin.y>20.71f&&origin.y<26.42f){
        V o=lodgePoint(origin);
        if(o.x>20&&o.x<41&&o.z< -18&&o.z> -34)
            result=stockSteam(o,d,t,result,f.time);
    }
    if(glass>0)result=mix(result,V(.31f,.217f,.161f),glass);
    return result;
}
// One ray per pixel per preview frame. During the first ViewSamples frames
// integrate a full exposure. Then store its difference from a cheaper fixed
// ray, evaluated without AO. The live ray still responds to direct shadows,
// mist and changing lamps. Never accumulate a moving object's silhouette.
__global__ __launch_bounds__(128,5) void renderSamples(Geo g,Film f,V *acc,int y0,
        int phase,float4 *history,const unsigned char *rigged){
    int x=blockIdx.x*blockDim.x+threadIdx.x,y=blockIdx.y*blockDim.y+threadIdx.y+y0;
    if(x>=f.w||y>=f.h)return;
    int id=y*f.w+x;
    int current=f.sample;
    float4 record=make_float4(0,0,0,0);
    if(phase>0)record=history[id];
    bool background=phase>=0&&record.w==0;
    bool settled=background&&phase>=ViewSamples;
    if(phase>=0){
        // Permute 1..15 per pixel to avoid coherent waves of shading across
        // a wall while it settles. Phase 0 is also the ongoing live ray.
        f.sample=background&&phase>0&&phase<ViewSamples?
            1+int((phase-1+scramble(id)%(ViewSamples-1))%(ViewSamples-1)):0;
    }
    uint32_t seed=scramble(id)^scramble(f.sample*131+70843);
    // One stratified decision per ray for the whole plant, shared with
    // shadows, ambient visibility and canal reflections. Independent of time.
    float gate=fract(hash(x+11,y-3)+float(f.sample%16)*.5625f);
    float cutoff=62.f+64.f*gate;
    g.gardenScale/=cutoff*cutoff;
    float treeCutoff=178.f+182.f*gate;
    g.crownScale/=treeCutoff*treeCutoff;
    float jx=fract(.754877666f*f.sample+hash(x,y)),jy=fract(.569840296f*f.sample+hash(y+17,x+19));
    V d=unit(f.forward+f.right*((x+jx-f.w*.5f)/f.h)+f.vertical*((f.h*.5f-y-jy)/f.h));
    bool movingHit=false;
    V drops;
    V sample=pixel(g,f,f.eye,d,seed,phase>=0?rigged:nullptr,settled,movingHit,drops);
    if(phase<0)sample+=drops;
    if(phase<0){
        if(!current)acc[id]=sample;
        else acc[id]=mix(acc[id],sample,1.f/(current+1));
        return;
    }
    V value(record.x,record.y,record.z);
    if(movingHit||!background){
        // If the background was hidden during integration it has no reliable
        // estimate. Otherwise keep its correction for after the object passes.
        if(background&&phase<=ViewSamples)history[id]=make_float4(0,0,0,1);
        acc[id]=sample;
    }else if(phase<ViewSamples){
        V mean=phase?mix(value,sample,1.f/(phase+1)):sample;
        history[id]=make_float4(mean.x,mean.y,mean.z,0);
        acc[id]=mean;
    }else if(phase==ViewSamples){
        V correction=value-sample;
        history[id]=make_float4(correction.x,correction.y,correction.z,0);
        acc[id]=value;
    }else{
        acc[id]=hi(V(0),sample+value);
    }
    acc[id]+=drops;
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
    V color=acc[i];if(!f.live)color+=bloom[i]*(.14f+.198f*lampsOn(f.dusk));
    float gray=dot(color,V(.26f,.63f,.11f));
    color=mix(V(gray),color,1.098f)*.86f*(1-.42f*(u*u+v*v));
    float grain=(hash(y,x)-.5f)*.012f;
    out[i]=0xff000000u|(grade(color.x,grain)<<16)|(grade(color.y,grain)<<8)|grade(color.z,grain);
}
// Animate only cloth. BVH leaves contain the whole motion envelope.
// Every sample of one exposure sees the exact same triangle positions.
__global__ void flutter(const Thread *threads,V *p,int count,float sec,const WindSample *track){
    int j=blockIdx.x*blockDim.x+threadIdx.x;
    if(j<count)p[j]=clothAt(threads[j],sec,track,gusts);
}
__global__ void tailor(Tri *tris,const Thread *threads,const Stitch *st,const V *p,V *normals,int verts,int faces){
    int j=blockIdx.x*blockDim.x+threadIdx.x;
    if(j<verts){
        auto &v=threads[j];
        V q=cross(p[j+v.right]-p[j+v.left],p[j+v.bottom]-p[j+v.top]);
        normals[j]=unit(q);
    }
    if(j<faces){
        Stitch s=st[j];
        Tri &t=tris[s.tri];
        t.a=p[s.a];t.e=p[s.b]-p[s.a];t.f=p[s.c]-p[s.a];
    }
}
// All eight local models are deformed once per time step, regardless of
// how many times they are instanced. Always start with the rest triangle.
__global__ void bendTips(const FlexFace* skin,const Pose* joints,int count,bool bend){
    int i=blockIdx.x*blockDim.x+threadIdx.x;
    if(i>=count)return;
    const auto& f=skin[i];
    Tri& t=const_cast<Tri*>(catalog[MaxForms+f.form].tri)[f.index];
    if(!bend){t.a=f.a;t.e=f.e;t.f=f.f;return;}
    const auto& a=joints[f.root];
    t.a=a.point(f.a);
    if(f.root==f.u&&f.root==f.v){
        t.e=a.vector(f.e);t.f=a.vector(f.f);
    }else{
        t.e=joints[f.u].point(f.a+f.e)-t.a;
        t.f=joints[f.v].point(f.a+f.f)-t.a;
    }
}
// Street bounds above the refitted levels already include the entire gust.
// Small local trees are refitted right up to their root.
template<bool Local=false>
__global__ void refit(Node* tree,const Tri* tris,const int *jobs,int n){
    int i=blockIdx.x*blockDim.x+threadIdx.x;
    if(i>=n)return;
    int index=jobs[i];
    if constexpr(Local){
        const auto& model=catalog[MaxForms+(index>>24)];
        tree=const_cast<Node*>(model.bvh);tris=model.tri;index&=0xffffff;
    }
    auto &b=tree[index];
    V low(1e18f),high(-1e18f);
    if(b.count){
        for(int j=b.start;j<b.start+b.count;++j){
            auto& t=tris[j];
            if constexpr(Local){
                V q=t.a+t.e,r=t.a+t.f;
                low=lo(low,lo(t.a,lo(q,r)));high=hi(high,hi(t.a,hi(q,r)));
            }else if(t.mat.mode>=Panel&&t.mat.mode<PlantCode){
                V a=panelX(t)*t.f.x,b=panelY(t)*t.f.y,c=facing(t)*t.f.z;
                V ext=(hi(a,-a)+hi(b,-b)+hi(c,-c))*.5f;
                low=lo(low,t.a-ext);high=hi(high,t.a+ext);
            }else{
                V q=t.a+t.e,r=t.a+t.f;
                low=lo(low,lo(t.a,lo(q,r)));high=hi(high,hi(t.a,hi(q,r)));
                if(t.mat.mode>=Card){low=lo(low,q+t.f);high=hi(high,q+t.f);}
                if(t.mat.mode>=PlantCode&&plantRoot(t.mat.mode)){
                    const Plant& plant=gardenPlants[plantIndex(t.mat.mode)];
                    V ext=plantExtent(plant);
                    V centre=plant.frame.a;
                    if(plant.rig>=0){
                        const Pose& pose=branchPoses[plant.rig];
                        centre=pose.point(centre);
                        V u=pose.x*ext.x,v=pose.y*ext.y,w=pose.z*ext.z;
                        ext=hi(u,-u)+hi(v,-v)+hi(w,-w);
                    }
                    low=lo(low,centre-ext);high=hi(high,centre+ext);
                }
            }
        }
        low=low-V(.0002f);high+=V(.0002f);
    }else{
        const Node &l=tree[b.start],&r=tree[b.start+1];
        low=lo(l.low,r.low);high=hi(l.high,r.high);
    }
    b.low=low;b.high=high;
}
__global__ void articulate(Tri *mesh,Lamp *lamps,const MovingPart *parts,int n,const Pose *poses,int m){
    int i=blockIdx.x*blockDim.x+threadIdx.x;
    if(i<m&&poses[i].lamp>=0)lamps[poses[i].lamp].p=poses[i].light;
    if(i>=n)return;
    auto &part=parts[i];auto &p=poses[part.rig];
    Tri &tri=mesh[part.index];
    if(p.hidden){tri.a=part.a;tri.e=tri.f=V();return;}
    tri.a=p.point(part.a);
    if(tri.mat.mode>=Panel&&tri.mat.mode<PlantCode){
        // Only shop signs pivot about their own horizontal axis.
        tri.e.y=dot(p.y,V(-part.e.z,0,part.e.x));
    }else{
        tri.e=p.vector(part.e);tri.f=p.vector(part.f);
    }
}
extern "C" const Pose *evaluateStreet(float time,float hour);
extern "C" const Pose *evaluateTips(float time);
constexpr int RefitPasses=9;
int *refitIDs=nullptr,firstJob[RefitPasses+1]{};
namespace {
Geo gpu{};
MovingPart *moving=nullptr;
Pose *poses=nullptr;
int movingCount=0,poseCount=0;
WindSample *drapeTrack=nullptr;
V *drapeXYZ=nullptr,*drapeN=nullptr;
int numThreads=0,numStitches=0;
float windTime=-1e20f;
bool lastFlex=false;
FlexFace* restTips=nullptr;
Pose* tipPose=nullptr;
int *tipJobs=nullptr,tipCount=0,jointCount=0;
std::vector<std::vector<int>> tipLevels;
std::vector<int> tipStart{0};
Pattern books[CatalogCount]{};
int *paneBins=nullptr;
Plant *plantsGPU=nullptr;
LeafFace *leafGPU=nullptr;
unsigned char *rigMask=nullptr;
float4 *history=nullptr;
int historyPixels=0;
V *acc=nullptr,*tmp=nullptr,*glow=nullptr;unsigned* out=nullptr;int capacity=0;
void check(cudaError_t code){if(code!=cudaSuccess)throw std::runtime_error(cudaGetErrorString(code));}
size_t gpuAllocations=0;
template<class T> T* device(int n,const T* src=nullptr){
    T* p=nullptr;if(n>0){check(cudaMalloc((void**)&p,sizeof(T)*n));gpuAllocations+=sizeof(T)*n;if(src)check(cudaMemcpy(p,src,n*sizeof(T),cudaMemcpyHostToDevice));}return p;
}
void freeFilm(){cudaFree(acc);cudaFree(tmp);cudaFree(glow);cudaFree(out);cudaFree(history);capacity=historyPixels=0;history=nullptr;acc=tmp=glow=nullptr;out=nullptr;}
}
extern "C" void setCafeDoor(int lot,float aperture){
    static float previous=-1;
    static int previousLot=-1;
    if(lot==previousLot&&aperture==previous)return;
    previousLot=lot;
    float radians=aperture*1.29f;
    DoorMotion state{lot,sinf(radians),cosf(radians),lot>=0};
    check(cudaMemcpyToSymbol(cafeDoor,&state,sizeof(state)));
    previous=aperture;
}
namespace { ContactMap contacts{}; Upkeep* housesGPU=nullptr; }
namespace bake {
Face* saved=nullptr;
int count=0;
Frame previous{};
void bind(const Site& s,const Face* faces,int n){
    if(!n||saved)throw std::runtime_error("Missing or duplicate bakery");
    saved=device(n,faces);count=n;
    check(cudaMemcpyToSymbol(site,&s,sizeof(s)));
    printf("BAKERY %.3f %.3f %.3f   %d faces, %zu bytes\n",s.flue.x,s.flue.y,s.flue.z,n,n*sizeof(Face));
}
void publish(const Frame& state){
    bool restock=state.enabled!=previous.enabled;
    for(int j=0;j<4;j++)restock|=state.mask[j]!=previous.mask[j];
    bool changed=restock||state.flame!=previous.flame||state.heat!=previous.heat||
        state.smoke!=previous.smoke||state.breeze!=previous.breeze;
    for(int j=0;j<trays;j++)changed|=state.steam[j]!=previous.steam[j]||state.flour[j]!=previous.flour[j];
    if(!changed||!saved)return;
    check(cudaMemcpyToSymbol(now,&state,sizeof(state)));
    if(restock){
        stock<<<(count+127)/128,128>>>(const_cast<Tri*>(gpu.tris),saved,count);
        check(cudaGetLastError());
    }
    previous=state;
}
}
namespace { rain::Tile *skyGPU=nullptr,*roadGPU=nullptr,*reliefGPU=nullptr; }
namespace { drift::Blade* fallenGPU=nullptr;drift::Branch* leafTreeGPU=nullptr; }
void setDrift(const drift::Blade* blades,int n,const drift::Branch* nodes,int count){
    drift::Grove scene{};
    if(n){
        if(n>drift::capacity||count!=2*n-1)throw std::runtime_error("Invalid fallen leaf BVH");
        if(!fallenGPU)fallenGPU=device<drift::Blade>(drift::capacity);
        if(!leafTreeGPU)leafTreeGPU=device<drift::Branch>(drift::capacity*2);
        check(cudaMemcpy(fallenGPU,blades,sizeof(*blades)*n,cudaMemcpyHostToDevice));
        check(cudaMemcpy(leafTreeGPU,nodes,sizeof(*nodes)*count,cudaMemcpyHostToDevice));
        scene={fallenGPU,leafTreeGPU,count};
    }
    check(cudaMemcpyToSymbol(drift::grove,&scene,sizeof(scene)));
}
namespace {
eaves::Bead* dropsGPU=nullptr;
drift::Branch* splashGPU=nullptr;
eaves::Crest* ringsGPU=nullptr;
int* cellsGPU=nullptr;
int dropCapacity=0,ringCapacity=0;
}
void setDrops(eaves::Frame frame,int beads,int waves){
    if(beads){
        if(frame.count!=2*beads-1)throw std::runtime_error("Invalid droplet tree");
        if(beads>dropCapacity){
            dropCapacity=std::max(1024,beads*2);
            cudaFree(dropsGPU);cudaFree(splashGPU);
            dropsGPU=device<eaves::Bead>(dropCapacity);
            splashGPU=device<drift::Branch>(2*dropCapacity);
        }
        check(cudaMemcpy(dropsGPU,frame.beads,beads*sizeof(*dropsGPU),cudaMemcpyHostToDevice));
        check(cudaMemcpy(splashGPU,frame.tree,frame.count*sizeof(*splashGPU),cudaMemcpyHostToDevice));
        frame.beads=dropsGPU;frame.tree=splashGPU;
    }
    if(waves){
        if(!cellsGPU)cellsGPU=device<int>(eaves::cols*eaves::rows);
        if(waves>ringCapacity){
            ringCapacity=std::max(1024,waves*2);
            cudaFree(ringsGPU);ringsGPU=device<eaves::Crest>(ringCapacity);
        }
        check(cudaMemcpy(cellsGPU,frame.first,eaves::cols*eaves::rows*sizeof(int),cudaMemcpyHostToDevice));
        check(cudaMemcpy(ringsGPU,frame.waves,waves*sizeof(*ringsGPU),cudaMemcpyHostToDevice));
        frame.first=cellsGPU;frame.waves=ringsGPU;
    }else frame.first=nullptr;
    check(cudaMemcpyToSymbol(eaves::frame,&frame,sizeof(frame)));
}
extern "C" void setStorm(rain::Field state){
    windTime=-1e20f; // a weather seek can leave the exposure clock unchanged
    breaks::upload(state);
    if(state.air){
        if(!skyGPU)skyGPU=device<rain::Tile>(rain::M);
        if(!roadGPU)roadGPU=device<rain::Tile>(rain::N);
        if(!reliefGPU)reliefGPU=device<rain::Tile>(rain::N,state.relief);
        state.relief=reliefGPU;
        check(cudaMemcpy(skyGPU,state.air,sizeof(rain::Tile)*rain::M,cudaMemcpyHostToDevice));
        check(cudaMemcpy(roadGPU,state.road,sizeof(rain::Tile)*rain::N,cudaMemcpyHostToDevice));
        state.air=skyGPU;state.road=roadGPU;
    }
    check(cudaMemcpyToSymbol(storm,&state,sizeof(state)));
}
extern "C" void bindPlants(const Plant* plants,int n,const LeafFace* records,int count,const FlexFace* skin,int joints){
    tipCount=count;jointCount=joints;
    restTips=device(count,skin);tipPose=device<Pose>(joints);
    check(cudaMemcpyToSymbol(tipRest,&restTips,sizeof(restTips)));
    check(cudaMemcpyToSymbol(tipJoints,&tipPose,sizeof(tipPose)));
    std::vector<int> ids;
    for(auto& row:tipLevels){
        ids.insert(ids.end(),row.begin(),row.end());tipStart.push_back(int(ids.size()));
    }
    tipLevels.clear();
    tipJobs=device(int(ids.size()),ids.data());
    printf("TIP SKIN %d triangles, %d joints, %zu local nodes, %zu levels\n",
        count,joints,ids.size(),tipStart.size()-1);
    plantsGPU=device(n,plants);leafGPU=device(count,records);
    check(cudaMemcpyToSymbol(gardenPlants,&plantsGPU,sizeof(plantsGPU)));
    check(cudaMemcpyToSymbol(gardenFaces,&leafGPU,sizeof(leafGPU)));
}
namespace loom {static void shopBounds(const Upkeep* data,int n);}
extern "C" void bindUpkeep(const Upkeep* data,int n){
    loom::shopBounds(data,n);
    // Index only actual ground-floor window fronts. Duplicate slot IDs from
    // hash collisions must not stack two pools of light from the same address.
    std::vector<int> bins[ContactBins];
    for(int j=0;j<n;j++){
        const auto& h=data[j];if(h.trade<0)continue;
        V c=h.p+h.f*2.3f;
        float r=h.width*.56f+3.2f;
        for(int x=contactCell(c.x-r);x<=contactCell(c.x+r);x++)
            for(int z=contactCell(c.z-r);z<=contactCell(c.z+r);z++){
                auto& v=bins[contactBin(x,z)];
                if(v.empty()||v.back()!=j)v.push_back(j);
            }
    }
    std::vector<int> table(ContactBins+1);
    for(int j=0;j<ContactBins;j++){
        table[j]=int(table.size());table.insert(table.end(),bins[j].begin(),bins[j].end());
    }
    table[ContactBins]=int(table.size());
    paneBins=device(int(table.size()),table.data());
    check(cudaMemcpyToSymbol(spillBins,&paneBins,sizeof(paneBins)));
    housesGPU=device(n,data);
    check(cudaMemcpyToSymbol(houseData,&housesGPU,sizeof(housesGPU)));
    printf("UPKEEP %d records %zu bytes\n",n,n*sizeof(Upkeep));
}
extern "C" void bindContacts(const Contact* src,int count){
    // Build once, in placement order. A hash collision can cost a few bounds
    // tests, but may never deposit the same mark twice in a pixel.
    std::vector<std::vector<int>> bins(ContactBins);
    int kinds[ContactKinds]={};
    for(int i=0;i<count;++i){
        const Contact &s=src[i];
        ++kinds[s.kind];
        float margin=s.kind==Doorstep?2.5f:1.63f;
        float x=s.rx+margin,z=s.rz+margin;
        for(int u=contactCell(s.p.x-x);u<=contactCell(s.p.x+x);++u)
            for(int v=contactCell(s.p.z-z);v<=contactCell(s.p.z+z);++v){
                auto& a=bins[contactBin(u,v)];
                if(a.empty()||a.back()!=i)a.push_back(i);
            }
    }
    std::vector<int> start,ids;
    for(const auto& a:bins){
        start.push_back(int(ids.size()));
        ids.insert(ids.end(),a.begin(),a.end());
    }
    start.push_back(int(ids.size()));
    size_t before=gpuAllocations;
    contacts={device(count,src),device(int(start.size()),start.data()),device(int(ids.size()),ids.data())};
    check(cudaMemcpyToSymbol(localMarks,&contacts,sizeof(contacts)));
    printf("CONTACT pot %d bed %d cask %d threshold %d drains %d entries %zu bytes %zu\n",
           kinds[FlowerPot],kinds[FlowerBed],kinds[Cask],kinds[Doorstep],kinds[Drain],ids.size(),gpuAllocations-before);
}
extern "C" void upload(const Tri* triangles,int tris,const Node* nodes,int count,const Lamp* lights,int lamps,const unsigned* atlas,const MovingPart *parts,int nParts){
    int deviceId=0;check(cudaGetDevice(&deviceId));cudaDeviceProp p;check(cudaGetDeviceProperties(&p,deviceId));
    printf("CUDA %s\n",p.name);
    std::vector<unsigned char> depth(count,0),active(tris,0);
    for(int j=0;j<nParts;j++)active[parts[j].index]=1;
    rigMask=device(tris,active.data());
    std::vector<int> list[RefitPasses],work;
    for(int j=count-1;j>=0;--j){
        auto& b=nodes[j];
        int level=0;
        if(b.count){
            // Tighten only leaves touched by cloth or moving hardware. The
            // upper levels retain their conservative full-motion envelope.
            for(int k=b.start;k<b.start+b.count;k++)if(active[k]||baseMode(triangles[k].mat.mode)<0){level=1;break;}
        }else{
            int child=max(int(depth[b.start]),int(depth[b.start+1]));
            if(child)level=child+1;
        }
        if(level>0)depth[j]=(unsigned char)level;
        if(level>0&&level<=RefitPasses)list[level-1].push_back(j);
    }
    for(int j=0;j<RefitPasses;j++){
        work.insert(work.end(),list[j].begin(),list[j].end());firstJob[j+1]=int(work.size());
    }
    if(!work.empty())refitIDs=device(int(work.size()),work.data());
    printf("REFIT %zu nodes %zu bytes\n",work.size(),work.size()*sizeof(int));
    gpu={device(tris,triangles),device(count,nodes),device(lamps,lights),lamps,device(AtlasWidth*AtlasWidth,atlas)};
}
extern "C" void bindStreet(const MovingPart *parts,int count,int rigs){
    movingCount=count;poseCount=rigs;
    if(count){moving=device(count,parts);poses=device<Pose>(rigs);}
    check(cudaMemcpyToSymbol(branchPoses,&poses,sizeof(poses)));
}
extern "C" void bindCloth(const Thread *v,int nv,const Stitch *f,int nf,const unsigned short *tex,const WindSample *track){
    drapeTrack=device(WindCount,track);
    gpu.threads=device(nv,v);gpu.seams=device(nf,f);
    gpu.ink=device(inkCount(),tex);numThreads=nv;numStitches=nf;
    drapeXYZ=device<V>(nv);drapeN=device<V>(nv);gpu.normals=drapeN;windTime=-1e20f;
}
#include "residency.cuh"
#include "swatch_host.cuh"
extern "C" void bindLodge(V origin,V axis,V a,V b){
    sw::origin=origin;sw::right=axis;
    float4 tables=make_float4(a.x,a.z,b.x,b.z);
    check(cudaMemcpyToSymbol(lodgeTables,&tables,sizeof(tables)));
    float4 basis=make_float4(origin.x,origin.z,axis.x,axis.z);
    check(cudaMemcpyToSymbol(lodgeFrame,&basis,sizeof(basis)));
}
extern "C" void refreshDoors(){windTime=-1e20f;}
extern "C" void setPortal(float a){
    check(cudaMemcpyToSymbol(portalGap,&a,sizeof(a)));
    refreshDoors();
}
extern "C" void bindHearth(V c,V n){gpu.hearth=c;gpu.hearthFacing=n;}
extern "C" void sendForm(int id,const Tri *tris,int count,const Node *nodes,int n,const unsigned *grid,const unsigned *pixels,int amount,int size){
    if(id>=MaxForms&&id<RoomFirst){
        std::vector<int> depth(n);
        for(int j=n-1;j>=0;--j){
            const Node& b=nodes[j];
            int level=b.count?0:1+max(depth.at(b.start),depth.at(b.start+1));
            depth[j]=level;
            if(level>=int(tipLevels.size()))tipLevels.resize(level+1);
            tipLevels[level].push_back(((id-MaxForms)<<24)|j);
        }
    }
    int rows=size/Cell;
    books[id]={device(count,tris),device(n,nodes),device(rows*rows*2,grid),device(amount,pixels),size};
    check(cudaMemcpyToSymbol(catalog,&books[id],sizeof(Pattern),sizeof(Pattern)*id));
}
void release(){
    loom::dispose();sw::previous=-1;sw::on=true;sw::inUse=0;
    int noLayers=0;check(cudaMemcpyToSymbol(sw::active,&noLayers,sizeof(noLayers)));
    cudaFree(bake::saved);bake::saved=nullptr;
    nocturne::close();
    breaks::close();
    cudaFree(fallenGPU);cudaFree(leafTreeGPU);fallenGPU=nullptr;leafTreeGPU=nullptr;
    cudaFree(dropsGPU);cudaFree(splashGPU);cudaFree(cellsGPU);cudaFree(ringsGPU);
    dropsGPU=nullptr;splashGPU=nullptr;cellsGPU=nullptr;ringsGPU=nullptr;
    dropCapacity=ringCapacity=0;
    cudaFree(skyGPU);cudaFree(roadGPU);skyGPU=roadGPU=nullptr;
    cudaFree(reliefGPU);reliefGPU=nullptr;
    cudaFree(restTips);cudaFree(tipPose);cudaFree(tipJobs);
    restTips=nullptr;tipPose=nullptr;tipJobs=nullptr;tipCount=jointCount=0;
    tipLevels.clear();tipStart.assign(1,0);
    cudaFree(plantsGPU);cudaFree(leafGPU);plantsGPU=nullptr;leafGPU=nullptr;
    cudaFree(housesGPU);housesGPU=nullptr;
    cudaFree(paneBins);paneBins=nullptr;
    cudaFree((void*)contacts.source);cudaFree((void*)contacts.start);cudaFree((void*)contacts.ids);contacts={};
    for(auto& b:books)if(b.tri){
        cudaFree((void*)b.tri);cudaFree((void*)b.bvh);cudaFree((void*)b.index);cudaFree((void*)b.samples);b={};
    }
    cudaFree((void*)gpu.tris);cudaFree((void*)gpu.tree);cudaFree((void*)gpu.lights);cudaFree((void*)gpu.atlas);
    cudaFree(rigMask);rigMask=nullptr;
    cudaFree((void*)gpu.threads);cudaFree((void*)gpu.seams);cudaFree((void*)gpu.ink);
    cudaFree(moving);cudaFree(poses);moving=nullptr;poses=nullptr;movingCount=poseCount=0;
    cudaFree(refitIDs);refitIDs=nullptr;
    cudaFree(drapeTrack);drapeTrack=nullptr;cudaFree(drapeXYZ);cudaFree(drapeN);drapeXYZ=drapeN=nullptr;
    numThreads=numStitches=0;gpu={};freeFilm();gpuAllocations=0;lastOptics=-1;
}
extern bool detailedMaterials,livedIn,showUpkeep,materialLight,gardenDetail,treeDetail,lampShadows;
extern squall::Flow weatherAt(float,float);
void draw(Camera camera,int w,int h,float dusk,float time,int sample,bool live,unsigned* bgra,int quality){
    loom::selectLevels(camera,h,live);
    if(loom::ready)sw::apply(camera,false,live);
    auto flow=weatherAt(time,dusk);
    static int previousMode=-1;
    if(windTime< -1.e19f||previousMode!=flow.mode){
        if(flow.air)flow.air=skyGPU; // same immutable weather grid; no extra texture
        check(cudaMemcpyToSymbol(gusts,&flow,sizeof(flow)));
        previousMode=flow.mode;
        windTime=-1e20f;
    }
    if(lastOptics!=plan.mode||plan.pose!=poses){
        plan.pose=poses;check(cudaMemcpyToSymbol(river,&plan,sizeof(plan)));lastOptics=plan.mode;
    }
    static float handsAt=-1;
    float hour=nocturne::uploaded.sky.enabled?nocturne::uploaded.sky.hour:-1;
    if((movingCount||numStitches||tipCount)&&(time!=windTime||hour!=handsAt||flexibleWind!=lastFlex)){
        if(tipCount&&(flexibleWind||lastFlex!=flexibleWind||windTime< -1.e19f)){
            check(cudaMemcpy(tipPose,evaluateTips(time),jointCount*sizeof(Pose),cudaMemcpyHostToDevice));
            bendTips<<<(tipCount+127)/128,128>>>(restTips,tipPose,tipCount,flexibleWind);
            for(size_t j=1;j<tipStart.size();j++){
                int n=tipStart[j]-tipStart[j-1];
                if(n)refit<true><<<(n+127)/128,128>>>(nullptr,nullptr,tipJobs+tipStart[j-1],n);
            }
        }
        lastFlex=flexibleWind;
        if(movingCount){
            check(cudaMemcpy(poses,evaluateStreet(time,hour),poseCount*sizeof(Pose),cudaMemcpyHostToDevice));
            articulate<<<(movingCount+127)/128,128>>>(const_cast<Tri*>(gpu.tris),const_cast<Lamp*>(gpu.lights),moving,movingCount,poses,poseCount);
        }
        if(numStitches){
            flutter<<<(numThreads+127)/128,128>>>(gpu.threads,drapeXYZ,numThreads,time,drapeTrack);
            tailor<<<(max(numThreads,numStitches)+127)/128,128>>>(const_cast<Tri*>(gpu.tris),gpu.threads,gpu.seams,drapeXYZ,drapeN,numThreads,numStitches);
        }
        for(int pass=0;pass<RefitPasses;pass++){
            int jobs=firstJob[pass+1]-firstJob[pass];
            if(jobs)refit<false><<<(jobs+127)/128,128>>>(const_cast<Node*>(gpu.tree),gpu.tris,refitIDs+firstJob[pass],jobs);
        }
        check(cudaGetLastError());windTime=time;handsAt=hour;
    }
    if(!capacity)printf("DEVICE static %zu B, film %zu B/px + %zu B/px for a locked preview\n",gpuAllocations,3*sizeof(V)+sizeof(unsigned),sizeof(float4));
    if(w*h>capacity){
        freeFilm();capacity=w*h;acc=device<V>(capacity);tmp=device<V>(capacity);
        glow=device<V>(capacity);out=device<unsigned>(capacity);
    }
    if(historyStep>=0&&w*h>historyPixels){
        cudaFree(history);history=nullptr;historyPixels=0;
        history=device<float4>(w*h);historyPixels=w*h;historyStep=0;
    }
    V f=unit(camera.look-camera.eye),r=unit(cross(up(),f)),u=cross(f,r);
    float s=2*tanf(camera.fov*pi/360);
    const auto& cycle=nocturne::uploaded.sky;
    if(cycle.enabled)dusk=cycle.cue;
    V sun=cycle.enabled?cycle.source():rain::solarVector(dusk);
    breaks::expose(sun,dusk);
    gpu.eye=camera.eye;gpu.lens=900.f/s;gpu.quality=quality;
    gpu.gardenScale=gardenDetail?gpu.lens*gpu.lens:0.f;
    gpu.crownScale=treeDetail?gpu.lens*gpu.lens:0.f;
    gpu.lampShadows=int(lampShadows);
    Film film{camera.eye,f,r*s,u*s,sun,dusk,time,w,h,sample,(int)live,(int)detailedMaterials,(int)livedIn,(int)showUpkeep,(int)materialLight,(int)gardenDetail,(int)windowLife};
    dim3 tile(16,8),grid((w+15)/16,(h+7)/8);
    for(int i=0;i<h;i+=256)
        renderSamples<<<dim3(grid.x,min(32,(h-i+7)/8)),tile>>>(gpu,film,acc,i,historyStep,history,rigMask);
    check(cudaGetLastError());
    if(!bgra)return;
    V *resolved=acc;
    if(!live){
        int radius=min(34,max(5,h/46));
        blur<<<grid,tile>>>(resolved,tmp,w,h,false,radius);
        blur<<<grid,tile>>>(tmp,glow,w,h,true,radius);
    }
    finish<<<grid,tile>>>(resolved,glow,out,film);
    check(cudaGetLastError());check(cudaMemcpy(bgra,out,w*h*sizeof(unsigned),cudaMemcpyDeviceToHost));
}
