// Tidal narrows below the East quay. The cheeks of the timber gates meet
// upstream. The two water skins meet on the very same mitre line.
struct EastLock : RiverPort {
    static constexpr float top=3.12f,H=eastlock::half,L=eastlock::heel;
    const Paint wet{0x414f4b,Stone},marl{0x968472,Stone},red{0xb64730,Wood},
        bottle{0x124448,Wood},saffron{0xe99d4c,Wall},blueTile{0x2e5866,Shingle};
    EastLock(Block& town):RiverPort(town,ports::East){a.o=eastlock::o;a.x=eastlock::X;a.z=eastlock::Z;}
    void rig(size_t first,V pivot,int id,float value,float travel,V normal=up()){
        if(!m.staticExport)m.hands.push_back({first,m.tris.size(),a.w(pivot),normal,value,1,0,id,false,travel});
    }
    void waterway(){
        using namespace eastlock;
        Paint stream(V(X.x*.5f+.5f,1,X.z*.5f+.5f),Stream);
        float stations[]={start,-39,-30,-24,-L,-10,-2,6,12,L,26,33,40,50,end};
        float edges[]={-apron,-H,0,H,apron};
        for(int i=1;i<int(std::size(stations));i++)for(int j=1;j<5;j++){
            float x0=stations[i-1],x1=stations[i],z0=edges[j-1],z1=edges[j];
            auto vertex=[&](float x,float z){
                float y=x0>=L?datum:cityLevel;
                if(x==start||x==end){
                    float h;if(island.surface(a.w({x,0,z}),h)>=256)y=h;
                }
                return V(x+(fabsf(x)==L?seam(z):0),y,z);
            };
            V p=vertex(x0,z0),q=vertex(x0,z1),r=vertex(x1,z1),s=vertex(x1,z0);
            auto first=m.tris.size();
            quad(p,q,r,s,stream);
            if(x0>=-L)rig(first,(p+q+r+s)*.25f,x0>=L?tide:basin,0,.78f);
        }
        box({9,eastlock::bed-.21f,0},102,.42f,21,Paint(0x645c4a,RiverRock));
    }
    void leaf(float dir,float sign){
        V h(L*dir,0,H*sign),v(-eastlock::mitre,0,-H*sign),u=unit(v),n=rightOf(u);
        auto at=[&](float t,float y,float d=0.f){return h+v*t+up(y)+n*d;};
        auto bar=[&](V p,V q,float height,float thick,Paint paint){
            m.beam(a.w(p),a.w(q),height,thick,paint,a.x*n.x+a.z*n.z);
        };
        size_t first=m.tris.size();
        bar(at(0,-.68f),at(1,-.68f),6.42f,.31f,tar);
        for(int j=0;j<18;j++){
            float f=(j+.5f)/18;
            bar(at(f,-3.84f),at(f,2.47f),.342f,.37f,j%3==0?ivy:pine);
        }
        for(float s:{-1.f,1.f}){
            for(float y:{-3.81f,-1.34f,.03f,1.17f,2.38f})
                bar(at(0,y,s*.203f),at(1,y,s*.203f),.225f,.18f,y<0?tar:husk);
            for(float t:{.04f,.49f,.96f}){
                bar(at(t,-3.86f,s*.227f),at(t,2.44f,s*.227f),.21f,.181f,oak);
                for(float y:{.06f,1.17f,2.38f})pin(at(t,y,.29f*s),at(t,y,.366f*s),.058f,brass,6);
            }
            for(int j=0;j<2;j++){
                float t=j*.46f;
                bar(at(.068f+t,.15f,s*.243f),at(.45f+t,2.27f,s*.243f),.179f,.145f,honey);
                bar(at(.068f+t,-3.68f,s*.247f),at(.45f+t,-.08f,s*.247f),.194f,.11f,tar);
            }
            bar(at(.13f,2.36f,.315f*s),at(.93f,2.36f,.315f*s),.078f,.04f,ochre);
        }
        bar(at(0,2.57f),at(1,2.57f),.16f,.66f,oak);
        bar(at(.18f,2.75f),at(.18f,3.71f),.293f,.3f,midnight);
        bar(at(.04f,3.45f),at(.33f,2.64f),.158f,.162f,oak);
        bar(at(-.557f,3.74f),at(.241f,3.74f),.38f,.39f,red);
        for(float f:{-.52f,-.442f,-.364f,.02f,.149f})bar(at(f,3.74f),at(f+.039f,3.74f),.406f,.416f,f<0?chalkWhite:lead);
        pin(h-up(3.97f),h+up(4.06f),.289f,tar,10);
        for(float y:{.27f,1.67f,2.7f,3.3f,4.01f})pin(h+up(y),h+up(y+.14f),.342f,brass,10);
        pin(h+up(4.14f),h+up(4.46f),.31f,copper,10,.061f);
        // Below the lowest course a stone sill seals the gap to the bed.
        rig(first,h,dir<0?eastlock::innerDoor:eastlock::outerDoor,sign,8);
        bar(at(0,-3.982f),at(1,-3.982f),.342f,.783f,wet);
    }
    void lighter(){
        size_t first=m.tris.size();
        // The narrow prow goes out first. On return the lighter is backed
        // through the same chamber, with no instantaneous turn at the outer end.
        a.x=-a.x;a.z=-a.z;
        hull(0,0,6.84f,1.76f,ivy,false,false);
        for(int j=-1;j<=1;j++)parcels({-1.56f,.396f,.968f*j},3,j?2:3,j+2);
        for(float s:{-1.f,1.f})cask({-3.55f,.391f,.68f*s},.45f);
        // Little arched canvas hood above the helmsman's bench.
        for(float x:{3.04f,4.97f})for(float s:{-1.f,1.f})
            pin({x,.54f,s*1.12f},{x,2.42f,s*1.12f},.058f,honey);
        for(int j=-5;j<5;j++){
            auto g=[&](float x,int i){return V(x,2.968f-.026f*i*i,.248f*i);};
            quad(g(2.87f,j),g(2.87f,j+1),g(5.15f,j+1),g(5.15f,j),abs(j)==4?scarlet:linen);
            for(float x:{2.87f,5.15f})beam(g(x,j),g(x,j+1),.066f,madder);
        }
        for(float s:{-1.f,1.f})beam({2.87f,2.32f,1.24f*s},{5.15f,2.32f,1.24f*s},.087f,red);
        chest({3.68f,.41f,0},.71f,.54f,1.97f,true);
        beam({6.79f,.3f,0},{6.79f,1.87f,0},.139f,tar);
        beam({6.84f,1.79f,0},{5.11f,1.86f,.09f},.102f,honey);
        coil({-5.68f,1.239f,0},.359f,3);
        a.x=-a.x;a.z=-a.z;
        rig(first,{},eastlock::barge,0,34,a.x);
    }
    void gauge(float x,float sign){
        V p(x,.59f,sign*(H-.084f));
        box(p,.548f,4.922f,.11f,lead);box(p-along(.071f*sign),.468f,4.806f,.061f,chalkWhite);
        for(int i=-9;i<=14;i++){
            float y=.2f*i;
            box({x+(i%5?.108f:0),y,sign*(H-.208f)},i%5?.197f:.439f,.059f,.034f,i%5?blue:red);
        }
        box({x+.33f,eastlock::cityLevel,sign*(H-.189f)},.28f,.075f,.05f,brass);
    }
    void culvert(float d,float s){
        // Pair of submerged by-passes. A rack lifts on the working side only.
        float x=d>0?eastlock::outlet:eastlock::inlet;
        V p(x,top,s*(H+1.13f));
        box({x,-1.91f,s*(H-.084f)},2.05f,2.07f,.141f,wet);
        box({x,-1.91f,s*(H-.179f)},1.69f,1.66f,.114f,tar);
        for(int i=-3;i<=3;i++)box({x+.244f*i,-1.91f,s*(H-.263f)},.066f,1.76f,.077f,iron);
        for(float t:{-1.f,1.f}){
            box(p+side(.48f*t)+up(.61f),.25f,1.24f,.68f,ivy);
            box(p+side(.48f*t)+up(.15f),.397f,.3f,.895f,lead);
        }
        box(p+up(1.21f),1.37f,.272f,.61f,tar);
        size_t first=m.tris.size();
        box(p+up(1.14f),.14f,2.26f,.154f,brass);
        box(p+up(2.29f),.31f,.105f,.22f,red);
        box({x,-1.87f,s*(H-.331f)},1.859f,1.765f,.099f,bottle);
        rig(first,p,eastlock::paddle,d,.76f);
        V hub=p+V(0,1.15f,.648f*s);
        first=m.tris.size();
        pin(hub-along(s*.69f),hub+along(s*.206f),.116f,brass,9);
        ring(hub,.654f,.09f,red);
        for(int i=0;i<6;i++){
            float f=i*tau/6;
            beam(hub,hub+V(cosf(f)*.642f,sinf(f)*.642f,0),.066f,bronze);
        }
        pin(hub+side(.59f),hub+side(.59f)+along(s*.275f),.058f,honey);
        rig(first,hub,eastlock::windlass,d,1.51f,a.z);
    }
    void watchMark(V p){
        pin(p,p-along(.202f),1.32f,bottle,32);
        p=p-along(.225f);ring(p,1.23f,.098f,brass,30);
        for(float s:{-1.f,1.f}){
            V arrow=p+side(s*.329f);
            beam(arrow+up(.17f-s*.32f),arrow+up(.17f+s*.42f),.115f,chalkWhite);
            for(float t:{-1.f,1.f})beam(arrow+up(.17f+s*.465f),arrow+V(.231f*t,.17f+s*.207f,0),.126f,ochre);
            for(int j=0;j<6;j++){
                auto wave=[&](int i){return p+V(.238f*(i-3),-.584f+.101f*s+.078f*(i%2),0);};
                beam(wave(j),wave(j+1),.08f,gold);
            }
        }
    }
    void house(){
        // The sight lines to both gates from the two corner windows are clear.
        const float z=10.49f;
        box({0,3.54f,z+3.34f},10.68f,1.04f,7.038f,brick2);
        box({0,6.223f,z+3.34f},10.19f,4.52f,6.68f,saffron);
        for(float s:{-1.f,1.f}){
            float f=s<0?z:z+6.68f;
            tri({-5.095f,8.48f,f},{5.095f,8.48f,f},{0,12.85f,f},lime);
            for(int j=-3;j<=3;j++){
                float x=1.6f*j;
                box({x,6.23f,f},.197f,4.58f,.23f,oak);
                float rise=4.38f-fabsf(x)*.85f;
                box({x,8.45f+rise*.5f,f},.17f,rise,.19f,oak);
            }
            for(float y:{4.03f,4.91f,7.72f,8.42f})box({0,y,f},10.67f,.2f,.393f,y==4.91f?ivy:oak);
            for(float d:{-1.f,1.f}){
                beam({d*4.81f,8.48f,f},{0,12.73f,f},.21f,oak);
                beam({d*3.143f,8.49f,f},{d*1.54f,10.91f,f},.162f,oak);
            }
            for(float k:{1.67f,4.89f}){
                V c(s*5.119f,6.285f,z+k);
                box(c,.183f,2.44f,2.42f,ivy);box(c+side(.121f*s),.086f,2.16f,2.092f,shade);
                for(int j=-2;j<=2;j++){
                    box(c+V(s*.209f,.525f*j,0),.108f,.079f,2.3f,rope);
                    box(c+V(s*.208f,0,.525f*j),.109f,2.18f,.077f,rope);
                }
                box(c+V(s*.23f,-1.23f,0),.49f,.166f,2.54f,limestone);
            }
            windowAt({s*3.165f,6.26f,z},2.474f,2.193f,green);
            for(float x:{1.61f,4.74f}){
                V c(s*x,7.79f,z-.36f);
                beam(c,c-along(.827f),.091f,lead);
                beam(c-up(.48f),c-along(.663f),.087f,lead);
                light(c-along(.784f)-up(.483f));
            }
            // The lamp beside the door throws a pool of light on the steps.
            m.lamps.push_back({a.w({s*1.61f,7.307f,z-1.17f}),.92f});
            // A planter on the sunny sill.
            V sill(s*3.16f,4.856f,z-.368f);
            box(sill,2.519f,.336f,.45f,red);
            for(int i=-6;i<=6;i++){
                V root=sill+V(.176f*i,.15f,.078f*sinf(i*17.f));
                V tip=root+V(.109f*cosf(i*7.f),.163f+.09f*cosf(i*13.f),-.13f);
                pin(root,tip,.1f,spruce,5,.043f);
                if(i%3)pin(tip,tip+up(.088f),.09f,i%2?ochre:chalkWhite,5,.063f);
            }
        }
        box({0,5.678f,z-.115f},2.17f,3.4f,.26f,tar);
        for(int j=-4;j<=4;j++)box({.206f*j,5.57f,z-.279f},.199f,3.05f,.098f,green);
        for(float y:{4.48f,6.58f})box({0,y,z-.34f},1.931f,.142f,.09f,ivy);
        box({0,6.19f,z-.414f},.77f,.64f,.109f,dusk);
        ring({0,6.19f,z-.52f},.43f,.084f,brass);
        for(int j=0;j<5;j++)box({0,top+.092f*(j+1),z-2.083f+j*.38f},2.8f,.184f*(j+1),.499f,marl);
        roof({0,8.36f,z+3.34f},5.762f,8.052f,4.906f,blueTile);
        watchMark({0,10.167f,z-.193f});
        // A little louvred bell lantern, with a copper finial.
        V bell(0,13.12f,z+3.38f);
        box(bell,2.49f,.51f,2.49f,ivy);
        for(float s:{-1.f,1.f})for(float d:{-1.f,1.f})
            box(bell+V(s,1.093f,d),.178f,2.21f,.178f,red);
        pin(bell+up(.722f),bell+up(1.61f),.604f,brass,12,.264f);
        pin(bell+up(.634f),bell+up(.805f),.693f,brass,12,.55f);
        pin(bell+up(.478f),bell+up(2.16f),.094f,tar);
        box(bell+up(2.16f),2.84f,.282f,2.84f,oak);
        for(int i=0;i<4;i++){
            auto vertex=[&](int j){return bell+V((j+1)%4<2?1.56f:-1.56f,2.31f,j%4<2?1.56f:-1.56f);};
            tri(vertex(i),vertex(i+1),bell+up(5.82f),copper);
            beam(vertex(i),bell+up(5.82f),.112f,gold);
        }
        pin(bell+up(5.61f),bell+up(6.89f),.089f,bronze);
        pin(bell+up(5.87f),bell+up(6.22f),.219f,brass);
        tri(bell+up(6.77f),bell+up(6.29f),bell+V(1.44f,6.5f,.28f),scarlet);
        box({-3.8f,11.02f,z+4.03f},.936f,5.67f,.974f,brick);
        box({-3.8f,13.807f,z+4.03f},1.24f,.36f,1.232f,limestone);
    }
    // Curved training walls open out onto the original water. At the north
    // fork the shorter wing on the creek side stops before the second mouth.
    void wing(float d,float s){
        float start=d>0?60.f:-42.f;
        float run=d>0?14.f:s<0?8.5f:12.f;
        auto edge=[&](int i){
            float t=i/8.f;
            return V(start+d*run*t,top-.118f*t,s*(H+(s<0?10.85f:10.21f)*t*t));
        };
        auto back=[&](V p){return V(p.x,p.y,s*21.f);};
        for(int i=0;i<8;i++){
            V p=edge(i),q=edge(i+1),u=back(p),v=back(q);
            quad(p,q,v,u,slab);
            quad(p,q,q-up(3.34f),p-up(3.34f),marl);
            quad(p-up(3.34f),q-up(3.34f),q-up(7.31f),p-up(7.31f),wet);
            quad(u,v,v-up(6.56f),u-up(6.56f),stone);
            if(i==7)quad(q,v,v-up(7.31f),q-up(7.31f),stone);
            m.beam(a.w(p-up(.13f)),a.w(q-up(.13f)),.78f,.33f,limestone,up());
            if(i%2==0){
                V t=p+along(s*.88f);
                pin(t,t+up(.53f),.178f,lead);
                pin(t+up(.46f),t+up(.61f),.237f,bronze);
                beam(p+up(.12f),p-up(4.42f),.241f,tar);
            }
        }
        // Wide polygonal caps and a sheltered night light at each horn.
        V p=edge(6)+along(s*.18f);
        pin(p-up(5.89f),p+up(.27f),1.29f,stone,10,1.07f);
        pin(p+up(.17f),p+up(.46f),1.214f,limestone,10);
        pin(p+up(.41f),p+up(2.61f),.645f,brick,8,.46f);
        for(float h:{.52f,1.13f,2.26f,2.55f})pin(p+up(h),p+up(h+.161f),h<2?.71f:.574f,limestone,8);
        pin(p+up(2.66f),p+up(2.888f),.78f,bottle,8);
        pin(p+up(2.88f),p+up(3.84f),.468f,lampGlass,8);
        for(int i=0;i<8;i++){
            V r=p+V(.491f*sinf(i*tau/8),2.82f,.491f*cosf(i*tau/8));
            pin(r,r+up(1.16f),.047f,tar,5);
        }
        pin(p+up(3.81f),p+up(4.831f),.843f,copper,8,.092f);
        pin(p+up(4.82f),p+up(5.12f),.119f,brass);
    }
    void towpath(float s){
        // A clear track along both cheeks; two worn bands take the handcarts.
        for(float z:{9.81f,11.48f,19.51f}){
            if(s>0&&z>10&&z<13){
                for(float d:{-1.f,1.f})box({d>0?33.f:-24.f,top,s*z},d>0?54.f:36.f,.023f,.297f,stone);
            }else if(z==9.81f){
                for(float d:{-1.f,1.f})box({d>0?31.f:-22.f,top,s*z},d>0?58.f:40.f,.021f,.314f,marl);
            }else box({9,top,s*z},102,.019f,.282f,stone);
        }
        for(int j=0;j<17;j++){
            float x=j*6.f-39;
            if(fabsf(x)>8)box({x,top,s*15.64f},.14f,.016f,7.38f,marl);
        }
        // Low stone kerbs with breaks at the steps. Keep the sightline
        // from the landing and the clear cart track past the bell house.
        for(float x:{-34.f,-16.f,16.f,33.f,50.f}){
            if(s<0&&x==-16)continue;
            V p(x,top,s*16.99f);
            box(p+up(.181f),8.651f,.362f,2.749f,brick);
            box(p+up(.366f),8.39f,.079f,2.482f,husk);
            for(float d:{-1.f,1.f}){
                box(p+V(0,.39f,d*1.32f),8.932f,.154f,.295f,limestone);
                box(p+V(d*4.319f,.389f,0),.285f,.156f,2.586f,limestone);
            }
            if(x!=16||s>0)m.treeAt(a.w(p+up(.358f)),x==33?10.29f:x==16?7.76f:8.72f);
            for(int i=-3;i<=3;i++){
                V r=p+V(i*1.083f,.756f+.109f*cosf(x+i),.18f*sinf(x*5+i));
                m.leaves(a.w(r),{.671f,.47f,.788f},56,i%3?0:6);
            }
        }
        for(float x:{-27.f,8.f,23.f,41.f}){
            V p(x,top,s*20.63f);
            for(int i=-1;i<=1;i++){
                V post=p+side(2.2f*i);
                box(post+up(.47f),.289f,.96f,.28f,stone);
                box(post+up(.97f),.423f,.163f,.414f,limestone);
                if(i> -1)a.link(post+up(.778f),post+V(-2.2f,.778f,0),.258f,.043f,iron);
            }
        }
    }
    void bankWorks(float s){
        // Cemented landing between two splayed noses, dark intertidal courses
        // below the drier ashlar. Steps at the landward side lead to the path.
        box({9,-.672f,s*13.47f},102,7.212f,15,marl);
        box({9,3.021f,s*13.55f},102,.198f,14.84f,slab);
        box({9,-1.98f,s*6.035f},102,4.38f,.213f,wet);
        for(int i=0;i<34;i++){
            float x=-40.5f+i*3;
            box({x,2.953f,s*6.36f},2.97f,.358f,1.087f,i%4?limestone:stone);
            if(i%3==1)box({x,1.468f,s*5.98f},.687f,2.702f,.173f,stone);
            float tide=x>L?-.54f:.025f;
            box({x,tide+.079f*sinf(x),s*5.951f},3.f,.515f+.165f*cosf(x*3),.094f,Paint(0x586453,Stone));
            if(fabsf(x)>27||fabsf(x)<8){
                box({x,.49f,s*5.85f},.238f,4.79f,.318f,tar);
                for(float y:{.792f,2.348f})box({x,y,s*5.85f},.271f,.154f,.354f,bronze);
            }
        }
        for(float x:{-35.f,-26.f,-8.f,8.f,27.f,36.f,45.f,54.f}){
            V b(x,top,s*6.538f);
            pin(b,b+up(.521f),.169f,lead);
            pin(b+up(.455f),b+up(.608f),.264f,bronze);
            if(x==8||x==27)coil(b+side(.91f),.414f,4);
        }
        for(float x:{-27.f,-6.f,6.f,28.f,44.f}){
            V p(x,top,s*8.25f);
            pin(p,p+up(3.05f),.133f,bottle,8,.084f);
            pin(p,p+up(.483f),.275f,lead,8,.185f);
            for(float y:{.459f,2.473f,2.935f})pin(p+up(y),p+up(y+.115f),.152f,brass);
            beam(p+up(2.947f),p+V(0,2.947f,-s*1.315f),.116f,iron);
            beam(p+up(2.269f),p+V(0,2.947f,-s*.883f),.094f,iron);
            V glow=p+V(0,2.459f,-s*1.212f);
            light(glow);
            if(x==6||x==-6||x==28||x==-27)m.lamps.push_back({a.w(glow),.948f});
        }
        for(float x:{-32.f,3.f,32.f}){
            for(float f:{-.337f,.337f}){
                V b(x+f,3.56f,s*5.538f);
                pin(b-up(5.5f),b,.06f,bronze);
                beam(b,b+along(s*.857f),.105f,bronze);
                beam(b+along(s*.855f),b+V(0,-.518f,s*.855f),.108f,bronze);
            }
            for(int j=0;j<14;j++)beam({x-.33f,2.95f-j*.35f,s*5.54f},{x+.33f,2.95f-j*.35f,s*5.54f},.061f,lead);
        }
        for(float x:{-25.f,-9.5f,10.34f,24.2f})gauge(x,s);
        for(float d:{-1.f,1.f}){leaf(d,s);culvert(d,s);}
        for(float x:{-16.f,17.f,33.f}){
            if(s<0&&x==-16)continue;
            V p(x,top-.316f,s*14.68f);
            for(float f:{-1.f,1.f})box(p+V(f*1.12f,.39f,0),.22f,.781f,.582f,ivy);
            for(int i=0;i<3;i++)box(p+V(0,.814f,.197f*(i-1)),2.955f,.087f,.186f,honey);
            for(float f:{-1.f,1.f})box(p+V(f*1.12f,1.27f,s*.279f),.108f,1.059f,.121f,oak);
            for(float y:{1.343f,1.605f})box(p+V(0,y,s*.272f),2.889f,.213f,.104f,husk);
        }
        for(int j=0;j<3;j++)box({9,top-.19f*(j+1),s*(21.18f+.334f*j)},101.78f,.333f,.38f,stone);
        wing(-1,s);wing(1,s);towpath(s);
    }
    void build(){
        waterway();
        for(float s:{-1.f,1.f})bankWorks(s);
        house();lighter();
        // Roofed shelter for spare fenders and lines, clear of both levers.
        for(float s:{-1.f,1.f})for(float d:{-1.f,1.f}){
            V p(3.47f*s,top,-12.11f+2.17f*d);
            box(p+up(1.787f),.275f,3.58f,.275f,bottle);
            beam(p+up(2.47f),p+V(-s,3.483f,0),.172f,oak);
            box(p+up(3.501f),.473f,.204f,.479f,brass);
        }
        roof({0,6.87f,-12.11f},4.132f,5.94f,2.437f,clay);
        for(float x:{-2.198f,-1.154f,1.961f})cask({x,top,-11.84f});
        chest({.48f,top,-12.837f},1.69f,.794f,1.179f,true);
        for(float x:{-2.21f,-.98f,1.734f})coil({x,top+.021f,-10.68f},.453f,5);
    }
};
