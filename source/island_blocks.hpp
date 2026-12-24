// Present-day island. Only the historic bridge reach retains the exact
    // curved stone coping used by the close-up scenes.
    int riverLots[2][2]{};
    std::vector<int> laneLots,stableLots;
    void islandLand(){
        for(auto& t:island.faces){
            V a=island.vertices[t[0]],b=island.vertices[t[1]],c=island.vertices[t[2]];
            V p=(a+b+c)/3;
            Paint m;
            if(t[3]>=256){
                float az=tau*(t[3]-256)/256.f;
                V current=E*cosf(az)+N*sinf(az);
                m=Paint(V(current.x*.5f+.5f,1,current.z*.5f+.5f),Stream);
                if(!eastlock::bare&&eastlock::carve(*this,a,c,b,m))continue;
            }else{
                float east=dot(p-S::clock,E),north=dot(p-S::clock,N);
                bool plaza=radiusOf(p)<96||sq(p-S::civic)<3400||sq(p-S::quad)<140*140||
                    sq(p-S::gate)<49*49||sq(p-S::basin)<760||sq(p-S::market)<2300||
                    sq(p-S::annex)<125*125||(fabsf(p.x)<154&&p.z>-165&&p.z<146);
                bool school=north<0&&north>-1710&&east>-730&&east<540;
                if(school&&!plaza){
                    plaza=nearest(p)<10.7f;
                    for(V q:{S::ignis,S::azurite,S::chronos})if(sq(p-q)<31*31)plaza=true;
                }
                float shade=.88f+.075f*sinf(east*.033f+north*.025f)+.065f*cosf(north*.045f);
                if(plaza||t[3]==2)m=Paint(north<-1870?0xb69c78:0xc3af96,Street);
                else if(t[3]==1)m=Paint(0x818650,Leaf)*shade;
                else if(t[3]==9)m=Paint(0x958b62,Leaf)*shade;
                else if(t[3]>=10&&t[3]<=19){
                    float fringe=(t[3]-10)/9.f;
                    m=Paint(mix(rgb(0x385c46),rgb(0x6b8046),fringe),Leaf)*shade;
                }
                else if(t[3]>=4&&t[3]<=8){
                    const unsigned crops[]={0xb4974f,0x8c9349,0xa3a350,0xb8a461,0x88813e};
                    m=Paint(crops[t[3]-4],Leaf)*(.88f+.1f*shade);
                }else{
                    float sun=.5f+.25f*sinf(east*.006f+north*.003f)+.25f*cosf(north*.009f-east*.004f);
                    m=Paint(0x667f46,Leaf)*(.64f+.36f*sun+.19f*shade);
                }
            }
            if(t[3]<256&&welfare::foundation(*this,a,c,b,m))continue;
            if(t[3]<256&&housing::enabled()&&welfare::cutFoundations(*this,a,c,b,m,housing::homes))continue;
            if(t[3]<256&&care::paving(*this,a,c,b,m))continue;
            if(t[3]<256&&ostler::pave(*this,a,c,b,m))continue;
            if(t[3]<256&&letters::pave(*this,a,c,b,m))continue;
            if(t[3]<256&&northgate::paving(*this,a,c,b,m))continue;
            triangle(a,c,b,m);
        }
        for(auto& v:island.edge){
            V a=island.vertices[int(v[0])],b=island.vertices[int(v[1])];
            V p=flat(a)+up(v[2]),q=flat(b)+up(v[3]);
            Paint m=radiusOf(a)>1600?Paint(0x7f794d,Stone):stone;
            quad(a-up(.65f),b-up(.65f),q,p,m);
            if(radiusOf(a)<1510&&(fabsf(a.x)>198||fabsf(a.z)>80)&&len(q-p)>1.2f&&
               sq(a-world(1395,-257))>32*32)
                beam(p,q,.36f,.19f,trim,up());
        }
        // A single run of reused quay stones survives at the florist's bend.
        for(auto& s:island.trace){
            V a=on(world(s[0],s[1])),b=on(world(s[2],s[3]));
            V t=rightOf(unit(flat(b-a)))*.245f;
            V d=unit(flat(b-a))*.012f;
            quad(on(a+t+d)+up(.019f),on(b+t-d)+up(.019f),on(b-t-d)+up(.019f),
                on(a-t+d)+up(.019f),Paint(0x948575,Street));
        }
    }
    void islandWalls(){
        for(size_t j=0;j+2<island.spans.size();++j){
            const auto& s=island.spans[j];
            bridge(world(s[0],s[1]),world(s[2],s[3]),s[4],s[5],s[5]+4,false,cut::bare||(j!=4&&j!=11));
        }
        // The last two approaches meet over the bend of the east cut.
        // A short tangent at the bend keeps the landing inside both banks.
        const auto& s=island.spans.back();
        const auto& prev=island.spans[island.spans.size()-2];
        V a=world(prev[0],prev[1],s[5]+.052f),b=world(s[2],s[3],s[5]+.052f);
        V x=unit(E*.79f-N*.61f),n=rightOf(x);
        V turn=world(s[0],s[1],s[5]+.2f)-E*3.7f-N*4.58f;
        V center[]={a,turn-x*4.3f,turn+x*4.3f,b};
        V across[]={N*4.8f,n*3.35f,n*3.35f,E*4.8f};
        for(int j=0;j<3;j++){
            V u=center[j],v=center[j+1],du=across[j],dv=across[j+1];
            int count=int(ceilf(len(v-u)/.45f));
            for(int i=0;i<count;i++){
                float t=i/float(count),q=(i+1.f)/count;
                Paint material=Paint(i%3==1?0x99704e:0x8c6244,Wood);
                quad(mix(u-du,v-dv,t),mix(u+du,v+dv,t),mix(u+du,v+dv,q),mix(u-du,v-dv,q),material);
            }
            for(float side:{-1.f,1.f}){
                V p=u+du*side,q=v+dv*side;
                beam(p-up(.22f),q-up(.22f),.41f,.48f,oak,up());
                if(j==1&&side>0)continue;
                for(int i=0;i<=5;i++){
                    V foot=mix(p,q,i/5.f);
                    rod(foot-up(.16f),foot+up(1.02f),.115f,oak,6);
                    rod(foot+up(.98f),foot+up(1.11f),.136f,iron,6);
                }
                for(float h:{.36f,.94f})beam(p+up(h),q+up(h),.14f,.16f,oak,up());
            }
        }
        // The little landing is stepped down on the river side. Timber piles
        // carry both the bend and the lower platform. Keep the towpath clear.
        for(float side:{-1.f,1.f})for(float end:{-1.f,1.f}){
            V p=turn+x*(end*4.1f)+n*(side*3.f);
            rod(p-up(7),p+up(1.13f),.31f,oak,8);
            rod(p+up(.87f),p+up(1.04f),.336f,iron,8);
        }
        V lower=turn+n*4.54f;
        rect(lower-up(3.61f),n,8.6f,.42f,2.56f,plank);
        for(int j=0;j<14;j++){
            V pos=lower+x*(1.5f-.365f*j)-up(.18f+.23f*j);
            rect(pos,n,.39f,.35f,1.84f,oak);
        }
        for(float end:{-1.f,1.f}){
            V p=lower+x*(3.99f*end)+n*1.08f;
            rod(p-up(7),p+up(.9f),.25f,oak,8);
            rod(p+up(.87f),p+up(.98f),.27f,iron,8);
        }
        beam(lower-x*4+n*1.08f+up(.88f),lower+x*4+n*1.08f+up(.88f),.15f,.16f,oak,up());
        rect(lower+x*3.f-up(.21f),n,2.6f,.42f,2.4f,oak);
        for(int j=0;j<2;j++){
            V p=lower+x*(j?3.43f:2.35f)+n*.16f;
            rect(p+up(.49f),x,.98f,.98f,.91f,plank);
            for(float s:{-1.f,1.f})rect(p+x*(.31f*s)+up(.49f),x,1.f,1.f,.064f,iron);
        }
        bridge(S::carriageS,S::carriageN,S::carriageWidth,5,6);
        float distance=32;
        for(auto& v:island.curtain){
            V a=on(world(v[0],v[1])),b=on(world(v[2],v[3]));
            float l=len(flat(b-a));
            V f=rightOf(unit(flat(b-a)));
            // The two new stone drums take over the final wall bays. Keep
            // the old cadence of watch towers further round the island.
            bool join=northgate::enabled()&&northgate::joinBay(a,b);
            if(!join)parapet(a,b,14.5f);
            int n=std::max(1,int(roundf(l/4)));
            if(!join)for(int i=0;i<n;++i)rect(mix(a,b,(i+.5f)/n)+up(14.83f),f,l*.51f/n,1.36f,3.6f,stone);
            distance+=l;
            if(distance>=77){
                distance=0;
                bool clear=true;
                for(auto& g:island.gates)if(sq(a-world(g[0],g[1]))<35*35)clear=false;
                for(auto& g:island.postern)if(sq(a-world(g[0],g[1]))<26*26)clear=false;
                if(!clear)continue;
                rod(a-up(3),a+up(18),6.4f,stone,8);rod(a+up(17),a+up(19),7.1f,trim,8);
                rod(a+up(19),a+up(34),7.8f,slate,8,.12f);
            }
        }
        for(auto& g:island.gates){
            V p=world(g[0],g[1],g[4]);
            if(northgate::enabled()&&sq(p-northgate::gate)<1)continue;
            portal(p,unit(flat(world(g[2],g[3])-p)),19,22,g[1]>1000?azure:jade,false);
        }
        for(auto& s:island.postern){
            V p=on(world(s[0],s[1])),dir=unit(flat(world(s[2],s[3])-p));
            portal(p,dir,12,15,crimson,false);
        }
        // Two working banks: timber rafts upstream, cargo sheds downstream.
        int id=0;
        for(auto& wh:island.wharves){
            V p=world(wh[0],wh[1],wh[4]+2.3f),n=E*wh[2]+N*wh[3],x=rightOf(n);
            if(!ports::bare){
                for(int j:{-1,1})farHome(on(p+n*24+x*(27.f*j)),-n,26,23,9,false,0,&riverLots[id][j<0]);
                ++id;continue;
            }
            rect(p-up(.31f),n,94,.62f,18,oak);
            for(int j=-5;j<=5;j++){
                V u=p+x*(8.7f*j)-n*8;
                rod(u-up(4),u+up(.8f),.44f,oak,6);
                if(j%3==0){
                    rect(u-n*8-up(.34f),n,4,.48f,19,plank);
                    for(int k:{-1,1})rod(u-n*16+x*(1.65f*k)-up(4),u-n*16+x*(1.65f*k)+up(.43f),.32f,oak,6);
                }else if(!id){
                    for(int k=0;k<6;k++){
                        V a=u+up(.43f+.75f*(k/3))+x*float(k%3-1);
                        rod(a,a+n*9,.46f,oak,7);
                    }
                }else for(int k=0;k<3;k++)rect(u+n*(3.f*k+1.9f)+up(.9f),n,3.74f,1.8f,2.4f,plank);
            }
            for(int j:{-1,1})farHome(on(p+n*24+x*(27.f*j)),-n,26,23,9,false);
            id++;
        }
    }
    bool landScan=false;
    int quarterPlots=0,quarterHouses=0;
    size_t quarterFaces=0;
    void islandTown(){
        int built[7]={};
        if(island.plots.size()!=std::size(quarter::plan))throw std::runtime_error("Re-survey parcels");
        const bool expand=quarter::active();
        for(auto& p:island.plots){
            V b=on(world(p[0],p[1])),f=E*p[2]+N*p[3];
            int k=int(p[7]),era=int(p[8]);
            if(era<1||era>6)throw std::runtime_error("Invalid occupation stratum");
            float w=p[4],d=p[5],h=p[6];
            if(radiusOf(b)<145||meridian::hallLot(b)||sq(b-S::gate)<77*77||
               sq(b-S::quad)<172*172||sq(b-S::council)<78*78||sq(b-S::sanctuary)<89*89||
               sq(b-S::station)<49*49||sq(b-S::market)<66*66||
               (fabsf(b.x)<84&&b.z>-108&&b.z<115)||sq(b-S::basin)<62*62||nearest(b)<31)continue;
            bool noble=k==2||era==1;
            int aid=welfare::refs.at(&p-island.plots.data());
            int plot=int(&p-island.plots.data());
            int house=housing::refs.at(plot);
            bool newHome=expand&&quarter::plan[plot].style!=0;
            // Paired narrow gables along the early trade routes. Wider spans,
            // iron-red tiles and pale drying cloth over the looms in the north.
            int count=!noble&&w>(era==2||era==3?11.6f:14.5f)?2:1;
            for(int j=0;j<count;j++){
                V x=rightOf(f),a=on(b+x*(w*((j+.5f)/count-.5f)));
                int was=lots;
                float height=h+(j?R(-1.6f,2.7f):0.f)+(era==5?2:0);
                bool yardLot=ostler::lot(b),renew=yardLot||northgate::replot(b);
                int ref=-1;
                if(newHome&&(renew||aid>=0||house>=0))throw std::runtime_error("Occupied quarter lot");
                size_t start=tris.size();
                farHome(a,f,w/count-.07f,d,height,noble,era,(renew||aid>=0||house>=0)?&ref:nullptr,
                        newHome?plot:-1,j);
                if(lots==was)continue;
                built[era]++;
                if(landScan){
                    int code=house>=0?1:aid>=0?2:renew?3:0;
                    printf("PARCEL %d %d %d %d %.3f %.3f %.3f %.3f %.3f %.3f %.3f\n",
                           int(&p-island.plots.data())+1,j,count,code,p[0],p[1],height,
                           on(a+f*(d*.5f)).y-a.y,on(a-f*(d*.5f)).y-a.y,
                           on(a+x*(w*.5f/count)).y-a.y,on(a-x*(w*.5f/count)).y-a.y);
                }
                // Keep the address stream and consume the original random draws
                // without leaving a chimney or a wash line in mid-air.
                if(renew||aid>=0||house>=0){
                    if(int(renew)+(aid>=0)+(house>=0)>1)throw std::runtime_error("Two uses of city lot");
                    if(house>=0){
                        auto& r=housing::homes[house];
                        (r.address<0?r.address:r.annex)=ref;
                    }else if(aid>=0){
                        if(welfare::address[aid]<0)welfare::address[aid]=ref;
                        else welfare::annex[aid]=ref;
                    }
                    else (yardLot?stableLots:laneLots).push_back(ref);
                    if(noble)pick(9);
                    else pick(5);
                    if(era==5&&!noble&&p[1]>480&&pick(4)==0)pick(3);
                    continue;
                }
                if(newHome){
                    // The old chimney, finial and laundry have been replaced.
                    // Consume the same draws to preserve every subsequent address.
                    if(noble)pick(9);else pick(5);
                    if(era==5&&!noble&&p[1]>480&&pick(4)==0)pick(3);
                    quarterFaces+=tris.size()-start;
                    quarterHouses++;
                    quarterPlots+=j==0;
                    continue;
                }
                if(noble&&pick(9)==0){
                    V t=a+up(height);
                    rod(t-up(3),t+up(9),3.2f,ashlar,6);
                    rod(t+up(9),t+up(25),3.68f,slate,6,.04f);
                }else if(!noble&&pick(5)==0){
                    rect(a+up(height+w/count*.33f)+f*(d*.27f),f,1.2f,4,1.4f,Paint(0x864338,Brick));
                }
                if(era==5&&!noble&&p[1]>480&&pick(4)==0){
                    V ledge=a+up(height*.64f)+(f.z>0?-f:f)*(d*.5f+.42f);
                    rect(ledge,f,w/count*.76f,.21f,1.42f,oak);
                    rect(ledge+up(.96f),f,w/count*.62f,1.88f,.12f,pick(3)?cream:azure);
                }
            }
        }
        if(expand){
            int expected=0;
            for(auto& spec:quarter::plan)expected+=spec.style!=0;
            if(quarterPlots!=expected||quarterHouses!=quarter::roofs)
                throw std::runtime_error("Residential plan and built parcels disagree");
            printf("QUARTERS %d plots %d houses %zu triangles\n",quarterPlots,quarterHouses,quarterFaces);
        }
        printf("Present-day roofs by district origin: %d %d %d %d %d %d\n",
            built[1],built[2],built[3],built[4],built[5],built[6]);
        for(auto& t:island.groves){
            V b=world(t.x,t.y);
            if(ignis::reserved(b,E*4,N*4)||sq(b-S::fair)<52*52)continue;
            bool willow=radiusOf(b)>1470&&pick(3)==0;
            bool conifer=!willow&&pick(5)!=0;
            if(wholesale::lot(b)||northgate::replot(b)||ostler::lot(b)){
                // Match copse's random draws without planting through the new quay.
                pick(2);if(!conifer)advance(6);
                continue;
            }
            copse(b,t.z,conifer);
        }
    }
