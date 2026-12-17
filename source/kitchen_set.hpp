// Inside Lodge. All dimensions and pivots are in the existing hall frame.
// One UV payload for the six small surfaces, another for cauldron scale.
    float atlasUV(int tile,float u,float v){
        float pad=.018f;
        int nx=tile>=6?2:3,ny=tile>=6?1:2,j=tile%6;
        return loom::pack(((j%nx)+pad+(1-2*pad)*u)/nx,((j/nx)+pad+(1-2*pad)*v)/ny);
    }
    int sheetFor(int tile){return tile>=6?loom::Broth:loom::Pantry;}
    void cuttingBlock(float x,float y,float z,float w,float d){
        box(x,y-.034f,z,w,.068f,d,ash);
        printPair(m.tris.size()-10,loom::Pantry,atlasUV(3,0,0),atlasUV(3,1,0),atlasUV(3,1,1),atlasUV(3,0,1));
    }
    // A flat top needs just one fan. Bread uses a separate continuous
    // profile so flour marks bend around the shoulders instead of streaking.
    void stillLife(V c,float rx,float rz,int tile,int sides=12){
        auto uv=[&](float a){return atlasUV(tile,.5f+.5f*cosf(a),.5f+.5f*sinf(a));};
        auto pt=[&](float a){return world(c+V(rx*cosf(a),0,rz*sinf(a)));};
        for(int j=0;j<sides;j++){
            float a=tau*j/sides,b=tau*(j+1)/sides;
            m.triangle(world(c),pt(b),pt(a),loom::encode(sheetFor(tile),
                {atlasUV(tile,.5f,.5f),uv(b),uv(a)}));
        }
    }
    void honeyRoll(int j){
        V p=loom::bunAt(j);
        float twist=j*.39f+.31f*sinf(j*2.f);
        float size=.976f+.064f*sinf(5.03f*j);
        float r[]={0,.49f,.83f,1,.97f,.78f},h[]={1,.938f,.734f,.412f,.158f,0};
        float st[]={0,.305f,.545f,.733f,.886f,1};
        auto point=[&](float a,int b){
            float wobble=1+.043f*sinf(3*a+j*.812f)+.014f*cosf(7*a+1.737f*j);
            return world(p+V(.168f*r[b]*cosf(a)*wobble,.136f*h[b]*(1+.051f*cosf(3*a+j)*r[b]),.145f*r[b]*sinf(a)*wobble)*size);
        };
        auto uv=[&](float a,int b){
            float d=.49f*st[b];
            return atlasUV(4,.5f+d*cosf(a+twist),.5f+d*sinf(a+twist));
        };
        for(int i=0;i<14;i++){
            float a=tau*i/14,b=tau*(i+1)/14;
            m.triangle(point(0,0),point(b,1),point(a,1),loom::encode(loom::Pantry,{uv(0,0),uv(b,1),uv(a,1)}));
            for(int t=1;t<5;t++){
                m.quad(point(a,t),point(b,t),point(b,t+1),point(a,t+1),ash);
                printPair(m.tris.size()-2,loom::Pantry,uv(a,t),uv(b,t),uv(b,t+1),uv(a,t+1));
            }
        }
    }
    void copperWall(V base,float h,float r,float lip,int sides){
        for(int j=0;j<sides;j++){
            float a=float(j)/sides,b=float(j+1)/sides;
            V l=disk(tau*a),q=disk(tau*b);
            m.quad(world(base+l*r),world(base+l*lip+up(h)),world(base+q*lip+up(h)),world(base+q*r),bronze);
            float u=float(j%(sides/4))/(sides/4),v=u+4.f/sides;
            if((j/(sides/4))%2){u=1-u;v=1-v;}
            printPair(m.tris.size()-2,loom::Pantry,atlasUV(2,u,1),atlasUV(2,u,0),atlasUV(2,v,0),atlasUV(2,v,1));
        }
    }
    void crock(float x,float y,float z,int tile,int n=1){
        // One continuous outer profile for a nested stack. No hidden disks
        // between rims. The only glazed face is on the topmost plate.
        float h=(tile<2?.097f:.036f)+.021f*(n-1);
        int sides=tile<2?20:n==1?14:10;
        for(int i=0;i<sides;i++){
            V a=disk(tau*i/sides),b=disk(tau*(i+1)/sides);
            float prev=0,r=.065f;
            auto strip=[&](float v,float radius,Paint p){
                V c(x,y+prev,z),t(x,y+v,z);
                m.quad(world(c+a*r),world(t+a*radius),world(t+b*radius),world(c+b*r),p);
                prev=v;r=radius;
            };
            if(tile<2){strip(h-.021f,.118f,ceramic);strip(h-.016f,.121f,blueInk());}
            for(int j=n-1;j>=0;j--){
                strip(h-.006f-.021f*j,.128f,ceramic);
                strip(h-.021f*j,j?.108f:.128f,blueInk());
            }
        }
        stillLife({x,y+h,z},.128f,.128f,tile,sides);
        if(tile<2)for(int j=0;j<sides;j++){
            float a=tau*j/sides,b=tau*(j+1)/sides;
            auto pt=[&](float w,float r,float v){return world(V(x,y+h+v,z)+disk(w)*r);};
            m.quad(pt(a,.118f,0),pt(b,.118f,0),pt(b,.127f,.012f),pt(a,.127f,.012f),ceramic);
            m.quad(pt(a,.127f,.012f),pt(b,.127f,.012f),pt(b,.128f,0),pt(a,.128f,0),ceramic);
        }
    }
    Paint blueInk(){return Paint(0x214878,Plain);}
    void kitchenFloor(){
        // A recessed stone bed, pitched paving on both sides, iron rails,
        // and short lift-out gratings. Only the two exposed slat sides and
        // crown are needed. Divide the first channel at the wash-up wall.
        float h=hallY-fall;
        box(30.5f,(h-.106f+5)*.5f,-28,17,h-.106f-5,12,stone);
        auto slab=[&](float a,float b){
            auto p=[&](float x,float z){return world({x,washFloor(z),z});};
            m.quad(p(22,a),p(22,b),p(39,b),p(39,a),stone);
        };
        slab(-34,loom::backGully-troughHalf);
        slab(loom::backGully+troughHalf,ridge);
        slab(ridge,loom::frontGully-troughHalf);
        slab(loom::frontGully+troughHalf,-22);
        Paint grate(0x39474b,Metal),rim(0x67513e,Metal),bed(0x14232a,Plain);
        for(float z:{loom::frontGully,loom::backGully}){
            box(30.5f,h-.087f,z,17,.046f,.25f,bed);
            for(float s:{-1.f,1.f}){
                box(30.5f,h-.041f,z+s*.112f,17,.082f,.028f,rim);
                box(30.5f,h-.008f,z+s*.091f,17,.015f,.014f,grate);
                box(30.5f,h-.002f,z+s*.101f,17,.005f,.005f,brass);
            }
            if(z==loom::frontGully)box(24.405f,h-.025f,z,.12f,.078f,.191f,stone);
            for(int i=0;i<17;i++){
                float u=22.f+i;
                box(u+.023f,h-.016f,z,.042f,.032f,.188f,grate);
                for(float s:{-.064f,.064f})cone({u+.023f,h,z+s},.003f,.009f,.007f,brass,6);
                for(int j=0;j<14;j++){
                    if(j>=5&&j<=8)continue;
                    float x=u+.081f+.067f*j;
                    auto point=[&](float dx,float y,float dz){return world({x+dx,h+y,z+dz});};
                    m.quad(point(-.018f,0,-.09f),point(-.018f,0,.09f),point(.018f,0,.09f),point(.018f,0,-.09f),grate);
                    for(float a:{-.018f,.018f})
                        m.quad(point(a,0,-.09f),point(a,0,.09f),point(a,-.021f,.09f),point(a,-.021f,-.09f),iron);
                }
                // Recess the brass pull so that carts can roll over it.
                float x=u+.516f;
                box(x,h-.021f,z,.233f,.035f,.17f,grate);
                box(x,h-.0025f,z,.112f,.004f,.102f,bed);
                for(int j=0;j<12;j++){
                    auto ring=[&](int n,float r){return world(V(x,h+.0005f,z)+disk(n*tau/12)*r);};
                    m.quad(ring(j,.030f),ring(j+1,.030f),ring(j+1,.039f),ring(j,.039f),brass);
                }
                box(x,h,z-.033f,.041f,.006f,.017f,bronze);
            }
        }
    }
    void coveredPan(float x,float y,float z,bool lid,int food){
        V p(x,y,z);
        cone(p,.224f,.176f,.206f,bronze,16);
        cone(p+up(.206f),.026f,.211f,.211f,iron,16);
        for(float s:{-1.f,1.f}){
            for(float a:{-.052f,.052f})beam(p+V(.187f*s,.17f,a),p+V(.265f*s,.19f,a),.019f,brass);
            beam(p+V(.265f*s,.19f,-.055f),p+V(.265f*s,.19f,.055f),.024f,walnut);
        }
        if(lid){
            cone(p+up(.233f),.046f,.214f,.061f,bronze,16);
            cone(p+up(.279f),.046f,.022f,.041f,walnut);
        }else{
            stillLife(p+up(.234f),.196f,.196f,food,16);
            beam(p+V(.055f,.21f,-.075f),p+V(.124f,.524f,-.239f),.021f,ash);
        }
    }
    void finishing(){
        float y=hallY+.938f;
        kitchenTable(31.25f,-26.24f,4.28f,1.36f);
        for(float x:{29.41f,30.22f,31.03f,31.84f,32.65f,33.18f})
            box(x,hallY+.526f,-25.702f,.063f,.553f,.063f,ash);
        for(float s:{-1.f,1.f}){
            box(31.25f,y-.06f,-26.24f+.68f*s,4.32f,.032f,.031f,bronze);
            box(31.25f,y-.635f,-26.24f+.626f*s,4.15f,.088f,.079f,ash);
        }
        // The chalk marks divide three outgoing trays. Leave the return
        // side free to set down the hot, lidded carriers from the range.
        for(int i=0;i<3;i++){
            float x=30.05f+1.2f*i;
            box(x,y+.026f,-26.f,.902f,.052f,.605f,walnut);
            box(x,y+.054f,-26.f,.845f,.01f,.55f,linen);
            for(float a:{-.448f,.448f})box(x+a,y+.065f,-26,.022f,.083f,.603f,ash);
            crock(x-.207f,y+.059f,-26.05f,i==1?1:5,i==1?1:3);
            crock(x+.157f,y+.059f,-25.961f,i==0?0:5,i==0?1:2);
            for(int j=0;j<=i;j++)box(x+.046f*(j-i*.5f),y-.059f,-25.536f,.021f,.058f,.012f,ivory);
            coveredPan(x,y,-26.641f,i!=1,i%2);
        }
        // Folded linen with a woven crimson stripe.
        box(32.998f,y+.014f,-25.806f,.32f,.027f,.591f,ivory);
        box(32.998f,y-.19f,-25.496f,.321f,.427f,.027f,ivory);
        for(float a:{-.316f,-.352f})box(32.998f,y+a,-25.48f,.323f,.014f,.009f,wine);
    }
    void washSink(float z){
        float y=hallY;
        box(22.708f,y+.445f,z,1.003f,.96f,2.36f,panel);
        box(22.708f,y+.951f,z,1.055f,.088f,2.416f,trim);
        for(int i:{-1,1}){
            float u=z+i*.585f;
            box(22.723f,y+1.005f,u,.824f,.026f,1.016f,Paint(0x4f7478,Metal));
            cone({22.724f,y+1.02f,u},.006f,.072f,.071f,bronze);
            for(int j=0;j<5;j++)box(22.724f+j*.021f-.042f,y+1.024f,u,.008f,.008f,.085f,iron);
            box(22.72f,y+1.069f,z+i*1.106f,1.055f,.162f,.129f,ceramic);
            box(22.72f+i*.464f,y+1.069f,z,.128f,.162f,2.353f,ceramic);
        }
        box(22.72f,y+1.069f,z,.851f,.162f,.133f,ceramic);
        for(float a:{-.486f,.486f})box(22.72f+a,y+1.154f,z,.051f,.011f,2.34f,blueInk());
        cone({22.279f,y+1.151f,z},.359f,.037f,.026f,bronze);
        auto bend=[&](int n){return V(22.477f-.198f*cosf(n*pi/10),y+1.51f+.198f*sinf(n*pi/10),z);};
        for(int i=0;i<10;i++)m.rod(world(bend(i)),world(bend(i+1)),.027f,brass,8);
        cone({22.675f,y+1.415f,z},.102f,.034f,.028f,brass);
        beam({22.274f,y+1.31f,z-.151f},{22.274f,y+1.31f,z+.151f},.034f,bronze);
        for(float a:{-.151f,.151f}){
            cone({22.274f,y+1.31f,z+a},.16f,.029f,.027f,brass);
            box(22.274f,y+1.478f,z+a,.14f,.036f,.039f,ivory);
        }
    }
    void washBay(){
        float y=hallY;
        washSink(-24.09f);washSink(-29.22f);
        box(24.404f,y+.715f,-24.316f,.136f,1.508f,4.276f,panel);
        box(24.404f,y+1.492f,-24.316f,.187f,.081f,4.299f,ash);
        for(int i=0;i<5;i++){
            float z=-22.3f-i*1.016f;
            box(24.404f,y+1.391f,z,.152f,2.792f,.134f,walnut);
            if(i<4)box(24.404f,y+2.71f,z-.509f,.111f,.111f,1.016f,ash);
        }
        box(25.145f,y+.446f,-25.664f,1.198f,.96f,.794f,panel);
        for(int j=0;j<3;j++){
            float h=y+.94f+.38f*j;
            box(25.145f,h,-25.664f,1.237f,.079f,.802f,ash);
            for(int i=0;i<3;i++)crock(24.81f+.332f*i,h+.04f,-25.664f,5,4+(i+j)%3);
        }
        for(float x:{24.59f,25.7f})box(x,y+1.315f,-25.32f,.081f,.9f,.084f,walnut);
        // Squeegee rests against the pier between the two wet stations.
        box(22.722f,y+.03f,-27.77f,.791f,.068f,.067f,walnut);
        box(22.722f,y-.001f,-27.742f,.831f,.03f,.042f,dark);
        beam({22.722f,y+.064f,-27.77f},{22.27f,y+1.67f,-27.97f},.042f,ash);
        cone({22.826f,y-.012f,-27.14f},.396f,.156f,.213f,ash,14);
        for(float h:{.08f,.331f})cone({22.826f,y+h,-27.14f},.028f,.18f+h*.13f,.18f+h*.13f,iron,14);
        cone({22.826f,y+.384f,-27.14f},.003f,.193f,.193f,dark,14);
    }
    void serviceWall(){
        float y=hallY;
        box(31,y+7.005f,-22,18.338f,8.27f,.384f,plaster);
        // Wall openings, sorted left to right, including the staff arch.
        float last=21.831f;
        for(float x:{23.2f,passX[0],serviceX,passX[1],passX[2]}){
            bool walk=x==serviceX,returns=x<24;
            float half=returns?.876f:walk?.94f:x<27?1.237f:1.59f;
            box((last+x-half)*.5f,y+1.435f,-22,x-half-last,2.87f,.384f,plaster);
            last=x+half;
            if(!walk){
                // One board through the opening. The ladle and the student's
                // tray meet on this surface, without a second unattended desk.
                box(x,y+.44f,-22,2*half,.88f,.662f,panel);
                box(x,y+.931f,-22,2*half+.138f,.104f,1.12f,ash);
                box(x,y+.932f,-21.432f,2*half+.153f,.029f,.026f,bronze);
                for(float s:{-1.f,1.f})box(x+s*(half-.083f),y+.463f,-21.611f,.117f,.917f,.12f,walnut);
                if(returns){
                    for(int j=0;j<3;j++)crock(x+(j-1)*.367f,y+.983f,-21.894f,5,j+1);
                    box(x,y+.46f,-21.662f,1.126f,.359f,.032f,teal);
                }else{
                    int n=x<27?1:x<34?2:3;
                    for(int j=0;j<n;j++)box(x+(j-(n-1)*.5f)*.14f,y+.451f,-21.66f,.061f,.316f,.036f,brass);
                    coveredPan(x-.825f,y+.983f,-22.198f,false,0);
                    coveredPan(x+.8f,y+.983f,-22.198f,false,1);
                    for(int i=-1;i<=1;i++)crock(x+.395f*i,y+.983f,-21.701f,i<0?0:i==0?1:5);
                    for(float a:{-.23f,.23f})crock(x+a,y+.983f,-22.239f,5,4);
                }
            }
            for(float s:{-1.f,1.f}){
                box(x+s*half,y+1.436f,-22,.14f,2.875f,.546f,walnut);
                beam({x+s*half,y+2.31f,-22},{x+s*(half-.502f),y+2.791f,-22},.136f,ash);
            }
            box(x,y+2.844f,-22,2*half+.14f,.212f,.554f,walnut);
            box(x,y+2.89f,-22,2*half+.168f,.029f,.578f,bronze);
        }
        box((40.169f+last)*.5f,y+1.435f,-22,40.169f-last,2.87f,.384f,plaster);
    }
    void rangePot(int i){
        float y=hallY,x=potX[i],z=potZ;
        box(x,y+.264f,z,1.55f,.608f,1.259f,clay);
        box(x,y+.579f,z,1.59f,.128f,1.32f,iron);
        cone({x,y+.641f,z},.024f,.561f,.557f,bronze,24);
        for(int j=0;j<8;j++){
            V p=V(x,y+.658f,z)+disk(tau*j/8)*.527f;
            cone(p,.021f,.015f,.011f,brass,5);
        }
        box(x,y+.283f,z+.644f,.776f,.368f,.042f,iron);
        box(x,y+.267f,z+.669f,.637f,.239f,.018f,Paint(0xF41206,Bulb));
        for(int j=-2;j<=2;j++)box(x+.124f*j,y+.273f,z+.688f,.021f,.293f,.028f,iron);
        V bottom{x,y+.642f,z};
        copperWall(bottom,.456f,.431f,.519f,32);
        copperWall(bottom+up(.465f),.038f,.526f,.519f,32);
        // Hollow rim and dark tinned inside. Leave the liquid plane exposed.
        for(int j=0;j<32;j++){
            V a=disk(tau*j/32),b=disk(tau*(j+1)/32),o=bottom+up(.51f);
            m.quad(world(o+a*.535f),world(o+b*.535f),world(o+b*.494f),world(o+a*.494f),bronze);
            m.quad(world(o+a*.494f),world(o+b*.494f),world(o+b*.484f-up(.101f)),world(o+a*.484f-up(.101f)),iron);
            m.quad(world(o+a*.535f),world(o+b*.535f),world(o+b*.523f-up(.027f)),world(o+a*.523f-up(.027f)),brass);
        }
        stillLife(bottom+up(.435f),.488f,.488f,6+i,32);
        for(float s:{-1.f,1.f}){
            for(int t:{-1,1}){
                beam(bottom+V(.451f*s,.323f,t*.147f),bottom+V(.63f*s,.391f,t*.147f),.047f,bronze);
                cone(bottom+V(.502f*s,.313f,.15f*t),.046f,.033f,.033f,brass,6);
            }
            beam(bottom+V(.63f*s,.391f,-.156f),bottom+V(.63f*s,.391f,.156f),.055f,iron);
        }
        V stick=bottom+V(i?.28f:-.30f,.416f,-.121f);
        beam(stick,stick+V(i?.259f:-.287f,.451f,-.112f),.04f,ash);
    }
    void kitchenTable(float x,float z,float w,float d){
        float y=hallY;
        box(x,y+.852f,z,w,.116f,d,walnut);
        box(x,y+.922f,z,w+.023f,.031f,d+.023f,ash);
        box(x,y+.241f,z,w-.19f,.088f,d-.17f,panel);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
            box(x+s*(w*.5f-.106f),y+.402f,z+t*(d*.5f-.11f),.134f,.804f,.134f,walnut);
            box(x+s*(w*.5f-.106f),y+.085f,z+t*(d*.5f-.11f),.166f,.143f,.166f,iron);
        }
    }
    void kneading(){
        float y=hallY+.938f;
        kitchenTable(35.68f,-27.89f,1.96f,2.23f);
        cuttingBlock(35.47f,y+.068f,-27.69f,1.374f,1.468f);
        for(int j=0;j<9;j++)if(j!=2)honeyRoll(j);
        // One has gone to the pass. A few broken flecks remain.
        for(int j=0;j<11;j++){
            V c=loom::bunAt(2)+disk(1.93f*j)*(.022f+.014f*j);
            cone(c,.004f+.002f*(j%4),.008f,.004f,j%2?ash:linen,5);
        }
        // A rolling pin, an open jam pot, a cloth over the board edge.
        cone({36.37f,y,-28.16f},.205f,.095f,.112f,teal);
        cone({36.37f,y+.205f,-28.16f},.009f,.091f,.091f,Paint(0x701626,Plain));
        beam({35.07f,y+.066f,-28.7f},{35.91f,y+.066f,-28.7f},.043f,walnut);
        m.rod(world({35.22f,y+.066f,-28.7f}),world({35.76f,y+.066f,-28.7f}),.068f,ash,10);
        box(36.345f,y+.009f,-27.169f,.347f,.017f,.824f,ivory);
        box(36.345f,y-.2f,-26.754f,.347f,.432f,.023f,ivory);
        for(float dx:{-.138f,.105f,.137f})box(36.345f+dx,y-.2f,-26.739f,.013f,.432f,.01f,wine);
    }
    void sculleryPrep(){
        kitchenTable(26.87f,-29.13f,3.24f,1.96f);
        float y=hallY+.938f;
        cuttingBlock(27.37f,y+.068f,-29.01f,1.076f,1.447f);
        float u=y+.068f;
        Paint carrot(0xe57522,Plain),leaf(0x537b29,Plain);
        for(int i=0;i<4;i++){
            V p(27.1f+.134f*i,u+.042f,-29.07f+.067f*(i%2));
            m.rod(world(p),world(p+V(.021f,0,.275f)),.052f,carrot,8,.012f);
            for(int j=-1;j<=1;j++)beam(p,p+V(.055f*j,.044f,-.153f-.034f*j),.029f,leaf);
        }
        for(int j=0;j<8;j++)
            cone({27.02f+.128f*(j%4),u,-28.54f+.137f*(j/4)},.027f,.049f,.048f,carrot,8);
        // Kitchen knife lies flat, handle near the cook.
        box(27.738f,u+.009f,-28.83f,.092f,.013f,.314f,iron);
        box(27.759f,u+.018f,-28.56f,.052f,.034f,.216f,walnut);
        for(int i=0;i<2;i++)cone({27.759f,u+.035f,-28.6f+i*.085f},.003f,.009f,.009f,brass);
        for(int i=0;i<3;i++){
            float x=26.272f,z=-29.754f+i*.626f;
            cone({x,y,z},.256f,.213f,.339f,walnut,10);
            cone({x,y+.221f,z},.045f,.346f,.348f,ash,10);
            for(int j=0;j<8;j++){
                V o=V(x,y+.276f,z)+disk(j*tau/7)*(j==7?0:.229f);
                cone(o-up(.065f),.119f,.086f,.072f,i==0?wine:i==1?ivory:green,7);
                cone(o+up(.05f),.044f,.072f,.012f,i==0?wine:i==1?ivory:green,7);
            }
        }
        for(int i=0;i<3;i++)crock(27.08f+.335f*i,y,-29.91f,i%2?0:5,2);
    }
    void brickOven(){
        float y=hallY,x=35.57f;
        box(x,y+2.61f,-33.071f,3.51f,5.22f,1.49f,clay);
        box(x,y+.385f,-32.203f,3.59f,.772f,.48f,stone);
        box(x,y+.83f,-32.06f,3.719f,.13f,.54f,trim);
        box(x,y+1.39f,-32.268f,2.286f,1.03f,.137f,dark);
        box(x,y+1.169f,-32.181f,1.97f,.527f,.049f,Paint(0xff1906,Bulb));
        for(int j=0;j<12;j++){
            float a=pi*(j+.5f)/12;
            V p(x+1.31f*cosf(a),y+1.19f+1.03f*sinf(a),-32.112f);
            V t(cosf(a),sinf(a),0);
            beam(p-t*.196f,p+t*.208f,.303f,j%2?clay:trim);
        }
        for(int j=0;j<6;j++){
            float u=x+.317f*(j-2.5f);
            beam({u-.16f,y+.89f,-32.048f},{u+.181f,y+.994f,-32.102f},.137f,walnut);
        }
        for(float s:{-1.f,1.f}){
            box(x+s*1.312f,y+1.019f,-32.112f,.36f,.368f,.417f,trim);
            box(x+s*1.489f,y+2.948f,-32.076f,.12f,1.05f,.972f,walnut);
        }
        box(x,y+2.748f,-32.198f,3.784f,.19f,.676f,walnut);
        // Glazed wheat tiles behind the bread oven. The marks are painted,
        // not modeled. Each medallion costs one existing pair of triangles.
        for(int t=-3;t<=3;t++){
            float u=x+.442f*t;
            auto pt=[&](float a,float h){return world({u+a,y+h,-32.308f});};
            m.quad(pt(-.216f,3.434f),pt(-.216f,3.866f),pt(.216f,3.866f),pt(.216f,3.434f),ceramic);
            printPair(m.tris.size()-2,loom::Pantry,atlasUV(5,0,1),atlasUV(5,0,0),atlasUV(5,1,0),atlasUV(5,1,1));
        }
        box(x,y+3.052f,-32.304f,2.88f,.465f,.18f,ash);
        for(int j=-2;j<=2;j++){
            V p(x+j*.459f,y+2.838f,-31.998f);
            cone(p,.279f,.147f,.124f,j%2?teal:ceramic);
            cone(p+up(.279f),.062f,.138f,.084f,bronze);
        }
    }
    void shelfAndLift(){
        float y=hallY;
        // Landing shutter, brass bell and twin guides. The shaft below
        // and the uphill delivery cart are outside this camera set.
        box(24.45f,y+1.31f,-33.411f,2.36f,2.62f,.91f,walnut);
        for(int j=0;j<12;j++)box(24.45f,y+.926f+.122f*j,-32.94f,1.87f,.116f,.077f,ash);
        for(float s:{-1.f,1.f})box(24.45f+s*.952f,y+1.285f,-32.848f,.045f,2.55f,.068f,iron);
        box(24.45f,y+.842f,-32.719f,2.391f,.155f,.684f,trim);
        box(24.45f,y+1.081f,-32.874f,.418f,.068f,.081f,brass);
        banner(24.45f,y+3.626f,-33.704f,1.178f,1.735f,1);
        // Airtight flour chests and a scoop waiting by the lift.
        for(int i=0;i<2;i++){
            V a(26.411f+i*.762f,y,-33.04f);
            cone(a,.736f,.307f,.34f,ash,11);
            for(float u:{.117f,.63f})cone(a+up(u),.039f,.346f,.346f,iron,11);
            cone(a+up(.743f),.048f,.354f,.351f,walnut,11);
            box(a.x,y+.819f,a.z,.218f,.063f,.056f,bronze);
        }
        cone({25.868f,y+1.733f,-33.53f},.167f,.124f,.042f,brass);
        cone({25.868f,y+1.843f,-33.53f},1.32f,.012f,.012f,iron);
        box(28.29f,y+1.575f,-33.719f,1.42f,3.15f,.265f,walnut);
        for(float x:{27.59f,28.99f})box(x,y+1.575f,-33.46f,.092f,3.15f,.727f,ash);
        for(int j=0;j<5;j++){
            float h=y+.391f+j*.647f;
            box(28.29f,h,-33.376f,1.46f,.083f,.748f,ash);
            if(j==4)break;
            for(int s=0;s<3;s++){
                if((s+j*3)%9==5)continue;
                float u=27.866f+s*.424f,r=.104f+.016f*((s*13+j)%4);
                float a=.189f+.059f*((s+2*j)%4);
                Paint glaze=((s+j)/3)%3==0?teal:s%2?ceramic:clay;
                V base(u,h+.042f,-33.265f);
                for(int i=0;i<8;i++){
                    V l=disk(tau*(i+.5f)/8)*r,q=disk(tau*(i+1.5f)/8)*r;
                    V cap=base+up(a),lid=cap+up(.046f);
                    m.quad(world(base+l),world(cap+l),world(cap+q),world(base+q),glaze);
                    m.quad(world(cap+l),world(lid+l*.78f),world(lid+q*.78f),world(cap+q),walnut);
                    m.triangle(world(lid),world(lid+q*.78f),world(lid+l*.78f),walnut);
                }
                // One paper label on the front, no geometry on hidden sides.
                V c=base+V(0,a*.55f,r*.924f+.001f),d(.038f,0,0);
                m.quad(world(c-d),world(c+d),world(c+d+up(.071f)),world(c-d+up(.071f)),s%3?ivory:wine);
            }
        }
        for(float x:{22.728f,38.272f}){
            for(int j=0;j<3;j++){
                if(x<30)continue;
                float z=-32.f+4.f*j;
                box(x,y+.469f,z,.848f,.936f,3.785f,panel);
                box(x,y+.985f,z,.96f,.124f,3.822f,trim);
                for(int s=-2;s<=2;s++){
                    float u=z+s*.658f;
                    if((s+j+(x<30?1:0))%3==0)continue;
                    if(s==0||s==1)crock(x,y+1.048f,u,5,j+4);
                    else if(j==2&&s!=2){
                        cone({x,y+1.049f,u},.283f,.131f,.076f,clay);
                        for(int k=-2;k<=2;k++){
                            V a(x,y+1.246f,u);
                            beam(a,a+V(.096f*k,.241f+.072f*(k%2),.054f*k*k),.047f,k%2?green:Paint(0x748935,Plain));
                        }
                    }
                    else{
                        cone({x,y+1.049f,u},.26f,.121f,.178f,s<0?green:clay);
                        for(int t=-1;t<=1;t++)beam({x,y+1.24f,u},{x+.126f*t,y+1.63f-.05f*t,u+.069f*t},.043f,ash);
                    }
                }
            }
        }
    }
    void kitchen(){
        float y=hallY;
        size_t first=m.tris.size();
        kitchenFloor();
        box(30.5f,26.28f,-28,17,.24f,12,plaster);
        box(30.5f,23.6f,-33.92f,17,5.6f,.16f,plaster);
        gable(30.5f,26.4f,-28,17,12,5);
        for(float s:{-1.f,1.f}){
            float x=30.5f+s*8.424f;
            box(x,y+.594f,-28,.152f,1.188f,12,clay);
            box(x,y+4.854f,-28,.152f,1.491f,12,plaster);
            for(int j=0;j<3;j++){
                float c=-32+j*4.f;
                box(x,y+2.65f,c,.102f,2.947f,2.202f,Paint(0xa4b6c3,LeadLight));
                for(float a:{-1.f,1.f})box(x,y+2.646f,c+a*1.55f,.152f,2.963f,.901f,plaster);
                box(x,y+2.624f,c,.302f,2.913f,.116f,walnut);
                box(x,y+3.143f,c,.302f,.093f,2.231f,walnut);
                box(x,y+1.169f,c,.431f,.142f,2.414f,trim);
                // The sill side of the pier is flush behind the sinks.
                box(x,y+2.728f,c+1.891f,s<0?.227f:.504f,5.457f,.229f,walnut);
                beam({x-s*.127f,y+3.57f,c+1.891f},{x-s*1.771f,y+5.193f,c+1.891f},.172f,ash);
            }
        }
        for(int j=0;j<7;j++)box(30.5f,y+5.125f,-22.14f-j*1.932f,16.89f,.266f,.211f,walnut);
        for(float x:{25.3f,30.5f,35.64f})for(float z:{-24.484f,-30.531f})lamp(x,y+3.351f,z,1.638f,.233f);
        for(int i=0;i<2;i++)rangePot(i);
        // Suspended copper canopy. Leave the underside open to the steam.
        for(int j=0;j<4;j++){
            float w=1.992f-j*.252f,d=1.024f-j*.154f;
            for(float s:{-1.f,1.f}){
                box(31.19f,y+3.163f+j*.148f,potZ+s*d,2*w,.174f,.068f,j?bronze:iron);
                box(31.19f+s*w,y+3.163f+j*.148f,potZ,.068f,.174f,2*d,j?bronze:iron);
            }
        }
        box(31.19f,y+4.411f,potZ,2.184f,1.649f,1.132f,iron);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
            cone({31.19f+s*1.862f,y+3.24f,potZ+t*.979f},1.873f,.021f,.021f,iron,6);
        // Stone fireback, blue tiles and a copper rail at the rear of the canopy.
        box(31.19f,y+1.68f,-33.745f,4.18f,3.36f,.174f,clay);
        for(float x:{29.217f,33.163f})box(x,y+1.533f,-33.44f,.286f,3.066f,.548f,trim);
        for(int j=0;j<8;j++)for(int i=0;i<3;i++){
            float x=29.62f+.448f*j,h=y+.972f+i*.449f;
            box(x,h,-33.627f,.438f,.437f,.054f,ceramic);
            if(i==1){
                auto pt=[&](float a,float b){return world({x+a,h+b,-33.597f});};
                m.quad(pt(-.215f,.215f),pt(.215f,.215f),pt(.215f,-.215f),pt(-.215f,-.215f),ceramic);
                printPair(m.tris.size()-2,loom::Pantry,atlasUV(5,0,0),atlasUV(5,1,0),atlasUV(5,1,1),atlasUV(5,0,1));
            }
        }
        box(31.19f,y+2.805f,-33.318f,4.291f,.064f,.062f,iron);
        for(int j=0;j<9;j++){
            float u=29.411f+j*.439f;
            float h=y+1.99f+.107f*(j%3)+.082f*sinf(j*2.4f);
            bool ladle=j%3==2;
            cone({u,h,-33.301f},y+2.806f-h,.019f,.023f,ladle?ash:bronze,6);
            cone({u,h+.151f,-33.301f},.217f,.028f,.028f,ladle?ash:walnut,7);
            float r=ladle?.095f:.185f-.025f*(j%2);
            V a(u,h,-33.301f);
            bool strainer=(j==3||j==7);
            m.rod(world(a),world(a+V(0,0,.087f)),.73f*r,strainer?iron:bronze,16,r);
            if(strainer){
                for(int t=0;t<12;t++){
                    V p=a+V(.092f*cosf(t*tau/12),.092f*sinf(t*tau/12),.088f);
                    m.rod(world(p),world(p+V(0,0,.004f)),.014f,dark,5);
                }
                continue;
            }
            for(int i=0;i<16;i++){
                auto at=[&](int q){return a+V(.94f*r*cosf(q*tau/16),.94f*r*sinf(q*tau/16),.088f);};
                auto uv=[&](int q){return atlasUV(2,.5f+.49f*cosf(q*tau/16),.5f+.49f*sinf(q*tau/16));};
                m.triangle(world(a+V(0,0,.093f)),world(at(i)),world(at(i+1)),
                    loom::encode(loom::Pantry,{atlasUV(2,.5f,.5f),uv(i),uv(i+1)}));
            }
        }
        shelfAndLift();brickOven();kneading();sculleryPrep();finishing();washBay();
        printf("KITCHEN 17 x 12 m, two stockpots, %zu triangles in kitchen excluding pass\n",m.tris.size()-first);
    }
