#pragma once
namespace pavement {
struct Place { const wchar_t* name;const wchar_t* title;float minute,light; };
constexpr Place views[]={
    {L"bread",L"蜂蜜パンの店・足もと",5,.39f},
    {L"kitchen",L"食堂・磨かれた石",5,.49f},
    {L"forge",L"鍛冶場・剥がれた塗膜",5,.39f},
    {L"grip",L"白猫喫茶・真鍮の取っ手",5,.42f},
    {L"salt",L"銅の雨樋・留め具",5,.50f},
    {L"mouth",L"銅の雨樋・降る前",5,.56f},
    {L"flow",L"銅の雨樋・雨の中",25,.56f},
    {L"ring",L"銅の雨樋・雨上がり",47,.56f},
    {L"stones",L"石畳・晴れ間",5,.48f},
    {L"washed",L"石畳・通り雨の後",47,.48f},
    {L"evening",L"石畳・窓明かり",47,.86f},
    {L"front",L"帰り道のパン屋",47,.81f},
    {L"silversmith",L"星の計器店・木目",5,.48f},
    {L"kick",L"食堂・蹴板",5,.74f},
    {L"flowers",L"花屋の軒先",36,.72f},
    {L"street",L"商店街の夕方",47,.81f}
};
constexpr int count=int(std::size(views));
inline Camera lens(int i){
    using namespace city;
    auto front=[](int id,V eye,V target,float fov,int edge=0){
        auto& b=heroFront[id];float u=edge?edge*(.5f*b.width-.176f):-.328f*b.width;
        auto pt=[&](V q){return b.pt(u+q.x,q.y,q.z);};
        return Camera{pt(eye),pt(target),fov};
    };
    switch(i){
    case 0:return front(Bakery,{.964f,.71f,2.24f},{-.034f,.36f,.391f},35);
    case 1:return front(Kitchen,{-.86f,.52f,1.76f},{.133f,.179f,.564f},32);
    case 2:return front(Smith,{.64f,.85f,1.91f},{.15f,.379f,.35f},36);
    case 3:return front(MilkCafe,{.227f,1.277f,1.01f},{.452f,1.143f,.281f},35);
    case 4:return front(Bakery,{.499f,.652f,1.27f},{.016f,.469f,.54f},34,-1);
    case 5:case 6:case 7:return front(Bakery,{.55f,.365f,1.79f},{.025f,.168f,.803f},36,-1);
    case 8:case 9:case 10:return front(Bakery,{1.26f,.695f,2.35f},{.141f,.025f,1.18f},30,-1);
    case 11:return front(Bakery,{1.16f,1.45f,4.41f},{.44f,1.164f,.43f},49);
    case 12:return front(Orrery,{.74f,.81f,1.45f},{.189f,.563f,.295f},41);
    case 13:return front(Kitchen,{.48f,.47f,1.09f},{-.134f,.253f,.35f},28);
    case 14:return front(Flowers,{.82f,.748f,2.67f},{.03f,.179f,.893f},38,-1);
    default:return rain::look(0);
    }
}
inline rain::Take shot(int i){
    return {1450,100,views[i].minute,views[i].minute,views[i].light,lens(i),true,true};
}
inline void book(int w,int spp,const std::filesystem::path& dir,bool both){
    avenue::output(w,spp,dir);
    for(int i=0;i<count;i++){
        auto t=shot(i);daybook::prepare(t);
        auto p=dir/views[i].name;t.write(p.replace_extension(L".rain"));
        for(int state=both?0:1;state<=1;state++){
            loom::useStreetPigments(state!=0);
            auto path=dir/(std::wstring(state?L"":L"base_")+views[i].name+L".png");
            shoot(t.camera,w,w*9/16,spp,t.dusk,t.time,path.wstring());
        }
        if(!loom::marketReport(i))throw std::runtime_error("Missing street textures");
    }
}
inline void movie(int w,int spp,const std::filesystem::path& dir){
    avenue::output(w,spp,dir);
    int index=0;
    for(int i:{0,6,9,11}){
        auto t=shot(i);daybook::prepare(t);
        auto& b=city::heroFront[city::Bakery];
        for(int j=0;j<72;j++){
            auto c=t.camera;
            float dt=j/24.f,u=j/71.f;
            V delta=city::rightOf(b.f)*((u*u*(3-2*u)-.5f)*(i==11?.71f:i==6?.087f:.29f));
            c.eye+=delta;c.look+=delta*.43f;
            shoot(c,w,w*9/16,spp,t.dusk,t.time+dt,(dir/(std::to_wstring(index++)+L".png")).wstring());
        }
    }
}
inline void check(const std::filesystem::path& dir){
    constexpr int w=960,h=540,n=21;
    avenue::output(w,4,dir);
    std::vector<unsigned> frame(w*h),ref(w*h);
    int shops=0,pipes=0;
    for(auto& a:city::properties)if(a.trade>=0){shops++;pipes+=a.leaders;}
    printf("MARKETCHECK %d shops %d leaders\n",shops,pipes);
    if(shops!=154||pipes!=43)throw std::runtime_error("Street address data");
    for(int id:{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15}){
        auto t=shot(id);daybook::prepare(t);
        double timings[2][n];
        int changed=0;
        for(int j=-4;j<n;j++)for(int pass=0;pass<2;pass++){
            int k=(j+4+pass)%2;
            loom::useStreetPigments(k!=0);
            auto start=steady_clock::now();
            draw(t.camera,w,h,t.dusk,t.time+(j+4)/24.f,0,true,(k?frame:ref).data());
            if(j>=0)timings[k][j]=millis(start);
            if(j==0&&pass==1)for(int l=0;l<w*h;l++)changed+=frame[l]!=ref[l];
        }
        for(auto& row:timings)std::sort(row,row+n);
        printf("MARKETCOST %d pixels %d preview median %.3f %.3f p95 %.3f %.3f ms\n",
             id,changed,timings[0][10],timings[1][10],timings[0][19],timings[1][19]);
        if(!changed)throw std::runtime_error("Unpainted view");
    }
    loom::useStreetPigments(true);
    auto t=shot(5);daybook::prepare(t);
    std::vector<Camera> places={t.camera};
    auto& b=city::heroFront[city::Bakery];
    for(float d:{5.f,11.f,14.f,18.f,23.f,29.f,40.f,68.f}){
        auto c=t.camera;c.eye=c.look+unit(b.f*.49f+up())*d;places.push_back(c);
    }
    places.push_back(folio::photo(12).camera);
    places.push_back(folio::photo(9).camera);
    places.push_back(t.camera);
    for(int pass=0;pass<2;pass++){
        loom::clothBudget(pass!=0,true);
        size_t nearSize=0,farSize=0;
        for(int i=0;i<int(places.size());i++){
            auto name=dir/(std::wstring(pass?L"full_":L"auto_")+std::to_wstring(i)+L".png");
            shoot(places[i],w,h,4,t.dusk,t.time,name.wstring());
            auto bytes=loom::marketReport(i);
            if(i==0)nearSize=bytes;
            if(i==9)farSize=bytes;
            if(i==11&&nearSize!=bytes)throw std::runtime_error("Failed to restore street detail");
        }
        if(!farSize||(pass?nearSize!=farSize:nearSize<farSize*60))throw std::runtime_error("Market residency");
    }
    loom::clothBudget(false,true);
    printf("MARKETCHECK PASS\n");
}
}
