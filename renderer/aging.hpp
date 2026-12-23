#pragma once
// Preserve identical camera, time, water, AO seed and exposure inside a pair.
bool livedIn=true;
// A deep clean removes only the loose layer. The old finish stays in place.
bool settledDust=true;
void agingPlates(int w,int spp,const std::filesystem::path& folder,bool both){
    if(!std::filesystem::create_directory(folder))throw std::runtime_error("Use a fresh patina directory");
    waterSettings(2,-1);
    const bool initial=livedIn;
    auto expose=[&](Camera camera,int n,float light){
        for(int i=both?0:1;i<2;i++){
            livedIn=i!=0;
            std::wstring name=(i?L"":L"base_")+std::to_wstring(n)+L".png";
            shoot(camera,w,w*9/16,spp,light,.75f,(folder/name).wstring());
        }
    };
    auto plate=[&](int id,int n,float light){expose(city::shots[id-1].camera,n,light);};
    for(int id=127;id<=135;id++)plate(id,id,city::sceneDusk(id-1));
    for(int id=73;id<=81;id++)plate(id,id,city::sceneDusk(id-1));
    for(int id:{118,119,120,117})plate(id,id,city::sceneDusk(id-1));
    plate(127,201,.91f);plate(128,202,.88f);plate(129,203,.04f);
    if(!previousTown)expose(city::downspout(),204,.34f);
    livedIn=initial;
}
