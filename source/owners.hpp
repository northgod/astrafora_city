#pragma once
// Art direction for this city. "Use" is traffic, "care" routine repainting,
// "age" the amount of underlying wear. None is a canonical date or biography.
struct Steward {float traffic,care,age;};
constexpr Steward mainShops[Trades]={
    {.91f,.87f,.88f}, // Bakery
    {.94f,.94f,.78f}, // MilkCafe
    {.64f,.26f,.96f}, // Smith
    {.66f,.97f,.86f}, // Guild
    {1.f,.79f,.99f},  // Kitchen
    {.46f,.52f,.91f}, // Bindery
    {.61f,.90f,.68f}, // Remedies
    {.73f,.81f,.66f}, // Flowers
    {.32f,.64f,.94f}  // Orrery
};
constexpr Steward quayHomes[9]={
    {.55f,.83f,.71f},{.29f,.95f,.88f},{.26f,.105f,.98f},
    {.38f,.62f,.73f},{.34f,.94f,.79f},{.12f,.24f,.92f},
    {.17f,.56f,.81f},{.21f,.78f,.63f},{.32f,.32f,.84f}
};
inline std::vector<Upkeep> properties;
inline int wharfLots[9]{},shopLots[Trades]{};
inline int keepAddress(V p,V f,float w,float h,float depth,int trade,int hero,int quay,bool noble=false){
    unsigned key=scramble(unsigned(int(floorf(p.x*11)))*15823u+unsigned(int(floorf(p.z*13)))*1723u);
    // Separate hash streams, so a new lot or a different build order never
    // changes the old streets. The city's layout RNG is untouched.
    auto draw=[&](unsigned salt){return float(scramble(key+salt)>>8)*5.96046448e-8f;};
    float lots=draw(17),care=draw(18),use=draw(19),age=draw(20);
    Steward s={.13f+.39f*use,.072f+.90f*care,.48f+.51f*age};
    if(noble)s.care=.53f+.46f*care;
    if(trade>=0){
        bool dining=trade==Kitchen||trade==MilkCafe||trade==Bakery;
        bool workshop=trade==Smith||trade==Bindery||trade==Orrery;
        s={dining?.81f+.18f*use:.31f+.48f*use,workshop?.16f+.77f*care:.66f+.33f*care,.63f+.36f*age};
    }
    int id=int(properties.size());
    if(hero>=0){s=mainShops[hero];shopLots[hero]=id;}
    if(quay>=0){s=quayHomes[quay];wharfLots[quay]=id;}
    properties.push_back({p,f,w,h,depth,s.traffic,s.care,s.age,lots,trade});
    return id;
}
inline void reportHomes(){
    int shop=0,home=0,outer=0,tended=0,overdue=0;
    for(auto& d:properties){
        if(d.trade==-2){++outer;continue;}
        if(d.trade<0)++home;else ++shop;
        if(d.care>.75f)++tended;
        if(d.care<.3f)++overdue;
    }
    printf("PROPERTIES %zu total / %d shops / %d houses / %d massing / near care high %d low %d\n",
        properties.size(),shop,home,outer,tended,overdue);
}
