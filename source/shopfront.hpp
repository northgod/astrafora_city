// Methods of Block. Use a shop-local seed so the city plan and the
// arrangement of upper windows do not depend on display inventory.
int tradeCount[Trades]{},frontCount=0;
struct Address{int id; Front m; bool featured;};
std::vector<Address> addresses;
void printAddresses() const{
    for(auto& e:addresses){
        V d=e.m.origin-flat(S::clock);
        printf("ADDRESS %d,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.2f\n",e.id,int(e.featured),
           dot(d,E),dot(d,N),d.y,dot(e.m.f,E),dot(e.m.f,N),e.m.width);
    }
}
void shopfront(const Front& m,float h,float pitch,float depth,int anchor,bool detailed){
    V p=m.origin,f=m.f,x=rightOf(f);
    float w=m.width;
    bool hero=anchor>=0;
    unsigned stamp=scramble(unsigned(int(p.x*11))*15823u+unsigned(int(p.z*13))*1723u);
    // Reserve the named cafe and trade hall. Choose neighbours by district.
    const int belt[]={Kitchen,Smith,Bindery,Bakery,Orrery,Flowers,Remedies};
    const int high[]={Bindery,Orrery,Remedies,Kitchen,Flowers,Bakery};
    bool craft=radiusOf(p)>880;
    int choices=craft?7:6,id=anchor;
    if(!hero)for(int trial=0;trial<choices;trial++){
        id=(craft?belt:high)[(stamp+trial)%choices];
        bool duplicate=id==Bakery&&sq(p-S::bakery)<145*145;
        // The main forge is built later in the upstream block.
        if(id==Smith&&sq(p-(S::shop+unit(flat(S::bakery-S::shop))*44.f))<32*32)duplicate=true;
        for(auto &other:addresses)if(other.id==id&&sq(other.m.origin-p)<23*23)duplicate=true;
        if(!duplicate)break;
    }
    addresses.push_back({id,m,hero});
    seed=stamp;
    auto a=[&](float u,float y,float z){return m.pt(u,y,z);};
    auto boxAt=[&](float u,float y,float z,float W,float H,float D,Paint paint){
        box(a(u,y,z),x*(W*.5f),up(H*.5f),f*(D*.5f),paint);
    };
    auto Eave=[&](V v,float W,float H,float D,Paint mat){box(v,x*(W*.5f),up(H*.5f),f*(D*.5f),mat);};
    auto bar=[&](V u,V v,float width,Paint paint){beam(u,v,width,width,paint,f);};
    const Livery& col=livery[id];
    float tone=hero?1.f:.81f+.29f*((stamp>>8)&255)/255.f;
    Paint frame=Paint(col.paint,Wood)*tone,canvas=Paint(col.canvas,Fabric)*tone,linen=Paint(col.light,Fabric),
          brass(0xc8944c,Gilt),copper(0x9d5130,Metal),sable(0x35323a,Metal),ivory(0xffedd2),twig(0x755035,Wood);
    if(!hero){
        canvas.albedo=canvas.albedo*V(1.f-.19f*R(),1.f-.2f*R(),1.f-.15f*R());
        if(stamp&0x40)std::swap(canvas,linen);
    }
    ++tradeCount[id];++frontCount;
    // A blade sign sits over the entrance. Both edges of its two hangers
    // join the casting; the bottom clears the walk by more than two metres.
    V q=m.board();
    float size=hero?1.57f:1.34f+.115f*((stamp>>15)&3);
    place(SignBase+id,q,x,V(size,size,.149f));
    place(Bracket,a(-.332f*w,3.69f,1.58f),x,V(2.89f,.77f,.107f));
    for(int side:{-1,1}){
        V link=q+f*(.212f*size*side);
        rod(link+up(size*.219f),link+up(1.012f),.021f,sable,5);
        if(hero)rod(link+up(.923f),link+up(.982f),.047f,brass,6);
    }
    // Painted shop sill, pilasters and an inset course of gilded foliage.
    boxAt(0,3.39f,.499f,w+.16f,.408f,.205f,frame);
    int repeats=id==Smith?3:id==MilkCafe||id==Flowers?5:4;
    float span=w/repeats;
    for(int i=0;i<repeats;i++){
        bool bead=id==Smith||id==Remedies||id==Orrery||(id==Kitchen&&i%2);
        place(bead?Moulding:Garland,a(span*(i-.5f*(repeats-1)),3.39f,.619f),f,V(span*(bead?.947f:.89f),.367f,.074f));
    }
    if(hero||detailed){
        for(float y:{3.203f,3.582f})boxAt(0,y,.596f,w+.22f,.045f,.079f,brass);
        for(float u:{-.43f*w,-.224f*w,.449f*w}){
            boxAt(u,1.598f,.295f,.237f,3.19f,.285f,frame);
            for(float y:{.24f,2.96f})boxAt(u,y,.328f,.328f,.185f,.374f,hero?brass:trim);
        }
        for(int i=0;i<5;i++){
            float u=-.328f*w+(i-2)*.263f;
            boxAt(u,1.239f,.279f,.248f,2.409f,.029f,frame*(.956f+.044f*(i%2)));
        }
        for(float y:{.293f,2.12f})boxAt(-.328f*w,y,.332f,1.39f,.096f,.062f,brass);
        // Copper gutter with a swan-neck leader at the eaves, and a row of cast finials.
        for(float s:{-1.f,1.f}){
            float edge=s*(w*.5f+.327f);
            boxAt(edge,h-.371f,-depth*.5f,.239f,.179f,depth+1.53f,copper);
            if(s<0&&!hero)continue;
            float u=s*(w*.5f-.176f);
            rod(a(edge,h-.38f,.52f),a(u,h-.86f,.491f),.095f,copper,7);
            rod(a(u,h-.86f,.491f),a(u,.373f,.491f),.094f,copper,7);
            rod(a(u,.373f,.491f),a(u,.152f,.794f),.107f,copper,7);
            for(float y=.47f;y<h-.45f;y+=2.85f)rod(a(u,y,.491f),a(u,y+.094f,.491f),.116f,brass,7);
        }
        float step=(depth+1.32f)/4;
        for(int i=0;i<4;i++)place(Crown,a(0,h+pitch+.491f,.788f-step*(i+.5f)),x,V(step,.88f,.135f));
        rod(a(0,h+pitch-.26f,.644f),a(0,h+pitch+1.11f,.644f),.095f,sable,6,.023f);
        globe(a(0,h+pitch+.84f,.644f),V(.136f),brass,7,4);
        place(Garland,a(0,h+.02f,.493f),f,V(w*.52f,.53f,.111f));
    }
    float left=-.214f*w,right=.466f*w;
    bool stonework=id==Guild||id==Smith;
    if(!stonework){
        // The bakery has a scalloped striped skirt. The cafe uses a curved
        // canvas profile and the other cloths have a straight or pointed edge.
        int count=hero?18:10;
        for(int j=0;j<count;j++){
            const float u=left+(right-left)*j/count,v=left+(right-left)*(j+1)/count;
            Paint cloth=(id==MilkCafe||id==Kitchen)?(j%6==0?linen:canvas):
                (id==Bakery||id==Flowers||id==Remedies)?(j%2?canvas:linen):(j%5?canvas:canvas*.84f);
            auto roof=[&](float c,float t){
                return a(c,3.17f-.647f*t+((id==MilkCafe||id==Flowers)?.874f*t*(1-t):0),.444f+t*1.66f);
            };
            int slices=hero?5:1;
            for(int k=0;k<slices;k++){
                float t=k/float(slices),u1=(k+1)/float(slices);
                quad(roof(u,t),roof(v,t),roof(v,u1),roof(u,u1),cloth);
            }
            V l=roof(u,1),r=roof(v,1);
            quad(l,r,r-up(.164f),l-up(.164f),cloth);
            if(!hero)continue;
            int n=(id==Bakery||id==MilkCafe||id==Flowers)?6:2;
            for(int k=0;k<n;k++){
                auto edge=[&](int i){return mix(l,r,i/float(n))-up(.164f+.132f*sinf(pi*i/n));};
                V b=edge(k),c=edge(k+1);
                quad(b,c,mix(l,r,(k+1)/float(n))-up(.16f),mix(l,r,k/float(n))-up(.16f),cloth);
                bar(b,c,.016f,linen);
            }
        }
        if(hero||detailed)for(float u:{left,right})bar(a(u,1.77f,.324f),a(u,2.49f,2.095f),.042f,sable);
        boxAt((right+left)*.5f,2.497f,2.042f,right-left,.081f,.082f,brass);
    }else{
        boxAt(.128f*w,3.004f,.94f,.715f*w,.235f,1.61f,frame);
        boxAt(.128f*w,3.116f,1.74f,.74f*w,.128f,.176f,brass);
        for(float u:{left,right}){
            if(hero)bar(a(u,2.12f,.351f),a(u,2.9f,1.653f),.15f,frame);
        }
    }
    if(!hero){
        // Neighbouring shops in the same trade vary the glass, door crest
        // and fascia finish without another library of baked signs.
        float u=-.328f*w;
        boxAt(u,2.42f,.296f,1.236f,.274f,.049f,frame);
        place((stamp&8)?Moulding:Garland,a(u,2.42f,.338f),f,V(1.121f,.242f,.049f));
    }
    if(!hero&&!detailed)return;
    auto lanternBox=[&](V q,float size,bool bright){
        rod(q+up(size*.32f),q+up(size*.91f),.017f,iron,5);
        Eave(q,.50f*size,.76f*size,.5f*size,lampGlass);
        for(V d:{x,-x,f,-f})place(LanternFrame,q+d*(size*.276f),d,V(.672f*size,.91f*size,.053f*size));
        for(float y:{-.396f,.396f})Eave(q+up(size*y),.658f*size,.068f*size,.658f*size,sable);
        rod(q+up(.428f*size),q+up(.68f*size),.46f*size,sable,6,.059f*size);
        if(bright)lamps.push_back({q,.98f});
    };
    if(id!=Bakery){
        V b=a(-w*.427f,2.49f,1.016f);
        bar(b+up(.502f)-f*.735f,b+up(.502f)+f*.134f,.053f,sable);
        lanternBox(b,.576f,hero);
    }
    // Round hanging baskets stand clear of the fascia.
    auto basket=[&](float u,float v,float top){
        V b=a(u,top-.665f,v);
        for(float s:{-1.f,1.f})rod(b+x*(s*.29f),b+up(.68f),.012f,sable,4);
        rod(b-up(.21f),b,.186f,twig,8,.313f);rod(b-up(.032f),b+up(.02f),.321f,brass,9);
        leaves(b+up(.108f),V(.372f,.213f,.352f),83,2);
        if(hero)vines(b,.448f,2);
    };
    if(!stonework&&id!=Bakery)basket(right-.29f,1.92f,2.536f);
    if(hero&&(id==Flowers||id==MilkCafe))basket(left+.284f,1.92f,2.536f);
    if(id==Bakery)return;
    if(!hero){
        if(id==Remedies||id==Flowers){pot(a(0,.02f,.87f),1.29f);pot(a(w*.318f,.012f,.87f),.88f);}
        else if(id==Kitchen||id==Smith)barrel(a(.304f*w,.015f,.837f));
        else place(SignBase+id,a(1.028f,1.524f,.29f),f,V(1.04f,1.04f,.103f));
        return;
    }
    auto counter=[&](float u,float W,float y,float z,float D){
        boxAt(u,y*.5f,z,W,y,D,frame);
        boxAt(u,y-.044f,z,W+.138f,.089f,D+.094f,twig);
        for(float k:{.144f,.82f})boxAt(u,k*y,z+D*.5f,W,.053f,.059f,brass);
        int count=std::max(1,int(W/.971f));
        for(int k=0;k<count;k++){
            float xc=u-W*.5f+(k+.5f)*W/count;
            boxAt(xc,.48f*y,z+D*.5f,W/count-.09f,.54f*y,.044f,frame*.76f);
            place(Garland,a(xc,.485f*y,z+D*.5f+.043f),f,V(W/count-.18f,.276f*y,.052f));
        }
    };
    auto bottle=[&](V b,float h,Paint glass){
        rod(b,b+up(h*.66f),h*.21f,glass,9,h*.225f);
        rod(b+up(h*.66f),b+up(.786f*h),h*.225f,glass,9,h*.09f);
        rod(b+up(.786f*h),b+up(.96f*h),h*.097f,glass,9);
        rod(b+up(.96f*h),b+up(1.037f*h),h*.104f,twig,7);
        rod(b+up(.226f*h),b+up(.493f*h),h*.228f,ivory,9);
    };
    Paint bottles[]={Paint(0x308e77,Metal),Paint(0x9d4531,Metal),Paint(0xac6c2d,Metal),
                     Paint(0x22678e,Metal),Paint(0x8f4875,Metal)};
    auto cup=[&](V b){
        rod(b,b+up(.021f),.127f,ivory,11);
        rod(b+up(.021f),b+up(.159f),.054f,ivory,12,.108f);
        rod(b+up(.155f),b+up(.165f),.11f,brass,12);
        rod(b+up(.163f),b+up(.167f),.097f,Paint(0x703317),12);
        V u=b+up(.053f)+x*.079f,v=u+up(.06f);
        rod(u,u+x*.054f,.012f,ivory,5);rod(v,v+x*.054f,.012f,ivory,5);
        rod(u+x*.054f,v+x*.054f,.012f,ivory,5);
    };
    auto table=[&](V b,float radius,float ht,Paint paint){
        rod(b,b+up(.093f),.29f,sable,10,.217f);
        rod(b,b+up(ht),.09f,sable,8,.051f);
        rod(b+up(ht-.085f),b+up(ht-.042f),radius,brass,14);
        rod(b+up(ht-.049f),b+up(ht),radius,paint,16);
        return b+up(ht);
    };
    // Round-bottomed display pans and the gimbals of a brass orrery.
    auto hoop=[&](V o,V u,V v,float t,Paint col,int n=16){
        auto point=[&](int i){return o+u*cosf(tau*i/n)+v*sinf(tau*i/n);};
        for(int i=0;i<n;++i)bar(point(i),point(i+1),t,col);
    };
    if(id==MilkCafe){
        for(float s:{-1.f,1.f}){
            float u=1.23f+s*1.68f;
            V b=table(a(u,-.055f,1.517f),.626f,.879f,ivory);
            cup(b-x*.216f+f*.173f);cup(b+x*.17f-f*.273f);
            V c=b+x*.186f+f*.052f;
            rod(c,c+up(.02f),.22f,ivory,16);
            for(int k=0;k<3;++k){
                rod(c+up(.019f+.061f*k),c+up(.078f+.061f*k),.142f,Paint(k==1?0xffdeb1:0xce6d42),12);
                globe(c+up(.21f)+disk(k*tau/3)*.068f,V(.05f,.064f,.051f),Paint(0xbc2e38),8,4);
            }
            for(float dx:{-.931f,.931f}){
                V seat=table(a(u+dx,-.045f,1.656f),.333f,.563f,twig);
                globe(seat,V(.336f,.077f,.335f),Paint(0xb75042,Fabric),12,5);
                V back=seat-f*.252f;
                for(float q:{-1.f,1.f})bar(back+x*(q*.214f),back+x*(q*.238f)+up(.481f),.056f,frame);
                Eave(back+up(.44f),.55f,.122f,.061f,frame);
            }
        }
        // Miru, the cafe's white cat. A seat deliberately set apart from service.
        V bed=table(a(1.21f,-.078f,2.42f),.427f,.681f,frame);
        globe(bed,V(.46f,.124f,.454f),Paint(0xa33344,Fabric),16,7);
        V base=bed+up(.132f);
        const Paint fur(0xfff5e0),peach(0xee9f93),eye(0xe49c2a,Gilt);
        // Face diagonally toward arriving pedestrians.
        V d=unit(f-x*.61f),r=rightOf(d),head=base+d*.108f+up(.394f);
        globe(base+up(.186f)-d*.068f,V(.231f,.232f,.222f),fur,14,9);
        globe(base+up(.276f),V(.214f,.146f,.201f),fur,12,8);
        globe(head,V(.19f,.161f,.192f),fur,28,16);
        hoop(bed+up(.027f),x*.461f,f*.451f,.015f,brass,32);
        for(int j=0;j<28;j++){
            V dir=disk(tau*j/28);
            V centre=base+up(.287f)+dir*.158f;
            rod(centre,centre+dir*.054f-up(.061f+.014f*(j%3)),.054f,fur,7,.029f);
        }
        for(float s:{-1.f,1.f}){
            V ear=head+r*(s*.122f)+up(.089f);
            rod(ear,ear+up(.128f)+r*(s*.042f),.084f,fur,7,.008f);
            triangle(ear+d*.075f-r*.055f,ear+d*.075f+r*.055f,ear+up(.124f)+r*(s*.038f)+d*.021f,peach);
            V pupil=head+d*.167f+r*(s*.078f)+up(.011f);
            globe(pupil,V(.036f,.037f,.037f),eye,12,6);
            globe(pupil+d*.032f,V(.019f,.026f,.018f),dark,10,6);
            globe(pupil+d*.048f+up(.018f)+r*.003f,V(.008f),Paint(0xffefd5,Bulb),8,4);
            globe(head+d*.149f+r*(s*.05f)-up(.048f),V(.072f,.05f,.066f),fur,10,7);
            for(int j=0;j<3;++j){
                V whisker=head+d*.179f+r*(s*.078f)-up(.035f+j*.018f);
                rod(whisker,whisker+r*(s*.206f)+up((1-j)*.039f),.0021f,ivory,4,.0006f);
            }
            globe(base+d*.169f+r*(s*.081f)+up(.071f),V(.078f,.086f,.081f),fur,10,6);
        }
        V nose=head+d*.211f-up(.033f);
        globe(nose,V(.017f,.012f,.015f),Paint(0xb96462),10,6);
        V lip=nose-up(.02f);
        rod(nose,lip,.003f,oak,5);
        for(float s:{-1.f,1.f}){
            V corner=lip+r*(s*.024f)-up(.008f);
            rod(lip,corner,.0036f,oak,6);rod(corner,corner+r*(s*.018f)+up(.01f),.0036f,oak,6);
        }
        for(int j=0;j<21;++j){
            float angle=-1.18f+j*.134f;
            globe(base+r*(cosf(angle)*.268f)+d*(sinf(angle)*.293f)+up(.074f+.011f*cosf(angle)),
                V(.087f-j*.00124f),fur,11,7);
        }
    }
    if(id==Smith){
        Paint brick(0xaa5941,Brick),black(0x29212b),embers(0xff570b,Bulb);
        // A masonry hearth and a rack of domestic copperware.
        boxAt(.02f,1.33f,.487f,2.83f,2.824f,1.042f,brick);
        boxAt(.02f,.927f,1.146f,2.947f,.28f,.973f,sable);
        boxAt(.02f,1.398f,1.034f,2.13f,.918f,.083f,black);
        for(int i=0;i<14;i++){
            float a0=pi*i/14,a1=pi*(i+1)/14;
            auto mouth=[&](float t,float r){return a(.02f+cosf(t)*r,1.698f+sinf(t)*r*.63f,1.11f);};
            quad(a(.02f,1.67f,1.088f),mouth(a0,1.074f),mouth(a1,1.074f),a(.02f,1.67f,1.088f),black);
            beam(mouth(a0,1.147f),mouth(a1,1.147f),.19f,.232f,trim*R(.78f,1.12f),f);
        }
        for(int k=0;k<80;k++){
            float u=R(-.927f,.927f),v=R(1.128f,1.547f);
            V b=a(u,1.103f+R(.02f,.127f)*(1-.615f*fabsf(u)),v);
            globe(b,V(.107f,.062f,.071f),k%3?black:embers*.61f,6,3);
        }
        for(int i=-7;i<=7;++i)bar(a(i*.14f,1.072f,1.5f),a(i*.14f,1.274f,1.567f),.029f,sable);
        boxAt(0,1.238f,1.566f,2.088f,.041f,.052f,sable);
        lamps.push_back({a(0,1.424f,1.568f),1.744f});
        boxAt(0,2.693f,1.042f,2.795f,.235f,.464f,sable);
        boxAt(0,2.709f,1.283f,2.846f,.066f,.056f,brass);
        // A low cast anvil on an oak stump.
        V foot=a(2.161f,-.11f,2.058f);
        rod(foot,foot+up(.71f),.411f,oak,11,.341f);
        for(float t:{.19f,.583f})rod(foot+up(t),foot+up(t+.064f),.416f-.101f*t,sable,11);
        Eave(foot+up(.776f),.72f,.131f,.464f,sable);
        Eave(foot+up(.91f),.38f,.232f,.344f,sable);
        Eave(foot+up(1.08f),.853f,.184f,.423f,sable);
        rod(foot+up(1.079f)-x*.411f,foot+up(1.112f)-x*.944f,.155f,sable,8,.024f);
        V b=a(2.926f,2.38f,.528f);
        Eave(b,2.737f,.087f,.122f,sable);
        for(int i=0;i<4;++i){
            V center=b+x*((i-1.5f)*.598f)-up(.699f+.26f*(i%2));
            bar(center,b+x*((i-1.5f)*.598f),.054f,sable);
            rod(center,center+f*.122f,.221f,copper,12,.269f);
            rod(center+f*.121f,center+f*.152f,.256f,brass,12,.231f);
            rod(center+f*.149f,center+f*.16f,.22f,Paint(0x82462d,Metal),12);
        }
        barrel(a(3.589f,.019f,1.223f));
    }
    if(id==Guild){
        // The exchange has a public notice board, a ledger and a working counter.
        for(float u:{-1.82f,1.219f,4.278f}){
            V b=a(u,-.082f,1.353f);
            rod(b,b+up(3.018f),.188f,trim,10,.139f);
            for(float y:{.22f,2.818f}){
                rod(b+up(y-.142f),b+up(y+.111f),.264f,frame,10);
                rod(b+up(y+.102f),b+up(y+.175f),.28f,brass,10);
            }
        }
        boxAt(2.76f,1.705f,.497f,2.466f,1.973f,.223f,frame);
        boxAt(2.76f,1.705f,.62f,2.256f,1.789f,.063f,oak);
        for(int i=0;i<6;++i){
            float u=2.036f+(i%3)*.728f,y=1.375f+(i/3)*.737f+R(-.068f,.055f);
            boxAt(u,y,.66f,.579f,.681f,.019f,i%3?cream:trim);
            for(int l=0;l<6;l++)boxAt(u,y+.171f-.067f*l,.678f,R(.253f,.461f),.016f,.016f,dark);
            rod(a(u+.16f,y-.173f,.682f),a(u+.16f,y-.173f,.694f),.065f,Paint(0xa32b33),10);
        }
        counter(-.294f,2.539f,1.082f,1.22f,.872f);
        V b=a(-.466f,1.091f,1.164f);
        rod(b,b+up(.145f),.223f,brass,9,.068f);
        rod(b,b+up(1.349f),.043f,brass,9);
        Eave(b+up(1.17f),1.656f,.058f,.065f,brass);
        globe(b+up(1.338f),V(.077f),brass);
        for(float s:{-1.f,1.f}){
            V pivot=b+x*(s*.622f)+up(1.176f);
            V dish=pivot-up(.699f);
            for(int j=0;j<3;j++)rod(pivot,dish+disk(tau*j/3)*.263f,.009f,brass,5);
            rod(dish-up(.09f),dish,.127f,brass,12,.268f);
        }
        for(int i=0;i<3;++i)boxAt(.46f,1.122f+.081f*i,1.349f,.611f,.076f,.342f,i==1?cream:frame);
        for(float u:{-1.158f,3.541f}){
            boxAt(u,4.842f,.837f,.86f,2.236f,.036f,indigo);
            boxAt(u,3.741f,.851f,.886f,.062f,.057f,brass);
            boxAt(u,5.937f,.659f,1.012f,.093f,.538f,brass);
            place(SignBase+Guild,a(u,4.946f,.892f),f,V(.877f,1.113f,.118f));
        }
    }
    if(id==Kitchen){
        counter(.667f,3.964f,.944f,1.232f,1.122f);
        for(int i=0;i<2;++i){
            V b=a(-.63f+1.63f*i,.942f,1.218f);
            rod(b,b+up(.167f),.546f,sable,10);
            rod(b+up(.164f),b+up(.618f),.364f,copper,14,.496f);
            rod(b+up(.6f),b+up(.689f),.53f,brass,16);
            rod(b+up(.68f),b+up(.699f),.47f,Paint(i?0xd5a34c:0xb6451f),16);
            rod(b+up(.636f),b+x*.351f+up(1.187f),.032f,oak,7);
            for(float s:{1.f,-1.f})hoop(b+x*(s*.516f)+up(.507f),x*.122f,up(.082f),.033f,brass,9);
        }
        for(int j=0;j<5;++j)rod(a(2.08f,.958f+j*.081f,1.38f),a(2.08f,1.096f+j*.081f,1.38f),.132f,ivory,10,.225f);
        for(int j=0;j<3;++j) table(a(-1.016f+j*1.328f,-.096f,2.39f),.289f,.728f,twig);
        barrel(a(3.521f,0,1.03f));
        lanternBox(a(3.077f,2.07f,1.51f),.543f,true);
        bar(a(3.077f,2.53f,1.51f),a(3.077f,2.827f,.12f),.026f,sable);
    }
    if(id==Flowers||id==Remedies||id==Bindery){
        Paint leather[]={Paint(0x703432),Paint(0x255357),Paint(0x394161),Paint(0x522b36),Paint(0x784329),Paint(0x4a5639)};
        for(float u:{-1.68f,1.04f,3.802f}){
            boxAt(u,1.606f,.62f,.072f,1.897f,.288f,twig);
            boxAt(u,1.686f,.779f,.043f,1.668f,.039f,brass);
        }
        float h0=id==Flowers?.44f:.817f;
        counter(1.052f,5.219f,h0,1.271f,1.25f);
        if(id==Flowers){
            for(int i=0;i<6;i++)for(int j=0;j<3;j++){
                float u=-1.069f+.852f*i;
                if(j==0&&i%2==0)continue;
                V b=a(u,j==0?-.059f:h0+.412f*(j-1),2.464f-j*.789f);
                if(j==2)Eave(b-up(.206f),.88f,.412f,.752f,twig);
                pot(b,j==0?1.186f:.869f);
                for(int v=0;v<3;v++)leaves(b+up(.846f+R(0,.158f))+disk(v*tau/3)*.213f,V(.191f,.127f,.186f),23,1);
            }
            for(float u:{-.663f,1.799f,3.45f})basket(u,.747f,3.011f);
        }else{
            for(int j=0;j<3;j++){
                float y=h0+.389f+j*.467f;
                boxAt(1.068f,y-.039f,.651f,5.388f,.078f,.469f,twig);
                if(id==Remedies){
                    for(int i=0;i<16;i++)bottle(a(-1.349f+.323f*i,y,.662f),R(.243f,.426f),bottles[pick(5)]);
                }else{
                    for(int i=0;i<29;i++){
                        float u=-1.377f+.174f*i,ht=R(.306f,.428f);
                        Paint binding=leather[pick(6)];
                        boxAt(u,y+ht*.5f,.718f,.162f,ht,.278f,binding);
                        boxAt(u,y+ht+.002f,.719f,.124f,.01f,.241f,ivory);
                        for(float k:{.083f,.718f,.904f})boxAt(u,y+ht*k,.861f,.153f,.009f,.014f,brass);
                        boxAt(u,y+ht*.571f,.863f,.114f,.075f,.017f,oak);
                        for(int k=0;k<2;k++)boxAt(u,y+ht*.57f+k*.019f,.873f,R(.03f,.087f),.006f,.01f,trim);
                        if(i%3==0)rod(a(u,y+ht*.317f,.858f),a(u,y+ht*.317f,.875f),.026f,brass,6);
                    }
                }
            }
            for(int i=0;i<6;i++){
                float u=-1.066f+.81f*i;
                if(id==Remedies){
                    if(i%2)pot(a(u,h0,1.388f),.72f);else bottle(a(u,h0,1.433f),.585f,bottles[pick(5)]);
                }else for(int j=0;j<2+i%3;j++){
                    float y=h0+j*.098f;
                    boxAt(u,y+.044f,1.35f,.672f,.094f,.39f,leather[pick(6)]);
                    boxAt(u,y+.043f,1.379f,.625f,.058f,.39f,cream);
                }
            }
        }
    }
    if(id==Orrery){
        counter(1.135f,5.29f,.898f,1.301f,.876f);
        for(int i=-1;i<=1;i++){
            float u=1.119f+i*1.693f,sz=i?.452f:.743f;
            V b=a(u,.901f,1.284f),o=b+up(sz+.183f);
            rod(b,b+up(.196f),sz*.64f,brass,11,sz*.27f);
            globe(o,V(sz*.29f),lampGlass,10,7);
            hoop(o,x*sz,up(sz),.041f,brass,24);
            hoop(o,(x*.56f+f*.72f)*sz,up(sz*.92f),.041f,brass,24);
            hoop(o,x*(.911f*sz),(.43f*up()+f*.82f)*sz,.036f,brass,20);
            globe(o+x*(sz*.821f)+up(.188f*sz)+f*(sz*.361f),V(.087f),teal,8,6);
        }
        lamps.push_back({a(1.119f,1.81f,1.284f),1.23f});
    }
}
