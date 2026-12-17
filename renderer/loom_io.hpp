#pragma once
// Textures are resources in Astrafora.exe. No real-time file IO or dependency
// on the boot directory. The GLB embeds the very same JPEG bitstreams.
namespace loom {
static constexpr const char* names[]={
    "standard","hearth","rug","chessrug","volume","folio","logbook","notice","sketch","door","oak","walnut","lime","damask","wool","boards","limestone","hide","brick","roof","relief","balcony"
};
static_assert(std::size(names)==Count);
struct Blob {const unsigned char *data;unsigned bytes;};
static Blob blob(int id){
    HRSRC entry=FindResourceW(nullptr,MAKEINTRESOURCEW(301+id),MAKEINTRESOURCEW(10));
    if(!entry)throw std::runtime_error("Missing Ignis swatch");
    auto p=LoadResource(nullptr,entry);
    auto n=SizeofResource(nullptr,entry);
    auto data=(const unsigned char*)LockResource(p);
    if(!n||!p||!data)throw std::runtime_error("Unreadable Ignis swatch");
    return {data,n};
}
extern "C" void bindSwatch(int id,int w,int h,const unsigned* pixels);
static V readSheet(int i,bool upload){
    auto valid=[](HRESULT r){if(FAILED(r))throw std::runtime_error("Ignis WIC decode");};
    ComPtr<IWICImagingFactory> wic;
    valid(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    {
        Blob src=blob(i);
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
inline void uploadSheets(){for(int i=0;i<Count;i++)readSheet(i,true);}
inline V average(int i){return readSheet(i,false);}
}
