#pragma once
// Decode from the embedded JPEG on approach. Identical box filters keep
// the texel values invariant when a level moves in or out of device memory.
namespace loom {
struct Level {int w,h; std::vector<unsigned char> bits;const unsigned char* blocks=nullptr;};
struct Sheet {
    std::vector<Level> mip;
    cudaMipmappedArray_t device=nullptr;
    cudaTextureObject_t sampler=0;
    int first=-1;
    V lower,upper;
    float density=0;
    size_t bytes=0,full=0;
    int codec=0;
    float3 originalMean{};
    bool opaque=false;
};
static Sheet shelf[sw::End];
// Block pointers reference immutable RCDATA for the lifetime of the module.
void bindBlocks(int id,const unsigned char* data,size_t bytes){
    if(id<Total||id>=sw::End||bytes<12||data[5]<9||data[5]>10||data[7]!=0)
        throw std::runtime_error("Invalid swatch header");
    const int source=sw::sourceId(id);
    const bool alpha=sw::black(source)||sw::cutout(source);
    if(data[6]!=int(alpha)||(data[4]!=7&&(alpha||data[4]!=1)))
        throw std::runtime_error("Swatch format mismatch");
    auto& b=shelf[id];
    if(b.device||!b.mip.empty())throw std::runtime_error("Duplicate compressed swatch");
    b.codec=data[4];b.opaque=!alpha;
    b.originalMean=make_float3(data[8]/255.f,data[9]/255.f,data[10]/255.f);
    size_t offset=12;
    for(int side=1<<data[5];side;side/=2){
        const size_t blocks=(side+3)/4;
        size_t size=blocks*blocks*(b.codec==1?8:16);
        if(size>bytes-offset)throw std::runtime_error("Incomplete BC levels");
        b.mip.push_back({side,side,{},data+offset});
        offset+=size;
    }
    if(offset!=bytes)throw std::runtime_error("Unexpected swatch length");
    b.full=bytes-12;
}
static bool greyscale(int id){return id>=Count&&id!=Nebula&&id<Moss;}
static bool bordered(int id){
    if(id>=Total)return !sw::tiled(sw::sourceId(id));
    return mapped(id)||id==Lunar||id==MarketScuff||id==MarketDrop||
           (id>=Drip&&id<=Soot)||id>=Well;
}
static bool ready=false,pinned=false;
static int applied=-1;
static bool colour=true;
static int edits=0;
static size_t traffic=0;
static void drop(Sheet& b){
    if(b.sampler)check(cudaDestroyTextureObject(b.sampler));
    if(b.device)check(cudaFreeMipmappedArray(b.device));
    b.device=nullptr;b.sampler=0;b.first=-1;
    gpuAllocations-=b.bytes;b.bytes=0;
}
static void resident(int id,int first){
    auto& b=shelf[id];
    if(first==b.first)return;
    int count=int(b.mip.size())-first;
    if(first<0||count<1)throw std::runtime_error("Invalid resident level");
    drop(b);
    const auto& lead=b.mip[first];
    bool grey=greyscale(id);
    auto desc=grey?cudaCreateChannelDesc<unsigned char>():cudaCreateChannelDesc<uchar4>();
    if(b.codec==7)desc=cudaCreateChannelDesc<cudaChannelFormatKindUnsignedBlockCompressed7>();
    if(b.codec==1)desc=cudaCreateChannelDesc<cudaChannelFormatKindUnsignedBlockCompressed1>();
    check(cudaMallocMipmappedArray(&b.device,&desc,make_cudaExtent(lead.w,lead.h,0),count));
    for(int k=0;k<count;k++){
        const auto& m=b.mip[first+k];
        cudaArray_t dst;
        check(cudaGetMipmappedArrayLevel(&dst,b.device,k));
        size_t row=b.codec?((m.w+3)/4)*(b.codec==1?8:16):size_t(m.w)*(grey?1:4);
        size_t rows=b.codec?(m.h+3)/4:m.h;
        check(cudaMemcpy2DToArray(dst,0,0,b.codec?m.blocks:m.bits.data(),row,row,rows,cudaMemcpyHostToDevice));
        b.bytes+=row*rows;
    }
    gpuAllocations+=b.bytes;
    cudaResourceDesc src{};
    src.resType=cudaResourceTypeMipmappedArray;
    src.res.mipmap.mipmap=b.device;
    cudaTextureDesc params{};
    params.normalizedCoords=1;
    params.addressMode[0]=params.addressMode[1]=bordered(id)?cudaAddressModeClamp:cudaAddressModeMirror;
    if(id==ScaleRoof)params.addressMode[1]=cudaAddressModeWrap;
    params.filterMode=params.mipmapFilterMode=cudaFilterModeLinear;
    params.readMode=cudaReadModeNormalizedFloat;
    params.maxMipmapLevelClamp=float(count-1);
    check(cudaCreateTextureObject(&b.sampler,&src,&params,nullptr));
    auto& a=b.mip.front();
    const auto& base=b.mip.back().bits;
    float3 mean=b.codec?b.originalMean:grey?make_float3(0,0,0):make_float3(base[0]/255.f,base[1]/255.f,base[2]/255.f);
    Map item{b.sampler,float(a.w),float(a.h),mean,first,int(b.opaque)};
    check(cudaMemcpyToSymbol(library,&item,sizeof(item),sizeof(item)*id));
    b.first=first;edits++;traffic+=b.bytes;
}
void bindSwatch(int id,int w,int h,const unsigned* data){
    if(id<0||id>=sw::End)throw std::runtime_error("Invalid texture ID");
    auto& b=shelf[id];
    if(!b.mip.empty()){
        if((id>=Count&&id<MarketOak)||!b.mip[0].bits.empty()||b.mip[0].w!=w||b.mip[0].h!=h)
            throw std::runtime_error("Duplicate sheet or bad dimensions");
        b.mip.clear();b.full=0;
    }
    const int lanes=greyscale(id)?1:4;
    std::vector<unsigned char> a(size_t(w)*h*lanes);
    if(lanes==4)memcpy(a.data(),data,a.size());
    else for(size_t i=0;i<a.size();i++)a[i]=static_cast<unsigned char>(data[i]&255);
    if(id>=Total){
        int src=sw::sourceId(id);
        bool mask=sw::black(src),cut=sw::cutout(src);
        for(size_t i=0;i<a.size();i+=4){
            int alpha=cut?a[i+3]:mask?int(255*smooth(.022f,.15f,max(a[i],max(a[i+1],a[i+2]))/255.f)):255;
            a[i+3]=static_cast<unsigned char>(alpha);
            if(cut||mask)for(int k=0;k<3;k++)a[i+k]=static_cast<unsigned char>((a[i+k]*alpha+127)/255);
        }
    }
    int x=w,y=h;
    for(;;){
        b.full+=a.size();
        b.mip.push_back({x,y,std::move(a)});
        if(x==1&&y==1)break;
        int u=max(1,x/2),v=max(1,y/2);
        a.resize(size_t(u)*v*lanes);
        auto& p=b.mip.back().bits;
        for(int j=0;j<v;j++)for(int i=0;i<u;i++){
            int sums[4]={},n=0;
            for(int t=j*y/v;t<(j+1)*y/v;t++)for(int l=i*x/u;l<(i+1)*x/u;l++){
                for(int c=0;c<lanes;c++)sums[c]+=p[(t*x+l)*lanes+c];
                n++;
            }
            for(int c=0;c<lanes;c++)a[(j*u+i)*lanes+c]=(sums[c]+n/2)/n;
        }
        x=u;y=v;
    }
    if(id>=Count&&id<MarketOak){
        resident(id,0);
        // These six light maps never need to be restaged.
        std::vector<Level>().swap(b.mip);
    }
    if(id==Total-1)ready=true;
}
void stageBounds(int id,V low,V high,float gradient){
    auto& b=shelf[id];
    b.lower=low;b.upper=high;
    b.density=gradient*min(b.mip[0].w,b.mip[0].h);
    if(!(b.density>0&&b.density<1.e7f))throw std::runtime_error("Swatch UV footprint");
}
extern "C" void clothBudget(bool reference,bool paint){pinned=reference;colour=paint;}
void warmSheets(const int* ids,int count);
// Every pigment hit lies inside a shop's padded frontage box. No visible
// sample as far as 13 m from the closest box. Load before that distance
// and retain to 24 m to avoid oscillation across the same street corner.
struct BlockBounds { V low,high; };
static std::vector<BlockBounds> markets;
// 0 includes all the detailed facades, 1 is for the quays, 2..10 are the
// named shops. A rare book should not cost a full sheet at every counter.
struct District {BlockBounds box;int area;};
static std::vector<District> district;
static bool elaborate=true;
static int appliedGuild=-1;
extern "C" void useGuild(bool value){elaborate=value;}
extern "C" size_t guildReport(int capture){
    size_t gpu=0,host=0,full=0;
    int sharp=0;
    for(int i=Trowel;i<Total;i++){
        auto& b=shelf[i];gpu+=b.bytes;full+=b.full;
        for(auto& m:b.mip)host+=m.bits.size();
        sharp+=b.first==0;
    }
    printf("GUILD %d GPU %zu full %zu host %zu sharp %d\n",capture,gpu,full,host,sharp);
    return gpu;
}
static int areaFor(int i){
    if(i>=Moss&&i<=ScaleRoof)return 1;
    if(i==Amber)return 2;
    if(i==LaceEdge)return 3;
    if(i==Fire)return 4;
    if(i==Well||i==Locks)return 5;
    if(i>=Herbal&&i<=Cinder)return 7;
    if(i==Orbit||i==Dial||i==Phases)return 10;
    return 0;
}
static bool painting=true,stocked=false;
static int appliedMarket=-1;
static float approach=0;
extern "C" void useStreetPigments(bool value){painting=value;}
static void shopBounds(const Upkeep* data,int count){
    markets.clear();district.clear();
    int binder=-1;
    int drains=0;
    auto magnitude=[](V a){return V(fabsf(a.x),fabsf(a.y),fabsf(a.z));};
    for(int i=0;i<count;i++){
        auto& h=data[i];if(h.trade< -1)continue;
        V right(-h.f.z,0,h.f.x);
        float top=h.height+.001f*h.pitchMM;
        V mid=h.p+h.f*(1.6f-.5f*h.depth)+up(.5f*top);
        V pad=magnitude(right)*(.5f*h.width+.91f)+magnitude(h.f)*(.5f*h.depth+2.63f)+up(.5f*top+1.7f);
        int area=h.quay>=0?1:h.leaders==2?2+h.trade:0;
        district.push_back({{mid-pad,mid+pad},area});
        if(area==7)binder=i;
        if(h.trade<0)continue;
        V c=h.p+h.f*3.1f+up(.5f*h.height);
        V extent=magnitude(right)*(.5f*h.width+1.1f)+magnitude(h.f)*3.7f+up(h.height*.5f+1.1f);
        markets.push_back({c-extent,c+extent});
        drains+=h.leaders;
    }
    check(cudaMemcpyToSymbol(guild::bookshop,&binder,sizeof(binder)));
    printf("FACADE %zu buildings, bindery %d\n",district.size(),binder);
    printf("MARKET pigment %zu addresses %d leaders\n",markets.size(),drains);
}
extern "C" size_t marketReport(int capture){
    size_t gpu=0,host=0,full=0;
    for(int i=MarketOak;i<Trowel;i++){
        gpu+=shelf[i].bytes;full+=shelf[i].full;
        for(auto& m:shelf[i].mip)host+=m.bits.size();
    }
    printf("PIGMENT %d range %.2f GPU %zu full %zu host %zu active %d\n",
           capture,approach,gpu,full,host,appliedMarket);
    return gpu;
}
static void selectLevels(Camera cam,int height,bool live){
    if(!ready)return;
    if(applied!=int(colour)){
        applied=int(colour);check(cudaMemcpyToSymbol(glaze,&applied,sizeof(applied)));
    }
    // Never evict a level used by the continuous LOD filter. Preload
    // before its first sample; release later, preventing churn at a boundary.
    float pixel=2*tanf(cam.fov*pi/360)/(live?max(height,900):height);
    bool prefetched=false;
    int requested[Total],needed=0,cuts[Count];
    approach=1.e8f;
    for(auto& block:markets){
        V d=hi(hi(block.low-cam.eye,cam.eye-block.high),V(0));
        approach=fminf(approach,dot(d,d));
    }
    approach=sqrtf(approach);
    stocked=pinned||approach<(stocked?24.f:17.f);
    int show=painting&&stocked;
    if(appliedMarket!=show){
        check(cudaMemcpyToSymbol(market::enabled,&show,sizeof(show)));appliedMarket=show;
    }
    float nearest[11];for(float& r:nearest)r=1.e18f;
    for(const auto& zone:district){
        V d=hi(hi(zone.box.low-cam.eye,cam.eye-zone.box.high),V(0));
        float r=dot(d,d);
        nearest[0]=fminf(nearest[0],r);
        nearest[zone.area]=fminf(nearest[zone.area],r);
    }
    int detail=elaborate&&(pinned||nearest[0]<17*17);
    if(appliedGuild!=detail){
        check(cudaMemcpyToSymbol(guild::enabled,&detail,sizeof(detail)));appliedGuild=detail;
    }
    float spans[Count];
    for(int i=0;i<Count;i++){
        auto& b=shelf[i];
        float range=len(hi(hi(b.lower-cam.eye,cam.eye-b.upper),V(0)));
        float span=range*pixel*b.density*(mapped(i)?.63f:.85f);
        int cut=0;
        if(!pinned)for(int k=1;k<=3;k++){
            float threshold=(1<<k)*(b.first>=k?1.15f:1.53f);
            if(span>=threshold)cut=k;
        }
        // Keep only the mip tail on the host at long range. One early
        // decode per preview frame spreads the work on a normal approach.
        // After a cut or teleport never present an under-resolved frame.
        bool missing=cut!=b.first&&b.mip[cut].bits.empty();
        bool early=live&&!prefetched&&b.mip[0].bits.empty()&&
            ((cut==3&&b.mip[1].bits.empty()&&span<19)||(cut==1&&span<3.25f));
        if(missing||early){requested[needed++]=i;prefetched=true;}
        cuts[i]=cut;spans[i]=span;
    }
    int cutsLocal[Total];
    for(int i=MarketOak;i<Total;i++){
        auto& b=shelf[i];
        float distance=i<Trowel?approach:sqrtf(nearest[areaFor(i)]);
        // Walking needs hysteresis. A still should have the same residency
        // for a given lens regardless of the route used to get there.
        bool active=i<Trowel?stocked:pinned||distance<(live&&b.first==0?23.f:16.f);
        cutsLocal[i]=active?0:3;
        if(b.mip.front().bits.empty()&&b.first!=0&&
           (active||(live&&!prefetched&&distance<29.f))){
            requested[needed++]=i;prefetched=true;
        }
    }
    warmSheets(requested,needed);
    for(int i=MarketOak;i<Total;i++){
        auto& b=shelf[i];resident(i,cutsLocal[i]);
        bool cold=i<Trowel?approach>32.f:nearest[areaFor(i)]>32*32;
        if(cutsLocal[i]!=0&&cold){
            for(int k=0;k<3;k++)if(!b.mip[k].bits.empty())std::vector<unsigned char>().swap(b.mip[k].bits);
        }else if(!cutsLocal[i]&&!b.mip[0].bits.empty())std::vector<unsigned char>().swap(b.mip[0].bits);
    }
    for(int i=0;i<Count;i++){
        auto& b=shelf[i];
        int cut=cuts[i];float span=spans[i];
        resident(i,cut);
        if(cut==3&&span>24){
            for(int j=0;j<3;j++)if(!b.mip[j].bits.empty())std::vector<unsigned char>().swap(b.mip[j].bits);
        }else if(cut==0&&!b.mip[0].bits.empty())std::vector<unsigned char>().swap(b.mip[0].bits);
    }
}
extern "C" size_t kitchenReport(int view){
    const auto& a=shelf[Pantry];const auto& b=shelf[Broth];
    printf("PANTRY %d GPU %zu full %zu first %d %d\n",view,a.bytes+b.bytes,a.full+b.full,a.first,b.first);
    return a.bytes+b.bytes;
}
extern "C" size_t clothReport(const char* label){
    size_t swatches=0,full=0,air=0,host=0;
    int bins[4]={};
    for(int i=0;i<Total;i++){
        auto& b=shelf[i];
        if(i<Count){
            swatches+=b.bytes;full+=b.full;
            for(const auto& a:b.mip)host+=a.bits.size();
            if(b.first>=0)bins[b.first]++;
        }else if(i<MarketOak)air+=b.bytes;
    }
    printf("SHEETS %s full %zu gpu %zu sky %zu tiers %d/%d/%d/%d changes %d copied %zu host %zu\n",
        label,full,swatches,air,bins[0],bins[1],bins[2],bins[3],edits,traffic,host);
    edits=0;traffic=0;
    return swatches;
}
static void dispose(){
    for(auto& b:shelf){
        drop(b);
        b=Sheet{};
    }
    if(ready){int off=0;check(cudaMemcpyToSymbol(glaze,&off,sizeof(off)));}
    if(appliedMarket>=0){int off=0;check(cudaMemcpyToSymbol(market::enabled,&off,sizeof(off)));}
    if(appliedGuild>=0){int off=0;check(cudaMemcpyToSymbol(guild::enabled,&off,sizeof(off)));}
    appliedGuild=-1;elaborate=true;district.clear();
    appliedMarket=-1;painting=true;stocked=false;markets.clear();
    applied=-1;ready=false;edits=0;traffic=0;
}
}
