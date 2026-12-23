// Small team of resting draught horses. Local front is -z. The forelegs
// end at the carpus, the hind legs at a separate hock and fetlock. In the
// yard each hoof has its own ground sample. Inside there is a level bed.
struct ChestSection {V c;float rx,ry;};
void loft(V x,V y,std::initializer_list<ChestSection> sections,Paint c,int n=12){
    auto first=sections.begin(),last=sections.end()-1;
    auto section=[&](const ChestSection& sec,int i){
        float t=tau*i/n;
        return sec.c+x*(sec.rx*cosf(t))+y*(sec.ry*sinf(t));
    };
    for(auto u=first;u<last;u++)for(int i=0;i<n;i++){
        V p=section(*u,i),q=section(*u,i+1),r=section(u[1],i+1),s=section(u[1],i);
        quad(p,q,r,s,c);
        if(u==first)tri(u->c,q,p,c);
        if(u+1==last)tri(last->c,s,r,c);
    }
}
void roundel(V p,V r,Paint c,int n=8){
    loft(side(),along(),{{p-up(r.y*.97f),r.x*.28f,r.z*.28f},
        {p-up(r.y*.63f),r.x*.82f,r.z*.82f},{p,r.x,r.z},
        {p+up(r.y*.63f),r.x*.82f,r.z*.82f},{p+up(r.y*.97f),r.x*.28f,r.z*.28f}},c,n);
}
void draught(V foot,int dye,bool drink=false){
    const unsigned coats[]={0x994427,0xd2c9b8,0x613428,0xb46a35};
    Paint coat(coats[dye],ShortFur),mane(dye==3?0xF2CB8D:dye==1?0x544c49:0x2c1e20,ShortFur),
        toe(0x352727),sock(0xf0dfbf,ShortFur),nose(dye==1?0x867975:0x472e2a,ShortFur),
        leather(0x683721,Wood),eye(0x140f16);
    auto at=[&](float y,float z){return foot+V(0,y,z);};
    loft(side(),up(),{{at(1.19f,-.948f),.108f,.152f},{at(1.22f,-.87f),.28f,.303f},
        {at(1.246f,-.657f),.364f,.417f},{at(1.209f,-.405f),.371f,.429f},
        {at(1.153f,-.113f),.402f,.416f},{at(1.177f,.194f),.386f,.381f},
        {at(1.265f,.454f),.368f,.324f},{at(1.304f,.689f),.409f,.366f},
        {at(1.265f,.867f),.377f,.322f},{at(1.178f,1.052f),.21f,.193f},
        {at(1.17f,1.08f),.068f,.094f}},coat,16);
    for(float s:{-1.f,1.f})for(int back:{0,1}){
        float shift=(back?.092f:-.076f)*s;
        V root=foot+side(s*.218f);
        auto leg=[&](float y,float z){return root+V(0,y,z);};
        V knee=leg(.513f,(back?.839f:-.659f)+shift*.44f),pastern=leg(.214f,(back?.709f:-.62f)+shift);
        V shoe=leg(0,(back?.646f:-.677f)+shift);
        if(drink)shoe.y+=on(a.w(shoe)).y-a.o.y;
        pastern.y=shoe.y+.211f;
        if(back)loft(side(),along(),{{leg(1.486f,.681f),.124f,.148f},
            {leg(1.201f,.708f),.194f,.323f},{leg(.919f,.62f),.163f,.236f},
            {leg(.771f,.595f),.121f,.144f},{knee+up(.06f),.072f,.108f},{knee,.067f,.083f}},coat,10);
        else loft(side(),along(),{{leg(1.435f,-.623f),.128f,.182f},
            {leg(1.236f,-.62f),.166f,.234f},{leg(.943f,-.514f),.127f,.17f},
            {leg(.794f,-.555f),.107f,.126f},{knee,.065f,.076f}},coat,10);
        auto socks=dye==1||s*(back?1:-1)>0?sock:mane;
        roundel(knee,{.077f,.096f,.097f},coat,7);
        pin(knee,pastern,.065f,mane,9,.047f);
        pin(mix(knee,pastern,.508f),pastern,.055f,socks,9,.094f);
        pin(pastern+up(.021f),shoe+up(.073f),.083f,socks,9,.102f);
        pin(shoe,shoe+up(.123f)+along(.033f),.116f,toe,10,.09f);
        pin(shoe,shoe+up(.019f),.121f,iron,10);
    }
    V tail=at(1.488f,.947f);
    loft(side(),along(),{{tail,.07f,.07f},{at(1.28f,1.121f),.093f,.087f},
        {at(.878f,1.137f),.109f,.123f},{at(.409f,1.226f),.162f,.109f},
        {at(.221f,1.227f),.126f,.084f}},mane,10);
    for(int i=-2;i<=2;i++)pin(at(.71f,1.219f)+side(.049f*i),
        at(.161f+.024f*((i+3)%3),1.272f)+side(.057f*i),.037f,mane*.78f,5,.009f);
    V poll=drink?at(1.304f,-1.455f):at(2.04f+.018f*dye,-1.153f);
    V crest=drink?at(1.57f,-1.05f):at(1.965f,-.891f);
    // Cross sections normal to the neck, from withers to ears.
    V alongNeck=unit(poll-at(1.314f,-.67f)),rear={0,-alongNeck.z,alongNeck.y};
    V middle=drink?at(1.341f,-1.04f):at(1.7f,-.9f);
    loft(side(),rear,{{at(1.31f,-.59f),.312f,.377f},{middle,.244f,.3f},
        {mix(middle,poll,.59f),.168f,.209f},{poll,.116f,.125f}},coat,13);
    V line[]={at(1.642f,-.417f),at(1.694f,-.681f),crest+rear*.096f,poll+rear*.116f,poll+up(.096f)};
    for(int j=0;j<4;j++){
        pin(line[j],line[j+1],.089f,mane,9,.084f);
        for(int i=0;i<5;i++){
            V u=mix(line[j],line[j+1],i*.2f);
            float width=j<2?.215f:.151f;
            V tip=u-rear*(.123f+.021f*(i%3))+side(width)-up(.081f);
            // Let each lock fall over the crest rather than cutting through it.
            V fold=mix(u,tip,.48f)+side(.061f)+rear*.046f;
            pin(u,fold,.048f,mane,6,.041f);
            pin(fold,tip,.041f,mane*(.83f+.081f*(i%3)),6,.007f);
        }
    }
    V down=drink?V(0,-.971f,-.239f):V(0,-.8f,-.6f);
    V noseward(0,-down.z,down.y);
    auto head=[&](float y,float z,float x=0.f){return poll+down*y+noseward*z+side(x);};
    loft(side(),noseward,{{head(-.092f,.028f),.099f,.103f},{head(.015f,.037f),.159f,.18f},
        {head(.145f,.029f),.176f,.2f},{head(.248f,.073f),.142f,.16f},
        {head(.412f,.118f),.097f,.107f},{head(.5f,.124f),.104f,.112f}},coat,13);
    loft(side(),noseward,{{head(.468f,.124f),.096f,.107f},{head(.553f,.116f),.117f,.135f},
        {head(.634f,.124f),.087f,.09f}},nose,12);
    for(float s:{-1.f,1.f}){
        V ear=head(-.073f,.01f,.082f*s);
        V tip=ear+V(.066f*s,.179f,-.019f);
        pin(ear,tip,.06f,coat,8,.018f);
        pin(ear-along(.041f),tip-along(.014f),.028f,nose,6,.005f);
        V pupil=head(.128f,.138f,.145f*s);
        roundel(pupil,{.026f,.024f,.038f},eye);
        roundel(pupil+side(.021f*s)+V(0,.01f,-.009f),V(.007f),salt,6);
        roundel(head(.542f,.194f,.085f*s),{.023f,.034f,.024f},eye);
        V buckle=head(.417f,.139f,.116f*s);
        pin(ear+side(.063f*s),head(.225f,.028f,.177f*s),.019f,leather);
        pin(head(.225f,.028f,.177f*s),buckle,.017f,leather);
        halo(buckle,down,noseward,.039f,.013f,brass,9);
    }
    for(int i=-2;i<3;i++){
        V lock=head(-.091f,.107f,i*.03f);
        pin(lock,head(.005f,.209f,i*.032f),.044f,mane,6,.033f);
        pin(head(.005f,.209f,i*.032f),head(.065f+i*.011f,.237f,i*.032f-.029f),.033f,mane,6,.006f);
    }
    if(dye==0||dye==3){
        V last=head(.027f,.217f);
        for(V h:{head(.145f,.237f),head(.248f,.241f),head(.41f,.229f),head(.516f,.251f)}){
            pin(last,h,.028f,sock,6,.021f);last=h;
        }
    }
    halo(head(.416f,.121f),side(),noseward,.114f,.028f,leather,14);
}
