#pragma once
#include <future>
// Textures are resources in Astrafora.exe. No real-time file IO or dependency
// on the boot directory. The GLB embeds the same JPEG and PNG bitstreams.
namespace loom {
static constexpr const char* names[]={
    "standard","hearth","rug","chessrug","volume","folio","logbook","notice","sketch","door","oak","walnut","lime","damask","wool","boards","limestone","hide","brick","roof","relief","balcony","azurite","chronos","provisions","stock",
    "hall_cycle_v001","homeward_v001","fortis_v001","ignis_windrose_v001","ignis_passage_v001","ignis_clover_v001"
};
static_assert(std::size(names)==Count);
struct Blob {const unsigned char *data;unsigned bytes;};
static Blob blob(int id){
    // 363 is the kettle audio. Keep the existing ranges stable for old sheets.
    int resource=id>=Total?500+sw::sourceId(id)-Total:id>=Count?325+id-Count:
                 id>=Fortis?368+id-Fortis:id>=HallCycle?364+id-HallCycle:id>=Pantry?361+id-Pantry:301+id;
    HRSRC entry=FindResourceW(nullptr,MAKEINTRESOURCEW(resource),MAKEINTRESOURCEW(10));
    if(!entry)throw std::runtime_error("Missing Ignis swatch");
    auto p=LoadResource(nullptr,entry);
    auto n=SizeofResource(nullptr,entry);
    auto data=(const unsigned char*)LockResource(p);
    if(!n||!p||!data)throw std::runtime_error("Unreadable Ignis swatch");
    return {data,n};
}
struct Sheet;
bool packedSheet(int id){
    auto src=blob(id);
    return src.bytes>=4&&!memcmp(src.data,"ASW1",4);
}
void bindSwatch(int id,int w,int h,const unsigned* pixels,Sheet* staging);
void bindBlocks(int id,const unsigned char* data,size_t bytes,Sheet* staging);
static V readSheet(int i,bool upload,Sheet* staging=nullptr){
    Blob src=blob(i);
    if(i>=Total&&src.bytes>=4&&!memcmp(src.data,"ASW1",4)){
        if(!upload)throw std::runtime_error("Compressed swatches are viewer-only");
        bindBlocks(i,src.data,src.bytes,staging);
        return V();
    }
    auto valid=[](HRESULT r){if(FAILED(r))throw std::runtime_error("Ignis WIC decode");};
    ComPtr<IWICImagingFactory> wic;
    valid(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    {
        ComPtr<IWICStream> stream;
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICFormatConverter> pixels;
        valid(wic->CreateStream(&stream));
        valid(stream->InitializeFromMemory(const_cast<unsigned char*>(src.data),src.bytes));
        valid(wic->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnLoad,&decoder));
        valid(decoder->GetFrame(0,&frame));
        valid(wic->CreateFormatConverter(&pixels));
        valid(pixels->Initialize(frame.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
        UINT w,h;valid(pixels->GetSize(&w,&h));
        if(w<256||h<256||w>2048||h>2048)throw std::runtime_error("Ignis swatch size");
        std::vector<unsigned> data(w*h);
        valid(pixels->CopyPixels(nullptr,w*4,w*h*4,(BYTE*)data.data()));
        if(upload){bindSwatch(i,w,h,data.data(),staging);return V();}
        double r=0,g=0,b=0;
        for(unsigned q:data){r+=q&255;g+=(q>>8)&255;b+=(q>>16)&255;}
        double t=255.*data.size();
        return hi(V(float(r/t),float(g/t),float(b/t)),V(.09f));
    }
}
// The interactive decoder fills a private chain. It never touches CUDA
// or the renderer's live shelf, even if a photo interrupts a transfer.
void decodePreview(int id,Sheet* staging){
    if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))throw std::runtime_error("Texture preview COM");
    try{readSheet(id,true,staging);}catch(...){CoUninitialize();throw;}
    CoUninitialize();
}
// Startup and offline exposures join all workers before sampling.
void warmSheets(const int* ids,int count){
    if(!count)return;
    if(count==1){readSheet(ids[0],true);return;}
    const int workers=count<6?count:6;
    auto run=[=](int first){
        for(int i=first;i<count;i+=workers)readSheet(ids[i],true);
    };
    std::future<void> tasks[5];
    for(int i=1;i<workers;i++)tasks[i-1]=std::async(std::launch::async,[=]{
        if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))throw std::runtime_error("Texture COM");
        try{run(i);}catch(...){CoUninitialize();throw;}
        CoUninitialize();
    });
    run(0);
    for(int i=1;i<workers;i++)tasks[i-1].get();
}
void stageBounds(int id,V low,V high,float gradient,bool append);
extern "C" void clothBudget(bool reference,bool colour);
extern "C" size_t clothReport(const char* label);
extern "C" size_t kitchenReport(int view);
extern "C" size_t marketReport(int capture);
extern "C" void useStreetPigments(bool value);
extern "C" void useGuild(bool value);
extern "C" size_t guildReport(int capture);
inline void uploadSheets(const Mesh& mesh){
    int ids[Count];
    for(int i=0;i<Count;i++)ids[i]=i;
    warmSheets(ids,Count);
    for(int i=Count;i<Total;i++)readSheet(i,true);
    // Conservative lower bound on texels covered by one pixel. The material
    // still uses its original derivatives & tile size in the actual shader.
    struct Patch {V low=1e10f,high=-1e10f;float gradient=1e10f;};
    // Disjoint campuses share the same GPU sheet. A single world AABB
    // would keep the full-resolution books resident on the entire canal.
    Patch sites[Count][3];
    auto patch=[&](int k,V p)->Patch&{
        return sites[k][city::sq(p-city::S::chronos)<70*70?2:city::sq(p-city::S::azurite)<70*70?1:0];
    };
    auto include=[](Patch& b,V p){
        b.low=lo(b.low,p);b.high=hi(b.high,p);
    };
    for(const Tri& t:mesh.tris)if(t.mat.mode==IgnisSilk){
        int k=loom::index(t.mat.albedo);
        if(scales(k))continue; // River residency is driven by the west sluice.
        if(k>=Count)throw std::runtime_error("Invalid textile slot");
        auto& b=patch(k,t.a);
        include(b,t.a);include(b,t.a+t.e);include(b,t.a+t.f);
        if(!mapped(k))continue;
        V uv=decode(t.mat.albedo),a=unpack(uv.x),u=unpack(uv.y)-a,v=unpack(uv.z)-a;
        V n=cross(t.e,t.f);n=n/fmaxf(dot(n,n),1.e-22f);
        V du=cross(t.f,n),dv=cross(n,t.e);
        float size=fmaxf(len(du*u.x+dv*v.x),len(du*u.y+dv*v.y));
        b.gradient=fminf(b.gradient,size);
    }
    for(const Stitch& face:mesh.seams)if(face.tile>=IgnisCourt){
        int k=court(face.tile-IgnisCourt);
        auto& b=patch(k,mesh.threads[face.a].rest);
        for(int j:{face.a,face.b,face.c})include(b,mesh.threads[j].rest);
        b.gradient=fminf(b.gradient,k==Azurite?.244f:.32f);
    }
    for(int k=0;k<Count;k++){
        bool placed=false;
        for(auto& item:sites[k])if(item.low.x<=item.high.x){
            stageBounds(k,item.low-V(6),item.high+V(6),mapped(k)?item.gradient:density(k),placed);
            placed=true;
        }
        if(!placed)throw std::runtime_error("Unplaced dorm texture");
    }
}
inline V average(int i){return readSheet(i,false);}
}
