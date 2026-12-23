#pragma once
namespace city::errand {
// Only on the ten marked compositions. Walking away, advancing the day or
// closing the gate gives back the normal camera / river instrumentation.
inline bool inShot(int id,V eye){
    if(id<estuary::firstErrand||id>=estuary::endErrand||!enabled()||northgate::shut||!errandToday())return false;
    auto& page=estuary::errandStops[id-estuary::firstErrand];
    return sq(eye-point(page.place,page.shot.eye))<.09f&&std::abs(rain::skyClock.hour-page.shot.hour)<.027;
}
inline void lettering(HDC dc,int x,int y,int w,int h,int id,bool keys){
    int j=id-estuary::firstErrand;
    auto& scene=estuary::errandStops[j];
    int m=int(scene.shot.hour*60+.5);
    wchar_t heading[100];
    swprintf_s(heading,L"%02d:%02d    %s",m/60,m%60,scene.shot.name);
    int saved=SaveDC(dc);
    SetBkMode(dc,TRANSPARENT);
    auto line=[&](const wchar_t* str,int y0,int pixels,int align,COLORREF ink,bool serif){
        HFONT font=CreateFontW(-pixels,0,0,0,serif?FW_BOLD:FW_SEMIBOLD,FALSE,FALSE,FALSE,
            DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,serif?L"Yu Mincho":L"Yu Gothic UI");
        auto old=SelectObject(dc,font);
        SIZE extent{};int n=int(wcslen(str));
        GetTextExtentPoint32W(dc,str,n,&extent);
        int tx=x+(align<0?w/28:align>0?w-w/28-extent.cx:(w-extent.cx)/2);
        int ty=y+y0-extent.cy/2;
        int r=std::max(1,pixels/19);
        SetTextColor(dc,RGB(33,27,34));
        for(int dx:{-r,0,r})for(int dy:{-r,0,r})if(dx||dy)TextOutW(dc,tx+dx,ty+dy,str,n);
        SetTextColor(dc,ink);TextOutW(dc,tx,ty,str,n);
        SelectObject(dc,old);DeleteObject(font);
    };
    line(heading,h/14,std::max(10,w/55),-1,RGB(255,235,191),false);
    if(keys&&w>=580){
        wchar_t navigation[96];
        swprintf_s(navigation,L"浮くかどうか　%d / %d　 Ctrl+Shift + Backspace 戻る ・ L 次へ　 H 表示",
            j+1,int(std::size(estuary::errandStops)));
        line(navigation,h/14,std::clamp(w/81,10,18),1,RGB(255,241,218),false);
    }
    line(scene.line,h*9/10,std::max(9,w/40),0,RGB(255,250,228),true);
    RestoreDC(dc,saved);
}
// Use the same Win32 glyphs as the live viewer. No changes to clean stills.
inline void captioned(int w,int spp,const std::filesystem::path& dir){
    if(w<480||w>3840||w%16||spp<1||spp>256||!std::filesystem::create_directory(dir))
        throw std::runtime_error("Use --errandviews width spp new-folder");
    int h=w*9/16;
    BITMAPINFO info{};auto& bi=info.bmiHeader;
    bi.biSize=sizeof(bi);bi.biWidth=w;bi.biHeight=-h;bi.biPlanes=1;bi.biBitCount=32;bi.biCompression=BI_RGB;
    struct Buffer {
        HDC dc=CreateCompatibleDC(nullptr);
        HBITMAP bitmap=nullptr; HGDIOBJ previous=nullptr;
        ~Buffer(){if(previous)SelectObject(dc,previous);if(bitmap)DeleteObject(bitmap);if(dc)DeleteDC(dc);}
    } b;
    void* ptr=nullptr;
    b.bitmap=CreateDIBSection(b.dc,&info,DIB_RGB_COLORS,&ptr,nullptr,0);
    if(!b.dc||!b.bitmap||!ptr||!(b.previous=SelectObject(b.dc,b.bitmap)))throw std::runtime_error("Caption surface");
    auto pixels=static_cast<unsigned*>(ptr);
    for(int id=estuary::firstErrand;id<estuary::endErrand;id++){
        auto shot=estuary::take(id);daybook::prepare(shot);rain::skyClock=shot.observation;
        if(!inShot(id,shot.camera.eye))throw std::runtime_error("Caption outside composition");
        for(int i=0;i<spp;i++)draw(shot.camera,w,h,shot.dusk,shot.time,i,false,i+1==spp?pixels:nullptr);
        lettering(b.dc,0,0,w,h,id,false);GdiFlush();
        for(int k=0;k<w*h;++k)pixels[k]|=0xff000000u;
        png((dir/(L"view"+std::to_wstring(id)+L".png")).wstring(),w,h,pixels);
    }
    printf("ERRAND %zu captioned shots %dx%d at %d spp\n",std::size(estuary::errandStops),w,h,spp);
}
}
