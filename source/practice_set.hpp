// Inside Lodge. The last turn is visible from the front desk. A separate
// corridor serves the hall so wet coats never need to cross the mat.
    const Paint truss{0x513128,Wood},honey{0xb67c49,Wood},chalk{0xffedc0},
        brass{0xca8c3d,Gilt},dove{0xd1c1ae,Wall},cord{0xcd954d,Fabric},
        damask{0x932731,Fabric},chalkboard{0x263340},reed{0x798447,Fabric};
    Paint opal()const{return Paint(0xffdda2,exporting?Glass:LeadLight);}
    void passage(){
        float y=hallY;
        box(-31,13.395f,13.99f,18,14.81f,4.02f,stone);
        box(-31,22.783f,15.97f,18,3.971f,.267f,dove);
        box(-39.81f,22.76f,14,.32f,4.182f,4.2f,dove);
        box(-31,24.905f,14,18,.238f,4.173f,truss);
        gable(-31,25.07f,14.16f,18,3.74f,1.35f);
        banner(-31,22.86f,15.516f,1.59f,2.537f,-1);
        box(-31,21.172f,15.686f,17.779f,.771f,.34f,walnut);
        box(-31,21.599f,15.639f,17.791f,.089f,.453f,ash);
        for(float x:{-32.454f,-29.546f})lamp(x,23.316f,15.209f,1.462f);
        carpet(-21.52f,y,14.044f,30.74f,1.72f,green);
        for(float s:{-1.f,1.f}){
            box(-14.57f,21.117f,14+s*1.782f,16.98f,.637f,.164f,walnut);
            box(-14.57f,21.49f,14+s*1.773f,17.11f,.061f,.186f,ash);
            box(-14.57f,24.22f,14+s*1.751f,17.03f,.21f,.34f,truss);
        }
        for(int j=0;j<8;j++){
            float x=-9.f-4.f*j;
            box(x,24.41f,14,.243f,.329f,3.96f,truss);
            lamp(x,23.43f,14,.694f,.164f);
            for(float s:{-1.f,1.f}){
                float z=14+s*1.722f;
                if(s<0&&fabsf(x+31)<2.9f)continue;
                box(x,22.474f,z,.23f,3.55f,.249f,walnut);
                beam({x,23.443f,z},{x,24.28f,14+s*.863f},.169f,truss);
                box(x,21.058f,z,.305f,.517f,.322f,ash);
            }
            if(j<4){
                float a=-9.866f-j*3;
                box(a,22.714f,12.191f,1.494f,2.262f,.07f,opal());
                for(float k:{-.82f,0.f,.82f})box(a+k,22.712f,12.266f,k?.117f:.048f,2.368f,.099f,oak);
                for(float k:{-1.181f,.318f,1.181f})box(a,22.713f+k,12.265f,1.719f,.089f,.11f,walnut);
                box(a,21.491f,12.374f,1.846f,.148f,.413f,honey);
                if(j%2)flowers({a+.414f,21.57f,12.393f},false);
            }
        }
        // Reserved door for the common room, legible from the junction.
        box(-15.099f,22.052f,15.633f,1.69f,2.51f,.197f,panel);
        for(float s:{-1.f,1.f}){
            box(-15.099f+s*.89f,22.132f,15.497f,.148f,2.69f,.207f,truss);
            box(-15.099f+s*.404f,22.237f,15.514f,.652f,1.73f,.109f,walnut);
        }
        box(-15.099f,23.453f,15.55f,2.164f,.19f,.368f,ash);
        orb({-14.397f,21.951f,15.342f},.075f,brass);
        for(float x:{-9.89f,-19.65f,-26.45f,-36.4f}){
            banner(x,22.921f,15.516f,1.37f,2.472f,-1);
            box(x,21.332f,15.637f,1.73f,1.083f,.26f,walnut);
        }
        for(float x:{-37.82f,-35.72f,-26.31f,-24.21f}){
            box(x,21.114f,15.492f,1.945f,.645f,.597f,panel);
            box(x,21.452f,15.476f,2,.112f,.683f,ash);
            for(int i=-1;i<=1;i++){
                box(x+i*.613f,21.131f,15.164f,.55f,.495f,.049f,truss);
                box(x+i*.613f,21.246f,15.12f,.109f,.031f,.043f,brass);
            }
        }
        pot(-38.93f,hallY,13.15f);
    }
    void hallDoor(){
        float x=practiceX,y=hallY;
        box(x,y+7.069f,12,17.97f,7.561f,.302f,dove);
        for(float s:{-1.f,1.f}){
            box(x+s*5.217f,y+1.648f,12,7.54f,3.3f,.302f,dove);
            size_t first=m.tris.size();
            float u=x+s*halfGate*.5f;
            box(u,y+1.62f,12,halfGate-.009f,3.234f,.132f,panel);
            for(float n:{-1.f,1.f}){
                float z=12+n*.083f;
                for(float l:{-.59f,.59f})box(u+l,y+1.62f,z,.169f,3.232f,.07f,walnut);
                for(float h:{.114f,1.234f,3.072f})box(u,y+h,z,1.406f,.191f,.08f,truss);
                for(float h:{.662f,2.15f}){
                    box(u,y+h,z,.951f,h>1?1.46f:.745f,.06f,walnut);
                    box(u,y+h,z+.037f*n,.829f,h>1?1.338f:.623f,.05f,oak);
                }
                for(float h:{.266f,2.839f}){
                    box(u+s*.308f,y+h,z+.071f*n,.719f,.079f,.031f,iron);
                    for(int i=0;i<3;i++)orb({u+s*i*.267f,y+h,z+.092f*n},.017f,brass);
                }
                float k=x+s*.197f;
                box(k,y+1.317f,z+.069f*n,.13f,.551f,.028f,brass);
                beam({k,y+1.198f,z+.128f*n},{k,y+1.451f,z+.128f*n},.046f,gold);
                for(float h:{1.198f,1.451f})
                    beam({k,y+h,z+.071f*n},{k,y+h,z+.133f*n},.049f,gold);
            }
            m.hands.push_back({first,m.tris.size(),world({x+s*halfGate,y,12}),
                unit(cross(across*(-s),axis)),0,1,0,studio});
            box(x+s*1.521f,y+1.616f,12,.168f,3.34f,.631f,truss);
            box(x+s*1.614f,y+.421f,12,.319f,.844f,.759f,stone);
            lamp(x+s*2.18f,y+2.24f,12.477f,1.17f,.173f);
            lamp(x+s*2.18f,y+2.95f,11.535f,.511f,.221f);
        }
        box(x,y+3.363f,12,3.538f,.202f,.712f,walnut);
        box(x,y+3.386f,12.37f,3.36f,.059f,.061f,brass);
        for(int j=0;j<7;j++){
            float a=x+(j-3)*.403f,h=1.109f+.433f*(3-abs(j-3));
            box(a,y+3.466f+h/2,11.824f,.368f,h,.081f,opal());
        }
        for(float s:{-1.f,1.f}){
            box(x+s*1.467f,y+3.925f,11.748f,.14f,1.166f,.216f,truss);
            beam({x+s*1.483f,y+4.429f,11.746f},{x,y+5.997f,11.746f},.19f,truss);
            beam({x+s*1.38f,y+3.517f,11.719f},{x,y+5.391f,11.719f},.08f,walnut);
        }
    }
    // A pair of lancets and a small quatrefoil recessed into each stone bay.
    void highWindow(float z){
        auto v=[&](float a,float h,float depth=0.f){return V(-22.41f-depth,hallY+h,z+a);};
        Paint lead{0x684331,Wood},stonework{0xaf8c68,Stone};
        box(-22.40f,22.19f,z,.716f,.192f,3.555f,trim);
        for(float s:{-1.f,1.f}){
            box(-22.47f,24.95f,z+s*1.494f,.278f,5.51f,.18f,stonework);
            for(int i=0;i<9;i++){
                float a=i/9.f,b=(i+1)/9.f;
                auto top=[&](float t){return v(s*(1.49f-1.49f*t*t),6.775f+2.158f*t);};
                m.quad(world(v(s*1.49f*(1-a*a),1.44f)),world(v(s*1.49f*(1-b*b),1.44f)),
                    world(top(b)),world(top(a)),opal());
                beam(top(a)-side(.139f),top(b)-side(.139f),.239f,stonework);
                beam(top(a)-side(.261f),top(b)-side(.261f),.081f,lead);
            }
            for(int i=0;i<12;i++){
                auto arc=[&](int k){float t=pi*k/12;return v(s*.724f+.66f*cosf(t),6.077f+1.16f*sinf(t),.153f);};
                beam(arc(i),arc(i+1),.093f,lead);
            }
        }
        for(float a:{-.731f,0.f,.731f})beam(v(a,1.4f,.126f),v(a,a?7.21f:6.73f,.126f),a?.048f:.108f,lead);
        for(float h:{2.83f,4.296f,5.951f})beam(v(-1.438f,h,.128f),v(1.438f,h,.128f),.062f,lead);
        for(int j=0;j<4;j++){
            V a=v(.346f*cosf(pi*j/2),7.62f+.346f*sinf(pi*j/2),.181f);
            for(int i=0;i<8;i++){
                auto arc=[&](int q){float t=pi*j/2+(q-4)*.514f;return a+along(.285f*cosf(t))+up(.285f*sinf(t));};
                beam(arc(i),arc(i+1),.065f,lead);
            }
        }
    }
    void pennant(float x,float z,bool rear){
        Paint cloth(0x932737,exporting?Fabric:IgnisSilk);
        V h=rear?side():along(),a(x,26.6f,z);
        auto q=[&](float w,float v){return a+h*w+up(v);};
        m.quad(world(q(-1,-1.51f)),world(q(1,-1.51f)),world(q(1,2.037f)),world(q(-1,2.037f)),cloth);
        m.triangle(world(q(-1,-1.51f)),world(q(1,-1.51f)),world(q(0,-2.055f)),cloth);
        beam(q(-1.186f,2.105f),q(1.186f,2.105f),.079f,brass);
        for(float s:{-1.f,1.f}){
            orb(q(s*1.201f,2.105f),.08f,brass);
            for(float k:{.31f,.866f})beam(q(s*k,2.01f),q(s*k,2.12f),.086f,damask);
        }
    }
    void roofFrame(){
        box(-31,13.392f,-8.5f,18,14.816f,41,stone);
        box(-31,26.263f,-28.842f,18,10.942f,.31f,dove);
        for(float s:{-1.f,1.f}){
            float x=practiceX+s*8.857f;
            box(x,26.243f,-8.51f,.284f,10.916f,41.05f,dove);
            box(x-s*.22f,21.41f,-2.47f,.252f,1.241f,28.58f,truss);
            box(x-s*.27f,22.026f,-2.47f,.32f,.107f,28.58f,honey);
            box(x-s*.254f,30.662f,-2.42f,.429f,.538f,28.84f,truss);
            box(x-s*.193f,29.929f,-2.42f,.353f,.238f,28.84f,walnut);
            // Exterior retains the same footprint and ten rows of windows.
            for(int i=0;i<10;i++){
                float c=-27.f+4.04f*i;
                box(x+s*.15f,27.7f,c,.252f,4.526f,2.16f,blue);
                box(x+s*.15f,27.7f,c,.388f,4.695f,.117f,trim);
                box(x+s*.15f,28.7f,c,.389f,.117f,2.286f,trim);
            }
        }
        gable(-31,31.7f,-8.5f,18,41,5);
        // A luminous inner liner below the pitched ridge. Outside, lead
        // and glass sit above the roof tiles on the same slope.
        for(float s:{1.f,-1.f}){
            auto v=[&](float w,float z,float h){
                return V(-31+w*s,36.7f-.5528f*w+h,z);
            };
            for(float h:{-.177f,.048f}){
                V a=v(.11f,-15.6f,h),b=v(2.241f,-15.6f,h),e=along(25.92f);
                m.quad(world(a),world(b),world(b+e),world(a+e),h<0?opal():blue);
                for(int i=0;i<=12;i++){
                    float z=-15.6f+i*2.16f;
                    beam(v(.06f,z,h),v(2.29f,z,h),.118f,walnut);
                }
                for(float w:{.104f,1.126f,2.23f})beam(v(w,-15.6f,h),v(w,10.32f,h),.139f,truss);
            }
        }
        for(int j=0;j<5;j++){
            float z=-13.5f+5.5f*j;
            box(-31,30.372f,z,17.64f,.398f,.361f,truss);
            box(-31,30.148f,z,17.64f,.065f,.391f,honey);
            box(-31,33.393f,z,.209f,6.079f,.21f,walnut);
            for(float s:{-1.f,1.f}){
                float x=-31+s*8.524f;
                box(x,25.68f,z,.332f,9.778f,.401f,truss);
                box(x,21.127f,z,.52f,.68f,.582f,stone);
                box(x,29.91f,z,.59f,.453f,.623f,panel);
                beam({x,30.398f,z},{-31,36.367f,z},.271f,truss);
                beam({x,31.338f,z},{-31,36.149f,z},.295f,walnut);
                for(int i=0;i<8;i++){
                    auto brace=[&](float t){return V(x-s*2.32f*(1-cosf(t)),27.947f+2.274f*sinf(t),z);};
                    beam(brace(i*pi/16),brace((i+1)*pi/16),.246f,truss);
                }
                float a=practiceX+s*4.8f;
                box(a,30.326f,z,.439f,.59f,.489f,walnut);
                box(a,30.078f,z,.469f,.072f,.493f,bronze);
                lamp(a,27.486f,z,2.36f,.235f);
                pennant(x-s*.527f,z,false);
            }
            if(j<4)highWindow(z+2.75f);
        }
        for(float s:{1.f,-1.f})pennant(practiceX+s*4.9f,11.552f,true);
        for(float z:{-10.75f,-5.25f,.25f,5.75f}){
            for(float h:{23.71f,27.33f}){
                box(-39.628f,h,z,.187f,2.817f,3.667f,walnut);
                box(-39.508f,h,z,.091f,2.53f,3.42f,panel);
                for(int i=-1;i<=1;i++)box(-39.444f,h,z+.884f*i,.109f,2.58f,.049f,truss);
            }
        }
    }
    void lookingGlass(){
        // The opening left at the far end returns behind the glass.
        box(-29.38f,26.263f,-16.977f,14.733f,10.94f,.329f,dove);
        box(-38.28f,27.788f,-16.977f,3.414f,7.904f,.327f,dove);
        box(-36.776f,22.325f,-16.931f,.18f,3.107f,.488f,walnut);
        box(-38.154f,23.866f,-16.931f,2.826f,.169f,.488f,truss);
        float z=mirrorZ,lo=-36.284f,w=3.264f,bot=21.035f,top=28.167f;
        Paint silver(0x718695,exporting?Metal:LookingGlass),etch(0xb4d6e1,Metal);
        box(lo+2*w,24.622f,z-.148f,w*4+.237f,7.591f,.241f,truss);
        for(int i=0;i<4;i++){
            float x=lo+w*i;
            auto pt=[&](float u,float h){return V(x+u,h,z);};
            m.quad(world(pt(0,bot)),world(pt(w,bot)),world(pt(w,top)),world(pt(0,top)),silver);
            for(float s:{1.f,-1.f}){
                float u=s>0?.111f:w-.111f;
                for(float y:{top-.17f,bot+.14f}){
                    float h=y>24?-.331f:.331f;
                    beam({x+u,y+h,z+.012f},{x+u+s*.315f,y,z+.012f},.017f,etch);
                    beam({x+u,y,z+.012f},{x+u+s*.315f,y,z+.012f},.01f,etch);
                    beam({x+u,y,z+.012f},{x+u,y+h,z+.012f},.01f,etch);
                }
                beam({x+w*.5f,top-.027f,z+.013f},{x+w*.5f+s*.133f,top-.324f,z+.013f},.019f,etch);
                beam({x+w*.5f+s*.133f,top-.324f,z+.013f},{x+w*.5f,top-.489f,z+.013f},.019f,etch);
                beam({x+w*.5f+s*.077f,top-.214f,z+.013f},{x+u,top-.161f,z+.013f},.018f,etch);
            }
        }
        for(int i=0;i<=4;i++){
            float x=lo+w*i;
            box(x,24.624f,z+.034f,.111f,7.581f,.188f,truss);
            box(x,24.713f,z+.136f,.027f,7.094f,.041f,brass);
            box(x,21.162f,z+.081f,.197f,.293f,.227f,bronze);
            cone({x,28.368f,z},.51f,.136f,.002f,brass,5);
        }
        for(float y:{20.954f,28.279f}){
            box(lo+2*w,y,z+.078f,w*4+.318f,.199f,.274f,truss);
            box(lo+2*w,y+.073f,z+.218f,w*4+.36f,.036f,.039f,brass);
        }
        for(float x:{-38.24f,-29.726f}){
            lamp(x,29.215f,-16.184f,2.15f,.189f);
        }
    }
    void hourglass(float x,float z){
        box(x,21.342f,z,.809f,1.086f,.788f,walnut);
        box(x,21.886f,z,.918f,.106f,.915f,honey);
        box(x,21.961f,z,.943f,.036f,.448f,damask);
        box(x+.428f,21.592f,z,.046f,.773f,.449f,damask);
        for(float s:{-1.f,1.f})box(x+.459f,21.637f,z+s*.197f,.011f,.646f,.019f,piping);
        V a(x,22.022f,z);
        for(float h:{0.f,.716f}){
            cone(a+up(h-.04f),.068f,.238f,.238f,bronze,16);
            cone(a+up(h+.022f),.028f,.244f,.234f,brass,16);
        }
        for(int i=0;i<4;i++){
            V p=a+disk(i*pi*.5f+.61f)*.207f;
            cone(p,.72f,.016f,.016f,brass);
            for(float h:{.097f,.62f})orb(p+up(h),.024f,brass);
        }
        // Thin glints suggest the clear bulbs, leaving the sand legible.
        for(int j=0;j<4;j++){
            auto curve=[&](float t){
                float r=.019f+.146f*powf(fabsf(sinf(pi*(t-.5f))),1.28f);
                return a+up(.051f+.614f*t)+disk(j*pi*.5f+.132f)*r;
            };
            for(int i=0;i<16;i++)
                beam(curve(i/16.f),curve((i+1)/16.f),.006f,Paint(0xc8dfe1,Metal));
        }
        cone(a+up(.048f),.118f,.149f,.006f,piping,16);
        cone(a+up(.155f),.221f,.003f,.003f,ivory,5);
        cone(a+up(.354f),.191f,.011f,.132f,piping,16);
    }
    void slateBoard(){
        V c(-39.14f,23.19f,-11.87f);
        box(c.x,c.y,c.z,.153f,2.334f,3.71f,chalkboard);
        for(float s:{-1.f,1.f}){
            box(c.x+.035f,c.y,c.z+s*1.914f,.214f,2.642f,.117f,truss);
            box(c.x+.035f,c.y+s*1.218f,c.z,.215f,.142f,4.104f,walnut);
        }
        for(int i=0;i<5;i++){
            V o=c+V(.085f,.53f*cosf(1.725f*i),-1.24f+.616f*i);
            for(int j=0;j<14;j++){
                auto p=[&](float t){return o+(along(cosf(t))+up(sinf(t)))*(i%2?.174f:.242f);};
                beam(p(j*tau/14),p((j+1)*tau/14),.013f,ivory);
            }
            beam(o-up(.102f),o+up(.102f),.009f,piping);
            beam(o-along(.102f),o+along(.102f),.009f,piping);
        }
        for(int j=0;j<25;j++){
            auto p=[&](int i){return c+V(.087f,.53f*cosf(i*.2875f),-1.24f+.103f*i);};
            if(j%4!=3)beam(p(j),p(j+1),.012f,linen);
        }
        box(-38.994f,21.387f,c.z,.751f,1.151f,3.931f,panel);
        box(-38.939f,21.986f,c.z,.902f,.085f,4.066f,honey);
        books(-38.873f,22.034f,-12.928f,8);
        for(int j=0;j<3;j++)box(-38.821f,22.038f+.006f*j,-11.501f+.059f*j,.369f,.005f,.49f,ivory);
        flowers({-38.87f,22.04f,-10.39f},false);
    }
    void wallStand(float x,float z){
        float s=x< -31?1.f:-1.f;
        for(float y:{21.037f,22.104f}){
            box(x,y,z,.369f,.134f,2.221f,truss);
            box(x+s*.202f,y,z,.053f,.07f,2.227f,bronze);
        }
        for(float a:{-1.f,1.f})box(x,21.657f,z+a*1.043f,.153f,1.719f,.121f,walnut);
        for(int j=-3;j<=3;j++){
            V a(x+s*.156f,21.1f,z+.27f*j),b=a+V(-s*.197f,1.457f+.148f*cosf(3.46f*j+.3f*z),0);
            beam(a,b,.059f,j%2?ash:oak);
            for(float t:{.18f,.827f,.913f})orb(mix(a,b,t),.046f,brass);
            cone(b,.182f,.078f,0,j%3?brass:Paint(0x93c2d7,Metal),5);
        }
    }
    // The return from the library is an episode cue. Only the window table
    // and its little vase belong here permanently.
    void readingTable(){
        float x=-23.017f,z=.872f,y=21.678f;
        box(x,y-.047f,z,.703f,.094f,1.787f,honey);
        box(x,y-.116f,z,.668f,.061f,1.742f,truss);
        box(x,y-.205f,z,.59f,.157f,1.639f,panel);
        for(float n:{-1.f,1.f}){
            box(x-.305f,y-.212f,z+.405f*n,.031f,.137f,.751f,walnut);
            orb({x-.334f,y-.206f,z+.405f*n},.03f,brass);
            for(float k:{-1.f,1.f}){
                V p(x+k*.252f,hallY,z+n*.746f);
                cone(p,.672f,.038f,.054f,walnut);
                for(float a:{.067f,.488f,.607f})cone(p+up(a),.046f,.061f,.061f,bronze);
            }
        }
        flowers({x+.102f,y,.243f},false);
        if(exporting)return;
        size_t first=m.tris.size();
        Paint leather(0x632722,Fabric),slate(0x25464b,Fabric);
        auto book=[&](float a,float b,float c,float h,Paint binding){
            box(a,b+h*.5f,c,.313f,h-.017f,.23f,ivory);
            for(float k:{.29f,.48f,.63f,.71f})
                box(a,b+h*k,c,.314f,.00137f,.231f,linen);
            for(float k:{.005f,h-.005f})box(a,b+k,c,.335f,.01f,.252f,binding);
            box(a,b+h*.5f,c+.121f,.337f,h,.021f,binding);
            for(float n:{-1.f,1.f}){
                box(a+n*.119f,b+h*.5f,c+.134f,.013f,h,.009f,brass);
                box(a+n*.145f,b+h+.001f,c,.0027f,.0024f,.209f,brass);
                box(a,b+h+.001f,c+n*.104f,.292f,.0024f,.0027f,brass);
            }
            box(a-.124f,b+h*.5f,c-.04f,.169f,.003f,.029f,damask);
        };
        book(x+.061f,y,.634f,.058f,slate);
        float a=x-.096f,c=1.147f,h=y+.092f;
        book(a,y,c,.092f,leather);
        // Three strokes and the same four-point star as the vestibule.
        for(float n:{-1.f,1.f}){
            for(float k:{-1.f,1.f}){
                V o(a+.026f,h+.002f,c),d=o+V(n*.014f,0,k*.014f);
                m.quad(world(o),world(o+side(.074f*n)),world(d),world(o+along(.062f*k)),piping);
                beam({a+n*.091f,h+.002f,c+k*.104f},{a+n*.145f,h+.002f,c+k*.055f},.004f,brass);
            }
            box(a-.1f,h+.002f,c+n*.043f,.002f,.002f,.01f,piping);
        }
        for(int j=-1;j<=1;j++)box(a-.1f,h+.002f,c+j*.017f,.033f,.003f,.006f,piping);
        m.hands.push_back({first,m.tris.size(),world({x,y,z}),up(),0,1,0,libraryCopy});
    }
    void changing(){
        box(-31,25.749f,-22.931f,17.608f,.303f,11.953f,dove);
        box(-37.108f,22.361f,-19.807f,5.266f,3.142f,.225f,panel);
        box(-27.25f,22.412f,-19.807f,8.942f,3.242f,.24f,walnut);
        box(-31.092f,23.864f,-19.813f,17.144f,.22f,.352f,truss);
        // Trim on the blind side of the mirror protects the plaster from
        // wet bags and leaves the cut-through to the lockers unobstructed.
        box(-29.512f,21.386f,-17.227f,14.29f,1.171f,.169f,walnut);
        box(-29.512f,22.001f,-17.281f,14.29f,.094f,.202f,honey);
        for(int j=0;j<8;j++){
            float x=-36.26f+j*1.962f;
            box(x,23.267f,-17.242f,.175f,4.924f,.161f,truss);
            if(j%2)banner(x-.984f,23.331f,-17.286f,1.319f,2.418f,-1);
        }
        carpet(-31,hallY,-23.509f,13.67f,3.063f,green);
        carpet(-34.87f,hallY,-18.48f,8.43f,1.578f,wine);
        for(float z:{-17.865f,-20.29f,-23.523f,-26.343f}){
            box(-31,25.49f,z,17.56f,.348f,.209f,truss);
            for(float s:{-1.f,1.f}){
                float x=-31+s*8.56f;
                box(x,23.139f,z,.221f,4.811f,.252f,walnut);
                beam({x,24.18f,z},{x-s*1.148f,25.412f,z},.134f,truss);
            }
        }
        for(float s:{-1.f,1.f}){
            float x=-31+s*8.49f;
            box(x,21.667f,-23.54f,.251f,1.733f,6.62f,panel);
            box(x,22.53f,-23.54f,.35f,.096f,6.631f,honey);
            for(float z:{-21.949f,-24.861f}){
                box(x,24.031f,z,.112f,1.69f,1.964f,opal());
                for(float j:{-1.f,0.f,1.f})box(x-s*.139f,24.02f,z+j,.138f,1.77f,.081f,truss);
                for(float j:{-.844f,.14f,.844f})box(x-s*.156f,24.031f+j,z,.169f,.088f,2.08f,walnut);
            }
        }
        box(-31,23.927f,-26.538f,17.11f,.171f,.192f,honey);
        box(-31,23.619f,-26.536f,17.1f,.496f,.14f,panel);
        for(int j=0;j<=6;j++){
            float x=-39.484f+j*2.829f;
            box(x,22.356f,-26.472f,.126f,3.102f,.167f,walnut);
            box(x,23.308f,-26.465f,.21f,.141f,.253f,brass);
            if(j<6){
                box(x+1.41f,23.591f,-26.418f,.694f,.263f,.053f,truss);
                for(int k=0;k<=j;k++)
                    box(x+1.41f+.081f*(k-.5f*j),23.586f,-26.368f,.028f,.136f,.046f,brass);
            }
        }
        pot(-38.95f,hallY,-25.68f);pot(-23.13f,hallY,-21.367f);
        for(float x:{-37.497f,-29.217f,-24.458f}){
            banner(x,22.43f,-19.621f,1.308f,2.226f,1);
            box(x,21.342f,-19.55f,1.881f,1.089f,.26f,walnut);
            box(x,21.893f,-19.511f,1.976f,.074f,.281f,ash);
            flowers({x+.58f,21.96f,-19.479f},false);
        }
        for(float x:{-35.2f,-27.f}){
            lamp(x,23.998f,-22.61f,1.471f,.214f);
            lamp(x,23.443f,-18.478f,2.051f,.148f);
        }
        for(int j=0;j<6;j++){
            float x=-38.15f+j*2.829f;
            box(x-1.334f,22.01f,-27.523f,.099f,2.423f,2.214f,walnut);
            box(x,23.118f,-26.43f,2.845f,.083f,.083f,brass);
            for(int i=0;i<(j==2?5:15);i++){
                float w=x-1.288f+.181f*i;
                box(w,21.995f,-26.476f+.046f*cosf(i*pi),.192f,2.17f,.09f,(j%2?green:damask)*(.82f+.16f*(i%2)));
                box(w,21.066f,-26.408f+.046f*cosf(i*pi),.193f,.033f,.063f,piping);
            }
        }
        for(float x:{-36.f,-26.3f}){
            box(x,21.239f,-23.654f,2.682f,.131f,.688f,ash);
            for(float s:{1.f,-1.f})box(x+s*1.085f,21.001f,-23.654f,.184f,.414f,.582f,walnut);
            for(int j=0;j<3;j++)box(x+.764f,21.35f+.079f*j,-23.677f,.506f,.077f,.38f,j==1?linen:ivory);
        }
        for(int j=0;j<24;j++){
            float x=-38.948f+j*.687f;
            if(x>-34.58f&&x<-31.55f)continue;
            box(x,21.964f,-20.151f,.669f,2.278f,.508f,panel);
            box(x,21.99f,-20.43f,.567f,2.051f,.062f,walnut);
            box(x,22.61f,-20.471f,.242f,.109f,.026f,brass);
            orb({x+.162f,21.943f,-20.519f},.041f,brass);
        }
    }
    void practice(){
        passage();hallDoor();roofFrame();lookingGlass();changing();
        box(practiceX,20.846f,practiceZ,12.6f,.078f,18,Paint(0x748348,exporting?Fabric:RushMat));
        for(float s:{-1.f,1.f}){
            box(practiceX+s*6.283f,20.855f,practiceZ,.088f,.071f,18.066f,cord);
            box(practiceX,20.855f,practiceZ+s*8.975f,12.66f,.071f,.092f,cord);
            if(exporting)for(int j=0;j<48;j++){
                V a(practiceX,20.893f,practiceZ+s*3.9f);
                beam(a+disk(j*tau/48)*1.024f,a+disk((j+1)*tau/48)*1.024f,.051f,cord);
            }
        }
        for(float z:{-13.5f,-8.f,-2.5f,3.f,8.5f}){
            wallStand(-22.985f,z);
            if(z>-9)wallStand(-39.022f,z);
        }
        readingTable();
        for(float z:{-10.95f,6.92f,10.59f})lilies(-23.025f,z);
        lilies(-38.943f,4.67f);lilies(-38.979f,10.352f);
        hourglass(-37.872f,6.854f);
        slateBoard();
    }
