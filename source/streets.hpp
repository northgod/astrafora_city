void avenue(){
        // Keep shopfronts and the taller trees back from every junction.
        std::vector<V> used;
        for(const Link& link:network){
            V dir=unit(flat(link.b-link.a)),x=rightOf(dir);
            float length=len(flat(link.b-link.a));
            for(int sign:{1,-1})for(float u=6;u<length-1;u+=12.7f){
                V p=on(link.a+dir*u),q=x*float(sign);float r=radiusOf(p);
                if(r>1664||fabsf(r-S::radius)<27||r<136||sq(p-S::gate)<54*54||sq(p-S::quad)<176*176)continue;
                if(fabsf(p.x)<129&&p.z>-139&&p.z<142)continue;
                if(sq(p-S::market)<48*48||sq(p-S::station)<33*33)continue;
                bool home=false;
                for(V a:{S::ignis,S::azurite,S::chronos,S::workshop,S::books,S::park})if(sq(p-a)<39*39)home=true;
                if(home)continue;
                bool hill=r>438&&r<788&&dot(p-S::clock,E)<-100;
                float edge=link.width/2+2;
                if(fabsf(dot(p-S::clock,E))<2.f)edge=13.7f;
                V b=on(p+q*(edge+4));
                if(nearest(b)<edge||armDist(b)<20)continue;
                bool taken=false;
                for(auto &a:used)if(sq(a-b)<136)taken=true;
                if(taken)continue;
                used.push_back(b);
                V c=on(p+q*(edge-1.77f));
                if(nearest(c)>4.9f){
                    if(pick(4)==0){lantern(c,4.5f,false);flag(c+up(3.8f),-q,1.8f,azure);}
                    else if(hill||pick(2)==0)copse(c,R(8,17),hill&&pick(3)==1);
                }
                if(hill&&sign==1&&pick(3)>0){
                    V a=on(b-dir*5.9f),d=on(b+dir*5.9f);
                    parapet(a,d,1.21f);continue;
                }
                if(hill&&sign==-1&&pick(2)){
                    parapet(on(b-dir*5.9f),on(b+dir*5.9f),3.17f);
                    copse(b+q*4,13,true);
                }else if(radiusOf(b)<910||radiusOf(b)>974){
                    if(nearest(b+q*6.2f)<10)continue;
                    size_t before=tris.size();
                    house(b,-q,R(9.8f,11.87f),pick(2)+2,false,pick(4)==0);
                    if(tris.size()>before)++alongRoad;
                }
            }
        }
        for(int j=0;j<2;j++){
            auto low=j==0?S::workshop:S::books;
            V f=j==0?-E:unit(flat(S::park-S::books));
            V n=rightOf(f);
            hall(on(low+n*(j==0?22.f:18.f)),-n,23,11,2,j?slate:Paint(0x447663,Shingle),j?azure:jade,false);
        }
        for(int i=-4;i<=4;i++)for(int s:{-1,1}){
            V p=S::park+E*(i*4.7f)+N*(s*13.f);
            if(nearest(p)>5){copse(p,9);leaves(on(p)+up(.61f),V(1.6f,.6f,1.6f),122,4);}
        }
        for(int j=1;j<20;j++){
            V p=mix(S::cross,S::workshop,j/20.f);
            if(armDist(p)<27||sq(p-S::azurite)<3000)continue;
            V b=on(p+N*19);
            if(nearest(b)<17)continue;
            rod(b,b+up(13),1.76f,Paint(0xac6656,Brick),8,1.2f);
            rod(b+up(13),b+up(15),1.57f,iron,8);
        }
        V outward=unit(flat(S::pier-S::clock)),sidewalk=rightOf(outward);
        for(int j=-6;j<=6;j++){
            V p=flat(S::clock)+outward*(S::radius-11.3f)+sidewalk*(j*1.4f);
            rect(flat(p)+up(3.07f),outward,1.39f,.54f,9.6f,oak);
            if(j%3==0){barrel(flat(p)+up(3.34f));rod(flat(p)+outward*4.6f,flat(p)+outward*4.6f+up(4.1f),.28f,plank);}
        }
        boat(flat(S::clock)+unit(flat(S::pier-S::clock))*(S::radius+4)-up(.31f));
    }
    void steps(){
        V a=S::stairTop,b=S::stairFoot,f=unit(flat(b-a)),x=rightOf(f);
        float length=len(flat(b-a));const int count=30;
        V before=unit(flat(S::ignis-a)),after=unit(flat(S::lane-b));
        rect(a+before*3-up(1.21f),before,9.5f,2.42f,6.18f,ashlar);
        rect(b+after*3-up(1.21f),after,9.5f,2.42f,6.18f,ashlar);
        for(int i=0;i<count;i++){
            V p=mix(a,b,(i+.5f)/count);
            rect(p-up(1.22f),f,9.8f,2.44f,length/count+.009f,ashlar);
            rect(p-up(.024f)+f*(length/(2*count)-.038f),f,9.82f,.072f,.126f,pale);
            if(i%3==0)for(int k:{-1,1}){
                V q=p+x*(k*4.49f);
                rect(q-up(.34f),f,.43f,3.09f,.43f,stone);
                rect(q+up(1.21f),f,.57f,.145f,.57f,trim);
            }
        }
        for(int j:{-1,1}){
            V d=x*(j*4.49f);
            for(float h:{.19f,1.14f})beam(a+d+up(h),b+d+up(h),.13f,.16f,iron,x);
            lantern(a+d,3.5f);lantern(b+d,3.5f);
            for(int k=0;k<4;k++)copse(a+d*2+f*(k*5.f),R(7,12),false);
            for(int i=0;i<9;i++){
                V p=on(S::lane+rightOf(unit(flat(S::shop-S::lane)))*(j*5.4f)+unit(flat(S::shop-S::lane))*((i-4)*1.51f));
                pot(p,1.53f);
            }
        }
    }
    void stall(V p,V f,int k){
        V x=rightOf(f);
        Paint cloth=k%4==0?crimson:k%4==1?jade:k%4==2?azure:Paint(0xd48735,Fabric);
        rect(p+up(.51f),f,4.21f,1.18f,1.8f,oak);rect(p+up(1.18f),f,4.45f,.17f,2.23f,plank);
        ++roofs;
        for(int s:{-1,1}){
            rod(p+x*(s*2.1f),p+x*(s*2.1f)+up(3.61f),.078f,plank);
            V normal=f*float(s);
            for(int i=-5;i<5;i++)canvasStrip(p+up(3.61f),x,normal*1.86f-up(.84f),normal,i*.49f,(i+1)*.49f,
                i%2?cloth:cream,3,0,.31f,0,1,false,4.9f);
        }
        for(int i=0;i<48;i++)globe(p+x*R(-1.9f,1.9f)+f*R(-.91f,.91f)+up(1.38f),V(.163f,.129f,.165f),Paint(k%3==1?0xa44a24:0xde9a38),5,3);
    }
    void townsfolk(){
        int j=0;
        for(V centre:{S::market,S::fair}){
            V f=unit(flat(centre-(centre.x==S::market.x?S::station:S::outBridge))),x=rightOf(f);
            for(int k:{-1,1})for(int i=-5;i<=5;i++){
                V p=on(centre+x*(k*7.1f)+f*(i*6.15f));
                if(nearest(p)<4||armDist(p)<17||toCountry(p)<5.1f)continue;
                stall(p,-x*float(k),j++);
                if(i%3==0){barrel(on(p+f*2.91f));lantern(on(p+f*2.86f+x*float(k)),3.72f,false);}
            }
        }
        for(int i=0;i<5;i++){
            V a=on(S::station+E*24+N*(i*9.f-16));
            rect(a+up(1.29f),N,3.22f,1.04f,5.16f,plank);rect(a+up(3.14f),N,3.62f,.29f,5.71f,crimson);
            for(int s:{1,-1})for(int t:{1,-1}){
                V b=a+E*(s*1.58f)+N*(t*1.72f);
                rod(b+up(.67f),b+up(.67f)+E*(s*.32f),.74f,iron,12);
                rod(b+up(1.35f),b+up(3.09f),.084f,oak);
            }
        }
        hall(on(S::station+E*39),-E,57,18,2,slate,azure,false);
    }
    void extensions(){
        // Three illustrative districts on the approaches to the clock tower.
        const V directions[]={E,N,-E};
        if(previousTown)for(int k=0;k<3;k++){
            V v=directions[k],u=rightOf(v);
            for(int j=0;j<68;j++){
                float r=179+j*21.45f;
                if(fabsf(r-945)<38||fabsf(r-410)<19||fabsf(r-691)<19)continue;
                for(int sign:{-1,1}){
                    V p=flat(S::clock)+v*r+u*(sign*12.4f),a=on(p);
                    if(j%5==0){
                        lantern(a,4.16f,false);
                        pennant(a+up(3.63f),v,1.37f,2.21f,k==0?jade:k==1?azure:crimson);
                    }else if(k==1||k==2){
                        copse(a,R(7.5f,14),k==1);
                    }
                    if(k==1&&r>1030&&r<1430){
                        V b=on(p+u*(sign*5.8f));
                        for(int i=0;i<3;i++){
                            V c=on(b+v*((i-1)*7.15f));
                            rod(c-up(.4f),c+up(6.36f),.51f,ashlar,7,.41f);
                            rect(c+up(6.29f),v,1.18f,.44f,1.18f,pale);
                            rect(c+up(6.88f),v,5.83f,.88f,7.22f,slate);
                        }
                    }else if(k==0&&r>780&&j%3!=0){
                        V b=on(p+u*(sign*4.f));
                        if(j%2==0){
                            for(int i=-1;i<=1;i++)rect(b+v*(i*1.84f)+up(.78f),v,1.68f,1.61f,1.63f,plank);
                            rect(b+up(2.3f),v,1.6f,1.47f,1.62f,oak);
                            rod(b+v*4,b+v*4+up(13),1.91f,Paint(0x954f37,Brick),9,1.09f);
                        }else{
                            rect(b+up(3),v,5,6,8,oak);
                            rect(b+up(6.26f),v,5.75f,.71f,8.43f,teal);
                            rod(b+up(6.5f),b+up(13),1.25f,teal,7,.45f);
                            globe(b+up(13.2f),V(.83f),gold,6,4);
                        }
                    }else if(k==2&&r>450){
                        V b=on(p+u*(sign*4.f));
                        rect(b+up(.71f),v,3.7f,1.76f,15.8f,grass2);
                        if(j%3==0)copse(b+v*6,10);
                    }
                }
            }
        }
        // Entrance to the old works is an exterior stop only.
        V q=on(S::under);
        rect(q+up(2.7f)-N*2,-N,11,6.32f,4,stone);
        rect(q+up(2.43f)-N*4.1f,-N,3.7f,4.95f,.26f,dark);
        for(int j=-4;j<=4;j++)rod(q-N*4.35f+E*(j*.42f),q-N*4.35f+E*(j*.42f)+up(4.91f),.067f,iron,4);
        for(int j:{-1,1})lantern(on(q-N*5+E*(j*3.72f)),3.8f,false);
        for(int j=1;j<6;j++){
            V b=on(S::bench+E*(j*4.f-12)+N*11);
            if(j!=3)copse(b,R(7,11),false);
        }
        if(!previousTown)return; // v002 roads, woods and parcels are already clipped to the island.
        // A continuous uphill country road leads from the temporary market to the annex.
        auto &road=routes[12];V a=road.point(0);
        for(float d=4;d<road.length;d+=4){
            V b=road.point(d),x=rightOf(unit(flat(b-a)));
            V u=on(a+x*4),v=on(a-x*4),w=on(b-x*4),z=on(b+x*4);
            quad(u+up(.044f),v+up(.044f),w+up(.044f),z+up(.044f),Paint(0xc79868,Street));
            if(int(d)%28==0&&d>74){
                for(int j:{1,-1}){
                    V base=on(b+x*(j*8.7f));
                    if(int(d)%112==0){
                        rect(base+up(.61f),x,.73f,1.51f,.74f,stone);
                        rect(base+up(1.44f),x,.83f,.19f,.84f,pale);
                    }else if(pick(3))copse(base,R(7,15),d>1380);
                }
            }
            if(int(d)%180==0&&d>240&&d<1500){
                for(int k=0;k<5;k++){
                    V housePos=on(b+x*R(30,44)+unit(flat(b-a))*(k*18.f));
                    if(toCountry(housePos)>24)farHome(housePos,-x,13,16,R(6,10),false);
                }
            }
            a=b;
        }
        for(int i=0;i<545;i++){
            V b=flat(S::annex)+disk(R(0,tau))*R(157,517);
            if(toCountry(b)>9)copse(b,R(8,24),true);
        }
        for(int i=0;i<820;i++){
            V b=flat(S::clock)+radial(R(0,tau))*R(1864,1918);
            if(toCountry(b)>16&&fabsf(dot(b-S::clock,E))>28)copse(b,R(6,16),true);
        }
    }
    #include "west_works.hpp"
    #include "cut_quays.hpp"
    #include "mill_yard.hpp"
    #include "craft_court.hpp"
    #include "relay_works.hpp"
    #include "sail_loft.hpp"
    #include "shipwright.hpp"
    #include "river_ports.hpp"
    #include "east_lock.hpp"
    #include "seafarers.hpp"
    #include "northfair.hpp"
    #include "wholesale.hpp"
    #include "northgate.hpp"
    #include "ostler.hpp"
    #include "errand_set.hpp"
    #include "letter_court.hpp"
    #include "printworks.hpp"
    #include "bookcourt.hpp"
    #include "care.hpp"
    #include "welfare.hpp"
    #include "housing.hpp"
    #include "bower.hpp"
    void construct(){
        setupWind();Printer{}.paint();
        if(!legacyScene)prepareOrnaments();
        if(!previousTown)prepareShops();
        Nursery{atlas}.bake();
        terrain.setup();
        if(!previousTown){care::survey();welfare::survey();housing::survey();}
        if(!previousTown){cut::survey();ports::survey();}
        tris.reserve(2800000);
        land();seed=120814;landscape();viaduct(0,0,0,len(S::bridgeN-S::bridgeS)/31.32f,true);
        spring();dressing();edges();
        if(previousTown){
            for(V p:{V(-21,0,-3.6f),V(14,0,7.3f),V(46,0,-4),V(-56,0,7)})boat(p);
        }else{
            tieUp(-19.45f,0);tieUp(27.6f,1);
            boat(V(14,-.31f,7.3f));boat(V(-56,-.31f,7));
            for(float x:{-22.f,33.f})chainLamp(V(x,6.17f,bank(x,1)),-along(),2.93f);
        }
        printf("Terrain and canal: %zu triangles\n",triangleCount());
        seed=16471;surroundings();town();
        if(!previousTown)seed=16471;
        highTown();steps();avenue();townsfolk();extensions();
        if(!previousTown){
            waterfront();
            ignis::Lodge{*this,staticExport}.build();
            if(!staticExport)ignis::Observer{*this}.build();
            if(!staticExport&&ignis::welcome)ignis::terrace::buildWatcher(*this);
            riverbed::build(*this);
            WestWorks{*this}.build();
            if(!cut::bare)CutQuays(*this).build();
            if(!mills::bare)MillYard(*this).build();
            if(!cut::bare&&!cut::noCourt)CraftCourt(*this).build();
            if(!relay::bare)RelayWorks(*this).build();
            if(!sail::bare)SailLoft(*this).build();
            if(!slip::bare)Shipwright(*this).build();
            if(!ports::bare)for(int k=0;k<ports::Banks;k++)RiverPort(*this,k).build();
            if(!eastlock::bare)EastLock(*this).build();
            if(haven::enabled())Seafarers(*this).build();
            if(northfair::enabled())NorthFair(*this).build();
            if(wholesale::enabled())Wholesale(*this).build();
            if(northgate::enabled())NorthGate(*this).build();
            if(ostler::enabled())Mews(*this).build();
            if(!staticExport&&errand::enabled())BreakfastRun(*this).build();
            if(letters::enabled())LetterCourt(*this).build();
            if(imprint::enabled())PrintWorks(*this).build();
            if(bookcourt::enabled())BookCourt(*this).build();
            if(care::enabled())Care(*this).build();
            if(welfare::enabled())Welfare(*this).districts();
            if(care::hasBower())Bower(*this).build();
            if(housing::enabled())Housing(*this).build();
            // Detailed facades replace parcels out of survey order. Restore
            // the address index only once all ranges have been recorded.
            std::sort(frontage.begin(),frontage.end(),[](auto& l,auto& r){return l.id<r.id;});
        }
        hashPlain();
        for(int j=0;j<Trades;j++)if(!heroFront[j].width)printf("MISSING SHOP %d\n",j);
        printf("Outer houses %d, street frontages %d, geometry %zu triangles\n",lots,alongRoad,triangleCount());
    }
};
