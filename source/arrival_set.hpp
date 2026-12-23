// Included inside Lodge. A new student takes a key and looks up.
    void fortisPortrait(){
        // The original remains byte-for-byte intact. The opening of the
        // frame takes a square from the painted area, clear of the title.
        constexpr float y=26.56f,w=1.94f,h=1.88f;
        constexpr float u=.265f,du=(w/h)*768.f/1408.f*.994f;
        auto point=[=](int j,float r,float d){
            return world({(j<2?-1.f:1.f)*(w*.5f+r),y+(j==0||j==3?-1.f:1.f)*(h*.5f+r),23.74f-d});
        };
        using loom::pack;
        m.quad(point(0,0,0),point(1,0,0),point(2,0,0),point(3,0,0),ivory);
        printPair(m.tris.size()-2,loom::Fortis,pack(u,.997f),pack(u,.003f),pack(u+du,.003f),pack(u+du,.997f));
        float last=0,depth=0;
        auto fillet=[&](float r,float d,Paint dye){
            for(int i=0;i<4;i++){
                int j=(i+1)%4;
                m.quad(point(i,last,depth),point(i,r,d),point(j,r,d),point(j,last,depth),dye);
            }
            last=r;depth=d;
        };
        fillet(.014f,.037f,bronze);fillet(.042f,.051f,gold);
        fillet(.061f,.038f,bronze);fillet(.108f,.084f,walnut);
        fillet(.132f,.091f,ash);fillet(.148f,.108f,brass);
        fillet(.17f,.095f,walnut);fillet(.17f,-.088f,walnut);
        for(float s:{-1.f,1.f})for(float f:{-1.f,1.f}){
            V c(s*1.077f,y+f*1.046f,23.633f);
            for(int j=0;j<4;j++){
                float a=j*pi/2;
                beam(c,c+V(.062f*cosf(a),.062f*sinf(a),0),.015f,brass);
            }
            orb(c,{.028f,.028f,.017f},gold);
        }
    }
    void clockRing(){
        V p=arrival::dial;
        // Minute dots, double hour batons and the enamel ring share a hub
        // with the two moving hands. The twelve o'clock mark is a star.
        auto rim=[&](float radius,float width,float offset,Paint dye){
            auto pt=[&](int i){
                float a=i*tau/60;
                return p+V(radius*sinf(a),radius*cosf(a),-offset);
            };
            for(int j=0;j<60;j++)beam(pt(j),pt(j+1),width,dye);
        };
        rim(.777f,.047f,.119f,brass);rim(.854f,.032f,.086f,gold);
        rim(.549f,.012f,.13f,bronze);rim(.173f,.015f,.13f,brass);
        for(int j=0;j<60;j++){
            float a=tau*j/60;
            V v(sinf(a),cosf(a),0),u(v.y,-v.x,0),c=p-along(.137f);
            if(j%5)beam(c+v*.688f,c+v*.721f,.012f,bronze);
            else if(j){
                for(float s:{-1.f,1.f})beam(c+v*.586f+u*(s*.018f),c+v*.704f+u*(s*.018f),.023f,walnut);
                if(j%15==0)beam(c+v*.579f-u*.041f,c+v*.579f+u*.041f,.018f,bronze);
            }else{
                V q=c+up(.645f);
                for(int k=0;k<8;k++){
                    float b=k*pi/4;
                    beam(q,q+V(sinf(b),cosf(b),0)*(k%2?.052f:.089f),.022f,bronze);
                }
            }
        }
        orb(p-along(.247f),{.068f,.068f,.039f},gold);
    }
    void tallCase(){
        box(0,21.987f,22.942f,1.476f,2.227f,.095f,Paint(0x271e20,Wood));
        box(0,21.064f,22.998f,1.956f,.486f,.489f,walnut);
        for(float h:{20.884f,21.247f,23.107f,25.098f}){
            box(0,h,23.178f,2.128f,.119f,.977f,ash);
            box(0,h+.067f,22.83f,2.019f,.024f,.184f,bronze);
        }
        for(float s:{-1.f,1.f}){
            cone({s*.791f,21.276f,22.888f},1.849f,.083f,.063f,walnut,12);
            for(float y:{21.352f,22.957f})cone({s*.791f,y,22.888f},.05f,.095f,.095f,brass,12);
            float bottom=s<0?21.96f:22.19f;
            cone({s*.549f,bottom,22.823f},23.06f-bottom,.008f,.008f,brass);
            cone({s*.549f,bottom,22.823f},.375f,.079f,.079f,bronze,12);
            for(float h:{0.f,.335f})cone({s*.549f,bottom+h,22.823f},.041f,.082f,.082f,brass,12);
            box(s*.906f,24.112f,22.89f,.085f,1.916f,.193f,ash);
            for(float h:{23.329f,24.908f})orb({s*.771f,h,22.839f},.052f,gold);
            beam({s*1.74f,24.53f,23.77f},{s*1.74f,24.53f,22.91f},.059f,iron);
            beam({s*1.74f,24.136f,23.77f},{s*1.74f,24.53f,23.159f},.048f,bronze);
            lamp(s*1.74f,24.15f,22.91f,.227f,.153f);
        }
        size_t start=m.tris.size();
        V a=arrival::pivot,b=a-up(arrival::drop);
        beam(a,b,.032f,brass);
        for(float s:{-1.f,1.f})beam(a+side(s*.052f),b+side(s*.052f),.014f,bronze);
        for(float y:{.11f,.94f,1.18f})box(0,a.y-y,a.z,.157f,.058f,.048f,brass);
        m.rod(world(b+along(.038f)),world(b-along(.031f)),.221f,bronze,36);
        m.rod(world(b-along(.031f)),world(b-along(.077f)),.204f,gold,36,.171f);
        orb(b-along(.078f),{.098f,.098f,.037f},brass);
        if(!exporting)m.hands.push_back({start,m.tris.size(),world(a),-axis,0,1,0,arrival::bob});
    }
    void luggage(V p,float w,Paint dye,bool high=false){
        float d=w*.58f,h=w*(high?.66f:.521f);
        box(p.x,p.y+h*.5f,p.z,w,h,d,dye);
        for(float s:{-1.f,1.f}){
            float x=p.x+w*.32f*s;
            box(x,p.y+h*.5f,p.z,w*.056f,h+.012f,d+.014f,walnut);
            box(x,p.y+h*.665f,p.z-d*.5f-.012f,.067f,.081f,.019f,brass);
            for(float b:{.089f,.91f})
                box(p.x+s*(w*.5f-.036f),p.y+h*b,p.z,.084f,.052f,d+.016f,bronze);
            box(p.x+s*.105f,p.y+h*.51f,p.z-d*.5f-.037f,.029f,.056f,.081f,brass);
        }
        box(p.x,p.y+h*.74f,p.z,w+.009f,.017f,d+.01f,bronze);
        box(p.x,p.y+h*.514f,p.z-d*.5f-.077f,.224f,.034f,.028f,walnut);
        box(p.x+.086f,p.y+h+.005f,p.z+.035f,.115f,.008f,.179f,linen);
        box(p.x+.119f,p.y+h+.012f,p.z+.035f,.016f,.006f,.158f,wine);
    }
    void portersDesk(){
        // Five stacks of mail, by wing. Always leave a few empty slots.
        constexpr float base=22.005f;
        for(int i=0;i<=5;i++){
            float z=18.492f+i*.26f;
            box(-4.389f,base+.219f,z,.394f,.438f,.02f,walnut);
            if(i==5)continue;
            for(int k=0;k<3;k++)if((i*5+k)%4!=1){
                float h=base+.039f+.14f*k;
                int n=1+(i*7+k)%3;
                box(-4.31f,h,z+.125f,.314f,.019f*n,.197f,ivory*(1-.061f*k));
                if(k!=1)box(-4.307f,h+.004f,z+.091f,.326f,.022f*n,.012f,wine);
            }
        }
        for(int i=0;i<=3;i++)box(-4.389f,base+.011f+.14f*i,19.142f,.404f,.022f,1.345f,i==3?ash:walnut);
        for(int i=0;i<5;i++){
            float z=18.622f+.26f*i;
            box(-4.178f,base+.455f,z,.044f,.078f,.164f,bronze);
            for(int k=0;k<=i;k++)box(-4.152f,base+.46f,z+.023f*(k-i*.5f),.01f,.037f,.009f,gold);
        }
        // The last brass key on the maroon felt. The tray's outer corner
        // has been strapped with metal after the lip split.
        box(-3.727f,base+.016f,17.581f,.391f,.032f,.658f,walnut);
        box(-3.727f,base+.034f,17.581f,.353f,.005f,.615f,wine);
        for(float s:{-1.f,1.f}){
            box(-3.727f+s*.184f,base+.043f,17.581f,.026f,.048f,.654f,ash);
            box(-3.727f,base+.043f,17.581f+s*.316f,.359f,.048f,.025f,ash);
        }
        box(-3.542f,base+.046f,17.846f,.03f,.055f,.049f,brass);
        V centre(-3.756f,base+.046f,17.476f),u=disk(.857f),v(-u.z,0,u.x);
        for(int j=0;j<16;j++)m.rod(world(centre+disk(tau*j/16)*.028f),
            world(centre+disk(tau*(j+1)/16)*.028f),.005f,brass,7);
        m.rod(world(centre+u*.024f),world(centre+u*.132f),.007f,brass,9);
        for(float t:{.099f,.116f,.128f})beam(centre+u*t,centre+u*t+v*(t==.116f?.013f:.022f),.009f,gold);
        beam(centre-u*.023f,centre-u*.093f,.004f,wine);
        cone(centre-u*.116f-up(.006f),.011f,.031f,.031f,bronze,12);
        cone({-4.34f,base,17.99f},.053f,.16f,.121f,bronze,12);
        cone({-4.34f,base+.05f,17.99f},.389f,.058f,.019f,brass,12);
        cone({-4.34f,22.414f,17.99f},.236f,.104f,.113f,lampGlass,10);
        cone({-4.34f,22.641f,17.99f},.135f,.188f,.058f,bronze,10);
        for(int i=0;i<4;i++){
            V d=disk(i*pi/2)*.119f;
            beam(V(-4.34f,22.397f,17.99f)+d,V(-4.34f,22.651f,17.99f)+d,.018f,iron);
        }
        for(int j=0;j<5;j++){
            float z=15.929f+j*1.022f;
            box(-3.531f,21.356f,z,.042f,.783f,.786f,walnut);
            box(-3.504f,21.356f,z,.028f,.675f,.692f,panel);
            if(j==1)box(-3.485f,21.356f,z-.254f,.013f,.674f,.085f,ash);
        }
        for(float h:{20.914f,21.857f})box(-3.498f,h,18,.134f,.106f,5.331f,walnut);
    }
    void arrivalHall(){
        fortisPortrait();tallCase();portersDesk();
        for(float s:{-1.f,1.f}){
            if(s>0)box(s*3.536f,21.457f,23.74f,4.719f,1.31f,.199f,walnut);
            else box(-4.694f,21.457f,23.74f,2.398f,1.31f,.199f,walnut);
            for(int j=0;j<6;j++){
                if(s<0&&j<3)continue;
                float x=s*(1.573f+.76f*j);
                box(x,21.442f,23.617f,.616f,.913f,.052f,panel);
                box(x,21.442f,23.586f,.526f,.796f,.044f,walnut);
            }
            for(float h:{20.912f,22.091f})box(s>0?3.529f:-4.694f,h,23.638f,s>0?4.781f:2.398f,.113f,.427f,ash);
            box(s*1.886f,20.811f,17.993f,.03f,.006f,11.31f,piping);
        }
        // A space off the main route for a trunk awaiting its owner.
        box(3.23f,21.287f,23.071f,3.248f,.091f,.652f,ash);
        for(float x:{1.823f,3.199f,4.654f}){
            box(x,21.043f,23.073f,.133f,.487f,.58f,walnut);
            box(x,21.69f,23.341f,.108f,.77f,.106f,walnut);
        }
        box(3.23f,21.923f,23.337f,3.249f,.201f,.092f,ash);
        luggage({4.33f,20.806f,21.714f},.88f,Paint(0x4d3632,Fabric),true);
        luggage({4.29f,21.393f,21.757f},.596f,green);
    }
    // The side walks follow the existing cobbles. Step the footings
    // individually on the slope, keep the vault springing level.
    void cloisters(){
        using namespace arrival;
        constexpr float springY=23.02f;
        for(float sign:{-1.f,1.f}){
            float x=inner*sign,back=outer*sign,mid=arrival::lane*sign;
            float centre=first+.5f*bays*pitch,span=bays*pitch+.58f;
            box(mid,soffit+.168f,centre,3.992f,.334f,span,walnut);
            box(mid,soffit+.386f,centre,2*halfRoof,.166f,bays*pitch+2*overhang,tile);
            box(x,soffit-.092f,centre,.593f,.166f,span,trim);
            box(x,soffit+.062f,centre,.761f,.15f,span+.072f,stone);
            box(back,soffit-.027f,centre,.47f,.272f,span,ash);
            for(int i=0;i<=bays;i++){
                float z=first+i*pitch;
                for(float a:{x,back}){
                    float y=terrain.floor(world({a,0,z}));
                    float h=springY-y;
                    box(a,y-.207f,z,.739f,1.273f,.739f,stone);
                    box(a,y+.456f,z,.792f,.124f,.792f,trim);
                    cone({a,y+.516f,z},.21f,.393f,.263f,stone,8);
                    cone({a,y+.718f,z},h-.892f,.277f,.228f,trim,10);
                    for(float s:{1.f,-1.f}){
                        cone({a,y+.719f,z+s*.208f},h-.896f,.111f,.091f,stone);
                        cone({a+s*.215f,y+.716f,z},h-.891f,.104f,.079f,stone);
                    }
                    cone({a,springY-.207f,z},.206f,.245f,.404f,stone,8);
                    box(a,springY,z,.779f,.128f,.779f,trim);
                    box(a,springY+1.233f,z,.374f,2.364f,.395f,a==x?stone:walnut);
                }
                beam({x,soffit-.104f,z},{back,soffit-.104f,z},.218f,ash);
                for(float s:{-1.f,1.f}){
                    beam({mid+s*1.51f,springY+.309f,z},{mid+s*.376f,soffit-.14f,z},.127f,walnut);
                    if(i<bays)beam({back,springY+.489f,z+pitch*.5f*(1-s)},
                        {back,soffit-.117f,z+pitch*.5f-s*.861f},.156f,ash);
                }
                if(i==bays)continue;
                float c=gap(i);
                // Twin circular arcs meet at a point. Fill the spandrels
                // between real archivolts. Nothing is painted over the view.
                auto arc=[&](float s,int j){
                    float t=j/10.f;
                    return V(x,springY+.047f+2.202f*sinf(t*1.188f)/sinf(1.188f),
                        c+s*2.46f*(cosf(t*1.188f)-cosf(1.188f))/(1-cosf(1.188f)));
                };
                for(float s:{-1.f,1.f})for(int j=0;j<10;j++){
                    V p=arc(s,j),q=arc(s,j+1);
                    beam(p,q,.313f,stone*(.954f+.027f*((i+j)%4)));
                    for(float f:{1.f,-1.f}){
                        V d=side(.153f*f),a=p+d*.77f,b=q+d*.77f;
                        m.quad(world(a),world(b),world({b.x,soffit,b.z}),world({a.x,soffit,a.z}),trim);
                        beam(p+d,q+d,.092f,trim);
                        beam(p+d+up(.18f),q+d+up(.18f),.035f,ash);
                    }
                }
                box(x,soffit-.226f,c,.447f,.465f,.234f,trim);
                orb({x-sign*.247f,soffit-.224f,c},.075f,brass);
                if(i%2==0)lamp(mid,lanternY,c,soffit-lanternY-.18f,.182f);
                if(i==1||i==3||i==5){
                    // Hang the pennant on the outboard post. A person on
                    // the path has the full width between the two footings.
                    banner(back-sign*.682f,23.693f,z-.221f,.888f,1.754f,-1);
                    beam({back,24.584f,z},{back-sign*1.231f,24.584f,z-.271f},.049f,bronze);
                }
            }
        }
    }
