// Within Lodge. Same stair bay, viewed from the washstand, the common
// bath below it, and the keeper's inspection landing below the bath.
    int waterWing=loom::waterworks::east;
    Paint jade{0x317671,Marble},seaTile{0x225254,Marble};
    const Paint creamTile{0xeddfbd,Marble},
        porcelain{0xfff8da,Plain},patina{0x41716a,Metal},copper{0xc67647,Metal},
        shadow{0x14262c,Plain},grit{0xb89d7f,Marble};
    void pipe(V a,V b,float r,Paint p,int n=10){
        m.rod(world(a),world(b),r,p,n);
    }
    void bandRing(V c,V u,V v,float r,Paint p,int count=18){
        auto point=[&](int i){return c+u*cosf(i*tau/count)+v*sinf(i*tau/count);};
        for(int i=0;i<count;i++)pipe(point(i),point(i+1),r,p,7);
    }
    // Revolved, open ceramic sections. Each station has an outer lip,
    // the inner glaze, and a smaller shadow at the outlet.
    void glaze(V c,float width,float depth,float h,bool closet){
        float r[]={.43f,.73f,.935f,1,.985f,.912f,.85f,.61f,.173f};
        float y[]={-.99f,-.81f,-.54f,-.132f,0,.012f,-.2f,-.54f,-.731f};
        auto pt=[&](int j,int k){
            float a=j*tau/22;
            return world(c+V(cosf(a)*width*r[k],y[k]*h,sinf(a)*depth*r[k]));
        };
        for(int k=0;k<8;k++)for(int j=0;j<22;j++)
            m.quad(pt(j,k),pt(j,k+1),pt(j+1,k+1),pt(j+1,k),
                k<3?creamTile:porcelain*(k<6?1.f:.87f-.088f*(k-6)));
        cone(c-up(.76f*h),.024f,.063f,.063f,closet?seaTile:bronze);
        if(closet)bandRing(c+up(.028f),side(.88f*width),along(.89f*depth),.04f,walnut,24);
    }
    void crossTap(V base,float s){
        V bend=base+side(s*.246f);
        pipe(base,bend,.025f,brass);
        pipe(bend+up(.012f),bend-up(.094f),.024f,brass);
        pipe(bend-up(.08f),bend-up(.104f),.033f,bronze);
        V hub=base+side(s*.084f);
        pipe(hub,hub+up(.086f),.017f,copper);
        pipe(hub+up(.088f)-along(.068f),hub+up(.088f)+along(.068f),.015f,brass);
        orb(hub+up(.097f),{.031f,.015f,.031f},porcelain);
        pipe(base-side(s*.024f),base+side(s*.021f),.058f,bronze);
    }
    void grate(float x,float y,float z,float w){
        box(x,y+.01f,z,w,.018f,.152f,shadow);
        for(float s:{-.08f,.08f})box(x,y+.021f,z+s,w+.025f,.016f,.019f,bronze);
        int slots=int(w/.057f);
        for(int j=0;j<slots;j++)box(x-w*.5f+(j+.5f)*w/slots,y+.022f,z,.02f,.014f,.146f,j%8?iron:bronze);
    }
    void folded(V p,float a,int n){
        for(int j=0;j<n;j++){
            float x=p.x+.018f*(j%2),y=p.y+.042f+j*.082f;
            box(x,y,p.z,a,.08f,.302f,j==1?green:ivory);
            box(x+a*.307f,y,p.z,.018f,.083f,.307f,j==1?piping:wine);
            box(x+a*.371f,y,p.z,.009f,.083f,.307f,j==1?piping:wine);
        }
    }
    void bathCase(int tier){
        namespace w=loom::waterworks;
        float y=w::base(tier);
        bool service=tier==0;
        Paint paleStone=service?Paint(0x605b51,Stone):plaster;
        if(tier!=1)box(59.2f,y-.07f,22.2f,5.6f,.14f,9.2f,service?stone:ash);
        // The middle level already has a structural deck.
        box(59.2f,y+.003f,22.2f,5.55f,.014f,9.139f,service?Paint(0x635949,Marble):grit);
        for(float z:{17.651f,26.749f})box(59.2f,y+1.74f,z,5.6f,3.474f,.102f,paleStone);
        box(61.946f,y+1.746f,22.2f,.108f,3.49f,9.2f,paleStone);
        float door=tier==2?baths::topGate:baths::lowGate;
        float span=tier==2?.577f:.711f;
        for(float s:{-1.f,1.f}){
            float z=door+s*span,edge=s<0?w::start:w::end;
            box(56.406f,y+1.767f,(edge+z)*.5f,.189f,3.534f,fabsf(edge-z),paleStone);
            box(56.401f,y+1.211f,z,.296f,2.422f,.091f,walnut);
            box(56.401f,y+.135f,z,.334f,.27f,.135f,bronze);
        }
        box(56.406f,y+2.96f,door,.182f,1.12f,span*2,plaster);
        box(56.401f,y+2.371f,door,.331f,.166f,2*span+.14f,ash);
        box(56.378f,y+.016f,door,.27f,.03f,span*2,bronze);
        if(service){
            box(56.515f,y+1.18f,door,.126f,2.36f,1.434f,walnut);
            for(float h:{.29f,1.89f})box(56.596f,y+h,door,.043f,.108f,1.42f,iron);
            return;
        }
        // Entrance emblems show a wave or a basin even from a distance.
        box(56.2f,y+2.399f,door,.076f,.344f,.536f,green);
        for(int j=0;j<2;j++)for(int i=0;i<10;i++){
            auto at=[&](int a){return V(56.148f,y+2.364f+j*.087f+.025f*sinf(a*1.06f),door+(a-5)*.036f);};
            beam(at(i),at(i+1),.017f,gold);
        }
        if(tier==2)box(56.145f,y+2.314f,door,.021f,.022f,.33f,ivory);
        for(int i=0;i<=waterWing;i++)
            box(56.143f,y+2.535f,door+.087f*(i-waterWing*.5f),.022f,.034f,.041f,brass);
        {
            float x=61.871f;
            box(x,y+.775f,22.2f,.055f,1.55f,9.06f,jade);
            for(float h:{.084f,1.49f,1.583f})box(x-.024f,y+h,22.2f,.093f,.048f,9.05f,h==1.49f?bronze:seaTile);
        }
        for(float z:{17.737f,26.661f}){
            box(59.2f,y+.78f,z,5.396f,1.565f,.065f,jade);
            box(59.2f,y+1.528f,z,5.416f,.071f,.099f,bronze);
            box(59.2f,y+.107f,z,5.42f,.169f,.114f,seaTile);
        }
        // Real, high-level openings are represented by obscured lights
        // on both faces of the outside wall. No view into a wet room.
        for(int i=0;i<3;i++){
            float z=tier==1?23.531f+i*1.232f:18.533f+i*1.217f;
            for(float s:{-1.f,1.f}){
                float x=61.947f+s*.089f;
                box(x,y+2.369f,z,.081f,1.34f,.967f,s<0?Paint(0x5eafb7,LeadLight):blue);
                for(float a:{-.523f,.523f})box(x+s*.026f,y+2.362f,z+a,.144f,1.51f,.103f,trim);
                for(float h:{1.689f,3.071f})box(x+s*.05f,y+h,z,.19f,.101f,1.145f,trim);
                box(x+s*.053f,y+2.373f,z,.035f,1.343f,.046f,bronze);
                box(x+s*.053f,y+2.513f,z,.043f,.043f,.973f,bronze);
            }
        }
        for(float z:{18.04f,20.421f,22.79f,26.355f}){
            box(59.2f,y+3.309f,z,5.445f,.211f,.171f,walnut);
            for(float s:{-1.f,1.f})
                beam({59.2f+2.68f*s,y+2.577f,z},{59.2f+1.989f*s,y+3.295f,z},.124f,ash);
        }
        lamp(59.15f,y+2.582f,19.67f,.707f,.158f);
        for(float x:{57.607f,60.69f})lamp(x,y+2.635f,24.108f,.716f,.157f);
    }
    void upstairsWash(){
        using namespace baths;
        constexpr float y=roomY;
        // An offset door and a tiled partition hide all cubicles.
        box(58.016f,y+1.223f,22.5f,3.12f,2.446f,.163f,jade);
        box(58.016f,y+2.46f,22.5f,3.15f,.084f,.208f,ash);
        for(int j=0;j<10;j++)box(56.581f+.323f*j,y+2.872f,22.5f,.066f,.76f,.066f,walnut);
        for(int i=0;i<=4;i++){
            float x=chamber(0)-.671f+1.342f*i;
            box(x,y+1.188f,18.692f,.09f,2.376f,1.965f,i<2?panel:seaTile);
            box(x,y+1.23f,19.661f,.111f,2.46f,.13f,ash);
            box(x,y+2.361f,18.69f,.114f,.073f,1.989f,bronze);
        }
        box(59.17f,y+2.369f,19.658f,5.411f,.116f,.135f,walnut);
        for(int i=0;i<2;i++){
            float x=chamber(i);
            // High cistern, separate pull, ceramic pan and oval timber seat.
            box(x,y+1.966f,17.981f,.76f,.427f,.312f,seaTile);
            for(float h:{1.761f,2.196f})box(x,y+h,17.981f,.813f,.053f,.373f,bronze);
            pipe({x,y+.31f,18.026f},{x,y+1.784f,18.026f},.039f,copper);
            pipe({x,y+1.934f,18.119f},{x+.432f,y+1.934f,18.119f},.016f,brass);
            pipe({x+.398f,y+1.94f,18.129f},{x+.398f,y+1.151f,18.129f},.007f,brass);
            orb({x+.398f,y+1.141f,18.129f},{.031f,.084f,.031f},ash);
            cone({x,y,18.36f},.254f,.17f,.116f,porcelain,16);
            box(x,y+.311f,18.095f,.246f,.18f,.29f,creamTile);
            glaze({x,y+.422f,18.437f},.243f,.315f,.279f,true);
            pipe({x+.393f,y+.73f,18.703f},{x+.632f,y+.73f,18.703f},.013f,bronze);
            box(x+.537f,y+.649f,18.777f,.118f,.161f,.009f,ivory);
            pipe({x+.418f,y+.73f,18.703f},{x+.581f,y+.73f,18.703f},.075f,ivory);
            // The first door rests against the divider. The other is bolted.
            float u=i?x:x-.553f,v=i?19.653f:19.057f;
            for(int j=-3;j<=3;j++)
                box(u+(i?.172f*j:0),y+1.182f,v+(i?0:.17f*j),i?.17f:.063f,2.106f,i?.062f:.168f,panel);
            for(float h:{.246f,2.12f})box(u,y+h,v,i?1.21f:.09f,.086f,i?.09f:1.181f,ash);
            box(u+.064f,y+1.017f,v+.051f,.18f,.07f,.057f,brass);
            if(i)box(u+.425f,y+1.046f,v+.066f,.112f,.107f,.025f,wine);
            float sx=chamber(2+i);
            crossTap({sx-.62f,y+.943f,18.396f},1);
            pipe({sx,y+1.035f,17.847f},{sx,y+2.112f,17.847f},.018f,copper);
            pipe({sx,y+2.112f,17.847f},{sx,y+2.112f,18.374f},.019f,copper);
            cone({sx,y+1.986f,18.374f},.127f,.113f,.019f,bronze,16);
            grate(sx,y,19.29f,.76f);
            for(int j=0;j<18;j++){
                float step=i?.066f:.013f;
                auto fold=[&](int k,float h){
                    return world({sx-.595f+k*step,y+h,19.612f+.039f*cosf(k*1.481f)});
                };
                for(int k=0;k<3;k++){
                    float h[]={.137f,.232f,.259f,2.312f};
                    m.quad(fold(j,h[k]),fold(j,h[k+1]),fold(j+1,h[k+1]),fold(j+1,h[k]),k==1?piping:green);
                }
            }
        }
        box(61.566f,y+.778f,24.655f,.596f,.086f,3.628f,seaTile);
        box(61.245f,y+.786f,24.655f,.045f,.086f,3.649f,bronze);
        for(int i=0;i<3;i++){
            float z=vanity(i);
            box(61.681f,y+.376f,z,.246f,.712f,.229f,creamTile);
            glaze({61.517f,y+.927f,z},.236f,.326f,.147f,false);
            crossTap({61.815f,y+1.088f,z},-1);
            box(61.806f,y+1.736f,z,.092f,1.047f,.782f,walnut);
            box(61.751f,y+1.736f,z,.031f,.968f,.716f,brass);
            box(61.728f,y+1.736f,z,.023f,.912f,.669f,Paint(0x9bb6ae,exporting?Metal:LookingGlass));
            if(i!=1){
                cone({61.557f,y+.821f,z+.452f},.128f,.053f,.063f,i?porcelain:jade,12);
                beam({61.54f,y+.87f,z+.457f},{61.483f,y+1.08f,z+.489f},.016f,ash);
            }
            orb({61.491f,y+.855f,z-.431f},{.069f,.035f,.045f},i==2?jade:ivory);
            if(i==1){
                for(int l=0;l<2;l++){
                    float h=y+.698f-l*.022f;
                    box(61.253f,h,z,.061f,.021f,.639f,brass);
                }
                box(61.207f,y+.492f,z,.061f,.445f,.4f,ivory);
                for(float h:{.311f,.348f})box(61.173f,y+h,z,.012f,.014f,.401f,green);
            }
        }
        box(56.567f,y+1.085f,23.829f,.115f,2.17f,2.23f,walnut);
        for(int i=0;i<5;i++){
            box(56.747f,y+.334f+.429f*i,23.829f,.49f,.058f,2.19f,ash);
            if(i<4)for(int j=0;j<4;j++)if((j+i*3)%5)
                folded({56.859f,y+.366f+.429f*i,23.038f+j*.535f},.283f,1+(i*2+j)%3);
        }
        for(int j=0;j<5;j++)box(56.792f,y+1.164f,22.756f+j*.535f,.48f,1.824f,.048f,panel);
    }
    void changingRoom(){
        namespace w=loom::waterworks;
        constexpr float y=hallY;
        // Two open courses. Each pair of shelves shares one coloured inlay;
        // the student can find their clothes by touch, no key or lock.
        constexpr int bays=w::shelves/2;
        box(59.77f,y+1.174f,17.823f,3.89f,2.278f,.107f,walnut);
        for(int i=0;i<=bays;i++){
            float x=baths::locker(i);
            box(x-.237f,y+1.054f,18.032f,.047f,2.064f,.496f,panel);
            if(i==bays)continue;
            for(int j=0;j<2;j++){
                float h=y+.276f+j*.871f;
                box(x,h+.65f,17.982f,.039f,.041f,.235f,bronze);
                cone({x,h+.667f,18.081f},.043f,.014f,.022f,brass,7);
                int turn=waterWing==w::east?0:waterWing+1;
                if((i+2*j+turn)%5==0){
                    // Folded cloak; the cuff hangs down over one edge.
                    Paint cloth=j?green:wine;
                    for(int k=0;k<3;k++)
                        box(x+.012f*k,h+.085f+k*.064f,18.073f,.354f,.071f,.327f,k?cloth:linen);
                    box(x+.055f,h+.191f,18.236f,.119f,.139f,.036f,cloth);
                    box(x+.055f,h+.145f,18.257f,.121f,.019f,.011f,piping);
                    orb({x-.081f,h+.184f,18.249f},{.022f,.022f,.01f},brass);
                }else if((i+j*3+turn)%4==1)folded({x-.021f,h+.043f,18.068f},.332f,i==5?1:2);
                else if(i==3&&!j){
                    box(x,h+.119f,18.052f,.298f,.144f,.232f,green);
                    box(x,h+.186f,18.063f,.269f,.02f,.229f,walnut);
                    box(x,h+.153f,18.174f,.051f,.042f,.011f,brass);
                }
                box(x,h,18.313f,.108f,.054f,.021f,bronze);
                box(x,h,18.329f,.071f,.032f,.013f,i%3==0?wine:i%3==1?jade:piping);
            }
            for(float s:{-1.f,1.f})
                beam({x+s*.204f,y+2.067f,18.281f},{x,y+2.176f,18.281f},.039f,ash);
        }
        for(float h:{.276f,1.147f,2.018f,2.226f})
            box(59.769f,y+h,18.043f,3.856f,.077f,.52f,h>2.2f?walnut:ash);
        for(float h:{.19f,2.296f})box(59.767f,y+h,18.094f,3.924f,.077f,.505f,ash);
        // Dry side dog-leg. Keep the shared stairs blind to the whole bench.
        auto screen=[&](float x,float z,float length){
            box(x,y+1.144f,z,.094f,2.287f,length,green);
            for(float s:{-1.f,1.f})box(x,y+1.571f,z+s*(length*.5f-.037f),.121f,3.151f,.088f,walnut);
            for(float h:{.133f,1.917f,2.269f})box(x,y+h,z,.139f,.079f,length,ash);
            for(float a=.158f;a<length-.067f;a+=.155f)box(x,y+2.725f,z-length*.5f+a,.061f,.868f,.041f,walnut);
        };
        screen(57.69f,18.614f,1.8f);
        screen(baths::gateLeft,19.912f,1.043f);
        // Air can escape through the grille above the panelling.
        for(bool right:{false,true}){
            float l=right?baths::gateRight:56.477f,r=right?61.853f:baths::gateLeft;
            box((l+r)*.5f,y+1.094f,20.432f,r-l,2.188f,.127f,panel);
            for(float x=l+.011f;x<r;x+=.221f)
                box(x,y+1.57f,20.43f,.072f,3.137f,.183f,walnut);
            for(float h:{.167f,2.15f,3.079f})box((l+r)*.5f,y+h,20.433f,r-l,.089f,.184f,ash);
            box(right?l:r,y+1.559f,20.425f,.131f,3.122f,.189f,walnut);
        }
        box(59.495f,y+2.47f,20.438f,1.528f,.118f,.163f,ash);
        for(int i=0;i<3;i++)box(60.994f,y+.465f,19.931f+i*.144f,1.48f,.068f,.134f,i==2?panel:ash);
        for(float x:{60.386f,61.548f})box(x,y+.221f,20.08f,.116f,.434f,.435f,walnut);
        box(60.994f,y+.165f,20.075f,1.122f,.052f,.379f,panel);
        for(float x:{60.67f,60.83f}){
            orb({x,y+.26f,20.035f},{.069f,.074f,.161f},walnut);
            cone({x,y+.259f,20.11f},.141f,.076f,.072f,walnut);
            cone({x,y+.397f,20.11f},.006f,.056f,.057f,shadow);
        }
        folded({61.403f,y+.502f,20.027f},.371f,2);
        box(61.545f,y+.462f,19.088f,.355f,.073f,1.418f,ash);
        for(float z:{18.525f,19.615f})box(61.546f,y+.21f,z,.318f,.425f,.102f,walnut);
        for(int j=0;j<10;j++)
            box(59.487f,y+.033f,19.78f+j*.098f,1.222f,.048f,.079f,j==7?panel:ash);
        box(61.763f,y+1.719f,19.18f,.13f,.12f,1.948f,panel);
        for(int j=0;j<4;j++){
            float z=18.519f+j*.461f;
            box(61.621f,y+1.718f,z,.231f,.037f,.043f,brass);
            if(j!=1){
                box(61.55f,y+1.291f,z,.069f,.83f,.304f,j?ivory:green);
                for(float h:{.902f,.958f})box(61.511f,y+h,z,.018f,.022f,.305f,j?wine:piping);
            }
        }
    }
    // Stone ribs spring from the same courses as the piers around the pool.
    void washArc(V foot,V span,float spring,float rise,float depth){
        auto point=[&](float u){
            float a=u*pi;
            return foot+span*cosf(a)+up(spring+rise*(.83f*sinf(a)+.17f*(1.f-fabsf(cosf(a)))));
        };
        for(int j=0;j<14;j++)beam(point(j/14.f),point((j+1)/14.f),depth,j==6||j==7?trim:ceramic);
        for(int j=0;j<2;j++)beam(point(.5f)+up(depth*.54f),point(.5f+(j?1.f:-1.f)/14),depth*.6f,trim);
    }
    void showerCourt(){
        namespace w=loom::waterworks;
        constexpr float y=hallY;
        for(int bank=0;bank<2;bank++){
            float s=bank?-1.f:1.f,face=w::pillar(bank);
            float wall=bank?61.479f:56.707f;
            // The deeper east lining conceals the original service risers.
            float core=bank?61.665f:56.603f;
            box(core,y+1.266f,21.88f,2*fabsf(wall-core),2.538f,2.733f,jade);
            for(float h:{.144f,1.697f,2.453f})
                box(wall+s*.012f,y+h,21.88f,.052f,.067f,2.713f,h<1?seaTile:trim);
            for(int j=0;j<3;j++){
                float z=w::firstPier+j*w::span;
                box((face+wall)*.5f,y+.909f,z,fabsf(face-wall),1.808f,.114f,seaTile);
                box((face+wall)*.5f,y+1.815f,z,fabsf(face-wall)+.034f,.087f,.156f,ceramic);
                cone({face,y,z},2.035f,.09f,.077f,trim,10);
                for(float h:{.02f,.21f,1.862f,1.972f})
                    cone({face,y+h,z},.092f,.121f,.126f,ceramic,10);
                cone({face,y+1.954f,z},.029f,.106f,.107f,bronze,10);
            }
            for(int j=0;j<2;j++){
                int id=2*bank+j;
                float z=w::roseZ(id),x=w::roseX(id);
                washArc({face,y,z},along(w::span*.5f),2.026f,.658f,.134f);
                // A dark pointed recess with a scalloped copper rose.
                box(wall+s*.033f,y+1.125f,z,.055f,2.131f,.859f,seaTile);
                for(float d:{-.449f,.449f})box(wall+s*.06f,y+1.105f,z+d,.065f,2.156f,.041f,trim);
                washArc({wall+s*.071f,y,z},along(.445f),2.159f,.298f,.051f);
                for(float h:{.209f,1.734f})
                    box(wall+s*.073f,y+h,z,.036f,.027f,.887f,bronze);
                float back=wall+s*.146f;
                V hub(back,y+1.098f,z);
                pipe(hub,hub+up(1.217f),.027f,copper);
                pipe(hub+up(1.211f),{x,y+2.309f,z},.026f,bronze);
                orb({back,y+2.309f,z},{.044f,.044f,.044f},brass);
                pipe({x,y+2.322f,z},{x,y+2.21f,z},.028f,brass);
                cone({x,y+w::roseHeight+.015f,z},.108f,.156f,.03f,patina,18);
                cone({x,y+w::roseHeight,z},.023f,.158f,.158f,brass,18);
                cone({x,y+w::roseHeight-.005f,z},.008f,.126f,.126f,bronze,18);
                for(int n=0;n<19;n++){
                    float angle=n<12?n*tau/12.f:.23f+(n-12)*tau/7.f;
                    V a=V(x,y+w::roseHeight-.009f,z)+disk(angle)*(n<12?.103f:.057f);
                    cone(a,.011f,.008f,.009f,shadow,5);
                }
                for(float h:{.109f,.625f,1.139f}){
                    cone(hub+up(h),.043f,.044f,.044f,brass);
                    pipe(hub+up(h),hub+up(h)-side(.129f*s),.016f,bronze);
                }
                pipe(hub-side(.093f*s),hub+side(.033f*s),.109f,patina,10);
                pipe(hub+side(.024f*s),hub+side(.084f*s),.049f,brass);
                V handle=hub+side(.091f*s);
                pipe(handle-up(.074f),handle+up(.074f),.016f,ivory);
                pipe(handle-along(.074f),handle+along(.074f),.016f,ceramic);
                orb(handle,{.032f,.032f,.032f},brass);
                V top(back+s*.056f,y+2.309f,z+.269f);
                pipe(top,top-along(.269f),.014f,bronze);
                pipe(top,top-up(.943f),.008f,brass,6);
                orb(top-up(.961f),{.029f,.07f,.029f},walnut);
                // A narrow soap shelf leaves the centre free of stools.
                box(x,y+1.04f,z-.526f,.327f,.057f,.204f,creamTile);
                if(id!=(waterWing+2)%4)orb({x,y+1.086f,z-.516f},{.079f,.029f,.054f},id?porcelain:green);
                grate(x,y,z+.025f,.758f);
                // A drawn-back linen hanging at each pier.
                pipe({face,y+1.987f,z-.58f},{face,y+1.987f,z+.58f},.018f,bronze);
                for(int n=0;n<7;n++){
                    auto fold=[&](int u,float h){
                        float grip=1.f-.48f*expf(-14.f*(h-1.082f)*(h-1.082f));
                        return world({face-.044f*s+cosf(2.66f*u)*.023f,y+h,
                                      z-.56f+(.042f*u+.053f)*grip});
                    };
                    float hem[]={.159f,.202f,.234f,.82f,1.057f,1.134f,1.601f,1.967f};
                    for(int k=0;k<7;k++){
                        float a=hem[k],b=hem[k+1];
                        Paint cloth=bank?green:wine;
                        if(waterWing==0)cloth=bank?linen:wine;
                        if(waterWing==1)cloth=bank?wine:Paint(0x244867,Fabric);
                        if(waterWing==2)cloth=bank?Paint(0xb36c38,Fabric):green;
                        if(waterWing==3)cloth=bank?wine:linen;
                        m.quad(fold(n,a),fold(n+1,a),fold(n+1,b),fold(n,b),k==1||k==4?piping:cloth);
                    }
                }
            }
        }
    }
    void soakingRoom(){
        namespace w=loom::waterworks;
        constexpr float y=hallY;
        changingRoom();
        showerCourt();
        // A broad three-course sill with returns and a worn central landing.
        // Both cheeks are stonework; the lion remains clear from the doorway.
        for(int j=0;j<3;j++){
            float z=23.23f+.287f*j,h=.155f*(j+1);
            float width=2.08f-.207f*j;
            box(59.2f,y+h*.5f,z+.142f,width,h,.292f,trim);
            for(int k=-1;k<=1;k++)
                box(59.2f+k*width/3.f,y+h+.016f,z+.123f,width/3.f-.006f,.042f,.317f,
                    k==0?creamTile:ceramic);
        }
        for(float sign:{-1.f,1.f}){
            float x=w::centre+sign*2.185f;
            box(x,y+.236f,25.237f,.343f,.472f,2.84f,trim);
            box(x,y+.493f,25.211f,.39f,.084f,2.888f,creamTile);
            // Two seats to a side. Dropped seat slabs extend below the water;
            // the seat backs and stone elbows are readable from the aisle.
            for(int k=0;k<w::poolSeats/2;k++){
                float z=24.6f+k*1.138f;
                box(x-sign*.349f,y+.061f,z,.47f,.116f,1.04f,trim);
                box(x,y+.611f,z,.28f,.337f,1.064f,trim);
                box(x,y+.796f,z,.321f,.061f,1.061f,creamTile);
                washArc({x,y,z},along(.549f),.815f,.265f,.084f);
            }
            for(int k=0;k<=2;k++){
                float z=24.033f+1.138f*k;
                box(x-sign*.14f,y+.423f,z,.61f,.481f,.151f,trim);
                box(x-sign*.15f,y+.674f,z,.652f,.065f,.185f,creamTile);
                cone({x,y+.689f,z},.221f,.079f,.059f,ceramic);
            }
            float edge=59.2f+sign*1.50f;
            box(edge,y+.231f,23.894f,1.274f,.462f,.313f,trim);
            box(edge,y+.484f,23.896f,1.283f,.079f,.379f,creamTile);
            for(int i=0;i<3;i++){
                float z=23.376f+.252f*i;
                float sx=59.2f+sign*(1.152f-.091f*i);
                box(sx,y+.208f+.051f*i,z,.218f,.408f+.102f*i,.257f,trim);
                box(sx,y+.422f+.102f*i,z,.25f,.055f,.276f,creamTile);
            }
            // Ribbed canopy springing from the two front responds.
            float fx=59.2f+sign*2.09f;
            cone({fx,y+.531f,23.869f},1.788f,.139f,.117f,trim,12);
            for(float h:{.574f,.699f,2.148f,2.244f})
                cone({fx,y+h,23.869f},.079f,.164f,.176f,creamTile,12);
            cone({fx,y+2.233f,23.869f},.022f,.162f,.162f,bronze,12);
            washArc({fx,y,25.145f},along(1.276f),2.309f,.674f,.155f);
            for(int i=0;i<12;i++){
                auto rib=[&](int n){float a=pi*.5f*n/12.f;
                    return V(59.2f+sign*2.085f*cosf(a),y+2.307f+.881f*sinf(a),23.869f+1.264f*(1-cosf(a)));};
                beam(rib(i),rib(i+1),.087f,trim);
                V a=rib(i),b=rib(i+1);
                a.z=50.266f-a.z;b.z=50.266f-b.z;
                beam(a,b,.087f,trim);
            }
        }
        washArc({59.2f,y,23.869f},side(2.09f),2.309f,.838f,.156f);
        cone({59.2f,y+3.078f,25.133f},.145f,.127f,.218f,bronze,12);
        box(59.2f,y+.241f,26.502f,4.105f,.472f,.238f,trim);
        box(59.2f,y+.491f,26.502f,4.118f,.079f,.308f,creamTile);
        box(59.2f,w::water-.013f,25.2f,4.041f,.026f,2.448f,Paint(0x377977,Plain));
        // A lion on the blind wall, washed by the light from the side.
        for(float x:{57.05f,61.35f}){
            cone({x,y+.592f,26.403f},1.72f,.146f,.114f,trim,12);
            for(float h:{.639f,2.21f})cone({x,y+h,26.403f},.103f,.18f,.204f,creamTile,12);
        }
        for(int i=0;i<28;i++){
            auto archPoint=[=](int j){return V(59.2f+2.162f*cosf(pi*j/28),y+2.296f+.838f*sinf(pi*j/28),26.387f);};
            beam(archPoint(i),archPoint(i+1),.169f,i%2?trim:creamTile);
        }
        box(59.2f,y+2.01f,26.526f,1.565f,1.565f,.145f,seaTile);
        box(59.2f,y+2.01f,26.424f,1.409f,1.409f,.089f,brass);
        box(59.2f,y+2.01f,26.361f,1.337f,1.337f,.044f,wine);onFront(loom::Relief,-1);
        pipe({59.2f,y+1.011f,26.64f},{59.2f,y+1.011f,w::spoutZ},.085f,bronze,14);
        pipe({59.2f,y+1.054f,w::spoutZ},{59.2f,y+.904f,w::spoutZ},.077f,brass,14);
        for(float x:{57.791f,60.609f}){
            box(x,y+1.954f,26.4f,.072f,.062f,.485f,bronze);
            lamp(x,y+1.642f,26.189f,.188f,.137f);
        }
    }
    void sluice(){
        namespace w=loom::waterworks;
        constexpr float y=w::works;
        // Three distinct fittings. Blue-green / brass for supply and return,
        // copper for grey water, cast iron for the segregated soil stack.
        for(float z:{w::pipeZ,w::pipeZ+.342f,w::greyZ}){
            bool grey=z==w::greyZ;
            float radius=grey?.092f:.064f;
            V a(61.63f,y,z);
            Paint dye=grey?copper:z==w::pipeZ?patina:brass;
            pipe(a,{a.x,w::basins+3.386f,a.z},radius,dye,12);
            for(int j=waterWing==w::east?0:1;j<3;j++)for(float h:{.32f,2.757f})
                cone(a+up(w::base(j)-y+h),.078f,radius+.025f,radius+.025f,bronze,12);
            if(waterWing!=w::east)continue;
            for(float h:{1.09f,1.202f})cone(a+up(h),.063f,.119f,.119f,brass,12);
            V b=a+up(1.16f)-side(.257f);
            pipe(b,b+side(.27f),.034f,dye);
            bandRing(b,up(.139f),along(.139f),.022f,wine);
            for(int j=0;j<5;j++)beam(b,b+up(.137f*cosf(tau*j/5))+along(.137f*sinf(tau*j/5)),.017f,bronze);
        }
        pipe({w::soilX,y-.597f,w::soilZ},{w::soilX,24.195f,w::soilZ},.115f,iron,14);
        pipe({w::soilX,24.112f,w::soilZ},{58.51f,24.112f,w::soilZ},.098f,iron);
        for(int j=0;j<2;j++){
            V foot(baths::chamber(j),24.112f,w::soilZ);
            pipe(foot,foot+along(.432f),.081f,iron);
            pipe(foot+along(.432f),foot+along(.432f)+up(.513f),.081f,iron);
        }
        // No waste is connected to the relic or to a supply pipe.
        // Vertical soil pipe turns under the cellar floor. The grey
        // branch is separately trapped and reaches a different header.
        pipe({w::soilX,y-.597f,w::soilZ},{w::soilX,y-.689f,17.59f},.115f,iron);
        // Overhead lines traced from the taps to the inspection landing.
        for(int i=0;i<3;i++){
            float x=57.038f+.404f*i,h=y+2.81f-.14f*i;
            float z=w::pipeZ+(i==2?1.543f:i*.342f);
            Paint dye=i==0?patina:i==1?brass:copper;
            pipe({x,h,17.593f},{x,h,26.617f},.109f,dye,14);
            pipe({x,h,z},{61.63f,h,z},.078f,dye,12);
            for(int k=0;k<6;k++){
                float a=18.022f+1.506f*k;
                pipe({x,h,a},{x,h,a+.132f},.139f,bronze,14);
                if(k%2)beam({x,h,a+.071f},{x,y+3.41f,a+.071f},.039f,iron);
            }
        }
        if(waterWing!=w::east)return; // No evidence for another relic or a passage.
        // The two old channels stop at the masonry. No location beyond
        // the maintenance boundary, and no shortcut from the student rooms.
        box(59.2f,y+.049f,25.38f,5.201f,.071f,2.3f,shadow);
        box(59.2f,y+.087f,25.47f,4.79f,.023f,2.22f,Paint(0x1d4141,Plain));
        box(59.2f,y+.114f,24.608f,5.342f,.207f,.231f,stone);
        for(float x:{56.986f,61.365f}){
            pipe({x,y,24.52f},{x,y+.85f,24.52f},.054f,iron);
            lamp(x,y+1.899f,23.942f,1.375f,.14f);
        }
        pipe({56.994f,y+.842f,24.52f},{61.365f,y+.842f,24.52f},.039f,bronze);
        for(int j=0;j<6;j++)box(57.226f+.773f*j,y+.427f,24.527f,.033f,.816f,.04f,iron);
        // The present spillway passes beneath an older, blank instrument.
        box(59.2f,y+1.712f,26.461f,5.424f,3.45f,.341f,stone*.47f);
        for(int k=0;k<7;k++)for(int i=0;i<7;i++){
            float x=56.627f+i*.789f+.298f*(k%2);
            if(x>61.78f)continue;
            box(x,y+.229f+k*.472f,26.422f,.781f,.459f,.38f,stone*(.54f+.047f*((3*k+i)%5)));
        }
        for(int j=0;j<22;j++){
            auto pt=[&](int a){return V(59.2f+1.606f*cosf(pi*a/22),y+1.522f+1.586f*sinf(pi*a/22),25.998f);};
            beam(pt(j),pt(j+1),.354f,(j==10||j==11?trim:stone)*(.64f+.042f*(j%4)));
        }
        for(float s:{-1.f,1.f}){
            float x=59.2f+s*1.604f;
            for(int i=0;i<4;i++)box(x,y+.213f+i*.383f,25.991f,.427f,.375f,.412f,stone*.71f);
            box(x,y+1.526f,25.991f,.542f,.146f,.564f,trim*.76f);
        }
        box(59.2f,y+.43f,26.103f,2.812f,.819f,.16f,shadow);
        for(int j=-7;j<=7;j++)box(59.2f+.183f*j,y+.43f,25.949f,.044f,.77f,.085f,iron);
        V c(59.2f,y+1.842f,25.978f);
        pipe(c+along(.301f),c,.985f,seaTile,48);
        for(float r:{.331f,.759f,.911f})bandRing(c-along(.069f),side(r),up(r),.034f,bronze,42);
        for(int j=0;j<24;j++){
            float a=j*tau/24+.17f;
            V u=side(cosf(a))+up(sinf(a)),p=c-along(.072f);
            beam(p+u*(j%3?.797f:.678f),p+u*.864f,j%3?.018f:.042f,j%3?brass:gold);
            if(j%3==0){
                V q=p+u*.249f;
                beam(q,p+u*.644f,.031f,patina);
                orb(p+u*.565f,{.045f,.045f,.044f},Paint(0x63b6b1,Plain));
            }
        }
        // Two tilted bezels read in silhouette against the blocked wheel.
        bandRing(c-along(.169f),V(.693f,.243f,0),V(-.119f,.47f,.162f),.032f,brass,36);
        bandRing(c-along(.258f),V(.447f,-.465f,.119f),V(.303f,.381f,.115f),.027f,patina,36);
        orb(c-along(.289f),{.164f,.177f,.145f},Paint(0x66c1bd,Plain));
        V feed(w::dropX,y+2.663f,w::dropZ);
        // An old stone catchment has its own weep, apart from both drains.
        pipe({w::dropX,y+2.663f,26.112f},feed,.071f,patina);
        pipe(feed+up(.031f),feed-up(.235f),.066f,patina);
        lamp(60.42f,y+2.61f,19.45f,.73f,.145f);
    }
    void waterBranches(){
        namespace w=loom::waterworks;
        auto run=[&](std::initializer_list<V> list,float r,Paint dye){
            for(auto q=list.begin()+1;q!=list.end();++q){
                pipe(*(q-1),*q,r,dye,8);
                if(q+1!=list.end())orb(*q,{r,r,r},dye);
            }
        };
        // Basin waste and washing-place traps in the two floor build-ups.
        for(int i=0;i<3;i++){
            float z=baths::vanity(i);
            run({{61.51f,25.269f,z},{61.51f,24.294f,z},{61.631f,24.294f,z},
                 {61.631f,24.274f,w::greyZ}},.029f,copper);
        }
        for(int i=0;i<2;i++){
            float x=baths::chamber(2+i);
            run({{x,24.401f,19.29f},{x,24.321f,19.29f},{61.462f,24.296f,19.29f},
                 {61.462f,24.269f,w::greyZ},{61.63f,24.27f,w::greyZ}},.031f,copper);
        }
        run({{61.011f,21.196f,25.943f},{61.011f,20.69f,25.943f},{61.63f,20.674f,25.943f},
             {61.63f,20.63f,w::greyZ}},.064f,copper);
        for(int bank=0;bank<2;bank++){
            float x=w::roseX(2*bank),a=w::roseZ(0)+.025f,b=w::roseZ(1)+.025f;
            float out=bank?20.65f:20.706f;
            run({{x,20.811f,a},{x,out+.048f,a},{x,out+.009f,b},{x,out,w::greyZ}},.032f,copper);
            pipe({x,20.811f,b},{x,out+.009f,b},.032f,copper);
        }
        run({{w::roseX(0),20.706f,w::greyZ},{w::roseX(2),20.65f,w::greyZ},
             {61.63f,20.642f,w::greyZ}},.039f,copper);
        // A pair of independent pressure lines in the masonry. A concealed
        // mixing box feeds the baths. The toilet cisterns take cold only.
        constexpr float cold=w::pipeZ,hot=cold+.342f;
        for(float z:{cold,hot}){
            bool warm=z==hot;
            Paint metal=warm?brass:patina;
            float x=warm?61.931f:61.973f;
            float top=warm?25.49f:25.372f;
            run({{61.63f,top,z},{x,top,z},{x,top,26.f}},.018f,metal);
            float h=warm?21.812f:21.714f;
            run({{61.63f,h,z},{x,h,z},{x,h,26.704f},{59.2f,h,26.704f},
                 {59.2f,21.811f,26.614f}},.022f,metal);
            // Risers feed the pairs behind the tiled lining. Offset the two
            // manifolds and leave the waste branches below them.
            float offset=warm?.031f:-.031f;
            float feed=warm?21.963f:21.829f;
            run({{x,h,z},{x,20.592f,z},{56.59f+offset,20.592f,z},
                 {56.59f+offset,feed,z}},.017f,metal);
            for(int i=0;i<w::showers;i++){
                float u=i<2?56.59f+offset:61.79f+offset;
                float centre=w::roseZ(i),valve=i<2?56.853f:61.333f;
                if(i==2)pipe({u,h,z},{u,feed,z},.018f,metal);
                run({{u,feed,z},{u,feed,centre},{valve,feed,centre},
                     {valve,21.898f,centre}},.018f,metal);
            }
            run({{61.63f,top,z},{x,top,z},{x,top,17.683f},{59.66f,top,17.683f}},.017f,metal);
            for(int i=0;i<3;i++){
                float s=baths::vanity(i);
                pipe({x,top,s},{61.804f,25.488f,s},.015f,metal);
            }
        }
        run({{61.973f,25.372f,17.683f},{61.973f,26.39f,17.683f},{57.161f,26.39f,17.683f}},.022f,patina);
        for(int i=0;i<2;i++){
            float x=baths::chamber(i),s=baths::chamber(i+2);
            pipe({x,26.39f,17.683f},{x,26.39f,17.96f},.019f,patina);
            run({{s,25.49f,17.683f},{s,25.49f,17.847f},{s,25.435f,17.847f}},.021f,brass);
            run({{s,25.372f,17.683f},{s,25.372f,17.847f},{s,25.435f,17.847f}},.019f,patina);
            run({{s,25.372f,17.847f},{s-.62f,25.343f,17.847f},{s-.62f,25.343f,18.396f}},.018f,brass);
        }
    }
    void sharedWater(){
        for(int j=waterWing==loom::waterworks::east?0:1;j<3;j++)bathCase(j);
        upstairsWash();soakingRoom();sluice();waterBranches();
    }
