#pragma once
// Shared CUDA allocator, separate residency policy. Sheets without a
// current set are requested only by the GPU proof pass.
namespace sw {
static V origin,right;
static std::vector<V> shoals;
static float riverRange(V eye){
    float nearest=1e16f;
    for(V centre:shoals)nearest=fminf(nearest,dot(eye-centre,eye-centre));
    return fmaxf(0,sqrtf(nearest)-5.f);
}
static bool on=true;
static int previous=-1;
static size_t inUse=0;
static int count=0;
enum Area { Store, Cook, House, Lane, Trees, Water };
static Area area(int i){
    if(i>=sign_loaf&&i<=sign_astral)return Lane;
    switch(i){
    case river_scales:case visitor_skins:return Water;
    case beech:case huck:case scullery:case iron:case tin:case quarry:case drain:
    case endgrain:case plate:case crock:case cloth:case breadflour:case preserve:
    case cork:case lidmarks:case crate:
    case banneton:case basin:return Cook;
    case lockplate:case blotter:case lamp:case ledger:case vellum:case spines:
    case rush:case wainscot:case ticking:case coverlet:case sewing:case baize:case post:
    case parquet:return House;
    case bark:case alder_bark:case plane_bark:case linden:case plane:case oakleaf:
    case alder:case fall:case ivy:case poppy:case violet:case daisy:return Trees;
    case ochre:case rose:case woad:case daub:case halftimber:case shingle:case dockwood:
    case potsalt:case lead:case oilcloth:case scaleiron:
    case ring:case soil:case flood:case coffee:case cats:return Lane;
    default:return Store;
    }
}
static void apply(Camera cam,bool all=false,bool live=false,FocusFrame* frame=nullptr){
    using namespace loom;
    int want=on||all;
    if(want!=previous){
        check(cudaMemcpyToSymbol(active,&want,sizeof(want)));previous=want;
    }
    V r=cam.eye-origin;
    V p(dot(r,right),cam.eye.y,r.z*right.x-r.x*right.z);
    auto distance=[&](V low,V high){return len(hi(hi(low-p,p-high),V(0)));};
    float ranges[]={1.e8f,distance({21,20,-35},{40,27,-20}),
        distance({-41,20,-19},{63,37,54}),approach,fmaxf(0,cam.eye.y-34),
        riverRange(cam.eye)};
    float future[]={1.e8f,1.e8f,1.e8f,1.e8f,1.e8f,1.e8f};
    if(frame&&frame->predicting){
        V a=frame->ahead-origin;
        p=V(dot(a,right),frame->ahead.y,a.z*right.x-a.x*right.z);
        future[Cook]=distance({21,20,-35},{40,27,-20});
        future[House]=distance({-41,20,-19},{63,37,54});
        future[Trees]=fmaxf(0,frame->ahead.y-34);
        future[Water]=riverRange(frame->ahead);
        for(auto& block:markets){
            V v=frame->ahead;
            future[Lane]=fminf(future[Lane],len(hi(hi(block.low-v,v-block.high),V(0))));
        }
    }
    float book=bookseller::range(cam.eye),bookAhead=frame&&frame->predicting?bookseller::range(frame->ahead):1.e8f;
    // Hysteresis avoids repeated allocation around the outer boundary.
    // Packed detail layers retain a 1/8 linear resolution base, so that a
    // painted sign is already recognisable on a cut, before fine lettering.
    int ids[End-First],n=0;
    bool need[End-First];
    bool prefetched=false;
    for(int i=First;i<End;i++){
        auto& b=shelf[i];auto group=area(i);
        float here=i==spines?fminf(ranges[group],book):ranges[group];
        float ahead=i==spines?fminf(future[group],bookAhead):future[group];
        bool use=all||(on&&group!=Store&&(pinned||here<(b.first==0?22.f:15.f)));
        if(frame){
            use|=on&&group!=Store&&ahead<15;
            int base=b.codec&&!b.mip.empty()?3:-1;
            stream::request(i,use?0:base,fminf(here,ahead+6)+(group==Trees?11.f:4.f));
            continue;
        }
        if(on&&live&&!use&&!prefetched&&ranges[group]<21.f){
            use=true;prefetched=true;
        }
        need[i-First]=use;
        // Compressed levels only retain pointers into the embedded resources.
        if(use&&b.first!=0&&b.mip.empty())ids[n++]=i;
        if(!use&&b.device){
            drop(b);b=Sheet{};
            Map blank{};check(cudaMemcpyToSymbol(library,&blank,sizeof(blank),sizeof(blank)*i));
        }
    }
    if(frame){
        stream::pump(*frame);
        inUse=0;count=0;
        for(int i=First;i<End;i++)if(shelf[i].device){++count;inUse+=shelf[i].bytes;}
        return;
    }
    warmSheets(ids,n);
    inUse=0;count=0;
    for(int i=First;i<End;i++)if(need[i-First]){
        auto& b=shelf[i];
        if(b.first!=0){
            resident(i,0);
            if(!b.codec)std::vector<Level>().swap(b.mip);
        }
        count++;inUse+=b.bytes;
    }
}
}
extern "C" bool swatchSlot(int slot){return sw::area(slot)!=sw::Store;}
extern "C" void swatchMode(bool value){sw::on=value;}
extern "C" size_t swatchBytes(){return sw::inUse;}
namespace loom {
void primePreview(){
    if(!ready)return;
    primeSurfaces();
    for(int i=sw::First;i<sw::End;i++)
        if(sw::area(i)!=sw::Store&&shelf[i].first<0&&packedSheet(i)){
            warmSheets(&i,1);
            resident(i,3);
        }
}
}
// Exercise the actual embedded resources and device samplers, including
// assets reserved for a later set. Each ID owns a cell in manifest order.
__global__ void proofGrid(unsigned* dst,int size){
    int x=blockIdx.x*blockDim.x+threadIdx.x,y=blockIdx.y*blockDim.y+threadIdx.y;
    if(x>=12*size||y>=10*size)return;
    int id=sw::First+x/size+(y/size)*12;
    float4 c=sw::fetch(id,((x%size)+.5f)/size,((y%size)+.5f)/size,1.f/size);
    V rgb=sw::rgbAt(c)+V(.22f,.26f,.28f)*(1-c.w);
    dst[x+y*size*12]=0xff000000u|(unsigned(255*sat(rgb.x))<<16)|(unsigned(255*sat(rgb.y))<<8)|unsigned(255*sat(rgb.z));
}
extern "C" void swatchProof(unsigned* result,int size){
    static_assert(sw::river_scales-sw::First==120 && sw::End==sw::river_scales+2);
    sw::apply(Camera{},true);
    size_t bytes=size_t(size)*size*120*sizeof(unsigned);
    unsigned* tmpGrid=nullptr;
    check(cudaMalloc(&tmpGrid,bytes));
    proofGrid<<<dim3((size*12+15)/16,(size*10+15)/16),dim3(16,16)>>>(tmpGrid,size);
    check(cudaGetLastError());check(cudaMemcpy(result,tmpGrid,bytes,cudaMemcpyDeviceToHost));
    check(cudaFree(tmpGrid));
    printf("SWATCH PROOF %d sheets, %zu bytes\n",sw::count,sw::inUse);
}
