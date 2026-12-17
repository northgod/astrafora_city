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
    void serviceWall(){
        float y=hallY;
        box(31,y+7.005f,-22,18.338f,8.27f,.384f,plaster);
        // Wall openings, sorted left to right, including the staff arch.
        float last=21.831f;
        for(float x:{passX[0],serviceX,passX[1],passX[2]}){
            bool walk=x==serviceX;
            float half=walk?.94f:1.59f;
            box((last+x-half)*.5f,y+1.435f,-22,x-half-last,2.87f,.384f,plaster);
            last=x+half;
            if(!walk){
                box(x,y+.517f,-22,2*half,1.034f,.384f,clay);
                box(x,y+1.041f,-22,3.45f,.129f,.874f,ash);
                box(x,y+.5f,-22.81f,3.43f,1.f,.932f,panel);
                box(x,y+1.027f,-22.85f,3.556f,.151f,1.073f,ash);
                // Bowls set out for the first sitting. No inaccessible count of plates.
                for(int i=-2;i<=2;i++)crock(x+.43f*i,y+1.103f,-22.89f,5,4+(i+3)%3);
                for(int i=-1;i<=1;i++)crock(x+.52f*i,y+1.243f,-19.96f,i<0?0:i==0?1:5);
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
        box(x,y+.284f,z,1.55f,.568f,1.259f,clay);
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
        kitchenTable(35.68f,-26.54f,1.96f,2.23f);
        cuttingBlock(35.47f,y+.068f,-26.34f,1.374f,1.468f);
        for(int j=0;j<9;j++)if(j!=2)honeyRoll(j);
        // One has gone to the pass. A few broken flecks remain.
        for(int j=0;j<11;j++){
            V c=loom::bunAt(2)+disk(1.93f*j)*(.022f+.014f*j);
            cone(c,.004f+.002f*(j%4),.008f,.004f,j%2?ash:linen,5);
        }
        // A rolling pin, an open jam pot, a cloth over the board edge.
        cone({36.37f,y,-26.81f},.205f,.095f,.112f,teal);
        cone({36.37f,y+.205f,-26.81f},.009f,.091f,.091f,Paint(0x701626,Plain));
        beam({35.07f,y+.066f,-27.35f},{35.91f,y+.066f,-27.35f},.043f,walnut);
        m.rod(world({35.22f,y+.066f,-27.35f}),world({35.76f,y+.066f,-27.35f}),.068f,ash,10);
        box(36.345f,y+.009f,-25.819f,.347f,.017f,.824f,ivory);
        box(36.345f,y-.2f,-25.404f,.347f,.432f,.023f,ivory);
        for(float dx:{-.138f,.105f,.137f})box(36.345f+dx,y-.2f,-25.389f,.013f,.432f,.01f,wine);
    }
    void sculleryPrep(){
        kitchenTable(25.98f,-26.94f,2.29f,2.42f);
        float y=hallY+.938f;
        cuttingBlock(26.48f,y+.068f,-26.64f,1.076f,1.447f);
        float u=y+.068f;
        Paint carrot(0xe57522,Plain),leaf(0x537b29,Plain);
        for(int i=0;i<4;i++){
            V p(26.21f+.134f*i,u+.042f,-26.88f+.067f*(i%2));
            m.rod(world(p),world(p+V(.021f,0,.275f)),.052f,carrot,8,.012f);
            for(int j=-1;j<=1;j++)beam(p,p+V(.055f*j,.044f,-.153f-.034f*j),.029f,leaf);
        }
        for(int j=0;j<8;j++)
            cone({26.13f+.128f*(j%4),u,-26.35f+.137f*(j/4)},.027f,.049f,.048f,carrot,8);
        // Kitchen knife lies flat, handle near the cook.
        box(26.848f,u+.009f,-26.64f,.092f,.013f,.314f,iron);
        box(26.869f,u+.018f,-26.37f,.052f,.034f,.216f,walnut);
        for(int i=0;i<2;i++)cone({26.869f,u+.035f,-26.41f+i*.085f},.003f,.009f,.009f,brass);
        for(int i=0;i<3;i++){
            float x=25.382f,z=-27.74f+i*.784f;
            cone({x,y,z},.256f,.213f,.339f,walnut,10);
            cone({x,y+.221f,z},.045f,.346f,.348f,ash,10);
            for(int j=0;j<8;j++){
                V o=V(x,y+.276f,z)+disk(j*tau/7)*(j==7?0:.229f);
                cone(o-up(.065f),.119f,.086f,.072f,i==0?wine:i==1?ivory:green,7);
                cone(o+up(.05f),.044f,.072f,.012f,i==0?wine:i==1?ivory:green,7);
            }
        }
        for(int i=0;i<3;i++)crock(26.19f+.335f*i,y,-27.72f,i%2?0:5,2);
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
        for(int j=0;j<3;j++){
            float x=28.567f+j*1.71f;
            box(x,y+1.575f,-33.719f,1.71f,3.15f,.265f,walnut);
            box(x-.834f,y+1.575f,-33.46f,.108f,3.15f,.727f,ash);
        }
        box(32.846f,y+1.575f,-33.46f,.108f,3.15f,.727f,ash);
        for(int j=0;j<5;j++){
            float h=y+.391f+j*.647f;
            box(30.28f,h,-33.376f,5.17f,.083f,.748f,ash);
            if(j==4)break;
            for(int s=0;s<12;s++){
                if((s+j*3)%9==5)continue;
                float u=27.982f+s*.424f,r=.104f+.016f*((s*13+j)%4);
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
        // Hollow the same 17 x 12 m footprint. Floor top remains at 20.8.
        box(30.5f,(y+5)*.5f,-28,17,y-5,12,stone);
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
                box(x,y+2.728f,c+1.891f,.504f,5.457f,.229f,walnut);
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
        // Hanging ladles, strainers and saucepans on the back edge of the hood.
        box(31.19f,y+2.805f,-29.22f,4.291f,.064f,.062f,iron);
        for(int j=0;j<9;j++){
            float u=29.411f+j*.439f;
            float h=y+1.99f+.107f*(j%3)+.082f*sinf(j*2.4f);
            bool ladle=j%3==2;
            cone({u,h,-29.203f},y+2.806f-h,.019f,.023f,ladle?ash:bronze,6);
            cone({u,h+.151f,-29.203f},.217f,.028f,.028f,ladle?ash:walnut,7);
            float r=ladle?.095f:.185f-.025f*(j%2);
            V a(u,h,-29.203f);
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
        shelfAndLift();brickOven();kneading();sculleryPrep();
        printf("KITCHEN 17 x 12 m, two stockpots, %zu triangles in kitchen excluding pass\n",m.tris.size()-first);
    }
