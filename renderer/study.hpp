#pragma once
// Only the finish changes between plates. No accumulated samples, camera
// change or advance of simulation time is allowed inside a pair.
bool detailedMaterials=true;
void finishPlates(int w,int spp,const std::filesystem::path& folder,bool both){
    if(!std::filesystem::create_directory(folder))throw std::runtime_error("Use a fresh finish directory");
    waterSettings(2,-1);
    const bool initial=detailedMaterials;
    auto expose=[&](int id,int n,float light){
        for(int i=both?0:1;i<2;i++){
            detailedMaterials=i!=0;
            std::wstring name=(i?L"":L"base_")+std::to_wstring(n)+L".png";
            shoot(city::shots[id-1].camera,w,w*9/16,spp,light,.75f,(folder/name).wstring());
        }
    };
    for(int id=118;id<=126;id++)expose(id,id,city::sceneDusk(id-1));
    for(int id:{109,110,111,114,116,117})expose(id,id,city::sceneDusk(id-1));
    expose(118,201,.04f);expose(118,202,.91f);expose(123,203,.3f);
    expose(122,204,.96f);expose(126,205,.30f);expose(124,206,.96f);
    detailedMaterials=initial;
}
