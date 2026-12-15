#pragma once
bool showUpkeep=true;
void housePlates(int w,int spp,const std::filesystem::path& folder,bool both){
    if(!std::filesystem::create_directory(folder))throw std::runtime_error("Use a fresh house directory");
    waterSettings(2,-1);
    bool initial=showUpkeep;
    auto pair=[&](int id,int number,float light){
        for(int i=both?0:1;i<2;i++){
            showUpkeep=i!=0;
            auto file=(i?L"":L"base_")+std::to_wstring(number)+L".png";
            shoot(city::shots[id-1].camera,w,w*9/16,spp,light,.75f,(folder/file).wstring());
        }
    };
    for(int i=136;i<=144;++i)pair(i,i,city::sceneDusk(i-1));
    for(int i:{117,120,125,127,133,135})pair(i,i,city::sceneDusk(i-1));
    for(int i=136;i<145;++i)pair(i,i+75,i==144?.31f:i==138?.742f:i==142?.12f:i==136?.36f:i==143?.268f:.86f);
    showUpkeep=initial;
}
// Read-only inventory for the art department. Use the world-space location,
// not the transient GPU index, to refer to a particular building.
void listHousebook(){
    printf("HOUSEBOOK x,y,z,front_x,front_z,width,height,depth,trade,featured,quay,traffic,care,age\n");
    for(int i=0;i<int(city::properties.size());++i){
        const auto& h=city::properties[i];
        if(h.trade==-2)continue;
        int jetty=0;
        if(!previousTown)for(int k=0;k<9;k++)if(i==city::wharfLots[k])jetty=k+1;
        bool named=h.trade>=0&&i==city::shopLots[h.trade];
        const char* kind=h.trade<0?"Home":city::livery[h.trade].name;
        printf("HOUSEBOOK %.3f,%.3f,%.3f,%.6f,%.6f,%.3f,%.3f,%.3f,%s,%d,%d,%.4f,%.4f,%.4f\n",
               h.p.x,h.p.y,h.p.z,h.f.x,h.f.z,h.width,h.height,h.depth,kind,int(named),jetty,h.use,h.care,h.age);
    }
}
void auditProperties(const Mesh& mesh){
    if(mesh.frontage.size()!=city::properties.size())throw std::runtime_error("Address mismatch");
    for(size_t i=0;i<mesh.frontage.size();++i){
        const auto& h=city::properties[i];auto span=mesh.frontage[i];
        if(span.id!=int(i)||span.end>mesh.tris.size()||fabsf(len(h.f)-1)>.001f||
           !(h.care>=0&&h.care<=1&&h.age>=0&&h.age<=1&&h.use>=0&&h.use<=1))
            throw std::runtime_error("Invalid home record");
        size_t changed=0;
        for(size_t j=span.first;j<span.end;j++){
            int m=mesh.tris[j].mat.mode;
            if(!structural(m))continue;
            int encoded=withHouse(int(i),m);
            if(readHouse(encoded)!=int(i)||encoded!=m)throw std::runtime_error("House tag");
            ++changed;
        }
        if(!changed)throw std::runtime_error("Empty address");
    }
    if(!previousTown){
        for(int k=0;k<city::Trades;k++)if(city::properties.at(city::shopLots[k]).trade!=k)
            throw std::runtime_error("Named storefront");
        if(city::properties.at(city::wharfLots[1]).care<=city::properties.at(city::wharfLots[2]).care)
            throw std::runtime_error("Canal pair");
    }
    printf("House audit PASS\n");
}
