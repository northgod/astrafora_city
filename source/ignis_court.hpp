    // The sign-out table, two leaves and warm edge of the threshold are
    // visible from both directions. All coordinates are in the lodge frame.
    void gate(int sign){
        float s=float(sign),x=s*.95f,y=hallY;
        size_t start=m.tris.size();
        box(x,y+1.57f,12,1.895f,3.127f,.173f,walnut);
        for(float f:{-1.f,1.f}){
            float z=12+f*.104f;
            for(int j=0;j<7;j++){
                float a=x+(j-3)*.225f;
                box(a,y+1.58f,z,.219f,2.916f,.048f,panel*(.886f+(j%3)*.047f));
            }
            for(float a:{.103f,.845f,2.535f,3.012f}){
                box(x,y+a,z+f*.03f,1.863f,.157f,.066f,walnut);
                box(x,y+a+.076f,z+f*.048f,1.839f,.022f,.069f,ash);
            }
            for(float a:{.108f,1.79f})box(s*a,y+1.58f,z+f*.039f,.169f,3.07f,.069f,oak);
            for(float a:{.416f,2.442f,2.821f}){
                box(s*1.226f,y+a,z+f*.081f,1.288f,.081f,.028f,iron);
                for(int j=0;j<5;j++)orb({s*(1.71f-.23f*j),y+a,z+f*.105f},.027f,bronze);
                for(float b:{-1.f,1.f})beam({s*.753f,y+a,z+f*.1f},{s*.476f,y+a+.101f*b,z+f*.103f},.039f,bronze);
            }
            box(s*.297f,y+1.327f,z+f*.042f,.142f,.743f,.031f,bronze);
            for(float a:{1.085f,1.548f}){
                beam({s*.297f,y+a,z+f*.044f},{s*.297f,y+a,z+f*.169f},.046f,gold);
                orb({s*.297f,y+a,z+f*.163f},.052f,gold);
            }
            cone({s*.297f,y+1.084f,z+f*.163f},.467f,.031f,.031f,gold,12);
            // Inlaid, worn brass kick plate, polished only at the threshold.
            box(x,y+.152f,z+f*.085f,1.781f,.18f,.017f,bronze);
            for(int j=0;j<7;j++)orb({x+.257f*(j-3),y+.151f,z+f*.103f},.019f,gold);
        }
        m.hands.push_back({start,m.tris.size(),world({s*gateWidth,y,12}),
            unit(cross(across*(-s),axis)),0,1,0,entrance});
    }
    void lilies(float x,float z){
        V a(x,hallY,z);
        cone(a,.384f,.167f,.267f,clay,12);
        cone(a+up(.342f),.089f,.281f,.29f,bronze,12);
        cone(a+up(.413f),.021f,.254f,.254f,Paint(0x462f29),12);
        for(int j=0;j<24;j++){
            V u=disk(2.39996f*j),v(-u.z,0,u.x);
            auto mid=[&](float t){return a+up(.427f+(.82f+.113f*(j%5))*t-(.613f+.049f*(j%3))*t*t)
                +u*(.08f+(.228f+.041f*(j%4))*t);};
            auto l=[&](float t){return v*(.073f*sinf(t*pi));};
            for(int k=0;k<4;k++){
                float p=.25f*k,q=p+.25f;
                m.quad(world(mid(p)-l(p)),world(mid(q)-l(q)),world(mid(q)+l(q)),world(mid(p)+l(p)),
                       Paint(j%3?0x47703c:0x7f9957,Leaf));
            }
            if(j%2==1)continue;
            V tip=a+up(.871f+j%5*.077f)+u*(.11f+.044f*(j%4));
            beam(mid(0),tip,.012f,green);
            for(int i=0;i<6;i++){
                V r=disk(i*tau/6+j),n(-r.z,0,r.x);
                V b=tip+r*.027f+up(.051f);
                m.quad(world(tip),world(b+n*.029f),world(tip+r*.072f+up(.067f)),world(b-n*.029f),
                    (j%4?ivory:Paint(0xf9b989,Fabric))*(1-.083f*(i%3)));
            }
            cone(tip+up(.028f),.035f,.008f,.014f,piping,5);
        }
    }
    void deskInk(){
        V jar(-4.202f,22.007f,16.959f);
        cone(jar,.124f,.086f,.079f,Paint(0x193440,Metal));
        cone(jar+up(.123f),.036f,.081f,.047f,bronze);
        cone(jar+up(.154f),.023f,.046f,.044f,gold);
        cone(jar+up(.174f),.005f,.038f,.038f,Paint(0x151226));
        V base=jar+up(.176f),tip=base+V(-.141f,.391f,.171f);
        beam(base,tip,.008f,ivory);
        for(int i=0;i<14;i++)for(float s:{-1.f,1.f}){
            float u=i/14.f,w=.22f+.752f*u,h=.057f*sinf(pi*u)*s;
            V p=mix(base,tip,w),q=p+V(-.024f,.032f,h+.021f);
            m.quad(world(p),world(q),world(q+up(.024f)),world(mix(base,tip,w+.052f)),(i%5?ivory:linen)*(.83f+.1f*s));
        }
        box(-3.873f,22.026f,16.273f,.708f,.093f,.858f,walnut);
        for(float s:{-1.f,1.f}){
            float z=16.273f+s*.19f;
            box(-3.869f,22.084f,z,.618f,.046f,.358f,ivory);
            box(-3.869f,22.109f,z+s*.068f,.57f,.001f,.002f,linen);
            for(int j=0;j<9;j++){
                float x=-4.107f+.057f*j;
                box(x,22.109f,z,.002f,.001f,.31f,linen);
                if(s<0&&j>5)continue;
                for(int i=0;i<4;i++)
                    box(x-.012f,22.11f,z+s*(i*.069f-.109f),.004f,.001f,.017f+.009f*((2*j+i*i)%5),panel);
            }
        }
        beam({-3.803f,22.125f,15.976f},{-3.591f,22.125f,16.171f},.015f,bronze);
        cone({-4.02f,22.009f,15.63f},.037f,.073f,.073f,wine,10);
        cone({-4.02f,22.046f,15.63f},.066f,.043f,.027f,bronze,10);
        orb({-4.02f,22.127f,15.63f},{.042f,.049f,.042f},walnut);
    }
    void threshold(){
        gate(-1);gate(1);
        box(0,24.278f,12,3.813f,.674f,.289f,walnut);
        for(float z:{11.81f,12.18f}){
            box(0,24.267f,z,3.563f,.459f,.115f,blue);
            for(int j=-5;j<=5;j++)
                for(float s:{-1.f,1.f})beam({j*.309f-.154f,24.276f+s*.221f,z+s*.086f},{j*.309f+.154f,24.276f-s*.221f,z+s*.086f},.036f,bronze);
            box(0,24.024f,z,4.218f,.12f,.32f,ash);
        }
        box(0,20.805f,11.998f,3.838f,.049f,.655f,trim);
        for(float s:{-1.f,1.f}){
            box(s*1.929f,22.411f,12,.155f,3.222f,.47f,walnut);
            box(s*2.37f,22.619f,12.43f,.193f,.241f,.42f,bronze);
            lamp(s*2.37f,22.21f,12.58f,.344f,.173f);
            lilies(s*3.231f,12.846f);
            for(int j=0;j<7;j++){
                float z=11.46f-j*.44f,y=20.795f-j*.116f;
                box(s*2.647f,y-.501f,z,1.23f,1.23f,.452f,stone);
                box(s*2.647f,y+.14f,z,1.299f,.135f,.483f,trim);
                if(j%3==0)cone({s*2.497f,y+.179f,z},.914f,.068f,.049f,iron);
            }
            beam({s*2.497f,21.897f,11.46f},{s*2.497f,21.201f,8.82f},.107f,ash);
            box(s*2.545f,20.393f,8.512f,.769f,1.168f,.747f,stone);
            box(s*2.545f,20.991f,8.512f,.874f,.142f,.859f,trim);
            orb({s*2.545f,21.267f,8.512f},.213f,bronze);
        }
        for(int j=0;j<7;j++){
            float z=11.46f-j*.44f,y=20.795f-j*.116f;
            box(0,y-.023f,z-.19f,3.952f,.051f,.063f,pale);
        }
        // Sign-out lectern, register and a pen, beside the returning students.
        deskInk();
        flowers({-3.888f,22.009f,20.16f},true);
    }

    void fountain(){
        V a=spring+up(terrain.floor(world(spring)));
        int mode=exporting?Metal:JetWater;
        Paint wet(0x728881,Stone),pool(0x4f8585,mode),drop(0xaed7d4,mode);
        cone(a-up(.49f),.61f,2.02f,2.02f,stone,24);
        cone(a+up(.12f),.13f,1.935f,1.845f,trim,24);
        cone(a+up(.25f),.195f,1.778f,1.76f,wet,24);
        cone(a+up(.445f),.107f,1.744f,1.744f,pool,24);
        for(int i=0;i<24;i++){
            V u=disk(i*tau/24),v=disk((i+1)*tau/24);
            // Each coping stone is a wedge. Its two ends meet the next
            // sector without the deep triangular notches of straight beams.
            auto ring=[&](float r,float y,float rr,float yy,Paint c){
                m.quad(world(a+u*r+up(y)),world(a+v*r+up(y)),
                       world(a+v*rr+up(yy)),world(a+u*rr+up(yy)),c);
            };
            Paint slab=trim*(.91f+.035f*((i*7)%5));
            ring(1.765f,.251f,1.868f,.322f,stone);
            ring(1.868f,.322f,1.868f,.508f,stone*(.94f+.037f*(i%3)));
            ring(1.868f,.508f,1.892f,.536f,bronze);
            ring(1.892f,.536f,1.912f,.579f,slab);
            ring(1.912f,.579f,1.912f,.696f,slab);
            ring(1.912f,.696f,1.875f,.733f,slab);
            ring(1.875f,.733f,1.671f,.733f,slab);
            ring(1.671f,.733f,1.637f,.702f,slab);
            ring(1.637f,.702f,1.637f,.364f,stone*.86f);
            beam(a+u*1.673f+up(.731f),a+u*1.877f+up(.731f),.009f,stone*.67f);
            if(i>=6&&i<=9||i>=15&&i<=18)
                gardenSprig(gardenPoint(a.x+u.x*2.088f,a.z+u.z*2.088f,.012f),
                    .132f+.031f*(i%3),i%3?14:11,scramble(i+21));
        }
        cone(a+up(.55f),.23f,.49f,.345f,stone,12);
        cone(a+up(.78f),.696f,.29f,.17f,trim,12);
        cone(a+up(.774f),.063f,.368f,.358f,trim,16);
        cone(a+up(.851f),.041f,.304f,.296f,bronze,16);
        cone(a+up(1.316f),.116f,.208f,.324f,trim,16);
        cone(a+up(1.43f),.033f,.351f,.351f,bronze,16);
        cone(a+up(1.46f),.267f,.295f,.855f,wet,16);
        cone(a+up(1.717f),.116f,.868f,.874f,trim,16);
        cone(a+up(1.833f),.015f,.878f,.877f,brass,16);
        cone(a+up(1.844f),.039f,.819f,.814f,pool,16);
        cone(a+up(1.85f),.33f,.25f,.116f,bronze);
        // Three small armillary hoops around a gilded ball, on the axis
        // of the old finial. All silhouettes, no extra lights.
        V hub=a+up(2.309f);
        cone(a+up(2.18f),.257f,.042f,.042f,bronze,12);
        m.globe(world(hub),V(.113f),gold,14,9);
        for(int k=0;k<3;k++){
            V x=disk(k*1.68f+.31f),z=cross(x,up());
            V y=k==0?up():k==1?z:unit(up()+z*.77f);
            auto hoop=[&](int j){return hub+(x*cosf(j*tau/32)+y*sinf(j*tau/32))*(.259f+.016f*k);};
            for(int j=0;j<32;j++)beam(hoop(j),hoop(j+1),k==1?.026f:.017f,k==2?gold:brass);
        }
        cone(hub+up(.26f),.169f,.057f,.004f,brass,12);
        for(int i=0;i<8;i++){
            V r=disk((i+.5f)*tau/8);
            beam(a+r*.269f+up(1.462f),a+r*.819f+up(1.722f),.069f,trim);
            m.rod(world(a+r*.718f+up(1.868f)),world(a+r*.845f+up(1.902f)),.048f,bronze,9,.032f);
            auto jet=[&](float t){return a+r*(.726f+.625f*t)+up(1.892f+.254f*t-1.601f*t*t);};
            for(int j=0;j<10;j++)
                m.rod(world(jet(j*.1f)),world(jet((j+1)*.1f)),.022f-j*.0013f,drop,5);
            if(exporting)for(int j=0;j<3;j++){
                float radius=.085f+.079f*j;
                for(int k=0;k<15;k++){
                    if((k+i*3+j)%5==1)continue;
                    V p=a+r*1.35f+up(.554f);
                    beam(p+disk(.419f*k)*radius,p+disk(.419f*(k+1))*radius,.012f-j*.003f,j?pool*1.43f:drop);
                }
            }
        }
    }
    void court(){
        courtyardGarden();
        fountain();
        float l=5.975f;
        for(float s:{-1.f,1.f}){
            float x=l*s,z=-17,y=terrain.floor(world({x,0,z}));
            if(s>0&&expedition)departureBench({x,y+.5065f,z});
            for(float b:{-1.f,1.f}){
                box(x,y+.127f,z+1.291f*b,.62f,.651f,.264f,stone);
                box(x+s*.318f,y+.577f,z+1.291f*b,.075f,1.039f,.125f,iron);
                gardenUrn(x,z+2.125f*b,b>0?8:12);
            }
            for(int k=-1;k<=1;k++){
                box(x+s*k*.178f,y+.463f,z,.167f,.087f,3.117f,ash*(1-.066f*k));
                box(x+s*.285f,y+.841f+k*.151f,z,.072f,.133f,3.117f,oak);
            }
            for(float v:{-23.66f,6.89f}){
                float u=s*5.71f,h=terrain.floor(world({u,0,v}));
                box(u,h+.388f,v,.929f,1.44f,.929f,stone);
                box(u,h+1.11f,v,1.068f,.152f,1.068f,trim);
                cone({u,h+1.17f,v},1.862f,.104f,.059f,bronze);
                for(float k:{-1.f,1.f}){
                    beam({u,h+2.97f,v},{u+k*.537f,h+2.97f,v},.074f,iron);
                    beam({u,h+2.642f,v},{u+k*.411f,h+2.97f,v},.053f,bronze);
                    lamp(u+k*.487f,h+2.529f,v,.229f,.151f);
                }
                pot(u-s*.806f,h,v);
            }
        }
        // Posted notices under a little slate cap. The wall facing the court
        // is deliberately blank between groups of notices.
        float z=-1.91f,y=terrain.floor(world({l,0,z}));
        for(float s:{-1.f,1.f}){
            box(l,y+1.158f,z+s*1.46f,.148f,2.79f,.148f,walnut);
            box(l,y+1.57f+s*.73f,z,.155f,.111f,3.17f,ash);
        }
        box(l,y+1.574f,z,.098f,1.404f,2.893f,panel);
        box(l,y+2.416f,z,.687f,.118f,3.453f,slate);
        if(!expedition){
            // The outward route comes off the notice board for the excursion.
            V p(l-.069f,y+1.61f,z+.926f);
            box(p.x,p.y,p.z,.021f,.63f,.90f,ivory);
            using loom::pack;
            printPair(m.tris.size()-2,loom::FieldMap,pack(0,1),pack(0,0),pack(1,0),pack(1,1));
            for(float s:{-1.f,1.f})orb(p+V(-.019f,.282f,.409f*s),.017f,brass);
        }
        for(int i=0;i<(expedition?6:4);i++){
            float u=z-1.165f+.465f*i,v=y+1.497f+.16f*((3*i)%5-2);
            box(l-.062f,v,u,.016f,.581f,.392f,i%3?ivory:linen);
            // Looking along +X from the fountain, screen right is -Z.
            float a=.02f+.5f*(i%2),b=.02f+.5f*((i/2)%2);
            using loom::pack;
            printPair(m.tris.size()-2,loom::Notice,pack(a,b+.46f),pack(a,b),
                      pack(a+.46f,b),pack(a+.46f,b+.46f));
            orb({l-.08f,v+.238f,u},.018f,bronze);

            orb({l-.083f,v-.175f,u+.069f},{.016f,.047f,.047f},i%3?wine:green);
        }
    }
