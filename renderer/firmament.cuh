#pragma once
// The catalogue is attached to the celestial sphere. Neither camera, weather
// seed nor time determines which stars exist. Stars, windows and the canal
// use the same angular query.
namespace {void check(cudaError_t);}
#include "sidereal.hpp"
namespace nocturne {
constexpr int bins=88,sideN=512;
constexpr float pitch=12;
struct Star {V ray;float power;V tint;float phase;};
struct Atlas {const Star* stars;const int2* spans;const int* ids;cudaTextureObject_t haze,uplift;int original;};
__constant__ Atlas library;
__constant__ astro::Dial clockFace;
__constant__ int parents[astro::figures*astro::count];
static int originalCount=0;
static astro::Dial uploaded{};
// Only when requested. Angular widths are filtered at the pixel footprint.
// Lines and rings are occluded by the clouds and never shine in the canal.
__device__ __noinline__ V tracery(V d,float pixel){
    using namespace astro;
    float line=0,ring=0;
    float w=.00066f+pixel*.42f;
    for(int g=0;g<figures;g++){
        int start=field+g*count;
        if(dot(d,library.stars[start+4].ray)<.76f)continue;
        for(int i=0;i<count;i++){
            V a=library.stars[start+i].ray;
            float r=len(a-d);
            if(absent(start+i))ring=fmaxf(ring,1-smooth(.55f*w,1.6f*w,fabsf(r-.016f)));
            int parent=parents[g*count+i];
            if(parent<0)continue;
            V ab=library.stars[start+parent].ray-a;
            float t=sat(dot(d-a,ab)/dot(ab,ab));
            float q=len(unit(a+t*ab)-d);
            float trim=smooth(.006f,.013f,len(ab)*fminf(t,1-t));
            line=fmaxf(line,trim*(1-smooth(0,w*1.7f,q)));
        }
    }
    return V(.43f,.287f,.135f)*line+V(.87f,.39f,.16f)*ring;
}
HD V pole(){return V(-.28734789f,0,.95782629f);}
HD V east(){return V(.95782629f,0,.28734789f);}
HD V centre(){return unit(pole()+up(.69f));}
HD V meridian(){return cross(centre(),east());}
HD V lane(){return unit(east()*.81f+meridian()*.59f);}
HD V normal(){return cross(centre(),lane());}
HD int indexOf(float x){return int(fminf(bins-1.f,fmaxf(0,(x+1)*(bins*.5f))));}
HD int bucket(int x,int y,int z){return (z*bins+y)*bins+x;}
HD int lookup(V p){return bucket(indexOf(p.x),indexOf(p.y),indexOf(p.z));}
HD float mapX(float x){return (x+16)/pitch+sideN*.5f;}
HD float mapZ(float z){return (z-944)/pitch+sideN*.5f;}
// Uplight is filtered at two footprints. Interpolate in actual world
// height at each occupied sample, including where rays cross the town edge.
D float streetLight(V p,float level){
    float2 glow=tex2D<float2>(library.uplift,.5f*mapX(p.x),.5f*mapZ(p.z));
    return (clockFace.sky.enabled==2?clockFace.sky.urban:1.f)*(glow.x+(glow.y-glow.x)*level)*(1-.27f*level);
}
D float amount(float dusk){return storm.night?smooth(.838f,.994f,dusk):0;}
D float ground(V p){
    float2 e=tex2D<float2>(library.haze,mapX(p.x),mapZ(p.z));
    float power=clockFace.sky.enabled==2?clockFace.sky.urban:1.f;
    return power*(1-expf(-e.x*expf(-.012f*fmaxf(0,p.y-12))-e.y*expf(-.0024f*fmaxf(0,p.y-40))));
}
// The lower the angle, the farther away the column of illuminated air.
// A town in front of an observer outside the walls still colours the horizon.
D float glow(V o,V d){
    float t=1/(.155f+fmaxf(0,d.y));
    float nearby=ground(o),middle=ground(o+d*(55*t));
    float2 farfield=tex2D<float2>(library.haze,mapX(o.x+d.x*283*t),mapZ(o.z+d.z*283*t));
    return sat(nearby*.64f+middle*.26f+(1-expf(-farfield.y*1.8f*(clockFace.sky.enabled==2?clockFace.sky.urban:1.f)))*(.10f+.51f*expf(-5.3f*fmaxf(0,d.y))));
}
D float square(float x){return x*x;}
D float gauss(float x){return expf(-x*x);}
D float lost(V d,float minute,float grain,float silk,float fine,V& threads){
    // Stars vanish inside two diffuse folds in the stellar band. They leave
    // no solid silhouette. The interpretation of the absence is open.
    float x=dot(d,east()),y=dot(d,meridian());
    float u=.91f*x+.415f*y,v=.91f*y-.415f*x;
    float reach=smooth(83.f,92.f,minute);
    float warp=.029f*(silk-.5f)+.022f*(grain-.5f)+.012f*(fine-.5f);
    v+=.046f*sinf(13*u+.4f)+warp;
    float r=sqrtf(square(u*.77f)+square((v-.022f)*1.23f));
    float angle=atan2f((v-.022f)*1.23f,u*.77f);
    float width=.060f+.023f*reach+.004f*sinf(3*angle+.8f);
    float cord=v+.040f*sinf(u*18.f+.12f)+.22f*u;
    float trail=gauss(cord/.039f)*(1-smooth(.05f,.49f,fabsf(u)));
    float coil=angle+11*r-.14f*reach+4*warp;
    float bow=r-width+.021f*sinf(2*coil+.4f);
    float arc=(.74f*gauss(bow/.008f)+.38f*gauss(bow/.028f))*smooth(-.66f,.57f,cosf(2*coil+.41f));
    float mist=gauss((r-width-.026f)/.064f);
    float flare=arc+.64f*mist*(.5f+.5f*sinf(2*angle+r*34+9*warp));
    V glimmer=mix(V(.032f,.241f,.398f),V(.42f,.081f,.211f),smooth(-.91f,.94f,sinf(angle)));
    threads=glimmer*(flare*(.17f+.94f*smooth(.26f,.75f,.42f*silk+.58f*fine)));
    return sat((1-smooth(width*.30f,width*1.55f,r))+.67f*trail);
}
D float lastLight(float minute){
    return (.80f+3.3f*gauss((minute-89.25f)*1.48f))*(1-smooth(89.4f,91.6f,minute));
}
D float visibility(float power,float veil){
    // The bright ones remain visible long after the faint population has gone.
    float cut=.008f+.85f*veil*veil;
    return (.045f+.955f*smooth(cut*.22f,cut*1.42f,power))*(1-.51f*veil);
}
// Keep the old optical response intact for saved v024-v026 exposures.
// Only the axis star retains the wide, long-rayed footprint. Faint points
// keep more of their energy than the brightest ones at subpixel sizes.
D V pinpoint(V d,Star s,float pixel,float veil,float time,bool fine=false,bool polar=false){
    if(polar)s.power=7.3f;
    float q=dot(d-s.ray,d-s.ray);
    float bright=smooth(1.07f,3.77f,s.power);
    float width=.00069f+.00035f*bright;
    bool small=fine&&!polar;
    if(small)width*=.86f-.15f*bright;
    float var=width*width+.20f*pixel*pixel;
    float core=expf(-q/(2*var))*width*width/var;
    float rays=0;
    if(bright>.01f){
        float x=dot(d-s.ray,tangent(s.ray));
        float y=dot(d-s.ray,cross(s.ray,tangent(s.ray)));
        float ax=fabsf(.994f*x+.11f*y),ay=fabsf(.994f*y-.11f*x);
        if(small){
            float spike=expf(-fminf(ax,ay)/(.00024f+.18f*pixel)-fmaxf(ax,ay)/(.002f+.00135f*bright));
            rays=bright*(.084f*spike+.020f*expf(-q*54000));
        }else{
            float spike=expf(-fminf(ax,ay)/(.00039f+.21f*pixel)-fmaxf(ax,ay)/(.003f+.003f*bright));
            rays=bright*(.145f*spike+.042f*expf(-q*23000));
        }
    }
    float twinkle=1+.12f*sinf(s.phase+time*(1.2f+.16f*s.phase))+.058f*sinf(3.7f*time+s.phase*7);
    if(fine){
        // The pole is a steady reference. Compress the strongest peaks
        // without erasing the hue of the four witnesses on the old chart.
        twinkle=1+(twinkle-1)*(polar?.16f:.53f);
        if(small){
            core*=1.19f-.14f*bright;
            s.power-=.48f*fmaxf(0.f,s.power-3.1f);
        }
    }
    return s.tint*(s.power*(core+rays)*twinkle*visibility(s.power,veil));
}
__device__ __noinline__ V sky(V o,V d,const Film& f,bool reflection,float veil){
    float h=sat(d.y);
    V air=mix(V(.0026f,.0058f,.028f),V(.014f,.067f,.154f),expf(-3.68f*h));
    air+=V(.012f,.049f,.066f)*gauss((h-.122f)*6);
    air+=V(.133f,.047f,.055f)*(veil*(.078f+.92f*expf(-5.8f*h)));
    if(h<.007f)return air;
    if(clockFace.era)d=astro::fixed(d,clockFace);
    // Continuous directional noise gives a band with narrow dust lanes
    // and cold outer filaments. There is no longitude seam at the poles.
    float u=dot(d,lane()),v=dot(d,normal()),w=dot(d,centre());
    float offset=fbm(u*3+w,v*2.6f+41);
    float g=u+.24f*(1-w);
    float grain=fbm(32*g+offset*5,58*v+w*4);
    float silk=fbm(11*g+2*w+grain*.73f,24*v+offset*3);
    float fine=fbm(107*g+11*w,128*v+silk*2);
    float y=v+.112f*(offset-.48f)+.047f*(grain-.5f)+.012f*(fine-.5f);
    float laneWidth=.115f+.16f*offset;
    float ribbon=gauss(y/laneWidth);
    float light=smooth(.23f,.84f,.48f*silk+.32f*grain+.2f*fine);
    float dirt=gauss((y-.024f)/.024f)*(.28f+.72f*grain)+.54f*gauss((y+.055f+.035f*silk)/.013f);
    V dust=mix(V(.065f,.036f,.164f),V(.027f,.162f,.223f),smooth(.16f,.79f,offset+.15f*u));
    V band=dust*(ribbon*(.24f+1.24f*light)*(.76f+.24f*w));
    band+=V(.34f,.205f,.279f)*(gauss(y/.092f)*light*light*(.16f+.84f*sat(w)));
    if(loom::glaze){
        // Use the same rotating basis as the catalogue. Two mirrored spans
        // close exactly around the sky. The texture contains no star points.
        V plume=loom::galactic(1+atan2f(u,w)/pi+.18f+.084f*offset,
            .50f+1.63f*y+.047f*(silk-.5f),fmaxf(len(f.vertical)/f.h,reflection?.0037f:0.f));
        V filaments=plume*plume*V(.93f,1.017f,1.37f)+plume*V(.124f,.125f,.26f);
        band=band*.64f+filaments*(1.23f*gauss(y/.237f)*(.68f+.32f*w)*(.57f+.73f*light));
    }
    band=band*(1-.83f*sat(dirt));
    float elevation=smooth(.024f,.285f,h);
    float veiling=sat(veil*(1.20f-.33f*h)+.34f*expf(-8*h));
    float pixel=len(f.vertical)/f.h;
    if(reflection)pixel=fmaxf(pixel,.0037f);
    float gap=0;
    V threads=0;
    if(storm.night==3&&clockFace.era!=2&&w>.77f){
        gap=lost(d,storm.minute,grain,silk,fine,threads);
    }
    int2 range=library.spans[lookup(d)];
    V stars=0;
    for(int i=range.x;i<range.y;i++){
        int id=library.ids[i];
        if(!clockFace.era&&id>=library.original)break;
        if(clockFace.era==1&&astro::absent(id))continue;
        Star star=library.stars[id];
        V value=pinpoint(d,star,pixel,veiling,f.time,clockFace.fine,clockFace.fine&&id==astro::poleStar);
        if(id==0&&storm.night==3&&clockFace.era!=2)stars+=value*lastLight(storm.minute);
        else stars+=value*(1-gap);
    }
    float transmission=1-.94f*veiling;
    air=air*(1-.51f*gap*transmission);
    if(clockFace.guide>0&&!reflection){
        float trace=clockFace.fine?smooth(0,1,clockFace.guide)*(.50f-.36f*veiling):1;
        stars+=tracery(d,pixel)*trace;
    }
    return air+((band*(1-.97f*gap)+threads)*transmission*transmission+stars)*elevation;
}
static Star* points=nullptr;
// Direction-space disks sit behind the same volume as the stars. A lunar
// surface normal in world space makes the bright limb face the actual sun
// at all phases, including a crescent above the daylight horizon.
__device__ __noinline__ V disks(V sky,V d,const Film& f,float night,bool reflected){
    const auto& a=clockFace.sky;
    float pixel=len(f.vertical)/f.h;
    float aa=fmaxf(.00012f,pixel*(reflected?.93f:.58f));
    float horizon=smooth(-.004f,.012f,d.y);
    V sun=a.sun.vector(),moon=a.moon.vector();
    float l=dot(d,sun),m=dot(d,moon);
    if(l>.73f&&sun.y>-.14f){
        float r=len(d-sun);
        float haze=smooth(-.14f,.08f,sun.y);
        V aureole=mix(V(1.45f,.315f,.138f),V(1.02f,.804f,.48f),smooth(.01f,.33f,sun.y));
        float disk=1-smooth(.012f-aa,.012f+aa,r);
        sky+=aureole*((.31f*expf(-r*r*14)+.94f*expf(-r*r*144)+1.3f*expf(-r*39))*haze
                    +disk*horizon*(8+8*haze));
    }
    if(m<.783f||moon.y<-.04f)return sky;
    float r=len(d-moon),height=smooth(-.02f,.32f,moon.y);
    float strength=a.lit*smooth(-.04f,.082f,moon.y);
    V tint=mix(V(1.69f,.534f,.205f),V(.85f,.953f,1.20f),height);
    sky+=tint*(strength*night*(.033f*expf(-r*r*12)+.133f*expf(-r*23)+.178f*expf(-r*r*539)));
    constexpr float radius=.019f;
    if(r>radius+aa)return sky;
    V p=(d-moon*m)/radius;
    float z=sqrtf(sat(1-dot(p,p)));
    V normal=unit(p-moon*z);
    float cosine=dot(normal,sun);
    float lit=smooth(-aa/radius,.035f+aa/radius,cosine);
    // Seas and chalky highlands stay registered to the lunar pole.
    V upMoon=a.lunarUp.vector();
    float u=dot(p,cross(upMoon,moon)),v=dot(p,upMoon);
    float basin=fbm(2.19f*u+8.31f,2.41f*v-5.8f);
    float sea=smooth(.47f,.615f,basin+.055f*noise(u*14,v*14));
    float chalk=1-.395f*sea+.16f*(noise(u*29,v*29)-.5f);
    if(loom::glaze){
        float mark=loom::ink(loom::Lunar,.5f+.486f*u,.5f-.486f*v,pixel*.53f/radius);
        chalk=.12f*chalk+.88f*(.62f+2.55f*(mark-.588f));
        chalk=fminf(1.15f,fmaxf(.185f,chalk));
    }
    V disk=tint*(chalk*(.42f+.58f*sqrtf(sat(cosine)))*(.71f+1.59f*night));
    float earthlight=(1-a.lit)*.065f;
    V dark=mix(sky,V(.002f,.004f,.014f)+V(.48f,.68f,1.1f)*(earthlight*chalk)+tint*(.026f*strength),night);
    V face=mix(dark,sky*(1-night)*.68f+disk,lit);
    return mix(sky,face,horizon*(1-smooth(radius-aa,radius+aa,r)));
}
static int* indices=nullptr;
static int2* spans=nullptr;
static cudaArray_t lightMap=nullptr,upliftMap=nullptr;
static cudaTextureObject_t tex=0,upliftTex=0;
static std::vector<Star> catalogue;
static std::vector<float2> plane;
template<class T>static T* copyArray(const std::vector<T>& a){
    T* ptr=nullptr;
    check(cudaMalloc(&ptr,a.size()*sizeof(T)));
    check(cudaMemcpy(ptr,a.data(),a.size()*sizeof(T),cudaMemcpyHostToDevice));
    return ptr;
}
// Three separable box filters approximate a diffuse source on the ground.
// A 24 m texel gives standard deviations of 156 and 300 m respectively.
// The edge beyond the survey contributes no lights.
constexpr int halfN=sideN/2;
static std::vector<float> districtLight(int radius){
    std::vector<float> a(halfN*halfN),b(a.size());
    for(int j=0;j<sideN;j++)for(int i=0;i<sideN;i++){
        auto e=plane[j*sideN+i];
        a[(j/2)*halfN+i/2]+=.25f*(e.y+.094f*e.x);
    }
    for(int pass=0;pass<6;pass++){
        for(int row=0;row<halfN;row++){
            double sum=0;
            auto at=[&](int x){return x<0||x>=halfN?0.f:a[row*halfN+x];};
            for(int k=-radius;k<radius;k++)sum+=at(k);
            for(int i=0;i<halfN;i++){
                sum+=at(i+radius);
                b[i*halfN+row]=float(sum/(radius*2+1));
                sum-=at(i-radius);
            }
        }
        a.swap(b);
    }
    return a;
}
static void bakeUplight(){
    auto low=districtLight(6),high=districtLight(12);
    std::vector<float2> field(low.size());
    for(size_t i=0;i<field.size();i++)
        field[i]=make_float2(1-expf(-1.7f*low[i]),1-expf(-1.7f*high[i]));
    auto desc=cudaCreateChannelDesc<float2>();
    check(cudaMallocArray(&upliftMap,&desc,halfN,halfN));
    size_t row=halfN*sizeof(float2);
    check(cudaMemcpy2DToArray(upliftMap,0,0,field.data(),row,row,halfN,cudaMemcpyHostToDevice));
    cudaResourceDesc r{};r.resType=cudaResourceTypeArray;r.res.array.array=upliftMap;
    cudaTextureDesc t{};t.addressMode[0]=t.addressMode[1]=cudaAddressModeBorder;t.filterMode=cudaFilterModeLinear;
    check(cudaCreateTextureObject(&upliftTex,&r,&t,nullptr));
}
void prepare(const Upkeep* lots,int n,const Lamp* lamps,int m){
    if(tex)return;
    // Separate immutable random stream. Uniform solid angle plus a dispersed
    // population in the stellar band. One quiet star marks the disappearance.
    uint32_t state=0x7fa94b1u;
    auto roll=[&](){return rnd(state);};
    catalogue.push_back({unit(centre()+east()*.031f+meridian()*.014f),4.3f,V(1,.73f,.43f),1.9f});
    std::vector<std::pair<V,int>> below;
    auto append=[&](V ray,int i){
        float rank=roll();
        float power=(.076f+.47f*powf(rank,3.2f)+3.55f*powf(rank,103.f))*(i<22200?1.f:.61f);
        float k=roll();
        V tint=k<.56f?mix(V(.36f,.61f,1.29f),V(.94f,1,1.12f),k/.56f):
                       mix(V(.94f,1,1.12f),V(1.23f,.53f,.30f),((k-.56f)*(k-.56f)/.1936f));
        catalogue.push_back({ray,power,tint,roll()*tau});
    };
    for(int i=0;i<35400;i++){
        float a=tau*roll(),t=2*roll()-1;
        V ray=up(t)+disk(a)*sqrtf(fmaxf(0,1-t*t));
        if(i>=22200){
            float b=(roll()+roll()+roll()-1.5f)*.25f;
            ray=unit(lane()*sinf(a)+centre()*cosf(a)+normal()*b);
        }
        // Preserve the original random sequence and every original id.
        if(ray.y<-.035f)below.emplace_back(ray,i);
        else append(ray,i);
    }
    originalCount=int(catalogue.size());
    for(auto& entry:below)append(entry.first,entry.second);
    int from[astro::figures*astro::count];
    for(int g=0;g<astro::figures;g++)for(int i=0;i<astro::count;i++){
        from[g*astro::count+i]=astro::ink[g][i].parent;
        V hue=i==4?V(1.21f,.73f,.37f):i%3==0?V(.52f,.82f,1.32f):V(.92f,1,1.14f);
        float light=i==4?10.f:i==0?7.3f:3.1f+3.2f*roll();
        catalogue.push_back({astro::mark(g,i),light,hue,roll()*tau});
    }
    check(cudaMemcpyToSymbol(parents,from,sizeof(from)));
    // Bin the full angular footprint across cell boundaries. Pixel work is
    // proportional to nearby entries, regardless of the catalogue size.
    std::vector<int2> ranges(bins*bins*bins,make_int2(0,0));
    auto visit=[&](const Star& s,auto fn){
        V p=s.ray;
        float r=s.power>.68f?.044f:.015f;
        for(int z=indexOf(p.z-r);z<=indexOf(p.z+r);z++)
        for(int y=indexOf(p.y-r);y<=indexOf(p.y+r);y++)
        for(int x=indexOf(p.x-r);x<=indexOf(p.x+r);x++)fn(bucket(x,y,z));
    };
    for(const auto& s:catalogue)visit(s,[&](int i){ranges[i].y++;});
    int head=0;
    for(auto& span:ranges){int count=span.y;span.x=span.y=head;head+=count;}
    std::vector<int> ids(head);
    for(int k=0;k<int(catalogue.size());k++)visit(catalogue[k],[&](int i){ids[ranges[i].y++]=k;});
    spans=copyArray(ranges);points=copyArray(catalogue);indices=copyArray(ids);
    // Two scales of diffuse upward light. Precompute from the building
    // register and actual lamp placements once. No hard district boundaries.
    plane.assign(sideN*sideN,make_float2(0,0));
    auto scatter=[](V p,float local,float wide){
        float x=mapX(p.x)-.5f,z=mapZ(p.z)-.5f;
        int i0=int(x),j0=int(z);
        for(int j=j0-28;j<=j0+28;j++)for(int i=i0-28;i<=i0+28;i++){
            if(i<0||j<0||i>=sideN||j>=sideN)continue;
            float r=(i-x)*(i-x)+(j-z)*(j-z);
            auto& a=plane[j*sideN+i];
            a.y+=wide*expf(-r/150);
            if(r<144)a.x+=local*expf(-r/15);
        }
    };
    for(int k=0;k<n;k++){
        const Upkeep& b=lots[k];
        float intensity=(.37f+.84f*b.use)*(.53f+.47f*sat(b.width*b.height/131));
        if(b.trade>=0)intensity*=1.55f;
        scatter(b.p,.057f*intensity,.0047f*intensity);
    }
    for(int k=0;k<m;k++)scatter(lamps[k].p,.127f*lamps[k].power,.005f*lamps[k].power);
    auto desc=cudaCreateChannelDesc<float2>();
    check(cudaMallocArray(&lightMap,&desc,sideN,sideN));
    size_t row=sideN*sizeof(float2);
    check(cudaMemcpy2DToArray(lightMap,0,0,plane.data(),row,row,sideN,cudaMemcpyHostToDevice));
    cudaResourceDesc r{};r.resType=cudaResourceTypeArray;r.res.array.array=lightMap;
    cudaTextureDesc t{};t.addressMode[0]=t.addressMode[1]=cudaAddressModeClamp;t.filterMode=cudaFilterModeLinear;
    tex=0;check(cudaCreateTextureObject(&tex,&r,&t,nullptr));
    bakeUplight();
    Atlas host{points,spans,indices,tex,upliftTex,originalCount};check(cudaMemcpyToSymbol(library,&host,sizeof(host)));
    printf("FIRMAMENT %zu stars, %d addresses, %d lamps, %zu GPU bytes\n",catalogue.size(),n,m,
        catalogue.size()*sizeof(Star)+ids.size()*sizeof(int)+ranges.size()*sizeof(int2)+(plane.size()+halfN*halfN)*sizeof(float2));
}
void close(){
    if(!tex)return;
    cudaDestroyTextureObject(tex);cudaFreeArray(lightMap);
    cudaDestroyTextureObject(upliftTex);cudaFreeArray(upliftMap);
    upliftTex=0;upliftMap=nullptr;
    cudaFree(spans);cudaFree(points);cudaFree(indices);
    tex=0;lightMap=nullptr;spans=nullptr;points=nullptr;indices=nullptr;
    catalogue.clear();plane.clear();
}
} // namespace nocturne
namespace astro {
void setDial(Dial d){
    auto& last=nocturne::uploaded;
    if(!last.sky.enabled&&!d.sky.enabled&&last.c==d.c&&last.s==d.s&&last.era==d.era&&last.guide==d.guide&&last.fine==d.fine)return;
    check(cudaMemcpyToSymbol(nocturne::clockFace,&d,sizeof(d)));
    last=d;
}
V direction(int id){return nocturne::catalogue.at(id).ray;}
} // namespace astro
