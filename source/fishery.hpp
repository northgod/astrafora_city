#pragma once
// Included in city::riverbed after the monthly sediment/weather ledger.
// Water moves downstream. Displaced fish may move against it, never their mud.
namespace fishery {
using namespace backwater;
using Shoal=std::array<int,loom::fishCount>;
struct Water {
    float detritus=0,cloud=0,upper=1,lower=1;
};
struct Habitat {
    float flushing,substrate,cover,stir;
};
struct Sample {
    Water water;
    std::array<float,loom::fishCount> use{};
    Shoal present{},caught{};
};
using Transect=std::array<Sample,reaches>;
inline std::vector<Transect> logbook;
inline std::array<Shoal,reaches> capacity{};
inline int rankInShoal[stock];
// Relative oxygen reserve, NOT mg/L. The upper layer exchanges with moving
// water. Decomposition draws first on the poorly flushed bottom layer.
// A dredging plume scatters light even as the organic stock is removed.
inline Water exchange(Water old,Water incoming,Habitat h,const Weather& w){
    Water a;
    float flow=sat(h.flushing+.12f*w.runoff);
    float warmth=sat((w.heat-.5f)*2);
    float decay=.052f+.068f*warmth+.054f*flow;
    float retained=old.detritus*(1-.86f*h.stir);
    float litter=h.substrate*(.103f+.028f*sat(w.runoff)+.025f*h.cover);
    a.detritus=sat(retained*(1-decay)+litter*(1-retained*.35f));
    float plume=.62f*h.stir+.13f*sat(w.runoff)+.20f*sat(w.scour*5);
    a.cloud=sat(.26f*old.cloud+.21f*incoming.cloud+plume+
                (.12f+.31f*(1-flow))*h.substrate+.086f*a.detritus);
    float demand=(.75f+.44f*warmth)*a.detritus;
    float air=1-.135f*warmth;
    float mixed=incoming.upper+(air-incoming.upper)*flow;
    a.upper=sat(.18f*old.upper+.82f*mixed-.21f*demand*(1-.81f*flow));
    float bottom=a.upper-(.68f*demand+.17f*h.substrate)*(1-.84f*flow);
    a.lower=fminf(a.upper,sat(.25f*old.lower+.75f*bottom));
    return a;
}
// Species-specific limits are art direction for this reach, not field
// tolerances. A slowly returning shoal remembers the disturbance for months.
inline void inhabit(Sample& s,Habitat h,bool initial){
    auto a=s.water;
    float clear=1-smooth(.17f,.92f,a.cloud);
    float clean=1-smooth(.12f,.91f,h.substrate);
    float oxygen=.55f*a.lower+.45f*a.upper;
    float edible=sat(.26f+h.cover+.55f*a.detritus);
    float suitable[]={
        smooth(.54f,.88f,oxygen)*(.45f+.55f*clear)*(.70f+.30f*h.flushing),
        smooth(.20f,.70f,a.upper)*(.64f+.36f*edible),
        smooth(.34f,.78f,oxygen)*(.45f+.55f*clear)*(.61f+.39f*h.cover),
        smooth(.32f,.75f,a.lower)*clean
    };
    for(int k=0;k<loom::fishCount;k++){
        float target=suitable[k]*(1-.92f*h.stir);
        float rate=initial?1:target<s.use[k]?.81f:.239f;
        s.use[k]+=rate*(target-s.use[k]);
    }
}
// Fixed bait, one opportunity per cast. Apportion the expected catch and
// misses together. This avoids dice noise when comparing the same spot.
constexpr int casts=12;
inline bool raised=false;
inline float retreat(const Water& a){return smooth(.81f,.19f,a.lower);}
inline int total(const Shoal& shoal){
    int n=0;for(int c:shoal)n+=c;return n;
}
inline int catchTotal(const Sample& s){
    return total(s.caught);
}
inline Shoal tryLine(const Sample& s,bool shallow=false){
    float attraction[]={1.46f,.56f,.92f,.83f};
    float weight[loom::fishCount+1]={};
    // At sparse sites most casts miss. Fish above the depleted bottom still
    // forage, though the bottom rig intercepts fewer of the higher shoal.
    float sum=9.f;
    weight[loom::fishCount]=sum;
    for(int k=0;k<loom::fishCount;k++){
        auto a=s.water;
        float active=k==Gudgeon?a.lower:k==Roach?.48f*a.upper+.52f*a.lower:(a.upper+a.lower)*.5f;
        if(shallow){
            // Identical effort. A raised bait misses bottom feeders but
            // intersects more of the same shoal that moved off the mud.
            float up=retreat(a);
            active=a.upper*(k==Gudgeon?0:k==Roach?.93f+1.36f*up:k==Perch?.64f+.46f*up:.82f);
        }
        weight[k]=s.present[k]*attraction[k]*active*(1-(k==Perch?.65f:.28f)*a.cloud);
        sum+=weight[k];
    }
    int count[loom::fishCount+1]{},remaining=casts;
    for(int k=0;k<=loom::fishCount;k++){
        float quota=casts*weight[k]/sum;
        count[k]=int(quota);
        weight[k]=quota-count[k];remaining-=count[k];
    }
    while(remaining-->0){
        int best=0;
        for(int k=1;k<=loom::fishCount;k++)if(weight[k]>weight[best])best=k;
        count[best]++;weight[best]=-1;
    }
    return {count[Trout],count[Roach],count[Perch],count[Gudgeon]};
}
inline Shoal trial(const Sample& s){return raised?tryLine(s,true):s.caught;}
// The leat draws from ABOVE the weir. Only the right bank of the basin
// receives the return. Its mixing fraction uses a local reference flow,
// not the discharge of the entire river.
inline Water confluence(Water old,Water pond,Water source,Habitat h,const Weather& w,float opening){
    float diverted=mills::discharge(opening);
    float fraction=diverted/(diverted+.56f+.31f*w.runoff);
    Water inlet{};
    inlet.upper=pond.upper+fraction*(source.upper-pond.upper);
    inlet.cloud=pond.cloud+fraction*(source.cloud-pond.cloud);
    return exchange(old,inlet,h,w);
}
inline Transect sample(Transect previous,const Month& bed,const Weather& w,bool worked,bool initial,float opening){
    // Apply the three measured stores to their own reaches. Mud & long
    // residence, more than clean sand, make the settling lane retain litter.
    float bank=sat(bed.fill.x/.31f);
    float fines=sat(.31f*bed.fill.y+1.59f*float(bed.mud)+.55f*bed.organic);
    Habitat section[reaches]={
        {.96f,.11f*bank,1,0},
        {.68f,.64f*bank,.61f,0},
        {.43f,.94f*bank,.44f,worked?.57f:0},
        {.13f,fines,.18f+.82f*bed.cover,worked?1.f:0},
        {.13f+.73f*opening,fines*(1-.81f*opening),.54f,0}
    };
    Water inlet{};
    for(int r=Gate;r<reaches;r++){
        Sample& s=previous[r];
        auto h=section[r];
        if(initial)s.water=Water{};
        else if(r==Outfall)
            s.water=confluence(s.water,previous[Basin].water,previous[Gate].water,h,w,opening);
        else s.water=exchange(s.water,inlet,h,w);
        inlet=s.water;
        inhabit(s,h,initial);
        for(int k=0;k<loom::fishCount;k++){
            s.present[k]=int(.5f+capacity[r][k]*s.use[k]);
        }
    }
    // The permanent gate shoal shelters behind the piles. Refuge slots on
    // its outer face can fill only when corresponding lower lies fall vacant.
    auto& atGate=previous[Gate];
    for(int k:{Trout,Gudgeon}){
        int lost=0;
        for(int r=Bend;r<=Basin;r++)lost+=capacity[r][k]-previous[r].present[k];
        int spaces=k==Trout?1:3;
        int moved=std::min(spaces,lost/3);
        atGate.present[k]=std::min(capacity[Gate][k]-spaces,atGate.present[k])+moved;
    }
    for(auto& s:previous)s.caught=tryLine(s);
    return previous;
}
inline void compile(const Seasons& weather){
    capacity={};
    for(int i=0;i<stock;i++){
        auto a=schools[i];
        rankInShoal[i]=capacity[a.reach][a.species]++;
    }
    logbook.resize(history.size());
    for(int base:{0,span}){
        Transect row{};
        for(int m=0;m<=limit;m++){
            auto& s=history[base+m];
            auto& w=weather[m?(m-1)%weather.size():0];
            row=sample(row,s,w,m&&s.last==m,m==0,mills::bare?0.f:mills::opening);
            logbook[base+m]=row;
        }
    }
}
// Read a narrow envelope around the nose and tail on the actual moving
// facets. Apply to all seven links together, only when changing months.
inline float floorOf(const backwater::Station& a,V fill){
    float high=-10;
    for(float t:{-.045f,a.size*.5f,a.size+.035f})for(float v:{-.10f,0.f,.10f}){
        float c=cosf(a.yaw),s=sinf(a.yaw);
        Lead lead;
        if(!survey({a.x+c*t-s*v,0,a.z+s*t+c*v},lead))
            throw std::runtime_error("Lost river fish station");
        high=fmaxf(high,lead.level(fill));
    }
    return high;
}
inline float pullFor(const Sample& gate){
    auto c=trial(gate);
    return .69f+.31f*sat(.32f*c[Trout]+.12f*c[Roach]+.13f*c[Perch]+.03f*c[Gudgeon]);
}
inline void changeDepth(){
    raised=!raised;
    // The rig does not affect the water, fish, or positions of the leaves.
    float pull=pullFor(logbook.at(page.load())[Gate]);
    if(pull==angling::pull)return;
    angling::pull=pull;
    if(street)bindCork(pull);
}
inline void place(int pageNo){
    auto& row=logbook[pageNo];
    for(int i=0;i<stock;i++){
        auto& a=schools[i];
        auto& s=row[a.reach];
        auto& lie=lies[i];
        lie={0,rankInShoal[i]>=s.present[a.species]};
        if(a.reach==Gate)continue;
        float top=backwater::level(a.x,a.z),home=backwater::start(i).y;
        float bottom=floorOf(a,history[pageNo].fill);
        float avoid=retreat(s.water);
        float lift=(a.species==Roach?.57f:.27f)*avoid;
        float y=a.species==Gudgeon?bottom+a.depth:fmaxf(home+lift,bottom+.17f);
        lie.rise=fminf(top-.19f,y)-home;
    }
    angling::pull=pullFor(row[Gate]);
}
inline int nearest(V p){
    if(fabsf(p.x-riverLife::outletX)<12&&p.z< -4)return Outfall;
    return p.x<50?Gate:p.x<156?Bend:p.x<247?Fan:Basin;
}
inline constexpr const wchar_t* names[]={L"釣り座",L"曲がり",L"流入口",L"沈砂池",L"右岸の合流点"};
inline std::wstring reading(V eye){
    int r=nearest(local(eye));
    auto& s=logbook[page.load()][r];
    auto& w=s.water;
    auto& n=s.present;
    wchar_t line[164];
    std::wstring place=names[r];
    if(r==Outfall&&!mills::bare)place+=L" 分水"+std::to_wstring(int(mills::opening*100+.5f))+L"%";
    swprintf_s(line,L"  %s　酸素指数 上 %.0f / 底 %.0f　濁り %.0f　有機物 %.0f　｜　魚影　鱒 %d　ローチ %d　パーチ %d　ガジョン %d",
               place.c_str(),100*w.upper,100*w.lower,100*w.cloud,100*w.detritus,n[0],n[1],n[2],n[3]);
    return line;
}
inline std::wstring diary(V eye){
    int r=nearest(local(eye));
    int index=page.load();
    auto& s=logbook[index][r];
    auto c=trial(s);
    bool annual=index%span>=12;
    auto last=trial(logbook[annual?index-12:index][r]);
    auto& pond=logbook[index][Basin];
    auto note=history[index].works&&history[index].last==index%span&&(r==Fan||r==Basin)?L"舟が出た。砂が落ち着くのを待とう。":
              raised&&c[Roach]>s.caught[Roach]&&s.water.lower<.4f?L"浅くしたら、銀色の連中が掛かった。":
              r==Outfall&&c[Trout]&&!trial(pond)[Trout]?L"池では来なかった鱒が、ここで引いた。":
              r==Outfall&&mills::opening==0&&!mills::bare?L"今日は水車も、ここの流れも静かだ。":
              r==Basin&&!raised&&!c[Gudgeon]&&logbook[index][Outfall].caught[Gudgeon]?L"右岸の戻り水では掛かったのに。":
              last[Gudgeon]&&!c[Gudgeon]?L"去年は底でも掛かったんだが。":
              !last[Gudgeon]&&c[Gudgeon]?L"ひげの連中がまた掛かる。":
              r==Gate&&s.present[Trout]>1?L"落ち込みに、もう一尾いる。":
              r==Gate&&s.present[Gudgeon]>6?L"この頃、堰の砂利にひげの連中が多い。":
              !c[Trout]&&last[Trout]?L"去年と同じ筋に流しても、鱒は来ない。":
              raised&&c[Roach]?L"浮きの下で、銀の腹が返った。":
              raised?L"少し深くして、もう一度。":
              !s.present[Gudgeon]&&s.water.lower<.4f?L"底に当たりがない。少し浅くしてみよう。":
              !s.present[Gudgeon]?L"砂利を探るひげが見えない。":
              !c[Trout]&&c[Gudgeon]?L"底を引くと、ひげのある小さなやつ。":
              c[Trout]?L"流れの際で、ぐんと引いた。":L"今月も、ここで竿を出した。";
    wchar_t line[164];
    std::wstring comparison=annual?L"（前年同月 "+std::to_wstring(total(last))+L"尾）":L"";
    swprintf_s(line,L"  %s　%d投 %d尾%s　鱒 %d　ローチ %d　パーチ %d　ガジョン %d　　%s",
               raised?L"浅く探る":L"底を探る",casts,total(c),comparison.c_str(),c[0],c[1],c[2],c[3],note);
    return line;
}
}
