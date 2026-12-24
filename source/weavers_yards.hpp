// Included by Housing. Positions are metres in the household's door frame.
// The two passes share the same layout. A prop must still stand without the
// second pass (petals, joinery, repairs and items left out by the occupants).
void yards(bool fine){
    if(house->type!=housing::Cottage)return;
    const int parcel=housing::sites[key].plot+1;
    const Paint peat{0x594031,Plain},
        sageLeaf{0x749243,Leaf},young{0xb1b94c,Leaf},darkLeaf{0x365b39,Leaf},
        bloomRed{0xe8604e,Plain},ochrePot{0xba5535,Brick},terracotta{0xd88052,Brick},
        willow{0xba874b,Wood},riverBlue{0x5795b6,Fabric},ironBand{0x46515b,Metal};
    auto foot=[&](V p){return earth(p.x,p.z);};
    // Register only on the original construction thread. Page replay must
    // not mutate the global contact map or consume leaf random numbers.
    auto mark=[&](V p,float wide,float deep,ContactKind kind){
        if(!fine)streetContacts.push_back({a.w(foot(p)),wide,deep,kind,a.x});
    };
    auto tuft=[&](V p,V size,int colour){
        auto before=m.seed;
        m.seed=scramble(unsigned(173*parcel+int(100*p.x)+int(100*p.z)+int(100*p.y)));
        m.leaves(a.w(p),size,22,colour);
        m.seed=before;
    };
    auto spray=[&](V p,float r,int seed){
        for(int j=0;j<10;j++){
            float t=seed*1.31f+j*2.4f;
            V stem=disk(t),across=disk(t+pi*.5f)*(.255f*r);
            float height=(.23f+.65f*j/10)*r;
            V tip=p+stem*(r*(.96f-j*.056f))+up(height);
            V fold=mix(tip,p,.41f)+up(.256f*r);
            Paint c=j<3?darkLeaf:j<8?sageLeaf:young;
            quad(p,fold-across,tip,fold+up(.079f*r),c);
            quad(p,fold+up(.079f*r),tip,fold+across,c*.86f);
        }
    };
    auto floret=[&](V p,float r,Paint c){
        for(int j=0;j<6;j++){
            V v=disk(tau*j/6),u=disk(tau*j/6+pi*.5f);
            V q=p+v*(.54f*r);
            quad(p,q-u*(.343f*r),p+v*r+up(.42f*r),q+u*(.343f*r),c);
        }
        pin(p,p+up(.32f*r),.32f*r,strawGold,5);
    };
    auto pot=[&](V p,float r,int type){
        Paint c=type==1?green:type==2?ochrePot:terracotta;
        V top=p+up(r*1.57f);
        if(!fine&&type==1)tuft(top+up(r*.62f),V(.858f,.42f,.892f)*r,4);
        if(!fine){
            pin(p,top-up(.12f*r),.65f*r,c,9,r);
            pin(top-up(.26f*r),top,1.065f*r,c*1.18f,9);
            pin(top,top+up(.018f*r),r*.86f,peat,9);
            spray(top,r*1.23f,type);
        }else{
            if(type==3)return;
            for(int i=0;i<4;i++){
                V b=top+(disk(i*2.39f)*.72f+up(1.21f+.17f*i))*r;
                beam(top,b,.015f,darkLeaf);
                floret(b,(type==1?.64f:.49f)*r,type==1?milk:type==2?bloomRed:strawGold);
            }
        }
    };
    auto can=[&](V p){
        pin(p,p+up(.365f),.192f,copper,10,.171f);
        pin(p+up(.365f),p+up(.379f),.166f,brass,10);
        pin(p+up(.379f),p+up(.381f),.137f,peat,9);
        V q=p+V(.554f,.391f,-.08f);
        pin(p+V(.14f,.092f,0),q,.066f,green,7,.027f);
        pin(q,q+V(.049f,.031f,0),.044f,brass,7,.087f);
        halo(p+V(-.197f,.218f,0),side(),up(),.157f,.03f,copper,12);
    };
    auto yardBench=[&](V p,float width,Paint c){
        if(!fine){
            for(float x:{-.5f,.5f})box(p+V(x*(width-.28f),.16f,0),.139f,.55f,.41f,c);
            for(int i=-1;i<=1;i++)box(p+V(0,.478f,.167f*i),width,.089f,.157f,honey);
        }else{
            // A fresh end splice and a pale hand-worn edge.
            box(p+V(width*.38f,.524f,.167f),width*.19f,.011f,.158f,willow*1.23f);
            beam(p+V(-.38f*width,.507f,-.248f),p+V(.23f*width,.507f,-.248f),.019f,willow*1.38f);
        }
    };
    auto lattice=[&](V p,float width,bool flowers){
        if(!fine){
            for(float t:{-.5f,.5f})box(p+side(t*width)+up(1.04f),.091f,2.43f,.104f,frameWood);
            for(int i=0;i<=4;i++)box(p+up(.32f+.45f*i),width+.23f,.069f,.065f,honey);
            for(int j=0;j<6;j++){
                float x=(j/5.f-.5f)*width;
                V v=p+side(x);
                beam(v,v+up(2.1f),.044f,willow);
                for(int i=0;i<=5;i++){
                    V leaf=v+V(.138f*sinf(j*3.8f+i*1.72f),.31f+.344f*i,-.106f);
                    if((j+2*i)%5==1)continue;
                    spray(leaf,.239f+.068f*cosf(i+j*4.f),j+i);
                    if(flowers&&i>0&&(i+j)%2==0)
                        tuft(leaf+up(.111f),{.334f,.213f,.227f},5);
                }
            }
        }else{
            for(int j=0;j<6;j++){
                V last=p+side((j/5.f-.5f)*width);
                for(int i=0;i<=5;i++){
                    V q=p+V((j/5.f-.5f)*width+.138f*sinf(j*3.8f+i*1.72f),.31f+.344f*i,-.106f);
                    beam(last,q,.023f,darkLeaf);last=q;
                    if((j+2*i)%5==1)continue;
                    if(flowers&&(i+j)%2)floret(q+V(0,.181f,-.19f),.131f,(i*j)%3?milk:bloomRed);
                    if(!flowers&&i>=3)pin(q+up(.058f),q+V(.05f,-.16f,-.191f),.046f,sageLeaf,5,.019f);
                }
            }
        }
    };
    auto bed=[&](V p,float width,bool kitchen){
        if(!fine){
            mark(p-along(.53f),width*.633f,.56f,YardSoil);
            if(!kitchen)for(int j=-1;j<=1;j++)
                tuft(p+V(j*width*.294f,.465f,.07f),{.456f,.196f,.355f},4);
            box(p+up(.095f),width,.289f,1.21f,peat);
            for(float t:{-.5f,.5f}){
                box(p+V(t*width,.105f,0),.096f,.362f,1.287f,frameWood);
                box(p+V(0,.105f,t*1.234f),width,.362f,.069f,willow);
            }
        }
        int count=int(width/.48f);
        for(int j=0;j<count;j++)for(int i=0;i<2;i++){
            V b=p+V(width*((j+.5f)/count-.5f),.241f,i*.532f-.271f);
            if(kitchen&&j==1&&i==0)continue; // the gap after the morning harvest
            if(!fine)spray(b,.308f+.052f*sinf(j*3.f+i),j+i);
            else if(!kitchen){
                V q=b+V(.035f,.491f+.14f*sinf(j*4.f+i),.021f);
                beam(b,q,.018f,darkLeaf);floret(q,.134f,j%3?milk:bloomRed);
            }else if(i==1){
                pin(b+up(.05f),b+up(.251f),.128f,young,7,.093f);
            }
        }
    };
    auto drying=[&](V p,bool yarn){
        if(!fine){
            for(float k:{-1.f,1.f})box(p+V(1.46f*k,.9f,0),.087f,2.146f,.118f,frameWood);
            box(p+up(1.868f),3.28f,.092f,.126f,honey);
        }
        for(int i=0;i<6;i++){
            float fall=yarn?.78f+.037f*(i%3):.48f+.22f*(i%3);
            V b=p+V((i-2.5f)*.445f,1.93f,-.074f);
            Paint c=yarn?(i<2?rose:i<4?riverBlue:strawGold):i%2?milk:forget;
            if(!fine){
                if(yarn){
                    for(float k:{-1.f,1.f})pin(b+side(.095f*k),b+V(.065f*k,-fall,0),.071f,c,6);
                    pin(b+V(-.071f,-fall,0),b+V(.071f,-fall,0),.075f,c,6);
                }else{
                    box(b-up(fall*.5f),.381f,fall,.039f,c);
                    box(b-up(fall*.885f)-along(.025f),.382f,.044f,.018f,strawGold);
                }
            }else if(yarn){
                box(b-up(fall*.72f),.276f,.067f,.152f,hemp);
                beam(b+V(-.113f,0,.153f),b-side(.103f),.063f,c);
                beam(b+V(.113f,0,.153f),b+side(.103f),.063f,c);
            }else{
                for(float t:{-.125f,.125f})box(b+V(t,0,-.019f),.041f,.141f,.067f,willow);
                if(i==2)patch(b+V(.082f,-.24f,-.026f),rose,.56f);
            }
        }
    };
    auto wheel=[&](V p,float r){
        if(!fine){
            halo(p,side(),up(),r,.068f,frameWood,16);
            pin(p-along(.113f),p+along(.102f),.103f,honey,8);
            for(int j=0;j<4;j++){
                V v=(side(cosf(j*pi/4))+up(sinf(j*pi/4)))*r;
                beam(p-v,p+v,.051f,willow);
            }
        }else{
            halo(p,side(),up(),r+.039f,.026f,ironBand,18);
            pin(p-along(.137f),p-along(.109f),.057f,brass,8);
        }
    };
    auto cart=[&](V p){
        for(float sign:{-1.f,1.f}){
            V ax=p+V(-.21f,.503f,.692f*sign);
            wheel(ax,.466f);
            if(!fine){
                box(p+V(0,.684f,sign*.544f),1.799f,.255f,.066f,pine);
                beam(p+V(.432f,.511f,sign*.418f),p+V(1.96f,.863f,sign*.377f),.092f,honey);
                box(p+V(.694f,.242f,sign*.442f),.082f,.574f,.091f,frameWood);
                mark(ax,1.381f,.103f,YardRut);
            }
        }
        if(!fine){
            for(int i=0;i<7;i++)mark(p+V(1.077f+.129f*i,0,.128f*(i%2)),.088f,.067f,YardSoil);
            pin(p+V(-.21f,.503f,-.734f),p+V(-.21f,.503f,.734f),.062f,frameWood,7);
            box(p+up(.549f),1.82f,.115f,1.139f,frameWood);
            box(p+V(-.865f,.72f,0),.11f,.241f,1.124f,pine);
            box(p+V(-.204f,.809f,0),1.114f,.366f,.949f,willow);
            for(int i=0;i<(parcel==5431?3:1);i++)for(int j=0;j<2;j++)
                spray(p+V(-.54f+.35f*i,1.003f,j*.447f-.214f),.238f,i+j);
            if(parcel==5065){
                for(int j=0;j<3;j++)box(p+V(.043f,1.029f+j*.081f,0),.531f,.082f,.84f,j==2?forget:hemp);
            }
        }else{
            for(float x:{-.692f,.297f})box(p+V(x,.825f,0),.082f,.435f,.99f,honey);
            for(int j=0;j<3;j++)box(p+V(-.2f,.72f+.116f*j,-.48f),1.11f,.016f,.016f,frameWood);
            box(p+V(.54f,.638f,-.017f),.325f,.069f,.86f,rose);

        }
    };
    auto storeWood=[&](V p,int n){
        if(!fine){
            for(float t:{-1.f,1.f}){
                box(p+V(1.223f*t,.676f,0),.109f,1.681f,.117f,frameWood);
                box(p+V(1.224f*t,.068f,0),.21f,.271f,.786f,slab);
            }
            box(p+up(1.573f),2.87f,.088f,1.043f,blueSlate);
            box(p+up(.145f),2.534f,.097f,.717f,oak);
            for(int j=0;j<n;j++)for(int i=0;i<8-j%2;i++){
                V b=p+V((i-3.5f+.5f*(j%2))*.275f,.332f+.241f*j,0);
                pin(b+along(.357f),b-along(.346f+.078f*sinf(j+i*5.f)),.135f,frameWood,7);
                V face=b-along(.346f+.078f*sinf(j+i*5.f));
                pin(face,face-along(.017f),.11f,honey*(.83f+.17f*cosf(i+2.f*j)),7);
            }
        }else{
            for(int j=0;j<7;j++)box(p+V((j-3)*.405f,1.634f,0),.049f,.044f,1.039f,pewter);
            box(p+V(-1.223f,.56f,0),.143f,.277f,.138f,copper);
        }
    };
    auto potShelf=[&](V p){
        if(!fine){
            for(float k:{-1.f,1.f})box(p+V(1.109f*k,.575f,0),.111f,1.406f,.488f,frameWood);
            for(float y:{.322f,.983f})box(p+up(y),2.671f,.082f,.552f,honey);
            mark(p-along(.416f),.902f,.435f,YardSoil);
            for(int j=0;j<4;j++)mark(p+V(-.94f+.49f*j,0,-.67f-.119f*(j%2)),.15f,.16f,YardSoil);
        }
        for(int i=0;i<4;i++)pot(p+V((i-1.5f)*.491f,1.024f,0),.167f+.028f*(i%2),i==2?1:i%3);
        for(int i=0;i<3;i++)pot(p+V(-.737f+.319f*i,.363f,0),.128f,3);
        if(fine)can(p+V(.458f,.363f,0));
    };
    auto yardFence=[&](float x,float from,float to,Paint c){
        int count=int((to-from)/.239f);
        for(int j=0;j<=count;j++){
            V p=earth(x,from+(to-from)*j/count);
            bool post=j%7==0||j==count;
            if(!fine){
                float height=(post?1.091f:.827f)+.017f*sinf(float(j*3));
                box(p+up(.45f),post?.141f:.063f,height,post?.151f:.147f,post?frameWood:c);
                if(post)box(p+up(1.021f),.205f,.091f,.215f,honey);
            }else if(!post){
                V end=p+up(.857f+.0085f*sinf(float(j*3)));
                for(float t:{-1.f,1.f})
                    tri(end+V(t*.031f,0,-.073f),end+V(t*.031f,0,.073f),end+V(t*.031f,.097f,0),c);
            }
        }
        if(!fine){
            for(float y:{.24f,.699f})
                beam(earth(x+.071f,from)+up(y),earth(x+.071f,to)+up(y),.075f,frameWood);
            for(int j=0;j<3;j++)tuft(earth(x-.21f,from+.45f+j*.735f)+up(.18f),{.351f,.22f,.478f},4);
        }
    };
    auto rainTub=[&](V p){
        if(!fine){
            pin(p-up(.023f),p+up(.964f),.381f,oak,12,.467f);
            for(float y:{.205f,.825f})pin(p+up(y),p+up(y+.071f),.42f+.078f*y,ironBand,12);
            pin(p+up(.967f),p+up(.978f),.429f,Paint(0x395652,Metal),12);
            mark(p,.741f,.717f,YardSoil);
        }else{
            halo(p+up(.981f),side(),along(),.457f,.047f,willow,14);
            box(p+V(-.194f,.997f,0),.216f,.044f,.879f,honey);
        }
    };
    auto littleRiver=[&](V p){
        if(!fine){
            for(float x:{-1.f,1.f})box(p+V(x,.206f,0),.14f,.574f,.765f,frameWood);
            box(p+up(.525f),2.656f,.112f,.978f,willow);
            box(p+up(.597f),2.693f,.032f,.481f,riverBlue);
            box(p+V(1.351f,.414f,0),.039f,.397f,.481f,riverBlue);
            for(float x:{-.938f,-.504f,.967f}){
                for(float t:{-1.f,1.f})box(p+V(x,.748f,t*.279f),.136f,.332f,.137f,berry);
                box(p+V(x,.957f,0),.176f,.107f,.811f,strawGold);
            }
            for(float t:{-1.f,1.f}){
                V q=foot(p+V(t*.749f,0,-1.021f));
                pin(q-up(.05f),q+up(.256f),.149f,honey,8,.094f);
                pin(q+up(.254f),q+up(.324f),.246f,t>0?berry:skyBlue,10);
            }
            mark(p-along(.81f),1.583f,1.04f,YardSweep);
        }else{
            skiff(p+V(.234f,.618f,0),true);
            shuttle(p+V(-1.036f,.581f,-.371f),strawGold);
            box(p+V(1.38f,.289f,0),.024f,.046f,.473f,milk);
            // The chalk game continues around the corner, short strides first.
            for(int i=0;i<6;i++){
                V q=foot(p+V(2.113f+.14f*sinf(float(i)),0,-.922f+i*.457f))+up(.027f);
                for(int j=0;j<4;j++){
                    V c=disk(pi*.5f*j),u=disk(pi*.5f*(j+1));
                    beam(q+c*.212f+u*.21f,q+c*.212f-u*.21f,.021f,i%3?limestone:riverBlue);
                }
            }
        }
    };

    if(parcel==5424&&!fine){
        // The passage widens where the path from the lane joins it.
        for(int j=0;j<17;j++)mark(earth(-42.1f+3.05f*j,17.65f+.154f*sinf(j*1.2f)),
                                  2.79f,.78f+.18f*sinf(j*1.83f),YardSweep);
        for(int j=0;j<=7;j++)mark(earth(-23.3f+.123f*sinf(j*1.66f),-2.53f+2.88f*j),
                                   .858f,2.813f,YardSweep);
    }
    // The front walks stay open. A different use of the back wall and
    // return gives each household a recognisable second view.
    switch(parcel){
    case 5424: // Home Lane: the spindle that goes to the children's home
        drying(earth(-3.814f,-5.31f),true);
        if(fine){
            V p=earth(-2.714f,-5.85f);
            pin(p,p+up(.457f),.326f,willow,11,.438f);
            for(int j=0;j<3;j++)shuttle(p+V(.217f*(j-1),.458f,.109f*(j%2)),fabric(j));
        }
        storeWood(earth(2.56f,d+.713f),2);break;
    case 5414:{
        V p=earth(2.86f,-5.063f);
        yardBench(p,2.239f,pine);
        if(fine){volume(p+V(-.699f,.525f,0),berry);teaAt(p+V(.73f,.525f,0),milk);}
        break;}
    case 5419:littleRiver(earth(3.394f,-5.21f));break;
    case 5430:{ // Cuttings go to the almost empty court next door.
        V p=earth(3.644f,-4.68f);
        lattice(p,3.356f,true);bed(earth(3.615f,-5.541f),3.525f,false);
        potShelf(earth(-3.48f,-4.673f));
        if(fine)can(earth(2.136f,-6.467f));
        for(int i=0;i<5;i++)pot(earth(w+.551f,1.23f+i*.87f),.274f+.051f*(i%2),i%3);
        bed(earth(-.47f,d+1.273f),4.732f,false);
        yardFence(w+1.608f,d-2.671f,d+2.289f,mint);
        yardFence(-w-.873f,d-1.613f,d+2.272f,mint);
        rainTub(earth(2.81f,d+.755f));
        yardBench(earth(-4.248f,d+1.027f),1.86f,pine);
        if(fine)can(earth(3.975f,d+1.113f));
        break;}
    case 5428:{
        V p=earth(-3.688f,-5.01f);
        yardBench(p,2.443f,frameWood);
        pot(p+V(-.827f,.524f,0),.194f,1);
        if(!fine)mark(p-along(.373f),1.91f,1.26f,YardSweep);
        break;}
    case 5427:drying(earth(-3.672f,-4.819f),false);break;
    case 5413:{
        V p=earth(-3.286f,-5.136f);
        yardBench(p,2.683f,berry);
        if(fine){
            box(p+V(-.68f,.551f,0),.614f,.065f,.475f,forget);
            box(p+V(-.68f,.333f,-.251f),.614f,.476f,.029f,forget);
            patch(p+V(-.733f,.325f,-.27f),hemp);shuttle(p+V(-.21f,.524f,0),milk);
        }
        break;}
    case 5432: // South Lane: field holdings and domestic plots
        bed(earth(3.063f,-5.27f),2.438f,true);
        yardBench(earth(-3.438f,-4.91f),1.47f,pine);break;
    case 5431:
        cart(earth(3.154f,-5.605f));
        bed(earth(-1.891f,d+1.49f),3.339f,true);
        lattice(earth(-1.891f,d+.644f),3.171f,false);
        bed(earth(1.967f,d+1.32f),2.884f,true);
        yardFence(-w-1.033f,d-1.481f,d+2.164f,willow);
        rainTub(earth(w+.814f,d-.613f));
        if(!fine){
            // A spade and two spare stakes hang against the end of the row.
            V edge=earth(-w+.209f,d+.692f);
            beam(edge+up(.146f),edge+V(.24f,1.562f,-.363f),.053f,willow);
            box(edge+up(.159f),.236f,.298f,.061f,ironBand);
            box(edge+V(.24f,1.562f,-.363f),.241f,.053f,.079f,frameWood);
            for(float x:{.333f,.51f})beam(edge+side(x),edge+V(.18f+x,1.923f,-.32f),.044f,honey);
        }
        break;
    case 5429:
        drying(earth(-3.773f,-4.866f),false);
        if(fine){
            V p=earth(-2.813f,-5.79f);
            for(int i=0;i<4;i++)box(p+up(.047f+.083f*i),.791f,.092f,.498f,i%2?milk:riverBlue);
        }
        break;
    case 5425:{
        storeWood(earth(3.53f,-4.48f),5);
        V q=earth(2.811f,-5.904f);
        if(!fine){
            pin(q-up(.088f),q+up(.558f),.394f,frameWood,9,.307f);
            pin(q+up(.556f),q+up(.579f),.284f,willow,9);
        }else for(int i=0;i<4;i++)beam(q+V(-.182f,.58f,i*.042f),q+V(.054f,.581f,-.069f),.021f,peat);
        break;}
    case 5421:
        lattice(earth(3.419f,-4.49f),2.69f,false);bed(earth(3.389f,-5.22f),2.917f,true);
        break;
    case 5415:
        yardBench(earth(-3.28f,-4.987f),1.87f,skyBlue);break;
    case 5426:{
        V p=earth(-3.265f,-5.58f);
        yardBench(p,2.47f,frameWood);wheel(p+V(.626f,.563f,-.387f),.518f);
        if(fine)for(int j=0;j<3;j++)box(p+V(-.572f,.557f,j*.104f-.117f),.945f,.062f,.055f,honey);
        break;}
    case 5422:storeWood(earth(3.712f,-4.715f),3);break;
    case 5416:
        potShelf(earth(-3.514f,-4.384f));bed(earth(3.45f,-5.129f),2.722f,false);break;
    case 5069: // The turn: the first doorway opens almost onto the street.
        yardBench(earth(-2.944f,-4.197f),1.842f,honey);break;
    case 5065:
        cart(earth(-3.528f,-5.179f));storeWood(earth(1.27f,d+.812f),4);break;
    case 5061:
        drying(earth(3.487f,-4.633f),true);pot(earth(2.51f,-5.532f),.338f,2);break;
    default:throw std::runtime_error("Missing household courtyard");
    }
}
