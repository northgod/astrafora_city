#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <array>
#include "core.hpp"
#include "project.hpp"
#include "export.hpp"

using Microsoft::WRL::ComPtr;
using namespace std::chrono;
extern "C" void upload(const Tri*,int,const Node*,int,const Lamp*,int);
void startup(const Mesh& mesh){
    upload(mesh.tris.data(),int(mesh.tris.size()),mesh.tree.data(),int(mesh.tree.size()),mesh.lamps.data(),int(mesh.lamps.size()));
}
static void expect(HRESULT r){if(FAILED(r))throw std::runtime_error("WIC error "+std::to_string(unsigned(r)));}
void png(const std::wstring& path,int w,int h,const unsigned* image){
    if(std::filesystem::exists(path))throw std::runtime_error("Output already exists. Select a new filename.");
    ComPtr<IWICImagingFactory> fac;
    expect(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&fac)));
    ComPtr<IWICStream> stream;expect(fac->CreateStream(&stream));
    expect(stream->InitializeFromFilename(path.c_str(),GENERIC_WRITE));
    ComPtr<IWICBitmapEncoder> enc;expect(fac->CreateEncoder(GUID_ContainerFormatPng,nullptr,&enc));
    expect(enc->Initialize(stream.Get(),WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;expect(enc->CreateNewFrame(&frame,nullptr));
    expect(frame->Initialize(nullptr));expect(frame->SetSize(w,h));
    WICPixelFormatGUID fmt=GUID_WICPixelFormat32bppBGRA;expect(frame->SetPixelFormat(&fmt));
    if(!IsEqualGUID(fmt,GUID_WICPixelFormat32bppBGRA))throw std::runtime_error("BGRA encoding unavailable");
    expect(frame->WritePixels(h,w*4,w*h*4,(BYTE*)image));expect(frame->Commit());expect(enc->Commit());
}
void shoot(Camera c,int w,int h,int samples,float dusk,float time,const std::wstring& path){
    std::vector<unsigned> img(w*h);
    auto start=steady_clock::now();
    for(int j=0;j<samples;j++)draw(c,w,h,dusk,time,j,false,j==samples-1?img.data():nullptr);
    png(path,w,h,img.data());
    printf("PNG %dx%d, %d spp, %.2fs\n",w,h,samples,duration<float>(steady_clock::now()-start).count());fflush(stdout);
}
struct Editor{
    HWND window=nullptr;
    int w=0,h=0,index=0,samples=0;
    float yaw=0,pitch=0,dusk=0,clock=0;
    Camera cam{};
    float walk=0;bool following=false;
    bool dragging=false,dirty=true,hud=true,quit=false,photo=false,refresh=true;
    POINT mouse{};
    std::vector<unsigned> bitmap;
    std::wstring status;
    void preset(int id){
        following=false;index=id;cam=city::shots[id].camera;V f=unit(cam.look-cam.eye);
        yaw=atan2f(f.x,f.z);pitch=asinf(f.y);dirty=true;status.clear();
    }
    void paint(){
        if(bitmap.empty()||!window||IsIconic(window))return;
        RECT r{};GetClientRect(window,&r);HDC dc=GetDC(window);
        BITMAPINFO info{};auto& bi=info.bmiHeader;bi.biSize=sizeof(bi);
        bi.biWidth=w;bi.biHeight=-h;bi.biPlanes=1;bi.biBitCount=32;bi.biCompression=BI_RGB;
        int width=std::min(int(r.right),int(r.bottom)*w/h),height=width*h/w,left=(r.right-width)/2,top=(r.bottom-height)/2;
        SetStretchBltMode(dc,COLORONCOLOR);
        StretchDIBits(dc,left,top,width,height,0,0,w,h,bitmap.data(),&info,DIB_RGB_COLORS,SRCCOPY);
        if(hud){
            SetBkColor(dc,RGB(28,31,39));SetTextColor(dc,RGB(255,237,190));
            HFONT font=CreateFontW(-17,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Yu Gothic UI");
            auto old=SelectObject(dc,font);
            std::wstring title=L"  ASTRAFORA    /    "+std::to_wstring(index+1)+L"   "+city::shots[index].name+
                (dusk>.5f?L"    夕景":L"    朝")+L"    FOV "+std::to_wstring(int(cam.fov))+L"°    "+status+L"  ";
            TextOutW(dc,left+12,top+12,title.c_str(),int(title.size()));
            const std::wstring keys=L"  1–9 視点    左ドラッグ 見回す    ホイール 画角    Space 通学路    WASD 移動    Q/E 下降・上昇    Shift 加速    T 朝夕    P 撮影    H 表示    Esc 終了  ";
            TextOutW(dc,left+12,top+height-34,keys.c_str(),int(keys.size()));
            SelectObject(dc,old);DeleteObject(font);
        }
        ReleaseDC(window,dc);
    }
    void save(){
        wchar_t exe[4096];GetModuleFileNameW(nullptr,exe,4096);
        auto folder=std::filesystem::path(exe).parent_path()/L"Pictures";
        std::filesystem::create_directories(folder);
        SYSTEMTIME now{};GetLocalTime(&now);wchar_t name[80];
        swprintf_s(name,L"Astrafora_%04d%02d%02d_%02d%02d%02d_%03d.png",now.wYear,now.wMonth,now.wDay,now.wHour,now.wMinute,now.wSecond,now.wMilliseconds);
        status=L"撮影中";paint();
        shoot(cam,1920,1080,12,dusk,clock,(folder/name).wstring());
        status=L"Pictures に保存";dirty=true;
    }
    LRESULT event(HWND win,UINT msg,WPARAM wp,LPARAM lp){
        if(msg==WM_CLOSE){quit=true;return 0;}
        if(msg==WM_PAINT){PAINTSTRUCT a{};BeginPaint(win,&a);EndPaint(win,&a);refresh=true;return 0;}
        if(msg==WM_LBUTTONDOWN){dragging=true;SetCapture(win);GetCursorPos(&mouse);}
        if(msg==WM_LBUTTONUP||msg==WM_CAPTURECHANGED){dragging=false;if(msg==WM_LBUTTONUP)ReleaseCapture();}
        if(msg==WM_MOUSEMOVE&&dragging){
            POINT p;GetCursorPos(&p);yaw+=(p.x-mouse.x)*.0027f;pitch-=(p.y-mouse.y)*.0027f;
            pitch=std::clamp(pitch,-1.52f,1.52f);mouse=p;dirty=true;
        }
        if(msg==WM_MOUSEWHEEL){cam.fov=std::clamp(cam.fov-GET_WHEEL_DELTA_WPARAM(wp)*.025f,16.f,95.f);dirty=true;}
        if(msg==WM_KEYDOWN&&!(lp&0x40000000)){
            if(wp==VK_ESCAPE)quit=true;
            if(wp>='1'&&wp<='9')preset(int(wp-'1'));
            if(wp==VK_SPACE){following=!following;walk=0;dirty=true;status=following?L"通学路":L"";}
            if(wp=='H'){hud=!hud;refresh=true;}
            if(wp=='T'){dusk=1-dusk;dirty=true;}
            if(wp=='P')photo=true;
        }
        return DefWindowProcW(win,msg,wp,lp);
    }
    static LRESULT CALLBACK proc(HWND win,UINT msg,WPARAM wp,LPARAM lp){
        if(msg==WM_NCCREATE)SetWindowLongPtrW(win,GWLP_USERDATA,(LONG_PTR)((CREATESTRUCT*)lp)->lpCreateParams);
        auto app=(Editor*)GetWindowLongPtrW(win,GWLP_USERDATA);
        return app?app->event(win,msg,wp,lp):DefWindowProcW(win,msg,wp,lp);
    }
    void run(bool test){
        preset(0);SetProcessDPIAware();
        WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
        wc.lpszClassName=L"ScarletFilmViewer";wc.lpfnWndProc=proc;wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);
        if(!RegisterClassW(&wc))throw std::runtime_error("Window class failed");
        window=CreateWindowW(wc.lpszClassName,L"学園都市アストラフォラ    |    Scarlet Renderer",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1296,762,nullptr,nullptr,wc.hInstance,this);
        if(!window)throw std::runtime_error("Window failed");
        if(!test)ShowWindow(window,SW_SHOW);
        auto prev=steady_clock::now();auto last=prev;
        MSG msg{};int step=0;
        while(!quit){
            while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
            if(quit)break;
            auto now=steady_clock::now();float dt=std::min(.14f,duration<float>(now-prev).count());prev=now;
            auto key=[&](int code){return GetForegroundWindow()==window&&(GetAsyncKeyState(code)&0x8000)?1.f:0.f;};
            V f(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch));
            V v=f*(key('W')-key('S'))+unit(cross(up(),f))*(key('D')-key('A'))+up(key('E')-key('Q'));
            if(len(v)>.01f||dragging){following=false;status.clear();}
            if(following){
                if(!IsIconic(window))walk=std::min(200.24f,walk+dt*(key(VK_SHIFT)?12.f:3.2f));
                cam=city::track(walk);
                f=unit(cam.look-cam.eye);yaw=atan2f(f.x,f.z);pitch=asinf(f.y);
                status=L"通学路   "+std::to_wstring(int(walk))+L" / 200 m";dirty=true;
                if(walk>=200.24f)following=false;
            }
            if(len(v)>.01f){cam.eye+=unit(v)*(dt*(key(VK_SHIFT)?18:4.1f));dirty=true;}
            cam.look=cam.eye+f;
            if(photo){photo=false;save();}
            if(dirty)last=now;
            bool live=duration<float>(now-last).count()<.14f;
            int width=live?768:1344;
            if(dirty||w!=width||(!live&&samples<20)){
                if(live||w!=width)samples=0;
                w=width;h=w*9/16;bitmap.resize(w*h);
                draw(cam,w,h,dusk,clock,samples,live,bitmap.data());samples++;dirty=false;refresh=true;
            }
            if(refresh){paint();refresh=false;}
            if(test){
                if(++step==1){SendMessageW(window,WM_KEYDOWN,'T',0);SendMessageW(window,WM_KEYDOWN,'4',0);}
                if(step==2)last=now-seconds(1);
                if(step==4){
                    if(!dusk||index!=3||w!=1344||samples<2)throw std::runtime_error("Window test failed");
                    printf("Viewer smoke PASS: %dx%d, preset 4 + dusk + progressive\n",w,h);quit=true;
                }
            }else MsgWaitForMultipleObjects(0,nullptr,FALSE,samples>=20?120:1,QS_ALLINPUT);
        }
        DestroyWindow(window);
    }
};
int wmain(int argc,wchar_t** argv){
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    int ret=0;try{
        std::wstring mode=argc>1?argv[1]:L"--view";
        city::Block cityMesh;cityMesh.construct();
        if(mode==L"--check"){return city::validate(cityMesh)?0:1;}
        if(mode==L"--glb"&&argc==3){exportGLB(cityMesh,argv[2]);return 0;}
        cityMesh.build();startup(cityMesh);
        if(mode==L"--view"||mode==L"--smoke"){Editor viewer;viewer.run(mode==L"--smoke");}
        else if(mode==L"--reel"&&argc==6){
            int fpshot=_wtoi(argv[2]),w=_wtoi(argv[3]),spp=_wtoi(argv[4]);
            if(fpshot<2||fpshot>480||w<320||w>4096||spp<1||spp>128)throw std::runtime_error("Bad reel parameters");
            if(!std::filesystem::create_directory(argv[5]))throw std::runtime_error("Select a new reel directory");
            for(int i=0;i<4*fpshot;i++){
                float dusk=0;Camera cam=city::reel(i/fpshot,float(i%fpshot)/(fpshot-1),dusk);
                wchar_t name[64];swprintf_s(name,L"%04d.png",i);
                shoot(cam,w,w*9/16,spp,dusk,i/24.f,(std::filesystem::path(argv[5])/name).wstring());
            }
        }
        else if((mode==L"--still"||mode==L"--travel")&&argc==7){
            int num=_wtoi(argv[2]),w=_wtoi(argv[3]),spp=_wtoi(argv[4]);
            float dusk=(float)_wtof(argv[5]);
            if(num<1||num>1200||w<320||w>6144||spp<1||spp>1024||!(dusk>=0&&dusk<=1))throw std::runtime_error("Bad parameters");
            if(mode==L"--still"){
                if(num>city::shotCount)throw std::runtime_error("Unknown camera");
                shoot(city::shots[num-1].camera,w,w*9/16,spp,dusk,0,argv[6]);
            }else{
                if(!std::filesystem::create_directory(argv[6]))throw std::runtime_error("Choose a new frame directory");
                for(int i=0;i<num;i++){
                    float t=float(i)/std::max(1,num-1);
                    wchar_t name[64];swprintf_s(name,L"%04d.png",i);
                    shoot(city::cruise(t),w,w*9/16,spp,dusk,i/24.f,(std::filesystem::path(argv[6])/name).wstring());
                }
            }
        }else if(mode==L"--sheet"&&argc==6){
            int w=std::clamp(_wtoi(argv[2]),320,4096),spp=std::clamp(_wtoi(argv[3]),1,256);
            if(!std::filesystem::create_directory(argv[5]))throw std::runtime_error("Choose a new output directory");
            for(int j=0;j<city::shotCount;j++){
                shoot(city::shots[j].camera,w,w*9/16,spp,(float)_wtof(argv[4]),0,(std::filesystem::path(argv[5])/(std::to_wstring(j+1)+L".png")).wstring());
            }
        }else throw std::runtime_error("Usage: --view | --smoke | --check | --glb file.glb | --reel frames-per-shot width spp folder | --still camera width spp dusk file.png | --sheet width spp dusk folder | --travel frames width spp dusk folder");
    }catch(const std::exception& ex){
        if(argc==1)MessageBoxA(nullptr,ex.what(),"Scarlet Renderer",MB_ICONERROR);
        fprintf(stderr,"Scarlet: %s\n",ex.what());ret=1;
    }
    release();CoUninitialize();return ret;
}
