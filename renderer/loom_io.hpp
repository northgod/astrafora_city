#pragma once
#include <future>
// Textures are resources in Astrafora.exe. No real-time file IO or dependency
// on the boot directory. The GLB embeds the very same JPEG bitstreams.
namespace loom {
static constexpr const char* names[]={
    "standard","hearth","rug","chessrug","volume","folio","logbook","notice","sketch","door","oak","walnut","lime","damask","wool","boards","limestone","hide","brick","roof","relief","balcony","azurite","chronos","provisions","stock"
};
static_assert(std::size(names)==Count);
struct Blob {const unsigned char *data;unsigned bytes;};
static Blob blob(int id){
    HRSRC entry=FindResourceW(nullptr,MAKEINTRESOURCEW(id>=Total?500+sw::sourceId(id)-Total:id<Pantry?301+id:id<Count?361+id-Pantry:325+id-Count),MAKEINTRESOURCEW(10));
    if(!entry)throw std::runtime_error("Missing Ignis swatch");
    auto p=LoadResource(nullptr,entry);
    auto n=SizeofResource(nullptr,entry);
    auto data=(const unsigned char*)LockResource(p);
    if(!n||!p||!data)throw std::runtime_error("Unreadable Ignis swatch");
    return {data,n};
}
void bindSwatch(int id,int w,int h,const unsigned* pixels);
void bindBlocks(int id,const unsigned char* data,size_t bytes);
static V readSheet(int i,bool upload){
    Blob src=blob(i);
    if(i>=Total&&src.bytes>=4&&!memcmp(src.data,"ASW1",4)){
        if(!upload)throw std::runtime_error("Compressed swatches are viewer-only");
        bindBlocks(i,src.data,src.bytes);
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
        if(upload){bindSwatch(i,w,h,data.data());return V();}
        double r=0,g=0,b=0;
        for(unsigned q:data){r+=q&255;g+=(q>>8)&255;b+=(q>>16)&255;}
        double t=255.*data.size();
        return hi(V(float(r/t),float(g/t),float(b/t)),V(.09f));
    }
}
// Cold cuts can need every dorm material at once. Only the CPU mip chains
// of distinct sheets are built in parallel. All CUDA calls stay on the
// render thread and happen after joining. No worker lives between frames.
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
void stageBounds(int id,V low,V high,float gradient);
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
    Patch b[Count];
    auto include=[&](int k,V p){
        b[k].low=lo(b[k].low,p);b[k].high=hi(b[k].high,p);
    };
    for(const Tri& t:mesh.tris)if(t.mat.mode==IgnisSilk){
        int k=loom::index(t.mat.albedo);
        if(k>=Count)throw std::runtime_error("Invalid textile slot");
        include(k,t.a);include(k,t.a+t.e);include(k,t.a+t.f);
        if(!mapped(k))continue;
        V uv=decode(t.mat.albedo),a=unpack(uv.x),u=unpack(uv.y)-a,v=unpack(uv.z)-a;
        V n=cross(t.e,t.f);n=n/fmaxf(dot(n,n),1.e-22f);
        V du=cross(t.f,n),dv=cross(n,t.e);
        float size=fmaxf(len(du*u.x+dv*v.x),len(du*u.y+dv*v.y));
        b[k].gradient=fminf(b[k].gradient,size);
    }
    for(const Stitch& face:mesh.seams)if(face.tile>=IgnisCourt){
        int k=court(face.tile-IgnisCourt);
        for(int j:{face.a,face.b,face.c})include(k,mesh.threads[j].rest);
        // 1.29 x 2.32 m, with reserve for stretch and the pointed hem.
        b[k].gradient=fminf(b[k].gradient,.32f);
    }
    for(int k=0;k<Count;k++){
        auto& item=b[k];
        if(item.low.x>item.high.x)throw std::runtime_error("Unplaced dorm texture");
        stageBounds(k,item.low-V(6),item.high+V(6),mapped(k)?item.gradient:density(k));
    }
}
inline V average(int i){return readSheet(i,false);}
}
