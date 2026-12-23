#pragma once
namespace craft {
constexpr pavement::Place views[]={
    {L"orbit",L"星の計器店・空の映る窓",5,0.38f},
    {L"luminous",L"星の計器店・灯を入れる",5,0.82f},
    {L"ember",L"鍛冶場・火から咲く薔薇",5,0.84f},
    {L"water",L"商工会・水の大窓",5,0.79f},
    {L"stitch",L"白猫喫茶・窓辺の糸",5,0.58f},
    {L"shower",L"白猫喫茶・通り雨",25,0.58f},
    {L"quiet",L"白猫喫茶・雨のあと",47,0.58f},
    {L"milk",L"白猫喫茶・こての跡",5,0.4f},
    {L"salt",L"鍛冶場・窓の下",5,0.51f},
    {L"minerals",L"運河の家・雨垂れ",25,0.41f},
    {L"patch",L"パン屋・塗り直したところ",5,0.44f},
    {L"stack",L"パン屋・煙突の口",5,0.38f},
    {L"scales",L"運河の屋根・魚鱗葺き",5,0.49f},
    {L"berth",L"繋ぎ場・船を待つ板",5,0.5f},
    {L"ledge",L"石積みの水際",5,0.61f},
    {L"honey",L"蜂蜜パンの店・蜜の瓶",5,0.54f},
    {L"bindings",L"製本屋・新しい表紙",5,0.5f},
    {L"papers",L"商工会・水門の図",5,0.56f},
    {L"brass",L"星の計器店・真鍮の輪",5,0.51f},
    {L"gold",L"星の計器店・月の巡り",5,0.54f},
    {L"lane",L"雨上がりの通学路",47,0.71f}
};
constexpr int count=int(std::size(views));
inline Camera lens(int i){
    using namespace city;
    auto at=[](const Upkeep& h,V e,V l,float fov){
        auto pt=[&](V v){return h.p+rightOf(h.f)*v.x+up(v.y)+h.f*v.z;};
        return Camera{pt(e),pt(l),fov};
    };
    auto shop=[&](int id,V eye,V l,float fov){return at(properties[shopLots[id]],eye,l,fov);};
    auto wharf=[&](int id,V eye,V l,float fov){return at(properties[wharfLots[id]],eye,l,fov);};
    switch(i){
    case 0:case 1:return shop(Orrery,{3.07f,4.96f,3.33f},{3.723f,5.01f,.34f},38);
    case 2:return shop(Smith,{4.48f,4.69f,3.36f},{3.86f,5.02f,.34f},37);
    case 3:return shop(Guild,{-4.42f,4.76f,3.32f},{-3.85f,5.f,.34f},39);
    case 4:case 5:case 6:return shop(MilkCafe,{3.29f,5.36f,1.72f},{3.71f,5.53f,.342f},30);
    case 7:return shop(MilkCafe,{-2.34f,4.98f,1.49f},{-1.978f,5.23f,.236f},39);
    case 8:return shop(Smith,{-2.74f,4.341f,1.82f},{-3.05f,4.066f,.236f},38);
    case 9:return wharf(2,{-2.054f,4.39f,1.673f},{-1.983f,4.04f,.19f},32);
    case 10:return shop(Bakery,{.472f,5.02f,1.53f},{.36f,5.038f,.22f},35);
    case 11:{
        auto& h=properties[shopLots[Bakery]];V top=honeyShop.flue.at();
        return Camera{top+rightOf(h.f)*1.08f+h.f*2.34f+up(.58f),top-up(.545f),36};
    }
    case 12:{
        auto& h=properties[wharfLots[2]];float y=h.height+.00058f*h.pitchMM;
        return wharf(2,{3.091f,y+1.79f,.766f},{1.52f,y,-.952f},34);
    }
    case 13:return wharf(0,{-2.74f,.882f,2.916f},{-2.16f,.021f,1.049f},39);
    case 14:return wharf(2,{1.66f,.06f,1.48f},{1.08f,-.235f,.15f},34);
    case 15:return shop(Bakery,{.88f,1.478f,.984f},{.746f,1.433f,.521f},28);
    case 16:
        if(bookshop::enabled())return shop(Bindery,{1.66f,1.597f,2.224f},{1.884f,1.163f,.898f},36);
        return shop(Bindery,{.455f,2.143f,1.718f},{.080f,1.062f,1.361f},46);
    case 17:return shop(Guild,{2.476f,1.868f,2.873f},{2.741f,1.71f,.69f},47);
    case 18:return shop(Orrery,{1.97f,1.952f,2.716f},{1.625f,1.911f,1.288f},36);
    case 19:return shop(Orrery,{.736f,.464f,3.02f},{.705f,.435f,1.761f},37);
    default:return shop(Orrery,{.137f,3.416f,6.58f},{2.72f,4.37f,.365f},45);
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
            loom::useGuild(state!=0);
            auto path=dir/(std::wstring(state?L"":L"base_")+views[i].name+L".png");
            shoot(t.camera,w,w*9/16,spp,t.dusk,t.time,path.wstring());
        }
        if(!loom::guildReport(i))throw std::runtime_error("Missing craft textures");
    }
}
inline void movie(int w,int spp,const std::filesystem::path& dir){
    avenue::output(w,spp,dir);
    int index=0;
    for(int i:{9,5,16,1}){
        auto t=shot(i);daybook::prepare(t);
        auto& b=city::heroFront[i==1?city::Orrery:i==5?city::MilkCafe:i==16?city::Bindery:city::Bakery];
        for(int j=0;j<72;j++){
            auto c=t.camera;
            float dt=j/24.f,u=j/71.f;
            V delta=(i==9?city::rightOf(city::properties[city::wharfLots[2]].f):city::rightOf(b.f))*((u*u*(3-2*u)-.5f)*(i==1?.72f:i==5?.11f:.29f));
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
    printf("CRAFTCHECK %d shops %d leaders\n",shops,pipes);
    if(shops!=154||pipes!=43)throw std::runtime_error("Street address data");
    for(int id=0;id<count;id++){
        auto t=shot(id);daybook::prepare(t);
        double timings[2][n];
        int changed=0;
        for(int j=-4;j<n;j++)for(int pass=0;pass<2;pass++){
            int k=(j+4+pass)%2;
            loom::useGuild(k!=0);
            auto start=steady_clock::now();
            draw(t.camera,w,h,t.dusk,t.time+(j+4)/24.f,0,true,(k?frame:ref).data());
            if(j>=0)timings[k][j]=millis(start);
            if(j==0&&pass==1)for(int l=0;l<w*h;l++)changed+=frame[l]!=ref[l];
        }
        for(auto& row:timings)std::sort(row,row+n);
        printf("CRAFTCOST %d pixels %d preview median %.3f %.3f p95 %.3f %.3f ms\n",
             id,changed,timings[0][10],timings[1][10],timings[0][19],timings[1][19]);
        if(!changed)throw std::runtime_error("Unpainted view");
    }
    loom::useGuild(true);
    auto t=shot(1);daybook::prepare(t);
    std::vector<Camera> places={t.camera};
    auto& b=city::heroFront[city::Orrery];
    for(float d:{5.f,11.f,14.f,18.f,23.f,29.f,40.f,68.f}){
        auto c=t.camera;c.eye=c.look+unit(b.f*.49f+up())*d;places.push_back(c);
    }
    places.push_back(folio::photo(12).camera);
    places.push_back(folio::photo(9).camera);
    places.push_back(t.camera);
    // Exercise a direct jump to every individual texture group as well.
    for(int j=0;j<count;j++)places.push_back(lens(j));
    for(int pass=0;pass<2;pass++){
        loom::clothBudget(pass!=0,true);
        size_t nearSize=0,farSize=0;
        for(int i=0;i<int(places.size());i++){
            auto name=dir/(std::wstring(pass?L"full_":L"auto_")+std::to_wstring(i)+L".png");
            shoot(places[i],w,h,4,t.dusk,t.time,name.wstring());
            auto bytes=loom::guildReport(i);
            if(i==0)nearSize=bytes;
            if(i==9)farSize=bytes;
            if(i==11&&nearSize!=bytes)throw std::runtime_error("Failed to restore craft detail");
        }
        if(!farSize||(pass?nearSize!=farSize:nearSize<farSize*12))throw std::runtime_error("Craft residency");
    }
    loom::clothBudget(false,true);
    printf("CRAFTCHECK PASS\n");
}
}
