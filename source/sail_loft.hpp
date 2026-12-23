// The upper court is kept dry for cutting. Small loads go down the steps to
// the skiffs. No cart or suspended sail crosses the open navigation lane.
struct SailLoft : RelayWorks {
    const Paint blue{0x274556,Wood},blue2{0x416074,Wood},amber{0xd79443,Wood},
        lime{0xf0d9ab,Wall},clay{0xb95d38,Shingle},brick2{0x923e2d,Brick},
        lead{0x34414a,Metal},bronze{0xa26333,Metal},spruce{0x72857c,Wood},
        linen{0xe7c592,Fabric},madder{0xab3f27,Fabric},dusk{0x1b3545,Glass};
    SailLoft(Block& town):RelayWorks(town){a.o=city::sail::point({});}
    void ring(V p,float radius,float band,Paint c,int n=18){
        halo(p,side(),up(),radius,band,c,n);
    }
    void coil(V p,float radius,int count=4){
        for(int k=0;k<count;k++)
            halo(p+up(.018f+k*.036f),side(),along(),radius-.017f*sinf(k*3.33f),.041f,rope*(.79f+.05f*k),14);
        beam(p+side(radius)-along(.038f)+up(.02f),p+V(.43f,.022f,-.39f),.036f,rope);
    }
    void bottom(){
        namespace h=city::sail;
        uint32_t seed=74502;
        // A shallow bank of silt alongside the piles, stone pitching below.
        // Terminate the tile under the walls or beyond the diving range.
        auto ground=[](float x,float z){return V(x,h::bed(x,z),z);};
        Paint marl(0x94876a,CanalSilt),silt(0x756342,CanalSilt);
        for(int i=-45;i<103;i+=2)for(int j=-10;j<10;j++){
            float x=float(i),z=float(j);
            Paint p=fabsf(z+.5f)>6?silt:marl;
            quad(ground(x,z),ground(x+2,z),ground(x+2,z+1),ground(x,z+1),p*(.963f+.04f*rnd(seed)));
        }
        for(float s:{-1.f,1.f}){
            for(int i=-40;i<=93;i++){
                float z=s>0?8.43f+.36f*smooth(10,80,float(i)):-8.87f;
                box({float(i),-5,z},1.02f,3.34f,.3f,i%7==0?a.cut:a.wet);
            }
        }
        for(int i=0;i<144;i++){
            float x=-24+58*rnd(seed),z=4.1f+4.04f*rnd(seed);
            float rad=.047f+.19f*rnd(seed);
            m.globe(a.w(ground(x,z)+up(.026f)),V(rad,rad*.52f,rad*.72f),
                   Paint(i%3?0x6e6a54:0xaca07f,RiverRock),5,3);
        }
        // Short, directionally swept tufts among the stones, outside the chains.
        for(int i=0;i<38;i++){
            float x=-19+46*rnd(seed),z=6.33f+1.56f*rnd(seed);
            V root=ground(x,z);
            for(int j=0;j<9;j++){
                float h=.18f+.65f*rnd(seed),slant=-.31f*rnd(seed),r=tau*rnd(seed);
                V across(.041f*cosf(r),0,.041f*sinf(r)),pt=root+across*float(j%4);
                V mid=pt+V(slant*.31f,.49f*h,.12f*sinf(r)),tip=pt+V(slant,h,.23f*sinf(r));
                Paint pigment(j%2?0x58753e:0x79944c,Leaf);
                quad(pt-across,pt+across,mid+across,mid-across,pigment*.7f);
                tri(mid-across,mid+across,tip,pigment);
            }
        }
    }
    void dock(){
        namespace h=city::sail;
        // The apron returns upstream to the last coping of the relay works.
        for(int i=-37;i<46;i++){
            float x=float(i),width=i==45?1.2f:1.f,l=x+.5f*width;
            for(float z:{h::quay,12.5f,16.5f}){
                float end=z<10?12.5f:z<15?16.5f:18.15f;
                auto edge=[](float x,float z){return V(x,h::path(x,z),z);};
                quad(edge(x,z),edge(x+width,z),edge(x+width,end),edge(x,end),slab*(.982f+.012f*cosf(i*1.7f)));
            }
            float level=h::path(l,h::quay);
            box({l,level-1.98f,8.71f},width,3.94f,.59f,a.old);
            box({l,level-.179f,8.61f},.988f,.349f,.72f,i==-8||i==24?a.ash:stone);
            box({l,-3.173f,8.371f},.997f,.71f,.133f,a.wet);
            if(i%5==0){
                box({x,-1.96f,8.27f},.25f,3.09f,.3f,tar);
                box({x,-1.91f,8.1f},.33f,.21f,.048f,bronze);
            }
        }
        // Lower landing. A replacement board stands out near the stair.
        constexpr float f=h::pier;
        for(int i=-14;i<14;i++){
            V p(i+.5f,f-.087f,6.59f);
            for(int j=0;j<4;j++)box(p+side(j*.25f-.375f),.245f,.174f,3.23f,
                i==2&&j==1?honey:plank*(.81f+.045f*((i+16+j)%4)));
        }
        for(float z:{5.46f,7.735f})box({0,f-.331f,z},28,.36f,.25f,tar);
        for(int i=-4;i<=4;i++){
            float x=i*h::spacing;
            for(float z:{h::post,7.89f}){
                if(z>7&&abs(i)<2)continue;
                V p(x,f,z);
                pin({x,-6.894f,z},p+up(.66f),.181f,oak,9,.146f);
                pin(p-up(1.95f),p-up(.67f),.186f,Paint(0x4a4f38,Wood),9,.178f);
                for(float y:{.21f,.55f})pin(p+up(y),p+up(y+.076f),.17f,lead,10);
                pin(p+up(.64f),p+up(.70f),.179f,bronze,10,.138f);
                if(z<6&&i%2==0)for(int k=0;k<3;k++)
                    halo(p+up(.043f*k+.34f),side(),along(),.163f,.042f,rope,10);
            }
            box({x,f-.321f,6.63f},.28f,.284f,3.46f,oak);
            beam({x,-4.96f,7.87f},{x,f-.37f,5.28f},.18f,oak);
            if(i%2)beam({x,-5.74f,7.84f},{x-2.71f,f-.39f,7.84f},.171f,tar);
        }
        // Landing back to the coping, 14 risers, handrail on the water side.
        constexpr int steps=14;
        for(int i=0;i<steps;i++){
            float y=f+(h::lip-f)*(i+1)/steps,x=3.79f-i*.33f;
            box({x,y-.087f,7.313f},.335f,.175f,1.855f,i==3?honey:plank);
            box({x+.131f,y+.003f,7.313f},.053f,.013f,1.69f,spruce);
            if(i%3==0||i==13)box({x,y+.33f,6.401f},.116f,1.31f,.126f,blue);
        }
        for(float z:{6.59f,8.05f})beam({4.17f,f-.22f,z},{-.86f,h::lip-.24f,z},.244f,tar);
        beam({3.86f,f+1.068f,6.40f},{-.608f,h::lip+.93f,6.40f},.104f,amber);
        box({-1.665f,h::lip-.108f,7.59f},2.035f,.215f,2.248f,plank);
        for(float x:{-2.57f,-.76f}){
            box({x,-1.55f,6.53f},.174f,3.19f,.17f,oak);
            box({x,.37f,6.51f},.127f,1.0f,.12f,blue);
        }
        beam({-2.6f,.814f,6.51f},{-.62f,.814f,6.51f},.104f,amber);
        beam({-2.57f,.817f,6.51f},{-2.57f,.817f,8.7f},.104f,amber);
        for(float x:{-11.f,-9.93f,9.4f,12.5f})coil({x,f+.004f,5.98f},.33f);
        chest({-8,f,6.15f},1.6f,.85f,.96f);
        chest({-6.41f,f,6.28f},1.36f,.72f,1.18f,true);
        // A submerged bridle from the outer dolphin to a stone anchor.
        V eye(10.14f,-3.942f,h::post),anchor(8.16f,h::bed(8.16f,4.48f)+.16f,4.48f);
        box(anchor,.81f,.49f,.69f,a.old);
        for(int j=0;j<21;j++){
            float t=j*.05f;
            V p=mix(eye,anchor,t)-up(.272f*sinf(t*pi));
            halo(p,unit(anchor-eye),j%2?along():unit(V(1,-1,0)),.092f,.021f,bronze,8);
        }
        for(float x:{-31.f,-15.f,6.f,32.51f,42.f})m.lantern(a.w({x,h::path(x,10.f),10}),3.83f);
    }
    void tackle(){
        namespace h=city::sail;
        // The boom turns on an iron pintle. Its radius reaches both the
        // dockside crates and the handcart lane, clear of the stair.
        V foot(-8.f,h::path(-8.f,9.74f),9.74f);
        V heel=foot+up(.59f),head=foot+up(4.79f),sheave=foot+V(0,3.68f,-3.59f);
        box(foot+up(.255f),1.21f,.55f,1.16f,a.cut);
        pin(foot+up(.51f),head,.216f,oak,10,.158f);
        for(float y:{.58f,1.36f,3.63f,4.57f})pin(foot+up(y),foot+up(y+.145f),.249f,iron,10);
        for(float s:{-1.f,1.f}){
            V d=side(.143f*s);
            beam(foot+up(3.68f)+d+along(.58f),sheave+d-along(.24f),.181f,oak);
            beam(heel+up(.75f)+d,sheave+d+along(.81f),.142f,oak);
            pin(head+d,sheave+d+along(.24f),.03f,tar,6);
            beam(heel+d,foot+d+V(0,1.63f,.64f),.123f,oak);
        }
        V drum=foot+V(0,1.67f,.65f),turn=foot+V(0,3.68f,.65f);
        pin(drum-side(.38f),drum+side(.38f),.178f,rope,10);
        for(float s:{-1.f,1.f}){
            V v=drum+side(.34f*s);
            pin(v,v+side(.076f*s),.302f,blue,10);
            beam(v+side(.072f*s),v+side(.072f*s)+up(.429f),.084f,bronze);
            pin(v+up(.429f),v+up(.429f)+side(.327f*s),.049f,honey);
        }
        for(V p:{turn,sheave}){
            pin(p-side(.107f),p+side(.107f),.205f,bronze,13);
            pin(p-side(.28f),p+side(.28f),.065f,brass,8);
        }
        pin(drum+along(.164f),turn+along(.217f),.032f,rope);
        pin(turn+up(.217f),sheave+up(.217f),.032f,rope);
        V bight(-8,1.14f,6.15f);
        for(float s:{-1.f,1.f})pin(sheave+along(.21f*s),bight+along(.132f*s),.029f,rope);
        pin(bight-side(.11f),bight+side(.11f),.153f,bronze,12);
        ring(bight-up(.233f),.14f,.047f,iron);
        // A paused load. Four spoked wheels, a loose red fold and two ties.
        V axle(-6.37f,h::path(-6.37f,15.26f)+.368f,15.26f);
        for(float s:{-1.f,1.f}){
            V t=axle+side(.909f*s);
            pin(t-along(.91f),t+along(.91f),.073f,iron);
            for(float f:{-1.f,1.f}){
                V p=t+along(.796f*f);
                ring(p,.343f,.066f,oak);
                ring(p,.37f,.022f,tar);
                for(int i=0;i<5;i++){
                    V d=(side(cosf(i*pi/5))+up(sinf(i*pi/5)))*.332f;
                    beam(p-d,p+d,.04f,honey);
                }
                pin(p-along(.102f),p+along(.102f),.091f,bronze,8);
            }
            beam(axle+V(-1.43f,.067f,.51f*s),axle+V(2.611f,.39f,.51f*s),.10f,oak);
        }
        box(axle+up(.179f),3.02f,.18f,1.37f,plank);
        for(int i=0;i<5;i++){
            box(axle+V(.06f*cosf(float(i)),.354f+.164f*i,0),2.68f,.159f,1.28f-.042f*i,
                i==4?madder:i==1?felt:linen);
        }
        for(float s:{-1.f,1.f}){
            V p=axle+side(.842f*s);
            for(float f:{-1.f,1.f})beam(p+along(.702f*f)+up(.132f),p+along(.57f*f)+up(1.118f),.051f,rope);
            beam(p-along(.57f)+up(1.118f),p+along(.57f)+up(1.118f),.051f,rope);
        }
    }
    void light(V p){
        box(p+up(.27f),.43f,.098f,.44f,lead);
        box(p-up(.27f),.39f,.09f,.4f,lead);
        pin(p-up(.24f),p+up(.24f),.186f,lampGlass,6);
        pin(p+up(.328f),p+up(.49f),.32f,bronze,6,.061f);
        for(int i:{-1,1})for(int j:{-1,1})box(p+V(.139f*i,0,.14f*j),.025f,.477f,.025f,tar);
    }
    void windowAt(V p,float w,float height,Paint frame){
        box(p,w+.21f,height+.22f,.182f,tar);
        box(p-along(.106f),w,height,.056f,p.x<0?shade:pane);
        for(int j=-2;j<=2;j++)box(p+V(w*.25f*j,0,-.16f),abs(j)==2?.095f:.049f,height+.1f,.09f,frame);
        for(int j=-2;j<=2;j++)box(p+V(0,height*j*.25f,-.16f),w,.055f,.09f,frame);
        box(p+V(0,-height*.5f-.12f,-.141f),w+.43f,.17f,.41f,limestone);
    }
    void roof(V centre,float half,float length,float rise,Paint tiles){
        // Open trusses and the staggered ends of the slate battens.
        V crest=centre+up(rise);
        for(float s:{-1.f,1.f}){
            V e=centre+side(half*s);
            m.beam(a.w(e),a.w(crest),.24f,length,tiles,a.z);
            beam(e-along(length*.5f),e+along(length*.5f),.231f,blue);
            for(int j=0;j<=10;j++){
                V v=along(length*(j*.1f-.5f));
                beam(e+v-up(.18f),crest+v-up(.18f),.142f,oak);
            }
            for(float t:{-1.f,1.f}){
                V v=along((length*.5f+.064f)*t);
                beam(e+v,crest+v,.314f,blue);
                beam(e+v+up(.153f),crest+v+up(.153f),.078f,amber);
            }
            for(int j=1;j<=13;j++){
                V b=mix(e,crest,j/14.f)+up(.15f);
                beam(b-along(length*.49f),b+along(length*.49f),.047f,tiles*.79f);
            }
        }
        pin(crest-along(length*.525f),crest+along(length*.525f),.203f,copper,9);
    }
    void mark(V p,float r){
        // A sail cut from two ivory gores above a copper skiff.
        pin(p,p-along(.18f),r,blue,24);
        p=p-along(.203f);
        ring(p,r*.93f,r*.083f,brass,24);
        auto pt=[&](float x,float y){return p+V(r*x,r*y,-.028f);};
        city::sail::emblem([&](int k,V b,V c,V d,V e){
            if(k==2)quad(pt(b.x,b.y),pt(c.x,c.y),pt(d.x,d.y),pt(e.x,e.y),brass);
            else tri(pt(b.x,b.y),pt(c.x,c.y),pt(d.x,d.y),k?linen:sail);
        });
        beam(pt(-.41f,-.61f),pt(.14f,-.61f),.043f,copper);
    }
    void shell(){
        constexpr float frontZ=18, rear=34;
        // A flush loft floor wide enough to strike a full sail in chalk.
        box({0,-.343f,26},18.5f,.522f,16.48f,a.cut);
        for(int i=-30;i<30;i++){
            box({(i+.5f)*.30f,-.061f,26.01f},.298f,.122f,16.04f,
                 (i==19||i==-14)?honey:plank*(.83f+.055f*((i+33)%5)));
        }
        for(float x:{-7.8f,7.8f}){
            box({x,.99f,17.89f},2.4f,1.98f,.45f,brick);
            box({x,4.88f,18},2.4f,5.81f,.22f,lime);
        }
        for(float s:{-1.f,1.f}){
            float x=9*s;
            box({x,1.04f,26},.388f,2.08f,16.34f,brick2);
            box({x,7.95f,26},.32f,1.76f,16.34f,lime);
            for(int j=0;j<4;j++){
                float z=20+4.f*j;
                V p(x,0,z);
                clearPane(p+V(0,2,-2),p+V(0,2,2),p+V(0,7.16f,2),p+V(0,7.16f,-2));
                for(int b=-2;b<=2;b++)box(p+V(0,4.58f,b*.8f),.139f,5.16f,.069f,blue);
                for(int b=0;b<=6;b++)box(p+up(2.08f+b*.823f),.15f,.067f,4,blue);
                box(p+up(2.07f),.54f,.17f,4,stone);
            }
            for(int i=0;i<=4;i++){
                float z=frontZ+4*i;
                box({x,4.54f,z},.44f,9.08f,.44f,blue);
                box({x,.563f,z},.71f,1.126f,.67f,a.cut);
                beam({x,5.91f,z},{6.07f*s,8.44f,z},.241f,blue);
                beam({x,8.48f,z},{0,16.06f,z},.21f,oak);
                beam({5.22f*s,11.66f,z},{2.41f*s,8.52f,z},.16f,oak);
                if(s>0){
                    box({0,8.51f,z},18.38f,.31f,.3f,oak);
                    box({0,12.18f,z},.22f,7.53f,.25f,oak);
                }
            }
            // The folding shutters are tied back, framing the unbroken sightline.
            float x0=s*5.01f;
            box({x0,2.51f,17.92f},3.33f,5.02f,.297f,brick);
            for(int j=-3;j<=3;j++)box({x0+j*.446f,2.27f,17.62f},.441f,4.45f,.168f,blue2*(.954f+.044f*cosf(float(j))));
            for(float y:{.34f,2.32f,4.292f})box({x0,y,17.49f},3.13f,.14f,.13f,blue);
            beam({s*3.57f,.39f,17.484f},{s*6.43f,4.22f,17.484f},.134f,blue);
            for(float y:{.51f,3.79f})box({s*3.98f,y,17.369f},1.01f,.108f,.05f,lead);
            box({s*3.361f,2.49f,17.77f},.275f,4.98f,.67f,blue);
            box({s*3.37f,.461f,17.74f},.345f,.922f,.72f,stone);
            windowAt({s*7.753f,2.99f,17.826f},1.65f,2.35f,blue);
            V hook(s*3.32f,3.67f,16.99f);
            beam(hook+up(.596f),hook+V(0,.596f,.68f),.084f,lead);
            pin(hook+up(.42f),hook+up(.61f),.02f,iron);
            light(hook);
            box({s*9.42f,4.15f,18.13f},.166f,8.3f,.172f,copper);
            pin({s*9.42f,.15f,18.15f},{s*9.42f,.07f,17.54f},.1f,copper);
            for(int j=0;j<=9;j++)box({s*9.42f,.14f,17.42f-j*.113f},.65f,.022f,.059f,iron);
        }
        box({0,2.27f,rear},18,4.54f,.4f,brick);
        box({0,6.73f,rear},18,4.39f,.38f,lime);
        for(int i=-2;i<=2;i++)windowAt({3.39f*i,5.93f,33.763f},2.47f,3.26f,blue);
        // Clerestory over the wide doors.
        box({0,4.91f,frontZ},18.51f,.67f,.61f,blue);
        box({0,5.169f,17.633f},18.83f,.113f,.22f,amber);
        clearPane({-8.94f,5.17f,18},{8.94f,5.17f,18},{8.94f,8.44f,18},{-8.94f,8.44f,18});
        for(int i=-12;i<=12;i++)box({.731f*i,6.84f,18},i%4==0?.162f:.062f,3.39f,.18f,blue);
        for(float y:{5.45f,6.137f,6.82f,7.51f,8.19f})box({0,y,18},18,.074f,.18f,blue);
        for(float z:{frontZ,rear})tri({-9,8.44f,z},{9,8.44f,z},{0,16.25f,z},lime);
        box({0,8.57f,17.73f},18.88f,.39f,.43f,blue);
        for(int i=-4;i<=4;i++){
            float h=7.42f-abs(i)*1.58f;
            box({1.84f*i,8.6f+h/2,17.91f},.174f,h,.188f,blue);
            if(abs(i)>1)beam({i*1.84f,8.64f,17.805f},{i*1.84f+(i<0?1.82f:-1.82f),9.96f,17.805f},.119f,blue);
        }
        box({0,11.9f,17.86f},9.71f,.16f,.17f,blue);
        mark({0,11.26f,17.59f},2.17f);
        roof({0,8.19f,26},9.66f,18.42f,8.21f,slate);
        // A weather vane above the cutting room and the old flue from the pitch stove.
        pin({0,16.39f,17.15f},{0,18.61f,17.15f},.065f,copper,7,.026f);
        pin({-1.32f,17.87f,17.15f},{1.27f,17.87f,17.15f},.045f,brass);
        tri({-1.52f,17.87f,17.15f},{-.98f,18.12f,17.15f},{-.98f,17.62f,17.15f},brass);
        tri({.59f,17.88f,17.15f},{1.16f,18.67f,17.15f},{1.16f,17.88f,17.15f},brass);
        m.globe(a.w({0,18.6f,17.15f}),V(.145f),brass);
    }
    void annex(){
        // Earlier, low rope store and its brick stair gable.
        box({-18.12f,-.22f,24.07f},18.12f,.42f,14.86f,a.cut);
        box({-18.12f,2.84f,24.17f},17.61f,5.69f,14.36f,brick);
        box({-18.12f,.61f,16.97f},17.71f,1.29f,.32f,brick2);
        box({-18.12f,1.27f,16.81f},17.91f,.16f,.36f,stone);
        for(int i=-3;i<=3;i++){
            float x=-18.12f+i*2.53f;
            if(i==-1||i==0){
                box({x,1.988f,16.695f},2.58f,3.99f,.43f,blue);
                for(int k=-3;k<=3;k++)box({x+.333f*k,2.f,16.454f},.327f,3.72f,.088f,spruce);
                for(float y:{.64f,3.26f})box({x,y,16.38f},2.44f,.128f,.084f,blue);
                ring({x+(i==0?-.94f:.94f),1.3f,16.304f},.133f,.033f,brass,9);
            }else windowAt({x,2.92f,16.872f},1.676f,2.54f,blue);
            box({x,4.82f,16.81f},2.44f,.27f,.451f,oak);
        }
        roof({-18.12f,5.14f,24.04f},9.29f,15.61f,5.43f,clay);
        for(int j=0;j<8;j++){
            float w=18.37f-j*2.27f;
            box({-18.12f,5.56f+j*.794f,16.46f},w,.772f,.414f,j%2?brick2:brick);
            box({-18.12f,5.929f+j*.794f,16.458f},w+.222f,.117f,.527f,stone);
        }
        for(int i=-1;i<=1;i++)windowAt({-18.12f+i*3.72f,6.75f,16.163f},1.69f,1.996f,cream);
        pin({-18.12f,9.37f,16.18f},{-18.12f,9.37f,13.44f},.107f,tar);
        beam({-18.12f,8.2f,16.21f},{-18.12f,9.37f,14.5f},.184f,oak);
        pin({-18.12f,9.39f,13.69f},{-18.12f,8.42f,13.69f},.028f,iron);
        ring({-18.12f,8.31f,13.69f},.194f,.091f,tar,10);
        box({-24.5f,7.306f,25.16f},1.31f,6.77f,1.31f,brick2);
        box({-24.5f,10.66f,25.16f},1.61f,.41f,1.61f,stone);
        for(int j=0;j<5;j++){
            float x=-32.f+.566f*j;
            for(int k=0;k<=2;k++){
                V p(x+.145f*k,.262f+.495f*k,20);
                pin(p-along(3.16f),p+along(3.16f),.267f,k==1?plank:honey,9,.18f);
            }
        }
        for(float z:{17.25f,21.7f})box({-30.64f,.035f,z},4.5f,.336f,.285f,tar);
        for(int j=0;j<3;j++){
            float x=-24.41f+j*.84f;
            coil({x,0,16.03f},.306f,8-j);
        }
    }
    void canvas(V head,float width,float drop,float narrow,int col){
        // Patches, boltropes and the maker's two stripes follow the SAME
        // cloth vertices. There is no overlay to flicker on a moving sail.
        constexpr int nx=26,ny=24;
        V end=head+side(width*narrow);
        pin(head-side(.33f),end+side(.3f),.08f,oak,8);
        int first=int(m.seams.size());
        m.clothGrid(Standard,nx,ny,-a.z,col?LoftSquare:LoftJib,1,m.breeze(a.w(head)),[&](float u,float v){
            float s=width*u*(narrow+v*(1-narrow)),h=drop*v;
            V p=head+V(s,-h-.25f*sinf(pi*u)*v,-v*(.145f*sinf(u*10*pi+v*.37f)+.71f*sinf(pi*u)));
            return Sample{a.w(p),u,.891f*smooth(0,.31f,v)*smooth(0,.15f,u)};
        });
        for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            Paint c=col?madder:sail;
            if(i==0||i==nx-1||j==ny-1||j==0)c=col?linen:madder;
            else if(j==ny-4||j==ny-6)c=col?linen:felt;
            else if((i>=15&&i<=17&&j>=10&&j<=12)||(i>=4&&i<=6&&j>=15&&j<17))c=col?wine:linen;
            for(int b:{0,1}){
                auto& ref=m.seams[first+2*(j*nx+i)+b];
                m.tris[ref.tri].mat.albedo=c.albedo*(.927f+.064f*((i/3)%2)+.017f*cosf(.4f*j+i*.06f));
            }
        }
    }
    void drying(){
        for(float x:{12.f,22.6f,31.87f}){
            V p(x,0,15.98f);
            pin(p-up(.25f),p+up(12.16f),.221f,oak,10,.121f);
            box(p+up(.57f),.713f,1.14f,.71f,stone);
            box(p+up(1.14f),.77f,.128f,.78f,limestone);
            for(float y:{1.57f,8.79f,10.62f,11.99f})pin(p+up(y),p+up(y+.134f),.246f,iron,9);
            beam(p+up(4.2f),p+V(0,-.115f,3.02f),.21f,oak);
            a.link(p+up(11.1f),p+V(0,.97f,6.1f),.18f,.033f,rope);
            box(p+V(0,.45f,6.1f),.341f,1.26f,.341f,tar);
            for(int k=0;k<5;k++)pin(p+up(1.9f+.068f*k),p+up(1.96f+.068f*k),.254f,rope,8);
            m.globe(a.w(p+up(12.19f)),V(.204f),brass);
        }
        for(float h:{8.86f,10.67f})a.link({12,h,15.9f},{22.6f,h,15.9f},.136f,.039f,rope);
        a.link({22.6f,10.67f,15.9f},{31.87f,10.67f,15.9f},.23f,.039f,rope);
        canvas({12.29f,10.32f,15.78f},9.43f,8.024f,.22f,0);
        canvas({22.94f,8.05f,15.79f},8.19f,6.078f,.81f,1);
        a.link({14.39f,10.334f,15.78f},{22.6f,11.871f,15.93f},.121f,.031f,rope);
        a.link({22.6f,10.431f,15.91f},{23.02f,8.071f,15.79f},.05f,.031f,rope);
        a.link({31.84f,10.57f,15.91f},{29.49f,8.071f,15.79f},.04f,.031f,rope);
        for(int i=0;i<5;i++){
            V p(16.38f+.71f*i,.033f,16.62f);
            coil(p,.262f,5);
        }
        // Mooring line reels under a small return shed.
        for(float z:{21.f,29.f})for(float x:{13.f,29.f})
            box({x,1.967f,z},.291f,4.46f,.291f,oak);
        roof({21,4.1f,25},8.72f,9.23f,2.61f,clay);
        box({21,2.01f,28.86f},16.21f,4.29f,.24f,brick2);
        box({21,-.06f,25},16.55f,.29f,8.38f,stone);
        for(int j=0;j<5;j++){
            V p(14.38f+j*3.235f,1.141f,24.279f);
            for(float s:{-1.f,1.f}){
                V q=p+side(s*.749f);
                pin(q-side(.072f),q+side(.072f),1.041f,plank,18);
                halo(q+side(.082f*s),up(),along(),.93f,.11f,iron);
            }
            pin(p-side(.831f),p+side(.831f),.186f,lead);
            for(int k=-7;k<=7;k++){
                V q=p+side(k*.09f);
                pin(q-side(.045f),q+side(.045f),.702f,j==4?tar:rope,12);
            }
        }
    }
    void cutting(){
        // Full-scale triangular cut. The last gore is still rolled, with the
        // shears, palm and a weighted tape where the stitching paused.
        auto layout=[](float u,float v){
            return V(-4.9f+9.36f*u*(.166f+.834f*v),.016f,31.94f-10.51f*v);
        };
        for(int i=0;i<13;i++){
            float l=i/13.f,r=(i+1)/13.f;
            auto b=[&](float u,float v){return layout(l+u*(r-l),v);};
            quad(b(0,0),b(1,0),b(1,1),b(0,1),i==12?madder:sail*(.92f+.047f*(i%2)));
            beam(b(0,0)+up(.01f),b(0,1)+up(.01f),.013f,linen);
        }
        for(float v:{.819f,.875f}){
            auto stripe=[&](float u,float off){return layout(u,v+off)+up(.008f);};
            quad(stripe(.012f,0),stripe(.898f,0),stripe(.898f,.024f),stripe(.012f,.024f),felt);
        }
        for(int k=0;k<17;k++)halo(layout(k/16.f,.981f)+up(.008f),side(),along(),.053f,.021f,bronze,9);
        pin({-4.96f,.217f,21.396f},{4.62f,.217f,21.396f},.207f,linen,11);
        for(float x:{-4.f,2.6f,3.7f})
            pin({x,.217f,21.396f},{x+.092f,.217f,21.396f},.221f,rope,11);
        V work(2.2f,.035f,23.96f);
        box(work,2.49f,.031f,.175f,honey);
        for(int j=-20;j<=20;j++)box(work+V(.058f*j,.021f,-.038f),.011f,.011f,j%4==0?.085f:.045f,tar);
        V hand=work+V(-.49f,.004f,.401f);
        for(float s:{-1.f,1.f}){
            halo(hand+V(.221f,0,.079f*s),side(),along(),.078f,.021f,brass,13);
            beam(hand,hand+V(.184f,0,.068f*s),.022f,iron);
            tri(hand+side(.04f),hand-along(s*.051f),hand+V(-.32f,0,.09f*s),pewter);
        }
        pin(hand,hand+up(.032f),.025f,brass);
        coil({-5.543f,0,24.51f},.412f);
        for(int j=0;j<4;j++){
            V c(7.763f,0,20.1f+3.81f*j);
            for(float s:{-1.f,1.f})for(float z:{-1.62f,1.62f})
                box(c+V(.58f*s,1.61f,z),.117f,3.22f,.117f,oak);
            for(int k=0;k<4;k++){
                V p=c+up(k*.721f+.18f);
                box(p,1.39f,.127f,3.4f,plank);
                for(int i=0;i<6;i++){
                    if((j*7+k*4+i*3)%13==1)continue;
                    V centre=p+V(0,.319f,(i-2.5f)*.513f);
                    Paint cloth=(i+2*j)%5==0?madder:(k+j+i)%4==1?felt:sail;
                    pin(centre-side(.79f),centre+side(.54f),.237f,cloth,11);
                    pin(centre-side(.814f),centre-side(.786f),.071f,tar,7);
                }
            }
        }
        for(int j=0;j<5;j++){
            V p(-7.54f,.94f,20.26f+2.884f*j);
            box(p,1.931f,.14f,2.8f,plank);
            for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
                box(p+V(s*.81f,-.47f,t*1.14f),.152f,.94f,.15f,oak);
            for(int k=0;k<4;k++){
                V spool=p+V(-.345f+.27f*k,.089f,-.633f+.166f*sinf(k*1.85f));
                pin(spool,spool+up(.318f),.053f,honey);
                pin(spool+up(.07f),spool+up(.26f),.112f,k==0?madder:linen);
            }
            coil(p+V(.319f,.075f,.511f),.268f);
            for(int k=0;k<3;k++)box(p+V(-.453f,.101f+.058f*k,.28f),.623f,.054f,1.08f,k?linen:felt);
        }
        for(float x:{-5.f,5.f})for(float z:{20.45f,26.1f,31.8f}){
            pin({x,4.71f,z},{x,8.39f,z},.022f,iron,5);
            light({x,4.27f,z});
        }
    }
    void build(){
        auto start=m.triangleCount(),old=m.threads.size();auto seed=m.seed;m.seed=505749;
        bottom();dock();tackle();shell();annex();drying();cutting();
        m.seed=seed;
        printf("SAIL dry loft and east landing %zu triangles, %zu cloth points\n",m.triangleCount()-start,m.threads.size()-old);
    }
};
