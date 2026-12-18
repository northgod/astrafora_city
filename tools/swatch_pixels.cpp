// Offline WIC decode, matching loom::readSheet and bindSwatch for square swatches.
// stdout is the complete premultiplied RGBA8 mip chain, never written to disk.
#include <windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <algorithm>
#include <cstdio>
#include <fcntl.h>
#include <io.h>
#include <vector>
using Microsoft::WRL::ComPtr;
int wmain(int argc,wchar_t** argv){
    if(argc!=3||FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))return 1;
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> pixels;
    UINT n,h;
    if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)))||
       FAILED(factory->CreateDecoderFromFilename(argv[1],nullptr,GENERIC_READ,WICDecodeMetadataCacheOnLoad,&decoder))||
       FAILED(decoder->GetFrame(0,&frame))||FAILED(factory->CreateFormatConverter(&pixels))||
       FAILED(pixels->Initialize(frame.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom))||
       FAILED(pixels->GetSize(&n,&h))||h!=n||(n!=512&&n!=1024))return 2;
    std::vector<BYTE> a(n*n*4);
    if(FAILED(pixels->CopyPixels(nullptr,n*4,n*n*4,a.data())))return 3;
    for(size_t i=0;i<a.size();i+=4){
        int alpha=255;
        if(*argv[2]==L'a')alpha=a[i+3];
        if(*argv[2]==L'b'){
            float v=std::max({a[i],a[i+1],a[i+2]})/255.f;
            float t=std::clamp((v-.022f)/(.15f-.022f),0.f,1.f);
            alpha=int(255*(t*t*(3-2*t)));
        }
        a[i+3]=BYTE(alpha);
        for(int c=0;c<3;c++)a[i+c]=BYTE((a[i+c]*alpha+127)/255);
    }
    _setmode(_fileno(stdout),_O_BINARY);
    for(;;){
        if(fwrite(a.data(),4,n*n,stdout)!=n*n)return 4;
        if(n==1)break;
        for(UINT y=0;y<n/2;y++)for(UINT x=0;x<n/2;x++)for(int c=0;c<4;c++){
            const BYTE* p=&a[8*(y*n+x)+c];
            a[(y*(n/2)+x)*4+c]=BYTE((p[0]+p[4]+p[4*n]+p[4*n+4]+2)/4);
        }
        n/=2;
    }
    return fflush(stdout)!=0;
}
