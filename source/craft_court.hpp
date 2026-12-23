// A shared repair court on the right bank, just above the boatbuilder.
// Included inside Block. A shop's z=0 is its facade, +Z enters the shop.
// The same three thresholds place the doors and wear the ground under them.
struct CraftCourt {
    Block& m;
    WestWorks a;
    V centre,across,inland;
    const Paint smoke{0x382c2b,Wood},honey{0xce9051,Wood},coal{0x302732,Plain},
        pewter{0x82939c,Metal},earth{0x82513b,Brick},russet{0x9c4430,Brick},
        verdigris{0x337271,Wood},wine{0x973831,Wood},ochre{0xc48a39,Wood},
        lime{0xedd5a2,Wall},creamwash{0xffe6bc,Wall},pine{0x2a4d4d,Wood},
        blade{0xd6cdb3,Metal},oxblood{0x843926,Fabric},hide{0xbc6434,Fabric},
        leather{0x6a382b,Fabric},linen{0xf5d8a4,Fabric},flagstone{0x8b8382,Street};
    explicit CraftCourt(Block& town):m(town),a{town}{
        centre=cut::craftBank.point({});across=-cut::heading(cut::craftBank.s);inland=rightOf(across);
    }
    void placeFrame(V p,V x,V z){a.o=p;a.x=x;a.z=z;}
    void box(V p,float w,float h,float d,Paint c){a.box(p,w,h,d,c);}
    void bar(V p,V q,float r,Paint c){a.bar(p,q,r,c);}
    void pin(V p,V q,float r,Paint c,int n=7,float end=-1){a.pin(p,q,r,c,n,end);}
    void plane(V p,V q,V r,V s,Paint c){m.quad(a.w(p),a.w(q),a.w(r),a.w(s),c);}
    void face(V p,V q,V r,Paint c){m.triangle(a.w(p),a.w(q),a.w(r),c);}
    void ball(V p,float r,Paint c){m.globe(a.w(p),V(r),c,6,3);}
    float level(float x,float z){return oldChannel::craft::bed(x,z,cut::footfall);}
    void paving(){
        // Bend the bed, not the individual painted stones. Join the seaward
        // lip to the towpath without covering the kerb or changing the bank.
        constexpr int nx=49,nz=49;
        auto grid=[&](int i,int j){
            float x=(i/float(nx)-.5f)*12.14f,z=j*(11.45f/nz)-6.1f;
            return V(x,level(x,z),z);
        };
        for(int i=0;i<nx;i++){
            for(int j=0;j<nz;j++)
                plane(grid(i,j),grid(i+1,j),grid(i+1,j+1),grid(i,j+1),flagstone);
            auto lip=[&](int k){
                V p=grid(k,0);p.z=-7.82f;p.y=on(a.w(p)).y+.069f-centre.y;return p;
            };
            plane(lip(i),lip(i+1),grid(i+1,0),grid(i,0),flagstone);
        }
        // Set back the two workshop aprons; narrow passages lead to the
        // rear yards. The roadside drain has a slab crossing at its mouth.
        for(float s:{-1.f,1.f}){
            box({s*9.04f,-.284f,-.28f},6.03f,.39f,11.51f,a.old);
            box({s*5.22f,-.212f,6.56f},2.1f,.45f,6.03f,a.cut);
            box({s*9,-.174f,4.78f},6.78f,.36f,3.52f,Paint(0x908371,Street));
            for(int i=0;i<9;i++){
                float x=s*(6.4f+i*.66f);
                box({x,-.17f,-6.07f},.653f,.207f,.36f,i==3?stone:a.old);
            }
            for(int i=0;i<11;i++){
                float z=-5.46f+.98f*i;
                box({s*5.49f,.012f*z+.002f,z},.28f,.018f,.97f,a.wet);
            }
            box({s*5.49f,-.054f,-5.31f},.38f,.034f,.67f,iron);
            for(int j=-3;j<=3;j++)box({s*5.49f,-.031f,-5.31f+j*.083f},.36f,.029f,.031f,pewter);
            float gate=s<0?-4.927f:5.64f;
            box({gate,.56f,8.6f},1.94f,1.47f,.2f,a.old);
            box({gate,1.31f,8.6f},2.12f,.14f,.29f,trim);
            m.vines(a.w({gate,1.31f,8.29f}),1.28f,5);
            // A short covered return ties the houses to their rear walls.
            // Keep a clear passage to the service yards on either side.
            float end=s<0?-6.54f:6.51f,span=fabsf(end-gate)*2;
            for(float u:{-.45f,.45f}){
                box({gate+span*u,1.47f,5.09f},.196f,3.05f,.24f,oak);
                bar({gate+span*u,2.14f,5.09f},{gate+span*u*.43f,2.83f,5.09f},.147f,oak);
            }
            box({gate,2.86f,5.09f},span+.17f,.186f,.294f,oak);
            m.beam(a.w({gate,2.99f,4.62f}),a.w({gate,3.77f,6.49f}),.15f,span+.29f,slate,across);
            bar({gate-span*.50f,2.95f,4.62f},{gate+span*.50f,2.95f,4.62f},.16f,plank);
            for(int i=-2;i<=2;i++)
                m.vines(a.w({gate+span*i*.203f,3.012f,4.55f}),.47f+.143f*(i+2),3);
            V root=a.w({s<0?-6.48f:6.35f,0,7.67f});
            m.treeAt(on(root),s<0?8.41f:7.02f);
        }
        box({.35f,-.20f,5.3f},9.12f,.39f,1.6f,stone);
        for(float s:{-1.f,1.f})box({s*9.f,-.31f,-6.28f},6.f,.27f,.48f,a.cut);
    }
    // A leaded window, with a deep reveal and one repaired glazing bar.
    void light(V p,float w,float h,Paint color,bool shutters){
        box(p,w+.24f,h+.25f,.16f,smoke);
        box(p-along(.092f),w,h,.052f,Paint(0x426074,Glass));
        for(float sign:{-1.f,1.f}){
            box(p+V(sign*(w*.5f+.044f),0,-.131f),.096f,h+.22f,.106f,oak);
            if(shutters){
                float width=.43f*w;
                V q=p+V(sign*(w*.5f+.17f+width*.5f),0,-.136f);
                for(int j=-1;j<=1;j++)box(q+side(j*width/3),width*.321f,h+.08f,.087f,color*(.94f+j*.04f));
                for(float y:{-.32f,.32f})box(q+V(0,y*h,-.061f),width,.069f,.055f,iron);
                bar(q+V(-.41f*width,-.3f*h,-.05f),q+V(.41f*width,.3f*h,-.05f),.066f,color*1.11f);
            }
        }
        for(int j=-1;j<=1;j++)box(p+V(j*w*.25f,0,-.133f),j==0?.064f:.031f,h,.045f,j==0?oak:smoke);
        for(int j=-1;j<=1;j++)box(p+V(0,j*h*.27f,-.149f),w,j==1?.063f:.032f,.044f,j==1?oak:smoke);
        box(p+V(0,-.5f*h-.15f,-.085f),w+.49f,.136f,.43f,trim);
        box(p+V(0,.5f*h+.14f,-.071f),w+.39f,.147f,.31f,oak);
    }
    // Wood doors are inset behind a dressed opening and an old, hollowed
    // threshold. Thin ends of the sill stay higher than the foot of the leaf.
    void doorway(float d,Paint color){
        V p(d,0,-.046f);
        box(p+up(1.33f),1.68f,2.79f,.19f,coal);
        for(int j=-3;j<=3;j++){
            V q=p+V(.183f*j,1.18f,-.115f);
            box(q,.18f,2.201f,.082f,color*(.955f+.043f*sinf(j*7.81f)));
            box(q+up(.40f)-along(.047f),.148f,.83f,.036f,color*.82f);
            box(q-up(.51f)-along(.047f),.148f,.638f,.036f,color*.89f);
        }
        for(float sign:{-1.f,1.f}){
            box(p+V(.746f*sign,1.24f,-.159f),.177f,2.56f,.249f,oak);
            box(p+V(.757f*sign,.269f,-.18f),.255f,.61f,.377f,a.old);
            box(p+V(.713f*sign,2.29f,-.19f),.28f,.132f,.29f,honey);
        }
        for(float h:{.22f,1.098f,2.073f}){
            box(p+V(-.256f,h,-.21f),.94f,.073f,.041f,iron);
            for(int i=0;i<3;i++)ball(p+V(-.57f+i*.33f,h,-.243f),.025f,a.brass);
        }
        box(p+V(.477f,1.16f,-.204f),.127f,.341f,.053f,iron);
        ball(p+V(.477f,1.22f,-.31f),.067f,a.brass);
        box(p+V(0,2.304f,-.183f),1.49f,.132f,.185f,smoke);
        for(int j=-2;j<=2;j++)box(p+V(.245f*j,2.484f,-.124f),.219f,.196f,.101f,Paint(0xcd9456,Glass));
        box(p+V(0,2.674f,-.163f),1.87f,.159f,.313f,oak);
        float last=0;
        for(int i=-6;i<=6;i++){
            float x=.137f*i,l=x-.0685f,r=x+.0685f;
            float h=.123f-.039f*cut::footfall*smooth(.87f,.16f,fabsf(x+.059f));
            float v=i==-6?h:last;last=h;
            Paint c=trim*(.88f+.09f*smooth(.89f,.19f,fabsf(x)));
            plane(p+V(l,v,-.58f),p+V(r,h,-.58f),p+V(r,h,-.12f),p+V(l,v,-.12f),c);
            plane(p+V(l,-.10f,-.58f),p+V(r,-.10f,-.58f),p+V(r,h,-.58f),p+V(l,v,-.58f),a.old);
        }
        for(float s:{-1.f,1.f})box(p+V(s*.894f,.047f,-.36f),.033f,.148f,.494f,stone);
        // Wall-mounted lantern, in the lee of the projecting upper floor.
        V lamp=p+V(-1.036f,2.095f,-.462f);
        bar(lamp+up(.324f),lamp+V(0,.324f,.47f),.041f,iron);
        pin(lamp-up(.224f),lamp+up(.13f),.121f,lampGlass,6,.148f);
        pin(lamp+up(.13f),lamp+up(.28f),.19f,iron,6,.045f);
        pin(lamp+up(.28f),lamp+up(.33f),.027f,iron,6);
        pin(lamp-up(.26f),lamp-up(.22f),.136f,iron,6);
        for(int j=0;j<6;j++){
            V v=disk(j*tau/6);
            pin(lamp+v*.121f-up(.224f),lamp+v*.15f+up(.14f),.012f,iron,4);
        }
    }
    void shell(int shop,float w,float h,float pitch,Paint plaster,Paint color,Paint tile){
        const float width=w/2,depth=6.24f;
        bool smith=shop==0;
        // A deep ground-floor opening. This is a working recess, not a
        // painted window. The end grain of the shelf sits inside the jambs.
        Paint low=smith?earth:plaster*.94f;
        box({0,1.42f,depth*.5f+.81f},w,3.56f,depth-1.62f,low);
        box({(-width+.1f)/2,1.42f,.81f},width+.1f,3.56f,1.62f,low);
        box({(width+3.4f)/2,1.42f,.81f},width-3.4f,3.56f,1.62f,low);
        box({1.75f,2.942f,.81f},3.3f,.46f,1.62f,oak);
        box({1.75f,-.16f,.81f},3.3f,.42f,1.62f,a.cut);
        box({1.75f,1.42f,1.576f},3.39f,2.68f,.13f,smoke);
        box({0,3.2f+(h-3.2f)/2,depth*.5f-.18f},w,h-3.2f,depth+.36f,plaster);
        for(int i=0;i<2;i++){
            float x=i?(width+3.4f)/2:(-width+.1f)/2,span=i?width-3.4f:width+.1f;
            box({x,.235f,-.027f},span,.66f,.141f,a.old);
            box({x,.58f,-.046f},span,.111f,.221f,stone);
        }
        box({0,3.16f,-.196f},w+.23f,.254f,.53f,oak);
        box({0,3.41f,-.398f},w+.22f,.185f,.184f,smoke);
        box({0,h-.1f,-.401f},w+.24f,.191f,.187f,oak);
        for(float x:{-width+.063f,-.031f,3.502f,width-.066f}){
            box({x,1.78f,-.079f},.194f,2.62f,.189f,oak);
            box({x,.35f,-.089f},.29f,.82f,.3f,stone);
        }
        for(int i=-3;i<=3;i++){
            V p(i*(w-.37f)/6,3.054f,-.319f);
            bar(p+V(0,-.369f,.288f),p+V(0,.166f,-.198f),.127f,oak);
            box(p,.162f,.165f,.45f,smoke);
            box(p-along(.233f),.154f,.141f,.05f,honey);
        }
        float mid=(h+3.34f)*.5f;
        for(int i=-1;i<=1;i++){
            V p(i*w*.313f,mid,-.40f);
            light(p,1.23f,1.48f,color,!smith||i==0);
            if(!smith||i==0){
                V trough=p+V(0,-1.028f,-.249f);
                box(trough,1.71f,.24f,.355f,shop==1?oak:color*.87f);
                for(float s:{-1.f,1.f})box(trough+side(s*.683f),.069f,.266f,.368f,iron);
                for(int j=-2;j<=2;j++){
                    V plant=trough+V(j*.30f,.216f+.037f*sinf(j*2.64f),-.069f);
                    m.leaves(a.w(plant),{.204f,.15f,.209f},66,3);
                }
            }
        }
        for(float s:{-1.f,1.f}){
            for(float k:{.162f,.491f})box({w*k*s,mid,-.392f},.151f,h-3.49f,.129f,oak);
            bar({s*(width-.135f),3.55f,-.406f},{s*(width-.87f),4.34f,-.406f},.112f,oak);
            // Half-timbered side walls, visible from the river.
            float x=s*(width+.034f);
            box({x,.211f,depth*.5f},.14f,.779f,depth+.09f,a.old);
            for(float y:{.555f,3.19f,h-.09f})box({x,y,depth*.5f},.169f,.187f,depth+.23f,oak);
            for(float u:{.086f,3.14f,depth-.05f})box({x,mid-.93f,u},.166f,h-1.18f,.169f,oak);
            for(float u:{1.57f,4.65f}){
                V win(x,mid,u);box(win,.19f,1.61f,1.438f,smoke);
                box(win+side(.111f*s),.065f,1.37f,1.244f,Paint(0x54727d,Glass));
                for(float j:{-.336f,0.f,.336f})box(win+V(.159f*s,0,j),.073f,1.37f,.049f,oak);
                box(win+V(.161f*s,.19f,0),.085f,.071f,1.27f,oak);
                box(win+V(.1f*s,-.864f,0),.351f,.119f,1.58f,trim);
            }
            bar({x,.658f,3.08f},{x,2.883f,s>0?5.88f:.33f},.137f,oak);
            // Roof pitch, verge and gutter are separate silhouettes.
            V ridge(0,h+pitch,-.79f),eave(s*(width+.31f),h-.24f,-.79f);
            m.beam(a.w(ridge+along(3.71f)),a.w(eave+along(3.71f)),.17f,7.42f,tile,a.z);
            bar(eave,ridge,.182f,smoke);
            bar(eave-along(.079f),ridge-along(.079f),.084f,honey);
            bar(eave,eave+along(7.42f),.135f,oak);
            pin(eave+up(.022f),eave+V(0,.022f,7.46f),.096f,a.patina,7);
            float drain=s*(width-.075f);
            V elbow(drain,h-.574f,-.271f);
            pin(eave+along(.482f),elbow,.079f,a.patina);
            pin(elbow,{drain,.307f,-.271f},.073f,a.patina);
            pin({drain,.307f,-.271f},{drain,.133f,-.539f},.079f,a.patina);
            for(float j:{.46f,2.21f,3.32f,h-.69f})pin({drain,j,-.271f},{drain,j+.066f,-.271f},.095f,iron);
        }
        for(float z:{-.36f,depth})
            face({-width,h,z},{width,h,z},{0,h+pitch,z},smith?russet:plaster);
        pin({0,h+pitch,-.88f},{0,h+pitch,6.65f},.133f,tile,8);
        for(int j=-3;j<=3;j++){
            float x=j*(width-.16f)/4;
            box({x,h+.5f*pitch*(1-fabsf(x)/width),-.415f},.139f,pitch*(1-fabsf(x)/width),.144f,oak);
        }
        for(float s:{-1.f,1.f})bar({s*width,h,-.432f},{0,h+pitch,-.432f},.154f,oak);
        light({0,h+1.044f,-.49f},.81f,1.03f,color,false);
        for(float x:{-1.36f,1.36f})bar({x,h,-.462f},{0,h+pitch*.61f,-.462f},.121f,oak);
        pin({0,h+pitch,-.711f},{0,h+pitch+.82f,-.711f},.044f,iron);
        ball({0,h+pitch+.52f,-.711f},.11f,a.brass);
        // A patched chimney, wider and more heavily capped at the forge.
        V stack(smith?2.46f:-2.18f,h+pitch-1.34f,4.09f);
        float flue=smith?1.18f:.74f;
        box(stack,flue,4.18f,flue,smith?earth:russet);
        for(float y:{.46f,1.64f,2.08f})box(stack+up(y),flue+.22f,.166f,flue+.21f,a.old);
        for(int j=0;j<(smith?2:1);j++){
            V pot=stack+V(smith?(j-.5f)*.559f:0,2.14f,0);
            pin(pot,pot+up(.494f),.212f,russet,8,.176f);
            pin(pot+up(.461f),pot+up(.527f),.228f,earth,8);
        }
        // Keep the supply door and deliveries on the back elevation.
        // A low return and slatted shutters read from the boatyard too.
        for(float x:{.08f-width,0.f,width-.08f})
            box({x,h*.5f,depth+.04f},.166f,h,.135f,oak);
        for(float y:{.41f,3.178f,h-.08f})
            box({0,y,depth+.047f},w,.173f,.15f,oak);
        for(float sign:{-1.f,1.f}){
            V c(sign*width*.498f,mid,depth+.041f);
            box(c,1.74f,1.76f,.21f,oak);
            box(c+along(.116f),1.516f,1.56f,.054f,Paint(0x536777,Glass));
            for(float y:{-.31f,.32f})box(c+V(0,y,.162f),1.57f,.052f,.066f,smoke);
            for(int j=-1;j<=1;j++)box(c+V(.389f*j,0,.161f),.051f,1.56f,.066f,oak);
            box(c+V(0,-.914f,.089f),1.93f,.144f,.315f,stone);
            bar({sign*width,h,depth+.05f},{0,h+pitch,depth+.05f},.161f,oak);
        }
        box({0,h+pitch*.38f,depth+.04f},.944f,1.23f,.134f,smoke);
        for(int j=0;j<6;j++)box({0,h+pitch*.38f+.382f-.151f*j,depth+.134f},.885f,.113f,.077f,color);
        float entry=shop==1?-1.27f:1.27f;
        box({entry,1.29f,depth+.121f},2.21f,2.58f,.183f,smoke);
        for(int j=-4;j<=4;j++)
            box({entry+j*.216f,1.24f,depth+.223f},.207f,2.46f,.088f,plank*(1+.094f*cosf(6.91f*j)));
        for(float y:{.306f,2.092f})box({entry,y,depth+.285f},2.11f,.091f,.063f,iron);
        box({entry,.009f,depth+.48f},2.41f,.217f,1.29f,a.old);
        for(int j=0;j<5;j++){
            float h=.087f+j*.132f;
            box({-entry*1.64f,h,depth+.67f},2.74f+.132f*cosf(2.16f*j),.121f,1.04f,j%2?oak:plank);
        }
    }
    // Trade tokens have a common wrought bracket. The silhouette within
    // each brass rim can be read across the court: anvil, plane or satchel.
    void token(int shop,Paint color){
        V p=shop==2?V(-.32f,2.43f,-2.13f):V(.09f,2.38f,-1.526f);
        V base(p.x,p.y+.703f,-.114f);
        bar(base,p+V(0,.703f,-.21f),.066f,iron);
        bar(base-up(.547f),base-along(.915f),.044f,iron);
        ball(p+V(0,.703f,-.234f),.083f,a.brass);
        for(float s:{-.19f,.19f})pin(p+along(s)+up(.307f),p+along(s)+up(.712f),.021f,iron,5);
        pin(p-side(.066f),p+side(.066f),.453f,a.brass,24);
        pin(p-side(.072f),p+side(.072f),.417f,color*.68f,24);
        Paint mark=gold;
        for(float sideSign:{-1.f,1.f}){
            V c=p+side(.083f*sideSign);
            auto tile=[&](float z,float y,float w,float h,Paint ink){box(c+V(0,y,z),.016f,h,w,ink);};
            if(shop==0){
                tile(0,-.169f,.404f,.056f,mark);tile(0,-.055f,.21f,.22f,mark);
                tile(.05f,.088f,.419f,.138f,mark);
                face(c+V(0,.15f,-.373f),c+V(0,.027f,-.15f),c+V(0,.15f,-.15f),mark);
            }else if(shop==1){
                tile(0,-.074f,.61f,.127f,mark);
                bar(c+V(0,-.05f,.107f),c+V(0,.176f,-.037f),.078f,mark);
                pin(c+V(0,-.04f,-.209f),c+V(0,.112f,-.209f),.046f,mark);
                ball(c+V(0,.103f,-.21f),.064f,mark);
            }else{
                tile(0,-.062f,.481f,.24f,mark);tile(0,.117f,.534f,.078f,mark);
                tile(0,.06f,.058f,.153f,mark);
                for(float z:{-.123f,.123f})tile(z,.181f,.036f,.119f,mark);
                tile(0,.24f,.28f,.039f,mark);
            }
        }
    }
    void table(V p,float w,Paint timber){
        for(float s:{-1.f,1.f}){
            for(float t:{-.311f,.311f})box(p+V(s*(w/2-.158f),.361f,t),.134f,.943f,.128f,oak);
            box(p+V(s*(w/2-.158f),.274f,0),.137f,.103f,.85f,plank);
            box(p+V(0,.681f,s*.311f),w-.22f,.176f,.109f,timber);
        }
        box(p+up(.266f),w-.28f,.138f,.098f,oak);
        for(int i=-1;i<=1;i++)box(p+V(0,.818f,.303f*i),w,.117f,.297f,timber*(1-.047f*i));
        for(float x:{-.41f,.41f})for(float z:{-.316f,.316f})
            pin(p+V(x*w,.874f,z),p+V(x*w,.881f,z),.018f,iron,6);
    }
    void handle(V p,V dir,float length,float r,Paint wood){
        V e=dir*length;
        pin(p,p+e*.17f,r*.85f,a.brass,8);
        pin(p+e*.17f,p+e*.81f,r*.89f,wood,9,r*1.13f);
        pin(p+e*.81f,p+e,r*1.13f,wood,9,r*.82f);
    }
    void bladeRack(V p,int n){
        box(p,.316f*n,.129f,.194f,oak);
        for(int i=0;i<n;i++){
            V q=p+V(.293f*(i-(n-1)*.5f),.119f,-.091f);
            handle(q,up(),.226f,.036f,i%2?smoke:honey);
            float h=.294f+(i%3)*.041f;
            plane(q-side(.036f),q+side(.075f),q+V(.072f,-h,.012f),q+V(-.039f,-h-.089f,.012f),pewter);
            face(q+V(.072f,-h,.012f),q+V(-.039f,-h-.089f,.012f),q+V(-.039f,-h-.032f,.012f),blade);
        }
    }
    void forge(){
        // Deep, soot-black hood; only a few coals are still bright.
        box({1.785f,.495f,.83f},2.53f,.941f,1.14f,earth);
        box({1.785f,.986f,.811f},2.69f,.158f,1.279f,a.cut);
        box({1.785f,1.56f,1.24f},2.45f,1.28f,.317f,coal);
        for(float s:{-1.f,1.f})box({1.785f+s*1.102f,1.498f,.84f},.277f,1.07f,1.06f,russet);
        for(int i=0;i<4;i++)box({1.785f,2.08f+.201f*i,.783f},2.68f-.363f*i,.207f,1.46f-.153f*i,iron);
        box({1.785f,1.978f,.771f},2.82f,.127f,1.551f,a.rust);
        for(int j=-5;j<=5;j++)ball({1.785f+.205f*j,1.982f,-.032f},.034f,a.brass);
        for(int j=0;j<27;j++){
            V p(1.675f+.483f*sinf(1.79f*j),1.13f+.084f*cosf(j*2.67f),.76f+.188f*sinf(j*.77f));
            ball(p,.092f+(j%3)*.023f,j%3==0?Paint(0xff772e,Bulb):coal);
        }
        for(int j=-4;j<=4;j++)
            pin({1.734f+j*.154f,1.063f,.395f},{1.734f+j*.154f,1.249f,.395f},.019f,iron,5);
        bar({1.054f,1.18f,.393f},{2.42f,1.18f,.393f},.034f,iron);
        // Horn and waist on a bound elm block. A second hammer waits flat.
        V t(1.31f,0,-1.336f);
        pin(t-up(.07f),t+up(.639f),.353f,oak,12,.308f);
        for(float h:{.171f,.523f})pin(t+up(h),t+up(h+.056f),.353f-.055f*h,iron,12);
        box(t+up(.681f),.571f,.104f,.383f,iron);
        box(t+up(.806f),.347f,.216f,.259f,iron);
        box(t+up(.936f),.725f,.153f,.267f,iron);
        box(t+up(1.021f),.734f,.035f,.274f,pewter);
        pin(t+V(-.356f,.944f,0),t+V(-.724f,1.014f,0),.103f,iron,9,.018f);
        table({2.85f,0,-.816f},1.596f,plank);
        bladeRack({2.85f,1.47f,-.63f},4);
        for(float x:{2.31f,3.38f})box({x,1.183f,-.58f},.076f,.663f,.077f,smoke);
        pin({2.421f,.921f,-1.053f},{3.047f,.932f,-1.14f},.042f,honey,7,.034f);
        box({2.478f,.969f,-1.06f},.131f,.154f,.319f,iron);
        // The fourth sample, borrowed from the maker across the court.
        handle({3.14f,.922f,-1.18f},unit(V(.93f,0,.36f)),.268f,.041f,oak);
        for(int j=0;j<3;j++){
            V head(-3.62f+j*.342f,1.98f,-.245f);
            bar(head,head-up(.617f+.134f*j),.067f,honey);
            box(head,.244f+.047f*j,.131f,.142f,iron);
        }
        box({-3.28f,1.88f,-.147f},1.23f,.126f,.11f,oak);
        // Grinding wheel, iron axle and the trough underneath it.
        V c(-3.23f,.983f,-1.086f);
        for(float s:{-.22f,.22f}){
            box(c+V(0,-.588f,s),1.12f,.221f,.071f,oak);
            for(float k:{-.48f,.48f})bar(c+along(s),c+V(k,-.994f,s),.119f,oak);
        }
        pin(c-along(.123f),c+along(.126f),.467f,Paint(0x9e9483,Marble),32);
        pin(c-along(.149f),c-along(.121f),.158f,iron,12);
        for(int i=0;i<4;i++){
            float angle=i*pi*.5f+.43f;
            ball(c+V(.123f*cosf(angle),.123f*sinf(angle),-.151f),.014f,a.brass);
        }
        pin(c-along(.312f),c+along(.309f),.102f,iron,10);
        bar(c-along(.32f),c+V(.159f,.103f,-.321f),.043f,iron);
        pin(c+V(.159f,.103f,-.321f),c+V(.159f,.103f,-.521f),.043f,honey);
    }
    void joinery(){
        // Pale billets drying behind the open bench, dark finished handles.
        for(int row=0;row<4;row++){
            float h=.56f+.469f*row;
            box({1.74f,h,.93f},3.11f,.11f,.85f,oak);
            for(int j=0;j<7;j++){
                float x=.53f+.384f*j;
                int count=1+(j*4+row*2)%3;
                for(int k=0;k<count;k++)
                    box({x,h+.111f+.105f*k,.78f+.079f*cosf(float(j+k))},.344f,.101f,.904f,(k+row)%2?honey:plank);
            }
        }
        for(float x:{.226f,3.248f})box({x,1.42f,.613f},.132f,2.77f,.141f,oak);
        table({1.704f,0,-1.132f},3.19f,honey);
        // A vise and a plane astride an unfinished ash board.
        box({1.68f,.923f,-1.266f},2.62f,.093f,.331f,Paint(0xe7b97a,Wood));
        box({.69f,.764f,-1.636f},.4f,.296f,.116f,plank);
        pin({.69f,.744f,-1.667f},{.69f,.744f,-1.846f},.065f,iron,8);
        pin({.55f,.562f,-1.81f},{.77f,.881f,-1.81f},.022f,honey);
        V q(1.49f,1.036f,-1.248f);
        box(q,.464f,.123f,.148f,oak);
        box(q-up(.049f),.468f,.034f,.151f,pewter);
        bar(q-side(.055f),q+V(.058f,.218f,0),.069f,iron);
        pin(q+side(.147f),q+V(.176f,.154f,0),.032f,plank);
        ball(q+V(.176f,.151f,0),.044f,oak);
        for(int i=0;i<12;i++){
            V start(1.74f+.048f*i,.971f,-1.29f+.078f*sinf(2.23f*i));
            float r=.017f+.004f*(i%3);
            V last=start;
            for(int j=1;j<8;j++){
                float t=j*.981f;
                V next=start+V(sinf(t)*r,(1-cosf(t))*r,.003f*j);
                plane(last,next,next+along(.022f),last+along(.022f),linen);
                last=next;
            }
        }
        // Customers compare grips at hand height. One has gone for fitting.
        for(float x:{.46f,2.949f})box({x,1.126f,-.813f},.091f,.66f,.081f,oak);
        box({1.71f,1.388f,-.837f},2.61f,.124f,.142f,smoke);
        for(int j=0;j<10;j++){
            V root(.646f+.239f*j,1.376f,-.967f);
            box(root+V(0,-.021f,.058f),.111f,.076f,.152f,j==3?honey:oak);
            pin(root+up(.015f),root+up(.022f),.042f,a.brass,7);
            if(j==3){
                pin(root+up(.021f),root+up(.023f),.029f,coal,7);
                continue;
            }
            handle(root,unit(V(.064f,.84f,-.33f)),.244f+.024f*(j%3),.041f,j%3==0?oak:j%3==1?honey:wine);
        }
        for(int j=0;j<8;j++){
            V u(-3.76f+(j%4)*.277f,.02f,-.977f-(j/4)*.235f);
            m.beam(a.w(u),a.w(u+V(.08f,1.884f+.24f*(j%4),.632f)),.247f,.123f,j%3?honey:plank,a.z);
        }
        m.barrel(a.w({-3.87f,.02f,-1.802f}));
    }
    void satchel(V p,float scale,Paint color){
        auto pt=[&](float x,float y,float z){return p+V(x,y,z)*scale;};
        box(p,.368f*scale,.329f*scale,.142f*scale,color);
        box(pt(0,.068f,-.067f),.389f*scale,.189f*scale,.044f*scale,color*1.16f);
        for(float s:{-1.f,1.f}){
            pin(pt(s*.174f,-.159f,0),pt(s*.174f,.158f,0),.066f*scale,color*.9f,8);
            pin(pt(s*.174f,.127f,-.049f),pt(s*.174f,.008f,-.079f),.036f*scale,color*1.07f,6);
            bar(pt(s*.213f,.142f,.026f),pt(s*.213f,-.141f,.026f),.011f*scale,color*1.19f);
        }
        for(int j=-7;j<=7;j++)
            box(pt(.023f*j,-.012f,-.092f),.012f*scale,.005f*scale,.004f*scale,linen);
        for(float s:{-.133f,.133f}){
            box(pt(s,-.022f,-.104f),.044f*scale,.233f*scale,.023f*scale,leather);
            box(pt(s,-.049f,-.122f),.061f*scale,.051f*scale,.013f*scale,a.brass);
            box(pt(s,-.049f,-.131f),.035f*scale,.028f*scale,.009f*scale,color);
            ball(pt(s,.054f,-.124f),.01f*scale,a.brass);
            bar(pt(s,.148f,0),pt(.53f*s,.234f,0),.023f*scale,leather);
        }
        bar(pt(-.077f,.234f,0),pt(.077f,.234f,0),.031f*scale,leather);
    }
    void leatherwork(){
        // Rolls of finished leather, not a tannery. Hide the wet process.
        for(int i=0;i<3;i++){
            float h=.67f+.56f*i;
            box({1.742f,h,.951f},3.15f,.081f,1.16f,oak);
            for(int j=0;j<8;j++){
                V p(.43f+.368f*j,h+.197f,.47f+.084f*cosf(i*2.16f+j));
                Paint c=(i+j)%4==0?hide:j%2==0?oxblood:i==2?pine:leather;
                pin(p,p+along(.942f),.153f,c,11);
                pin(p-along(.005f),p+along(.013f),.105f,c*.72f,10);
                pin(p-along(.01f),p+along(.014f),.058f,smoke,9);
            }
        }
        table({1.782f,0,-1.064f},3.28f,oak);
        for(int j=0;j<5;j++){
            V p(.514f+j*.56f,.901f,-1.453f);
            plane(p,p+side(.537f),p+V(.537f,-.568f,-.064f),p+V(0,-.532f,-.091f),j%2?hide:leather);
            plane(p,p+side(.537f),p+V(.537f,0,.835f),p+along(.835f),j%2?hide:leather);
        }
        satchel({1.946f,1.101f,-1.219f},1.18f,oxblood);
        satchel({2.62f,1.077f,-1.024f},1.04f,hide);
        box({-3.122f,2.19f,-.156f},1.52f,.14f,.135f,oak);
        for(int j=0;j<3;j++){
            V p(-3.61f+.465f*j,2.19f,-.241f);
            float drop=.48f+.166f*(j%2);
            pin(p,p-along(.084f),.035f,a.brass);
            for(float s:{-.169f,.169f})bar(p-along(.033f),p+V(s,-drop,-.064f),.027f,leather);
            satchel(p+V(0,-drop-.104f,-.081f),.824f,j==0?hide:j==1?pine:oxblood);
        }
        for(int j=0;j<3;j++){
            V p(.773f,.903f,-.899f-j*.194f);
            handle(p+up(.021f),-side(),.214f,.023f,j==0?honey:oak);
            Paint cover=j==1?blade:oxblood;
            float thick=j==1?.006f:.022f;
            V l=p-along(.049f),r=p+along(.044f),u=p+V(.411f,0,.056f),v=p+V(.326f,0,-.048f);
            if(j==1)u+=V(.02f,0,-.066f);
            plane(l+up(thick),r+up(thick),u+up(thick),v+up(thick),cover);
            for(auto pair:{std::pair{l,r},std::pair{r,u},std::pair{u,v},std::pair{v,l}})
                plane(pair.first,pair.second,pair.second+up(thick),pair.first+up(thick),cover*.76f);
            if(j!=1){
                for(int k=0;k<11;k++)
                    box(p+V(.031f+k*.028f,.024f,-.034f),.014f,.004f,.006f,linen);
                box(p+V(.028f,.024f,-.003f),.023f,.01f,.097f,leather);
                ball(p+V(.028f,.031f,.017f),.007f,a.brass);
            }
        }
        // Hand-woven sunshade, alternating broad coloured gores and fine
        // pale stripes. Keep the arched hem above the hanging bags.
        for(float x:{.284f,3.74f})bar({x,1.899f,-.119f},{x,2.347f,-2.112f},.056f,oak);
        pin({.208f,2.346f,-2.106f},{3.836f,2.346f,-2.106f},.047f,oak);
        for(int j=0;j<8;j++){
            float x=.29f+j*.43f;
            for(int i=0;i<6;i++){
                auto hem=[&](float u,float v){
                    return V(x+u*.43f,2.969f-.593f*v-.102f*sinf(pi*v)-.038f*sinf(pi*u),-.088f-2.07f*v);
                };
                float l=i/6.f,r=(i+1)/6.f;
                Paint cloth=(i==0||i==5)?linen:Paint(0x27706e,Fabric);
                for(int k=0;k<3;k++)plane(hem(l,k/3.f),hem(r,k/3.f),hem(r,(k+1)/3.f),hem(l,(k+1)/3.f),cloth);
                plane(hem(l,1),hem(r,1),hem(r,1)-up(.117f+.086f*sinf(pi*r)),hem(l,1)-up(.117f+.086f*sinf(pi*l)),cloth);
            }
        }
    }
    void build(){
        size_t first=m.triangleCount();
        auto before=m.seed;m.seed=3843109;
        placeFrame(centre,across,inland);paving();
        for(int i=0;i<3;i++){
            V sill=oldChannel::craft::sill(i);
            V axis=i==0?across:(i==1?inland:-inland),normal=rightOf(axis);
            float d=i==0?-1.60f:i==1?-1.89f:-1.88f;
            placeFrame(centre+across*sill.x+inland*sill.z-axis*d+up(.012f*sill.z),axis,normal);
            Paint color=i==0?wine:i==1?ochre:verdigris;
            if(i==0)shell(0,8.86f,6.06f,4.092f,lime,color,slate);
            if(i==1)shell(1,8.73f,6.42f,3.31f,Paint(0xe2b470,Wall),color,a.rust);
            if(i==2)shell(2,8.39f,5.84f,3.94f,creamwash,color,Paint(0x415766,Shingle));
            doorway(d,color);token(i,color);
            if(i==0)forge();
            if(i==1)joinery();
            if(i==2)leatherwork();
        }
        placeFrame(centre,across,inland);
        // Leave a full pot radius outside the benches, including the
        // projecting leaves, and keep the corner drain grates exposed.
        for(V p:{V(-4.97f,0,3.18f),V(-4.03f,0,3.61f),V(4.674f,0,3.92f),V(4.68f,0,-5.34f)}){
            p.y=level(p.x,p.z);
            m.pot(a.w(p),p.z>3.6f?.91f:1.23f);
        }
        m.lantern(a.w({-5.04f,-.062f,-5.29f}),3.11f,true);
        // The offcut store faces the stacked boat timbers downstream.
        // A stepped edging runs down to the old towpath.
        for(float sign:{-1.f,1.f}){
            box({sign*13.52f,-.21f,-1.62f},3.58f,.243f,8.91f,Paint(0xaa9171,Street));
            for(int j=0;j<7;j++)
                box({sign*15.29f,-.179f,-5.42f+j*1.27f},.25f,.278f,1.248f,stone);
            for(int j=0;j<4;j++){
                V p(sign*14.791f,-.146f,3.428f+1.33f*j);
                pin(p,p+up(1.46f),.109f,oak,6);
                if(j<3)for(float y:{.516f,1.177f})bar(p+up(y),p+up(y)+along(1.33f),.107f,plank);
            }
        }
        m.seed=before;
        printf("CRAFT three fronts and worn court: %zu triangles\n",m.triangleCount()-first);
    }
};
