#pragma once
// One world-space volume for the sky, the light on the city, water and glass.
// The weather grid holds condensate, not a separate sky animation.
namespace {void check(cudaError_t);}
namespace breaks {
constexpr int tile=128,mapSize=512;
constexpr float floorY=344,thickness=300,stepM=rain::sunStep;
struct Textures {cudaTextureObject_t flocks,air,light;};
__constant__ Textures bank;
D float cell(int x,int y,int z,int mask){
    unsigned code=(x&mask)+((y&mask)<<9)+((z&mask)<<18);
    return (scramble(code*7919u+8327u)>>8)*5.96046448e-8f;
}
D float fade(float u){return u*u*(3-2*u);}
D float lerp1(float a,float b,float t){return a+(b-a)*t;}
D float value(V p,int n){
    p=p*n;
    int x=int(fl(p.x)),y=int(fl(p.y)),z=int(fl(p.z)),m=n-1;
    float u=fade(p.x-x),v=fade(p.y-y),w=fade(p.z-z);
    float a=lerp1(cell(x,y,z,m),cell(x+1,y,z,m),u);
    float b=lerp1(cell(x,y+1,z,m),cell(x+1,y+1,z,m),u);
    float c=lerp1(cell(x,y,z+1,m),cell(x+1,y,z+1,m),u);
    float d=lerp1(cell(x,y+1,z+1,m),cell(x+1,y+1,z+1,m),u);
    return lerp1(lerp1(a,b,v),lerp1(c,d,v),w);
}
// Rounded towers undercut by smaller lobes. Bake just the seamless detail,
// once per process. No time, seed, camera or lighting enters this texture.
D float puffs(V p,int n){
    p=p*n;
    int x=int(fl(p.x)),y=int(fl(p.y)),z=int(fl(p.z)),m=n-1;
    float dist=2;
    for(int k=z-1;k<=z+1;k++)for(int j=y-1;j<=y+1;j++)for(int i=x-1;i<=x+1;i++){
        V c=V(float(i),float(j),float(k))+V(.09f)+V(cell(i,j,k,m),cell(j,k,i+3,m),cell(k,i,j+1,m))*.82f;
        dist=fminf(dist,dot(p-c,p-c));
    }
    return sat(1.08f-1.16f*sqrtf(dist));
}
__global__ void billows(uchar2 *out){
    int x=blockIdx.x*blockDim.x+threadIdx.x,y=blockIdx.y*blockDim.y+threadIdx.y,z=blockIdx.z;
    V p=V(x+.5f,y+.5f,z+.5f)/tile;
    float v4=value(p,4),v8=value(p,8),v16=value(p,16),v32=value(p,32),v64=value(p,64);
    V q=p+V(v16,v8,v32)*.023f;
    float a=.55f*v4+.27f*v8+.12f*v16+.06f*v32;
    float b=.57f*puffs(q,8)+.23f*puffs(q,16)+.12f*v32+.08f*v64;
    out[(z*tile+y)*tile+x]=make_uchar2((unsigned char)(sat(a)*255+.5f),(unsigned char)(sat(b)*255+.5f));
}
// Historical samples pass their own immutable parameters. No frame or camera
// state travels back into the water solver.
struct Front {float drift,minute,humidity;unsigned seed;bool painted,calendar;};
HD Front shape(const rain::Field& w){return {w.drift,w.minute,w.humidity,w.seed,w.painted,w.calendar};}
D float mass(V p,Front w){
    float height=(p.y-floorY)/thickness;
    if(height<=0||height>=1||w.humidity<=0)return 0;
    float4 air=tex2D<float4>(bank.air,rain::airX(p)+.5f,rain::airZ(p)+.5f);
    // Outside the forecast, dissolve to the broken fine-weather layer.
    float edge=1-smooth(2070.f,2520.f,fmaxf(fabsf(p.x+16),fabsf(p.z-944)));
    float front=sat(air.z*.63f)*edge;
    V q=V(p.x-w.drift,p.y*1.24f,p.z-w.minute*1.5f)*(1.f/1590.f);
    q+=V(hash(w.seed,19),hash(w.seed,47),hash(w.seed,73));
    float2 b=tex3D<float2>(bank.flocks,q.x,q.y,q.z);
    float2 c=tex3D<float2>(bank.flocks,q.z*3.76f+.21f,q.y*3.76f-w.minute*.0017f,q.x*3.76f);
    if(w.painted){
        // A broad flat base, rising cauliflower heads, then torn small edges.
        // Keep the parcel envelope and wind, including the advancing rain front.
        float lift=smooth(.29f,.68f,b.x+.17f*(c.x-.5f));
        float top=smooth(.23f+.24f*lift,.97f,height);
        float base=1-smooth(.065f,.20f,height+.069f*front+.052f*(c.x-.5f));
        // Wind combs the smaller tufts horizontally. Leave large connected
        // masses between them so the light and shade read at street scale.
        float2 comb=tex3D<float2>(bank.flocks,q.x*4.4f+.11f,q.y*9.6f,q.z*5.3f);
        float bulk=.52f*b.x+.37f*b.y+.11f*c.x+.098f*(c.y-.48f)+.047f*(comb.y-.48f);
        float fill=bulk-.561f+.259f*front+.116f*(w.humidity-1)-.22f*base-.238f*top;
        return smooth(-.004f,.040f,fill)*smooth(0,.075f,height)*(1-smooth(.83f,1,height))*sat(w.humidity*1.5f);
    }
    float structure=.67f*b.x+.255f*b.y+.075f*c.x+.123f*(c.y-.48f);
    float base=1-smooth(.035f,.27f,height+.10f*front);
    float cap=smooth(.36f,.985f,height);
    // Backdated knots must not borrow humidity from the shot on screen.
    float humidity=w.calendar?w.humidity:storm.humidity;
    float density=structure-.548f+.265f*front+.115f*(humidity-1)-.23f*base-.25f*cap;
    return smooth(-.014f,.088f,density)*smooth(0,.088f,height)*(1-smooth(.80f,1,height))*sat(humidity*1.5f);
}
D Front skyFront(){
    Front w=shape(storm);
    const auto& a=nocturne::clockFace.sky;
    if(a.enabled){
        w.drift+=a.drift;
        w.humidity*=1.f+a.weather;
    }
    return w;
}
D float mass(V p){return mass(p,skyFront());}
constexpr float absorption=.027f;
// Ground intercept of solar rays. Read the same field at the appropriate
// offset for upper floors, spires, ground level and mist along sight lines.
D float transmit(V a,V sun,Front w){
    V slope=sun/sun.y;
    float sum=0;
    constexpr int layers=24;
    for(int i=0;i<layers;i++){
        sum+=mass(a+slope*(floorY+thickness*((i+.5f)/layers)),w);
        if(sum*absorption*thickness/(layers*sun.y)>7.f)break;
    }
    return expf(-sum*(absorption*thickness/layers)/sun.y);
}
__global__ void project(float* field,V sun){
    int x=blockIdx.x*blockDim.x+threadIdx.x,z=blockIdx.y*blockDim.y+threadIdx.y;
    V a((x+.5f-mapSize*.5f)*stepM-16,0,(z+.5f-mapSize*.5f)*stepM+944);
    field[z*mapSize+x]=transmit(a,sun,skyFront());
}
// One ray per city reservoir plus a small cut-out of the 10 m map under
// the street. No need to shade 512 x 512 pixels for every unobserved tick.
__global__ void historyLight(float* field,V sun,V anchor,Front w){
    int k=blockIdx.x*blockDim.x+threadIdx.x;
    if(k>=rain::probes)return;
    int j=k-rain::M;
    V a=j<0?V((k%rain::A-.5f*(rain::A-1))*rain::spacing-16,0,
              (k/rain::A-.5f*(rain::A-1))*rain::spacing+944)
           :anchor+V((j%rain::patch)*stepM,0,(j/rain::patch)*stepM);
    field[k]=transmit(a,sun,w);
}
D float sunAt(V p,V sun){
    V a=p-sun*(p.y/sun.y);
    return tex2D<float>(bank.light,(a.x+16)/stepM+.5f*mapSize,(a.z-944)/stepM+.5f*mapSize);
}
D float sunAt(V p,const Film& f){return sunAt(p,f.sun);}
D V veilTone(float tw,float gold){
    return mix(mix(V(.78f,1.01f,1.24f),V(1.72f,.803f,.391f),gold),V(.174f,.159f,.329f),tw);
}
// Keep just two integrated light terms for the moonless deck. The cool
// body stays dim. Warm light reaches the underside through any lower cloud.
struct Bounce {
    float bottom=0,warmth=0;
    D void sample(V p,float height,float weight){
        float depth=mass(p-up(19))*31+mass(p-up(62))*60;
        float open=.12f+.88f*expf(-depth*.028f);
        float facing=open*(1-.46f*height);
        bottom+=weight*facing;
        if(storm.night>=2&&storm.cloudLight==2)
            warmth+=weight*facing*nocturne::streetLight(p,height);
    }
    D V colour(float tr,float h){
        float density=1-tr;
        // The slant path near the horizon is mostly air. Limit contrast
        // against the same indigo airglow that sits behind the stars.
        float path=expf(-4.4f*h);
        V air=V(.0019f,.0036f,.016f)+V(.011f,.049f,.121f)*path;
        air+=V(.006f,.025f,.039f)*nocturne::gauss(6*(h-.12f));
        V body=air*density+V(.0024f,.0050f,.010f)*bottom;
        // Small warm planes on the low, exposed folds of the cloud.
        float light=warmth/fmaxf(density,.0001f);
        float reflected=warmth*(.73f+.66f*smooth(.13f,.42f,light));
        return body+V(.139f,.070f,.048f)*reflected;
    }
};
// Front-to-back integration. A short second march sees the neighbouring
// cloud tops between each illuminated edge and the sun.
__device__ __noinline__ V skyLight(V o,V d,const Film& f,bool reflection){
    float tw=evening(f.dusk),late=smooth(.43f,.84f,f.dusk),blue=smooth(.80f,.984f,f.dusk);
    const auto& cycle=nocturne::clockFace.sky;
    V solar=cycle.enabled?cycle.sun.vector():f.sun;
    float mu=sat(dot(d,solar)),h=fmaxf(.008f,d.y);
    float warm=sat(late+.38f*seaMist(f.dusk)),halo=mu*mu*mu*mu;
    V rim=mix(V(1.18f,1.032f,.82f),V(1.42f,.54f,.216f),warm);
    V horizon=veilTone(blue,warm*(.28f+.72f*halo));
    V zenith=mix(V(.028f,.183f,.553f),V(.046f,.061f,.236f),late);
    zenith=mix(zenith,V(.012f,.023f,.092f),blue);
    V clear=mix(zenith,horizon,expf(-4.8f*h));
    clear+=V(1.46f,.303f,.125f)*(late*expf(-36*(h-.146f)*(h-.146f))*(.20f+.8f*halo)*(1-.85f*blue));
    if(storm.painted){
        // A clear strip of turquoise above the warm horizon, deepening to
        // ultramarine. The high translucent streaks remain above this wash.
        V overhead=mix(V(.009f,.080f,.381f),V(.033f,.025f,.179f),late);
        V strip=mix(V(.038f,.387f,.811f),V(.365f,.128f,.356f),late);
        V air=mix(strip,overhead,smooth(.18f,.88f,h));
        air=mix(air,horizon,expf(-8.4f*h));
        air+=V(1.67f,.413f,.122f)*(late*expf(-33*(h-.155f)*(h-.155f))*(.25f+.75f*halo));
        clear=mix(air,clear,blue);
    }
    // A brushed high veil well above the heavier clouds.
    float u=(d.x/(.19f+h)+o.x*.00047f)-(storm.drift+cycle.cirrus)*.00024f;
    float v=d.z/(.19f+h)+o.z*.00047f+float(storm.seed%811);
    float high=fbm(u*2.1f+v*1.7f,v*6.3f+3*noise(u,v)+.61f*noise(5*u,v*7));
    float skyPixel=fmaxf(len(f.vertical)/f.h,reflection?.003f:0.f);
    if(loom::glaze&&storm.painted&&storm.humidity>0&&h>.05f&&blue<1){
        float brush=loom::ink(loom::Cirrus,.50f*u+.16f*v,.42f*v-.08f*u,
            skyPixel*.49f/((h+.19f)*(h+.19f)));
        high+=.69f*(brush-.052f);
    }
    clear=mix(clear,mix(V(.83f,1.07f,1.32f),rim,late)*(.87f-.71f*blue),
        smooth(.54f,.89f,high)*.23f*smooth(.05f,.47f,h)*sat(storm.humidity));
    if(!cycle.enabled)clear+=rim*((1-blue)*(.208f*halo*halo+1.32f*powf(mu,103.f)+16*smooth(.99984f,.999965f,mu)));
    float midnight=nocturne::amount(f.dusk);
    float veil=0;
    if(midnight>0){
        veil=storm.night>=2?nocturne::glow(o,d):0;
        if(cycle.enabled)veil=sat(veil+cycle.silver*(.065f+.51f*powf(sat(dot(d,cycle.moon.vector())),8.f)));
        clear=mix(clear,nocturne::sky(o,d,f,reflection,veil),midnight);
        horizon=mix(horizon,V(.026f,.059f,.144f)+V(.168f,.085f,.082f)*veil,midnight);
    }
    if(cycle.enabled){
        float twilight=smooth(-.207f,-.027f,solar.y)*(1-smooth(.015f,.235f,solar.y));
        float belt=twilight*expf(-11*h)*halo;
        clear+=mix(V(.84f,.159f,.078f),V(.88f,.29f,.126f),cycle.dawn)*belt;
        clear=nocturne::disks(clear,d,f,midnight,reflection);
    }
    if(d.y<=.011f||o.y>=floorY+thickness||storm.humidity<=0)return clear;
    float first=fmaxf(0,(floorY-o.y)/h);
    float last=(floorY+thickness-o.y)/h;
    float nearSun=powf(mu,22.f),silver=powf(mu,76.f);
    float total=last-first;
    int steps=reflection?18:f.live?30:52;
    if(storm.painted&&!reflection)steps+=int((f.live?12:38)*(1-smooth(.11f,.39f,h)));
    float ds=total/steps;
    V sum=0;
    float tr=1;
    float tone=0,direct=0,crest=0,depthMoment=0;
    Bounce bounce{};
    bool moonless=midnight>0&&storm.cloudLight>0;
    float dusk=1-.86f*blue;
    V shade=mix(V(.086f,.151f,.288f),V(.068f,.051f,.159f),late)*(.99f-.50f*blue);
    V pearl=mix(V(.781f,.882f,1.02f),V(.88f,.431f,.344f),late)*dusk;
    for(int i=0;i<steps&&tr>.009f;i++){
        V p=o+d*(first+(i+.5f)*ds);
        float rho=mass(p);
        if(rho<.0009f)continue;
        float y=sat((p.y-floorY)/thickness);
        if(moonless){
            float absorb=1-expf(-rho*ds*absorption);
            bounce.sample(p,y,tr*absorb);
            if(midnight==1)depthMoment+=tr*absorb*(p.y-floorY);
            // Night needs no solar lookups. Use precisely the same
            // transmittance as the day march so stars stay behind the cloud.
            if(midnight==1){tr*=1-absorb;continue;}
        }
        float sideDensity=mass(p+f.sun*19);
        float sunDepth=sideDensity*31+mass(p+f.sun*64)*56+mass(p+f.sun*163)*138;
        float beam=expf(-sunDepth*.034f);
        float scatter=expf(-sunDepth*.0069f);
        float a=1-expf(-rho*ds*absorption);
        float top=smooth(.04f,.82f,y);
        float round=smooth(.03f,.51f,rho-sideDensity);
        if(storm.painted){
            // Group the values after integration. Stepping the individual
            // samples would leave stripes as the eye crosses a march layer.
            float weight=tr*a;
            depthMoment+=weight*(p.y-floorY);
            tone+=weight*(.41f*top+.41f*scatter+.18f*beam);
            direct+=weight*beam;
            crest+=weight*round*scatter;
            tr*=1-a;
            continue;
        }
        float wash=.58f*top+.38f*scatter+.09f*(1-rho);
        V body=mix(shade,pearl,.68f*wash+.18f*smooth(.31f,.52f,wash));
        float glint=beam*(.52f+.63f*top+1.33f*nearSun+2.83f*silver)+scatter*.072f*(1+halo);
        body+=rim*(dusk*(glint+(.63f+.38f*halo)*round*scatter));
        sum+=body*(tr*a);tr*=1-a;
    }
    // Paint only the visible cloud material, once per ray. Recover its
    // mean height to carry the brushwork in the advecting weather layer.
    // No edits to mass(), shadows, evaporation, or star transmittance.
    float relief=0;
    if(loom::glaze&&storm.painted&&tr<.99f){
        float meters=first+depthMoment/((1-tr)*h);
        V q=o+d*meters;
        float x=(q.x-storm.drift)/1370.f,z=(q.z-storm.minute*1.5f)/1370.f;
        float size=skyPixel*meters/(1370.f*fmaxf(.21f,h));
        float brush=loom::ink(loom::Cumulus,x+.22f*z+hash(storm.seed,19),z-.19f*x+hash(storm.seed,73),size);
        relief=(brush-.66f)*smooth(.01f,.12f,1-tr)*smooth(.065f,.3f,h);
    }
    if(storm.painted&&tr<1&&!(moonless&&midnight==1)){
        float opacity=1-tr,inv=1/fmaxf(.0001f,opacity);
        float key=tone*inv+.38f*relief;
        V deep=mix(V(.046f,.091f,.224f),V(.063f,.041f,.157f),late)*(.95f-.62f*blue);
        V mist=mix(V(.220f,.354f,.719f),V(.395f,.127f,.275f),late)*dusk;
        V ivory=mix(V(1.02f,1.24f,1.52f),V(1.65f,.503f,.294f),late)*dusk;
        float base=.57f*smooth(.065f,.42f,key)+.43f*smooth(.188f,.227f,key);
        float cap=.39f*smooth(.31f,.87f,key)+.61f*smooth(.474f,.529f,key);
        V colour=mix(mix(deep,mist,base),ivory,cap);
        // Sun-facing edges only. Thin cloud transmits light through the
        // scallops, even where the adjacent body is in blue shadow.
        float line=4*tr*opacity;
        float silvering=line*line*(.095f+.82f*direct*inv)*(.36f+1.12f*halo);
        silvering+=smooth(.50f,.78f,key)*(.24f+.76f*halo)*opacity*sat(1.7f*crest*inv);
        float sparkle=direct*(.52f+1.64f*nearSun+3.02f*silver)+crest*(.64f+.92f*halo);
        sum=colour*opacity+rim*(dusk*(sparkle+silvering));
    }
    if(moonless){
        sum=mix(sum,bounce.colour(tr,h),midnight);
    }else if(midnight>0){
        // The same transmittance masks stars and dust. Cloud bases scatter
        // light rising from the houses beneath them.
        float below=0;
        if(storm.night>=2)below=nocturne::ground(o+d*fminf(first,4300.f)-up(fminf(first,4300.f)*h));
        V base=V(.003f,.006f,.021f)+V(.068f,.033f,.039f)*(.55f*veil+.45f*below);
        V cloud=sum*V(.076f,.282f,.63f)+V(.028f,.110f,.181f)*(direct+.58f*crest);
        sum=mix(sum,cloud+base*(1-tr),midnight);
    }
    sum=sum*(1+relief*(.59f-.26f*midnight));
    if(cycle.enabled&&cycle.silver>0){
        float face=sat(dot(d,cycle.moon.vector()));
        float edge=tr*(1-tr);
        sum+=V(.31f,.51f,.97f)*(cycle.silver*(.034f*(1-tr)+.58f*edge*powf(face,13.f)));
    }
    float highBank=smooth(.035f,.234f,h);
    V bankColour=mix(horizon,sum+clear*tr,.34f+.66f*highBank);
    V result=mix(clear,bankColour,smooth(.011f,.103f,h));
    // Integrate the visible shafts only in the humid air below the deck.
    // Their convergence follows the solar vector, never a screen-space mask.
    if(first>0&&mu>.49f&&blue<1){
        float span=fminf(first,1350.f),lit=0;
        int steps=reflection?8:f.live?14:26;
        for(int j=0;j<steps;j++)
            lit+=sunAt(o+d*(span*((j+.5f)/steps)),f);
        lit/=steps;
        auto air=weather(o);
        float wet=sat(.62f*air.water+.52f*air.pores+.08f*air.b);
        float amount=(1-blue)*smooth(.49f,.95f,mu)*(.14f+.86f*wet)*(1-expf(-span*.0031f));
        V shadow=mix(V(.046f,.174f,.414f),V(.164f,.088f,.246f),late);
        result=mix(result,shadow,amount*(1-lit)*.30f)+rim*(amount*lit*(.23f+.23f*halo));
    }
    return result;
}
// Sunlit mist is clipped to the nearest surface. The cool layer hugs the
// canal after the shower. Integrate down to water level on elevated shots.
__device__ __noinline__ V airLight(V color,V o,V d,float dist,const Film& f){
    if(dist<3||fminf(o.y,o.y+d.y*dist)>floorY)return color;
    float tw=evening(f.dusk),set=smooth(.81f,.97f,f.dusk);
    float into=sat(dot(d,nocturne::clockFace.sky.enabled?nocturne::clockFace.sky.sun.vector():f.sun)),haze=into*into*into;
    float light=0;
    float span=fminf(690.f,dist);
    float skip=dist>span&&d.y<-.23f?dist-span:0;
    const int slices=f.live?6:12;
    for(int i=0;i<slices;i++){
        V p=o+d*(skip+span*((i+.5f)/slices));
        light+=sunAt(p,f);
    }
    light/=slices;
    auto wet=weather(o+d*(skip+span*.42f));
    float moisture=sat(wet.water*.52f+wet.pores*.68f);
    float sunlight=light*(1-set);
    float layer=0;
    if(moisture>0&&fminf(o.y,o.y+d.y*dist)<12){
        float start=d.y<-.0001f&&o.y>12.f?fminf((o.y-12)/(-d.y),dist):0;
        float near=fminf(166.f,dist-start);
        for(int i=0;i<4;i++){
            V p=o+d*(start+near*((i+.5f)/4.f));
            float bank=smooth(-7.5f,2.6f,canalBank(p));
            float high=1.2f+3.2f*noise(p.x*.046f-f.time*.037f,p.z*.068f);
            layer+=bank*(1-smooth(.2f,high,p.y));
        }
        layer*=.00355f*near*moisture*(1-.7f*sunlight)*smooth(4,30,dist);
    }
    float path=1-expf(-span*(.00049f+.00102f*moisture));
    float opacity=1-expf(-layer);
    V milk=mix(V(.421f,.628f,.926f),V(.137f,.122f,.29f),tw);
    V warm=mix(V(1.03f,.79f,.49f),V(1.38f,.444f,.21f),smooth(.41f,.79f,f.dusk));
    V hazeColour=mix(milk,warm,.67f*sunlight*haze);
    V air=mix(color,hazeColour,opacity);
    return air+warm*(sunlight*path*(.26f+.91f*haze)*(.5f+.5f*storm.humidity));
}
static Textures handles{};
static cudaArray_t bodyTex=nullptr,airTex=nullptr,lightTex=nullptr;
static float *shadow=nullptr;
static bool enabled=false,dirty=true;
static float previous=-1;
static V direction;
static cudaTextureObject_t sampler(cudaArray_t a,bool wrap){
    cudaResourceDesc r{};r.resType=cudaResourceTypeArray;r.res.array.array=a;
    cudaTextureDesc t{};
    for(int i=0;i<3;i++)t.addressMode[i]=wrap?cudaAddressModeWrap:cudaAddressModeClamp;
    t.normalizedCoords=wrap;t.filterMode=cudaFilterModeLinear;
    t.readMode=wrap?cudaReadModeNormalizedFloat:cudaReadModeElementType;
    cudaTextureObject_t tex=0;check(cudaCreateTextureObject(&tex,&r,&t,nullptr));return tex;
}
void upload(const rain::Field &front){
    enabled=front.air&&front.clearing;dirty=true;
    if(!enabled)return;
    if(!handles.flocks){
        auto desc=cudaCreateChannelDesc<uchar2>();
        cudaExtent size=make_cudaExtent(tile,tile,tile);
        check(cudaMalloc3DArray(&bodyTex,&desc,size));
        uchar2 *tmp=nullptr;check(cudaMalloc(&tmp,tile*tile*tile*sizeof(*tmp)));
        billows<<<dim3(tile/8,tile/8,tile),dim3(8,8)>>>(tmp);
        check(cudaGetLastError());
        cudaMemcpy3DParms c{};c.srcPtr=make_cudaPitchedPtr(tmp,tile*sizeof(*tmp),tile,tile);
        c.dstArray=bodyTex;c.extent=size;c.kind=cudaMemcpyDeviceToDevice;
        check(cudaMemcpy3D(&c));check(cudaFree(tmp));
        auto airChannel=cudaCreateChannelDesc<float4>(),lightChannel=cudaCreateChannelDesc<float>();
        check(cudaMallocArray(&airTex,&airChannel,rain::A,rain::A));
        check(cudaMallocArray(&lightTex,&lightChannel,mapSize,mapSize));
        check(cudaMalloc(&shadow,mapSize*mapSize*sizeof(float)));
        handles={sampler(bodyTex,true),sampler(airTex,false),sampler(lightTex,false)};
        check(cudaMemcpyToSymbol(bank,&handles,sizeof(handles)));
    }
    constexpr size_t stride=sizeof(rain::Tile)*rain::A;
    check(cudaMemcpy2DToArray(airTex,0,0,front.air,stride,stride,rain::A,cudaMemcpyHostToDevice));
}
void expose(V sun,float dusk){
    static float drift=0;
    float next=nocturne::uploaded.sky.drift;
    if(!enabled||(!dirty&&previous==dusk&&next==drift&&
       direction.x==sun.x&&direction.y==sun.y&&direction.z==sun.z))return;
    drift=next;
    project<<<dim3(mapSize/16,mapSize/8),dim3(16,8)>>>(shadow,sun);
    check(cudaGetLastError());
    constexpr size_t width=mapSize*sizeof(float);
    check(cudaMemcpy2DToArray(lightTex,0,0,shadow,width,width,mapSize,cudaMemcpyDeviceToDevice));
    previous=dusk;direction=sun;dirty=false;
}
// Independent dense reference along the solar ray for studio checks only.
__global__ void verify(V p,V sun,float *values){
    float tauSum=0;
    for(int i=0;i<128;i++)
        tauSum+=mass(p+sun*((floorY-p.y+thickness*(i+.5f)/128)/sun.y));
    values[0]=sunAt(p,sun);
    values[1]=expf(-tauSum*(absorption*thickness/128)/sun.y);
}
void skyProbe(V p,float *values){
    if(!enabled||dirty)throw std::runtime_error("No exposed sky");
    V sun=direction;
    float *out=nullptr;check(cudaMalloc(&out,2*sizeof(float)));
    verify<<<1,1>>>(p,sun,out);
    check(cudaMemcpy(values,out,2*sizeof(float),cudaMemcpyDeviceToHost));
    check(cudaFree(out));
}
void close(){
    if(handles.flocks)cudaDestroyTextureObject(handles.flocks);
    if(handles.air)cudaDestroyTextureObject(handles.air);
    if(handles.light)cudaDestroyTextureObject(handles.light);
    if(bodyTex)cudaFreeArray(bodyTex);
    if(airTex)cudaFreeArray(airTex);
    if(lightTex)cudaFreeArray(lightTex);
    cudaFree(shadow);shadow=nullptr;bodyTex=airTex=lightTex=nullptr;
    handles={};enabled=false;dirty=true;
}
} // namespace breaks
void rain::irradiance(const Field& front,V sun,float* out){
    using namespace breaks;
    static_assert(probes<=mapSize*mapSize);
    upload(front);
    historyLight<<<(probes+127)/128,128>>>(shadow,sun,anchor(sun),shape(front));
    check(cudaGetLastError());
    check(cudaMemcpy(out,shadow,probes*sizeof(float),cudaMemcpyDeviceToHost));
}
