#pragma once
namespace staging {
int parcelId(std::wstring s){
    if(!s.empty()&&s[0]==L'P'){
        s.erase(0,1);
        while(s.size()>1&&s[0]==L'0')s.erase(0,1);
    }
    int i=number(s,int(std::size(city::quarter::plan))+1);
    if(!i||!city::quarter::plan[i-1].style)throw std::runtime_error("Select a new residential parcel");
    return i-1;
}
Camera parcelCamera(int i,int view){
    using namespace city;
    const auto& a=island.plots.at(i);
    auto site=quarter::plan[i];
    V b=on(world(a[0],a[1])),f=unit(E*a[2]+N*a[3])*float(site.face),x=rightOf(f);
    V door=on(b+f*(a[5]*.5f));
    if(view==1){
        V eye=b+f*42+x*24+up(43);
        return {eye,b+up(6),55};
    }
    float gap=fmaxf(1.56f,fminf(6.41f,float(site.reach)-.37f));
    // Keep the tree trunks on the southern outskirts and the coach station
    // out of the lens. Their positions are not part of the plot survey.
    if(i==2742-1||i==3617-1||i==3633-1)gap=2.97f;
    V eye=on(door+f*gap+x*(gap<3?.32f:a[4]*.396f))+up(1.79f);
    return {eye,door+up(3.37f)-x*.74f,66};
}
void parcelCheck(Mesh& mesh){
    using namespace city;
    int homes=0,plots=0,obstructed=0,cameras=0;
    for(auto& a:properties)if(a.style){
        const auto& mark=quarterWalks.at(homes++);
        if(dot(rightOf(mark.out),a.f)<.999f)
            throw std::runtime_error("Approach faces into house");
        V entry=a.p+a.f*(.5f*a.depth)+up(a.landing);
        bool free=true;
        for(float u:{-.322f,0.f,.322f})for(float y:{.41f,1.57f}){
            V p=entry+rightOf(a.f)*u;
            float t=0;
            free&=mesh.clear(on(p+a.f*.18f)+up(y),on(p+a.f*1.94f)+up(y),t);
        }
        if(!free){
            printf("STOOP conflict east %.2f north %.2f\n",dot(a.p-S::clock,E),dot(a.p-S::clock,N));
            ++obstructed;
        }
    }
    for(int i=0;i<int(std::size(quarter::plan));i++)if(quarter::plan[i].style){
        ++plots;
        auto c=parcelCamera(i,0);
        float t=0;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.49f,t)){
            printf("PARCEL camera P%d\n",i+1);
            ++cameras;
        }
    }
    printf("QUARTER TEST %d houses, %d plots, %d blocked front walks, %d obstructed cameras\n",
           homes,plots,obstructed,cameras);
    if(homes!=quarter::roofs||homes!=int(quarterWalks.size())||obstructed||cameras)
        throw std::runtime_error("Check front walks");
}
void parcelViews(int argc,wchar_t** argv){
    auto light=city::estuary::take(city::estuary::firstHousing);
    daybook::prepare(light);rain::skyClock=light.observation;
    std::filesystem::path folder=argv[2];
    if(!std::filesystem::create_directory(folder))throw std::runtime_error("Use a fresh parcel folder");
    for(int j=3;j<argc;j++){
        int i=parcelId(argv[j]);
        for(int view:{0,1}){
            auto file=folder/(L"P"+std::to_wstring(i+1)+(view?L"_sky.png":L".png"));
            if(std::filesystem::exists(file))throw std::runtime_error("Duplicate parcel");
            shoot(parcelCamera(i,view),1920,1080,8,light.dusk,light.time,file.wstring());
        }
        printf("PARCEL P%d done\n",i+1);
    }
}
}
