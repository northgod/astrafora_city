// Domestic scenes in the survey parcels. Inward is +Z. Both storeys use
// the same local frame so every camera can leave its room via the stairs.
struct Housing : Welfare {
    Housing(Block& town):Welfare(town){}
    const housing::House* house=nullptr;
    housing::Recipe* exterior=nullptr;
    int key=0;
    float w=0,d=0,h=0;
    bool flats()const{return house->type==housing::Flats;}
    bool manor()const{return house->type==housing::Manor;}
    Paint paintwork()const{
        Paint c[]={pine,berry,skyBlue,malachite,lapis,frameWood};
        Paint added[]={lapis,pine,berry,malachite,berry,skyBlue,pine,lapis,malachite,berry,
                       frameWood,skyBlue,pine,malachite,lapis,pine};
        static_assert(std::size(added)+std::size(c)==housing::n);
        return key<6?c[key]:added[key-6];
    }
    Paint plaster()const{
        Paint c[]={ochreLime,scrub,vellumWall,russet,duckEgg,limeStone};
        Paint added[]={duckEgg,russet,ochreLime,scrub,vellumWall,ochreLime,russet,scrub,
                       ochreLime,duckEgg,scrub,russet,vellumWall,ochreLime,duckEgg,vellumWall};
        static_assert(std::size(added)+std::size(c)==housing::n);
        return key<6?c[key]:added[key-6];
    }
    Paint fabric(int j)const{
        Paint c[]={rose,forget,mint,strawGold,milk};
        return c[(key+j)%5];
    }
    void potLeaves(V p,float r){
        m.leaves(a.w(p+up(1.24f*r)),V(1.23f,.787f,1.141f)*r,24,5);
    }
    void flowers(V p,float r,int j){
        pin(p,p+up(.88f*r),r*.672f,rust,10,r);
        pin(p+up(.79f*r),p+up(.97f*r),1.066f*r,honey,10);
        pin(p+up(.94f*r),p+up(.98f*r),.935f*r,frameWood,9);
        V q=p+up(1.24f*r);
        potLeaves(p,r);
        size_t petals=m.tris.size();
        if(exterior)exterior->blooms.push_back({q,r,j});
        if(m.fromCatalogue())return;
        bloom(q,r,j);
        m.roomSpans.push_back({petals,m.tris.size(),key});
    }
    void bloom(V q,float r,int j){
        for(int i=0;i<9;i++){
            V b=q+V(.82f*sinf(2.39f*i),.39f+.21f*cosf(i*3.85f),.88f*cosf(2.39f*i))*r;
            beam(q,b+up(.296f*r),r*.041f,malachite);
            for(int k=0;k<4;k++){
                V petal=b+(disk(tau*k/4)*.116f+up(.339f))*r;
                pin(petal,petal+up(.061f*r),.13f*r,i%3?fabric(j):milk,5);
            }
            pin(b+up(.358f*r),b+up(.473f*r),.074f*r,sun,5);
        }
    }
    void apron(){
        auto pt=[&](float x,int j){
            float z=house->toe*j/6;
            return V(x,house->path(x,z).y-a.o.y,z);
        };
        float edge=w-.168f;
        for(int i=-6;i<6;i++)for(int j=0;j<6;j++){
            float x=edge*i/6,y=edge*(i+1)/6;
            quad(pt(x,j),pt(y,j),pt(y,j+1),pt(x,j+1),
                 (i==-1||i==0)?slab*.883f:manor()?limestone:slab);
        }
        for(float t:{-1.f,1.f}){
            for(int j=0;j<6;j++){
                V p=pt(edge*t,j),q=pt(edge*t,j+1);
                quad(p,q,q-up(2.5f),p-up(2.5f),stoneBlue);
                beam(p,q,.118f,limestone);
            }
            V end=pt(t*(edge-.244f),6);
            box(end+up(.449f),.374f,.979f,.384f,limestone);
            box(end+up(.952f),.469f,.118f,.458f,slab);
            pin(end+up(1),end+up(1.285f),.193f,manor()?bronze:paintwork(),7,.028f);
            for(int j=0;j<7;j++){
                float z=house->toe*(.068f+j*.131f),x=t*(edge-.242f);
                V p(x,house->path(x,z).y-a.o.y,z);
                box(p+up(.405f),.076f,.813f,.14f,paintwork());
            }
            for(float y:{.223f,.738f})beam(pt(t*(edge-.242f),0)+up(y),end+up(y),.089f,manor()?brass:honey);
            float u=manor()?3.123f:w-.985f;
            V p=pt(t*u,4);
            flowers(p,manor()?.481f:.349f,t<0?2:0);
            if(manor()){
                for(int j=0;j<3;j++){
                    V q=pt(t*(4.98f+1.36f*j),5);
                    box(q+up(.162f),1.34f,.356f,.916f,slab);
                    m.leaves(a.w(q+up(.741f)),{.831f,.677f,.683f},42,5);
                }
            }
        }
    }
    V earth(float x,float z){
        V p(x,0,z);
        return p+up(on(a.w(p)).y-a.o.y);
    }
    void shadeSeat(float x,float z,float height,float facing=-1){
        V b=earth(x,z);
        box(b-up(.089f),2.042f,.885f,1.837f,stoneBlue);
        box(b+up(.357f),2.191f,.161f,1.972f,limestone);
        box(b+up(.447f),1.879f,.03f,1.695f,frameWood);
        m.treeAt(a.w(b+up(.451f)),height);
        m.leaves(a.w(b+up(.495f)),{.905f,.325f,.754f},38,4);
        V seat=b+along(1.266f*facing);
        box(seat+up(.486f),2.192f,.132f,.516f,honey);
        for(float t:{-1.f,1.f}){
            box(seat+V(t*.88f,-.132f,0),.178f,1.11f,.254f,frameWood);
            box(seat+V(t*.88f,.687f,-.175f*facing),.1f,.572f,.141f,paintwork());
        }
        box(seat+V(0,.837f,-.188f*facing),2.233f,.244f,.104f,paintwork());
    }
    void pathLight(float x,float z){
        V p=earth(x,z);
        pin(p-up(.15f),p+up(.312f),.221f,slab,8,.164f);
        pin(p+up(.294f),p+up(3.25f),.103f,bronze,8,.051f);
        V b=p+V(0,3.142f,-.649f);
        beam(p+up(3.142f),b,.092f,frameWood);
        beam(p+up(2.678f),b+along(.156f),.063f,honey);
        pendant(b-up(.474f),.471f);
        pin(p+up(3.216f),p+up(3.448f),.093f,brass,8,.013f);
    }
    void border(float centre,float z,int count){
        // Breaks align with front walks. An irregular flowering edge on
        // stone keeps the paths readable when seen obliquely.
        for(int i=0;i<count;i++){
            float x=centre+(i-.5f*(count-1))*1.36f;
            V p=earth(x,z);
            box(p+up(.048f),1.36f,.402f,.824f,stoneBlue);
            box(p+up(.255f),1.346f,.087f,.923f,limestone);
            m.leaves(a.w(p+up(.485f)),{.758f,.276f+.056f*(i%3),.459f},21,i%4?4:5);
        }
    }
    void dryingFrame(float x,float z,int palette){
        // Shared stretching poles. Lighter hems follow the slack of the cord.
        auto peg=[&](float t){return earth(x+t,z)+up(2.946f);};
        V l=peg(-3.28f),r=peg(3.28f);
        for(V p:{l,r}){
            box(p-up(1.433f),.145f,3.101f,.153f,frameWood);
            box(p-up(2.822f),.368f,.584f,.382f,slab);
            box(p+up(.163f),.206f,.12f,.204f,honey);
        }
        auto line=[&](float t){return mix(l,r,t)-up(.72f*t*(1-t));};
        for(int i=0;i<6;i++)beam(line(i/6.f),line((i+1)/6.f),.036f,honey);
        for(int j=0;j<5;j++){
            float drop=1.54f+.232f*((j+palette)%3);
            auto cloth=[&](int i,float y){
                float u=.034f+.192f*j+.025f*i;
                return line(u)+V(0,-drop*y,.056f*(i%2)+y*(.16f+.07f*sinf(float(i+j))));
            };
            for(int i=0;i<6;i++){
                auto band=[&](float t,float b,Paint c){
                    quad(cloth(i,t),cloth(i+1,t),cloth(i+1,b),cloth(i,b),c);
                };
                Paint dye=fabric(j+palette);
                band(0,.83f,dye);band(.83f,.89f,j%3?milk:lapis);band(.89f,1.f,dye);
            }
        }
    }
    void lane(){
        // A through lane, with walks from the actual toes of the aprons.
        // The opposite house reaches the other edge of the same strip.
        if(key!=0&&key!=3&&key!=5)return;
        float nearZ=manor()?-8.2f:flats()?-9.4f:-10.33f;
        float farZ=nearZ-(manor()?5.382f:4.528f);
        float l=manor()?-19.31f:key?-12.7f:-57.25f,r=manor()?19.31f:flats()?28.667f:43.521f;
        auto pavement=[&](V tl,V tr,V bl,V br,Paint c){
            int nu=1+int(len(tl-tr)*1.46f),nv=1+int(len(tl-bl)*1.46f);
            auto point=[&](int i,int j){
                float u=float(i)/nu,v=float(j)/nv;
                V p=mix(mix(tl,tr,u),mix(bl,br,u),v);
                return on(p)+up(.052f);
            };
            for(int i=0;i<nu;i++)for(int j=0;j<nv;j++)
                m.quad(point(i,j),point(i+1,j),point(i+1,j+1),point(i,j+1),c);
        };
        auto strip=[&](float z,float end,Paint c){
            pavement(a.w({l,0,z}),a.w({r,0,z}),a.w({l,0,end}),a.w({r,0,end}),c);
        };
        strip(nearZ,nearZ-.17f,stoneBlue);
        strip(nearZ-.17f,farZ+.17f,manor()?limestone:slab);
        strip(farZ+.17f,farZ,stoneBlue);
        auto approach=[&](const welfare::Position& b,float radius,bool opposite=false){
            auto start=[&](float x){return b.at({x,0,b.toe});};
            auto finish=[&](V p){
                return p+a.z*((opposite?farZ:nearZ)-dot(p-a.o,a.z));
            };
            V left=start(-radius),right=start(radius);
            pavement(left,right,finish(left),finish(right),manor()?slab:scree);
        };
        approach(*house,manor()?2.308f:1.404f);
        if(!manor())approach(housing::homes[key+1],1.375f);
        if(key==0){
            approach(housing::homes[2],1.241f,true);
            if(welfare::enabled())approach(welfare::frames[44],1.383f);
            for(int i=6;i<=9;i++)approach(housing::homes[i],1.33f,i>=8);
            shadeSeat(-23.28f,-6.27f,6.64f);pathLight(-38.6f,nearZ+.65f);
            shadeSeat(-6.91f,-6.083f,7.3f);shadeSeat(23.439f,-6.984f,6.709f);
            shadeSeat(38.01f,-6.33f,7.94f);
            pathLight(7.383f,nearZ+.651f);pathLight(28.233f,nearZ+.651f);
            // The two open plots are communal yards. No poles, trees or
            // borders cross the school run from the house opposite the home.
            shadeSeat(-41.4f,-19.75f,8.33f,1);shadeSeat(-6.93f,-19.23f,7.58f,1);
            shadeSeat(22.71f,-19.58f,6.71f,1);
            pathLight(-10.12f,-15.74f);pathLight(-46.17f,-15.65f);
            dryingFrame(-29.57f,-21.1f,2);dryingFrame(1.28f,-22.33f,1);
            for(float x:{-46.58f,-31.06f,-15.53f,0.f,15.53f,31.06f}){
                if(x!=-46.58f)border(x-4.46f,-8.74f,4);
                if(x!=15.53f)border(x+4.36f,-16.54f,4);
            }
            border(-36.34f,-16.54f,4);border(10.31f,-16.54f,4);
            // Return via the drying lane. Keep the junctions open for carts.
            float north=farZ;
            nearZ=45.7f;farZ=nearZ+4.528f;
            strip(nearZ,nearZ+.17f,stoneBlue);strip(nearZ+.17f,farZ-.17f,slab);
            strip(farZ-.17f,farZ,stoneBlue);
            for(int i=10;i<=18;i++)approach(housing::homes[i],1.33f,i>=16);
            for(float x:{-38.8f,-7.63f,23.35f}){
                shadeSeat(x,41.f,6.18f);pathLight(x+1.84f,nearZ-.68f);
            }
            for(int j=0;j<6;j++)border(-42.09f+15.53f*j,44.18f,4);
            for(float x:{-4.38f,11.15f,26.68f})border(x,51.76f,4);
            dryingFrame(-16.35f,56.f,4);shadeSeat(-29.76f,54.79f,7.71f);
            auto link=[&](float x,float z){
                pavement(a.w({x,0,z}),a.w({x+4.5f,0,z}),a.w({x,0,farZ}),a.w({x+4.5f,0,farZ}),slab);
            };
            link(l-4.5f,-23.f);link(r,north);
            for(int i=19;i<=21;i++){
                auto& b=housing::homes[i];
                auto end=[&](V p){return p+b.z*((l-4.5f-dot(p-a.o,a.x))/dot(b.z,a.x));};
                V u=b.at({-1.34f,0,b.toe}),v=b.at({1.34f,0,b.toe});
                pavement(u,v,end(u),end(v),scree);
            }
        }else if(flats()){
            shadeSeat(8.527f,-6.124f,6.232f);shadeSeat(24.872f,-6.433f,7.652f);
            pathLight(-7.781f,nearZ+.63f);pathLight(21.237f,nearZ+.67f);
        }else for(float t:{-1.f,1.f}){
            shadeSeat(9.98f*t,-5.611f,8.723f);
            pathLight(3.37f*t,nearZ+.745f);
            for(int j=0;j<4;j++){
                V q=earth(t*(4.15f+j*1.326f),-4.879f);
                box(q+up(.136f),1.345f,.322f,.689f,limestone);
                m.leaves(a.w(q+up(.561f)),{.778f,.449f,.574f},39,4);
            }
        }
    }
    void opening(V p,V axis,float width,float height,int panes){
        if(m.splitRooms)exterior->windows.push_back({p,axis,width,height,panes});
        sash(p,axis,width,height,panes,m.splitRooms?Outline:CompleteGrid);
    }
    void ties(housing::Recipe::Shutter leaf){
        for(float a:{-.31f,.31f})box(leaf.centre+V(0,a*leaf.height,-.061f),.318f,.064f,.05f,honey);
    }
    void tracery(V centre,float r,bool spokes,bool lobes){
        for(int j=0;j<8;j++){
            float u=tau*j/8;
            if(spokes)beam(centre-along(.11f),centre+V(.915f*r*sinf(u),.915f*r*cosf(u),-.11f),.057f,brass);
            if(lobes&&manor())ring(centre+V(r*.566f*sinf(u),r*.566f*cosf(u),-.136f),.182f,.039f,limestone,9);
        }
    }
    enum RailPass { WholeRail,Gallery,Spacing,Infill };
    void balusters(V l,V r,int n,float height,RailPass pass=WholeRail){
        bool frameOnly=pass==Gallery&&m.splitRooms;
        if(frameOnly)exterior->rails.push_back({l,r,n,height});
        bool frame=pass==WholeRail||pass==Gallery;
        if(frame){
            beam(l+up(height),r+up(height),.098f,honey);
            beam(l+up(.158f),r+up(.158f),.069f,paintwork());
        }
        for(int i=0;i<=n;i++){
            V p=mix(l,r,float(i)/n);
            bool post=i==0||i==n||i%5==0;
            // Keep two of the four uprights in a normal five-bay run.
            // At close range fill the gaps without moving the first pair.
            bool spaced=i%5==2||i%5==4;
            bool drawBar=frame?!frameOnly:(pass==Spacing)==spaced;
            if(post?frame:drawBar)
                beam(p,p+up(height+.021f),post?.089f:.047f,post?frameWood:manor()?bronze:paintwork());
            if(post&&(frame?!frameOnly:pass==Infill))pin(p+up(height),p+up(height+.12f),.069f,brass,6,.033f);
        }
    }
    void deck(){
        box({0,-2.136f,d*.5f},2*w+.084f,4,d,stoneBlue);
        box({0,-.074f,d*.5f},2*w+.127f,.148f,d,manor()?limestone:plank);
        auto floor=[&](float l,float r,float z,float v){
            if(r-l>.01f&&v-z>.01f)
                box({(l+r)*.5f,h-.103f,(z+v)*.5f},r-l,.206f,v-z,plank);
        };
        float axis=house->axis(),s=house->width()*.5f,z=house->start(),v=house->end();
        float l=axis-s-.055f,r=axis+s+.055f;
        floor(-w,w,0,z);floor(-w,w,v,d);floor(r,w,z,v);
        if(manor()){
            floor(-w,-3.687f,z,v);floor(3.687f,l,z,v);
            for(float t:{-1.f,1.f})balusters({t*3.753f,h,z},{t*3.753f,h,v},19,.973f);
            for(float a:{z-.069f,v+.069f})balusters({-3.751f,h,a},{3.751f,h,a},23,.973f);
        }else floor(-w,l,z,v);
        float dy=h/house->steps();
        for(int j=0;j<house->steps();j++){
            V q(axis,dy*(j+1),z+(j+.5f)*.266f);
            box(q-up(.047f),2*s,.094f,.266f,honey);
            box(q+V(0,-dy*.5f,-.102f),2*s,dy,.06f,frameWood);
            box(q+V(0,.004f,0),s*1.17f,.008f,.241f,manor()?wine:flats()?plank:oak);
        }
        for(float t:{-1.f,1.f}){
            float x=axis+t*(s+.066f);
            beam({x,0,z},{x,h-.067f,v},.125f,frameWood);
            balusters({x,dy*.56f,z},{x,h,v},house->steps(),.923f);
            balusters({x+t*.071f,h,z},{x+t*.071f,h,v},house->steps(),.914f);
        }
        balusters({l,h,z-.076f},{r,h,z-.076f},6,.914f);
        box({0,2*h+.081f,d*.5f},2*w,.162f,d,plank);
        for(int j=0;j<=4;++j)
            box({0,2*h-.089f,.24f+(d-.48f)*j/4},2*w,.177f,.193f,frameWood);
    }
    // Recessed sashes open to daylight. Every doorway is an actual gap.
    void front(float y){
        Paint lime=plaster(),trim=paintwork();
        float gap=manor()?1.594f:flats()?1.216f:.945f;
        float head=h-.486f;
        if(y==0){
            box({0,(h+head)*.5f,.093f},gap*2,h-head,.186f,lime);
            box({0,head,-.105f},2*gap+.288f,.161f,.303f,trim);
            for(float t:{-1.f,1.f}){
                box({t*gap,head*.5f,-.047f},.139f,head,.308f,trim);
                V b(t*(gap-.107f),head*.494f,.123f+.5f*gap);
                box(b,.074f,head*.988f,gap,trim);
                for(float a:{-.391f,.391f})box(b+V(-.046f*t,head*a,0),.04f,.114f,gap,honey);
                pin(b+V(0,-.193f,gap*.384f),b+V(-.119f*t,-.193f,gap*.384f),.052f,brass);
                V light(t*(gap+.347f),head-.628f,-.36f);
                beam(light+up(.4f),light+V(0,.4f,.352f),.061f,bronze);
                pendant(light,.412f);
            }
        }else if(manor()||flats()){
            float top=h-.701f;
            box({0,y+top+.35f,.10f},gap*2,.702f,.196f,lime);
            box({0,y+top,-.072f},gap*2+.17f,.115f,.241f,trim);
            for(float t:{-1.f,1.f}){
                box({gap*t,y+top*.5f,0},.129f,top,.223f,trim);
                // Glazed leaves fold in pairs to clear the gallery crossing.
                for(int j=0;j<2;j++){
                    V b(t*(gap-.115f-j*.221f),y+.382f,.114f+gap*.25f);
                    box(b,.094f,.764f,gap*.5f,trim);
                    opening(b+up(.381f),along(),gap*.5f-.105f,top-.826f,2);
                    if(j)box(b+V(-.107f*t,.551f,gap*.156f),.073f,.217f,.082f,brass);
                }
            }
        }else{
            opening({0,y+.895f,.109f},side(),2*gap,h-1.462f,4);
            box({0,y+.4475f,.096f},gap*2,.895f,.192f,lime);
            box({0,y+h-.2835f,.096f},gap*2,.567f,.192f,lime);
        }
        for(float t:{-1.f,1.f}){
            float mid=(gap+w)*.5f,span=w-gap,sill=y>0?.826f:.984f;
            box({t*mid,y+sill*.5f,.096f},span,sill,.192f,lime);
            box({t*mid,y+h-.282f,.096f},span,.564f,.192f,lime);
            int n=manor()?3:span>4.25f?2:1;
            for(int i=0;i<n;i++){
                float step=span/n,u=t*(gap+step*(i+.5f)),len=step-.976f;
                V p(u,y+sill,.092f);
                opening(p,side(),len,h-.564f-sill,4);
                for(float k:{-1.f,1.f}){
                    box(p+V(k*(step-.488f)*.5f,(h-.564f-sill)*.5f,0),.488f,h-.564f-sill,.184f,lime);
                    if(!manor()){
                        V leaf=p+V(k*(len*.5f+.242f),(h-.564f-sill)*.5f,-.213f);
                        box(leaf,.321f,h-.642f-sill,.083f,trim);
                        housing::Recipe::Shutter shutter{leaf,h-.64f-sill};
                        if(m.splitRooms)exterior->shutters.push_back(shutter);else ties(shutter);
                    }
                }
                if(manor()){
                    V crown(u,y+h-.45f,-.154f);
                    for(float k:{-1.f,1.f})beam(crown+side(k*len*.581f),crown+up(.393f),.106f,limestone);
                    box(crown,len+.37f,.095f,.258f,limestone);
                }else if((i+key+int(y))%2==0){
                    box(p+V(0,-.193f,-.388f),len+.117f,.229f,.337f,frameWood);
                    for(int j=0;j<3;j++)flowers(p+V((j-1)*len*.334f,-.131f,-.413f),.213f,j+1);
                }
            }
            box({t*(w-.079f),y+h*.5f,.021f},.264f,h,.333f,manor()?limestone:frameWood);
            box({t*mid,y+.213f,-.064f},span,.317f,.17f,y>0?trim:stoneBlue);
            if(!manor())for(float k:{-1.f,1.f})
                beam({t*(mid+k*span*.46f),y+.244f,-.098f},{t*(mid+k*(span*.46f-.56f)),y+sill-.075f,-.098f},.094f,frameWood);
        }
        box({0,y+h-.065f,-.069f},2*w+.254f,.17f,.292f,manor()?limestone:frameWood);
    }
    void shell(){
        Paint lime=plaster();
        apron();deck();front(0);front(h);
        box({0,h,d-.13f},2*w,2*h,.26f,lime);
        for(float t:{-1.f,1.f}){
            for(float y:{0.f,h}){
                float x=t*(w-.115f);
                box({x,y+.476f,d*.5f},.23f,.952f,d,lime);
                box({x,y+h-.293f,d*.5f},.23f,.586f,d,lime);
                box({x-t*.137f,y+.335f,d*.5f},.069f,.662f,d,paintwork());
                box({x-t*.174f,y+.669f,d*.5f},.1f,.066f,d,honey);
                for(int j=0;j<3;j++){
                    float span=d/3,z=span*(j+.5f),win=span*.538f;
                    opening({x,y+.952f,z},along(),win,h-1.538f,5);
                    for(float k:{-1.f,1.f})
                        box({x,y+h*.5f+.183f,z+k*(span+win)*.25f},.23f,h-1.538f,(span-win)*.5f,lime);
                    box({x,y+h*.5f,j*span+.307f},.461f,h,.201f,manor()?limestone:frameWood);
                }
            }
            for(float y:{0.f,h}){
                box({w*t*.5f,y+.431f,d-.292f},w,.862f,.088f,paintwork());
                box({w*t*.5f,y+.866f,d-.348f},w,.068f,.135f,honey);
            }
        }
        if(key>=6){
            for(float y:{.48f,h,2*h}){
                box({0,y,d+.016f},2*w+.054f,.167f,.128f,frameWood);
                for(float t:{-1.f,1.f})box({w*t,y,d*.5f},.141f,.163f,d,frameWood);
            }
            for(int i=-2;i<=2;i++)
                box({w*i*.493f,h,d+.031f},.167f,h*2,.163f,frameWood);
            for(float t:{-1.f,1.f})for(float y:{.5f,h})
                beam({w*t*.51f,y,d+.04f},{w*t*.976f,y+h-.54f,d+.04f},.127f,frameWood);
        }
        float roof=2*h+.181f;
        Paint tiles=manor()||(key>=6&&key%5==1)?slate:key%2?blueSlate:redRoof;
        int bays=flats()?2:1;
        for(int i=0;i<bays;i++){
            float width=w/bays,cx=bays==1?0:(i?width:-width),height=width*(manor()?.49f:key<6?.897f:.747f+.081f*((key*7)%5));
            V ridge(cx,roof+height,-.532f);
            for(float t:{-1.f,1.f}){
                V edge(cx+t*(width+.307f),roof,-.532f);
                quad(ridge,edge,edge+along(d+1.019f),ridge+along(d+1.019f),tiles);
                beam(edge,ridge,.202f,frameWood);
                beam(edge+up(.111f),ridge+up(.111f),.056f,honey);
                beam(edge,edge+along(d+1.04f),.146f,copper);
                for(float z:{.047f,d-.047f})tri({cx,roof+height,z},{cx+t*(width+.307f),roof,z},{cx,roof,z},lime);
                for(int j=1;j<4;j++){
                    float u=.235f*j,x=cx+t*u*width;
                    box({x,roof+height*(1-u)*.5f,-.012f},.126f,height*(1-u),.187f,frameWood);
                    if(j<3)beam({x,roof,-.11f},{x+t*.207f*width,roof+height*(.75f-u),-.11f},.098f,frameWood);
                }
            }
            box({cx,roof-.046f,0},2*width+.38f,.237f,.262f,frameWood);
            box({cx,roof+.5f*height,-.027f},.163f,height,.18f,frameWood);
            V roseWindow(cx,roof+height*.423f,-.204f);
            float r=manor()?.916f:.596f;
            if(manor()||!key||(key>=6&&key%4==3)){
                pin(roseWindow,roseWindow-along(.072f),r,lapis,20);
                ring(roseWindow-along(.076f),r,.111f,honey,20);
                if(m.splitRooms)exterior->roses.push_back({roseWindow,r});
                else tracery(roseWindow,r,true,true);
            }else{
                // Ventilated lofts for drying cloth, and a pair of tiny panes.
                box(roseWindow,1.297f,1.344f,.159f,frameWood);
                V face=roseWindow-along(.098f);
                box(face,1.074f,1.178f,.063f,flats()?tar:RelayWorks::shade);
                if(flats())for(int j=-3;j<=3;j++)
                    box(face+V(0,.151f*j,-.061f),1.132f,.09f,.179f,paintwork());
                else{
                    box(face-along(.037f),.079f,1.213f,.12f,honey);
                    box(face-along(.037f),1.143f,.083f,.12f,honey);
                }
                box(face+V(0,-.668f,-.097f),1.493f,.136f,.346f,limestone);
            }
        }
        // Broad bands of cloth hung from the loft. Keep the dye colours even
        // when the small fittings in the windows are no longer legible.
        if(key>=6&&key%3!=1){
            V bar(0,roof-.42f,-.87f);
            for(float side:{-1.f,1.f}){
                V tip=bar+V(side*1.85f,0,0);
                beam(tip,tip+along(.91f),.098f,frameWood);
                beam(tip,tip+V(0,-.49f,.82f),.081f,honey);
            }
            beam(bar-V(2.05f,0,0),bar+V(2.05f,0,0),.094f,honey);
            for(int i=0;i<3;i++){
                V hem=bar+V((i-1)*1.06f,0,-.05f);
                float fall=1.06f+.16f*((i+key)%4);
                auto point=[&](int j,float v){
                    return hem+V((j-3)*.14f,-v*fall,-.055f*(j%2)-v*.081f);
                };
                for(int j=0;j<6;j++)for(int t=0;t<3;t++){
                    float u=t==0?0:t==1?.81f:.89f,v=t==0?.81f:t==1?.89f:1;
                    quad(point(j,u),point(j+1,u),point(j+1,v),point(j,v),
                         t==1?milk:fabric(i));
                }
            }
        }
        V stack(-w*.62f,roof,d*.791f);
        float rise=w*.456f+1.523f;
        box(stack+up(rise*.5f),.873f,rise,.891f,brick);
        box(stack+up(rise),1.072f,.197f,1.09f,limestone);
        for(float t:{-1.f,1.f})pin(stack+V(.219f*t, rise,0),stack+V(.219f*t,rise+.48f,0),.159f,rust,9);
    }
    void flight(){
        float x=house->axis();
        // Gaps in the landing rails are kept clear at both ends of the flight.
        for(float a:{-1.f,1.f}){
            float u=x+a*(house->width()*.5f+.074f);
            for(float z:{house->start(),house->end()})
                box({u,h*.491f,z},.147f,h*.982f,.146f,frameWood);
        }
    }
    void linenLine(bool fittings=false){
        V p(-w*.462f,h+1.793f,-.966f);float span=w*.308f;
        if(!fittings)for(float t:{-1.f,1.f})pin(p+side(t*span),p+V(t*span,0,.921f),.043f,bronze);
        auto line=[&](int k){float u=(k-4)*.25f;return p+V(span*u,.164f*(u*u-1),0);};
        for(int k=0;k<8;k++){
            V l=line(k),r=line(k+1);
            if(!fittings)beam(l,r,.024f,hemp);
            float len=.592f+.226f*sinf(float(k*7));
            V a=mix(l,r,.086f),b=mix(l,r,.914f);
            V tail(0,-len,-.117f);
            if(!fittings)quad(a,b,b+tail,a+tail,k%3?milk:fabric(k));
            if(m.splitRooms&&!fittings)continue;
            beam(a+tail+up(.045f),b+tail+up(.045f),.023f,k%2?mint:rose);
            box(a,.036f,.109f,.043f,honey);
        }
    }
    void porchHouse(){
        Paint c=paintwork();
        if(manor()){
            for(float t:{-1.f,1.f}){
                V p(t*(w-1.351f),0,-.367f);
                pin(p-up(.526f),p+up(2*h+.695f),1.351f,limestone,8);
                for(float y:{.44f,h,2*h+.542f})pin(p+up(y),p+up(y+.222f),1.474f,slab,8);
                for(float y:{1.391f,h+1.391f})for(int j=-1;j<=1;j++){
                    V f=disk(tau*j/8),u=rightOf(f),b=p-f*1.277f+up(y);
                    for(float r:{-.274f,.274f})beam(b+u*r,b+u*r+up(1.536f),.094f,bronze);
                    quad(b-u*.265f,b+u*.265f,b+u*.265f+up(1.527f),b-u*.265f+up(1.527f),lapis);
                    beam(b,b+up(1.503f),.051f,brass);
                    beam(b-u*.31f+up(.941f),b+u*.31f+up(.941f),.061f,brass);
                }
                pin(p+up(2*h+.753f),p+up(2*h+5.39f),1.557f,slate,8,.077f);
                pin(p+up(2*h+5.33f),p+up(2*h+6.14f),.081f,brass,8,.009f);
            }
        }
        float span=manor()?3.438f:flats()?w-.53f:1.771f,depth=flats()?1.714f:1.494f;
        box({0,h-.127f,-depth*.5f},span*2,.206f,depth,manor()?limestone:c);
        box({0,h-.13f,-depth},span*2+.167f,.104f,.121f,honey);
        for(float t:{-1.f,1.f}){
            V p(t*(span-.193f),0,-depth+.183f);
            if(manor()){
                pin(p-up(.299f),p+up(h-.214f),.165f,limestone,9);
                for(float y:{0.f,h-.62f})pin(p+up(y),p+up(y+.34f),.294f,slab,9);
            }else{
                box(p+up(h*.45f),.16f,h,.16f,c);
                box(p+up(.17f),.294f,.62f,.293f,stoneBlue);
            }
            beam(p+up(h-.987f),p+V(-t*.726f,h-.223f,0),.136f,c);
            if(flats()||manor())balusters(p+up(h),p+V(0,h,depth-.273f),5,.881f,Gallery);
        }
        if(flats()||manor())balusters({-span+.186f,h,-depth+.183f},{span-.186f,h,-depth+.183f},int(span*7),.881f,Gallery);
        if(flats()){
            // Boxes for letters on one side, a mended drying line above.
            for(int i=0;i<4;i++){
                V b(2.126f+i%2*.481f,.753f-(i/2)*.371f,-.218f);
                box(b,.449f,.336f,.331f,c);
                box(b-along(.176f),.401f,.257f,.033f,honey);
                box(b+V(0,.055f,-.204f),.271f,.036f,.032f,tar);
                box(b+V(0,-.051f,-.213f),.121f,.057f,.034f,brass);
            }
            linenLine();
        }else if(!manor()){
            settle({-w*.624f,0,-.803f},1.58f,c);
            teaAt({-w*.624f-.312f,.492f,-.806f},celadon);
        }
    }
    void bookshelf(V b,float span,int rows,int id){
        float ht=.46f*rows;
        box(b+V(0,ht*.5f,.152f),span,ht,.098f,frameWood);
        for(float t:{-1.f,1.f})box(b+V(t*span*.5f,ht*.5f,0),.092f,ht,.432f,frameWood);
        for(int j=0;j<=rows;j++)box(b+up(.46f*j+.04f),span+.14f,.079f,.493f,honey);
        for(int j=0;j<rows;j++){
            int count=int((span-.206f)/.106f);
            for(int i=0;i<count;i++){
                if((j+id*2+i/4)%7==0)continue;
                float ht=.244f+.082f*sinf(7.48f*i+3.91f*j);
                V p=b+V(-span*.5f+.139f+i*.106f,.081f+.46f*j,-.042f);
                box(p+up(ht*.5f),.097f,ht,.265f,fabric(i+j+id));
                if(i%3)box(p+V(0,ht*.69f,-.138f),.096f,.021f,.013f,brass);
            }
        }
    }
    void meal(V b,float span,int n,int id){
        tableTop(b,span,1.07f,.773f);
        for(float t:{-1.f,1.f})settle(b+along(t*.884f),span-.039f,paintwork());
        V p=b+up(.773f);
        box(p+up(.009f),.367f,.018f,1.096f,fabric(id));
        box(p+V(0,-.176f,-.55f),.367f,.378f,.026f,fabric(id));
        patch(p+V(.027f,-.231f,-.571f),milk,.721f);
        for(int j=0;j<n;j++){
            V q=p+V((j/2?1.f:-1.f)*span*.268f,0,j%2?.296f:-.30f);
            pin(q,q+up(.061f),.12f,milk,12,.162f);
            pin(q+up(.057f),q+up(.066f),.139f,hemp,12);
            beam(q+V(.19f,.028f,-.101f),q+V(.212f,.028f,.096f),.026f,honey);
        }
        teaAt(p+V(span*.321f,0,.03f),celadon);
        pin(p+up(.019f),p+up(.351f),.094f,pine,9,.156f);
        pin(p+up(.348f),p+up(.471f),.098f,honey,9,.064f);
    }
    void hearth(V b,float width){
        box(b+V(0,h*.5f,.312f),width,h,.593f,brick);
        box(b+V(0,.607f,-.041f),width*.689f,1.214f,.142f,tar);
        box(b+up(.096f),width+.238f,.192f,1.095f,slab);
        for(float t:{-1.f,1.f})box(b+V(t*width*.392f,.701f,-.164f),width*.196f,1.146f,.418f,limestone);
        box(b+V(0,1.271f,-.114f),width+.246f,.192f,.793f,frameWood);
        for(int i=-1;i<=1;i++)pin(b+V(-.451f,.283f,.174f*i-.293f),b+V(.451f,.314f,.174f*i-.293f),.082f,oak,7);
        for(int j=0;j<3;j++){
            V q=b+V(.342f*(j-1),1.374f,-.242f);
            pin(q,q+up(.253f),.122f,j==0?pine:celadon,9,.153f);
            pin(q+up(.254f),q+up(.327f),.113f,honey,9,.06f);
        }
    }
    V readingPot()const{return V(-w+.983f,0,8.294f)+up(.837f)+V(-.331f,0,.387f);}
    void cottage(){
        float x=-w*.392f;
        meal({x,0,4.627f},w*.527f,key==0?4:2,key);
        pendant({x,h-.818f,4.632f},.814f);
        hearth({-w*.49f,0,d-.954f},2.168f);
        tableTop({w*.386f,0,d-1.176f},2.137f,.976f,.921f);
        V board(w*.386f,.924f,d-1.176f);
        box(board+up(.023f),1.124f,.046f,.592f,honey);
        for(int i=-1;i<=1;i++){
            V bun=board+V(.317f*i,.047f,.031f*i);
            pin(bun,bun+up(.097f),.142f,Paint(0xd88944),9,.119f);
            pin(bun+up(.096f),bun+up(.128f),.12f,Paint(0xe39944),9,.067f);
        }
        for(int i=0;i<2;i++){
            V p(w*.386f,1.583f+i*.498f,d-.542f);
            box(p,2.339f,.094f,.521f,frameWood);
            for(int j=0;j<5;j++){
                V b=p+V((j-2)*.391f,.05f,0);
                if(i==0||j%2)teaAt(b,j%2?milk:celadon);
                else{
                    pin(b,b+up(.292f),.129f,celadon,9,.15f);
                    pin(b+up(.29f),b+up(.346f),.152f,honey,9,.11f);
                }
            }
        }
        box({x,.012f,4.627f},w*.527f+.47f,.024f,2.716f,forget);
        for(float t:{-1.f,1.f})box({x,.026f,4.627f+t*1.278f},w*.527f+.366f,.01f,.047f,strawGold);
        chest({w*.387f,0,d-2.347f},1.122f,.604f,.629f);
        // Handed-down work at the sunny window, different on each side of the lane.
        V p(-w+.983f,0,8.294f);
        tableTop(p,1.326f,1.566f,.837f);
        p=p+up(.837f);
        if(!key){
            box(p+up(.023f),.894f,.046f,1.319f,forget);
            box(p+V(.079f,.02f,-.718f),.733f,.029f,.158f,forget);
            box(p+V(.079f,-.131f,-.788f),.733f,.352f,.031f,forget);
            patch(p+V(.127f,-.153f,-.812f),rose);
            for(int i=0;i<3;i++)shuttle(p+V(i*.275f-.277f,.046f,.184f),fabric(i));
            shuttle(p+V(-.153f,.046f,-.284f),rose);
        }else if(key==1){
            volume(p+V(.176f,0,.294f),ivy);teaAt(p-along(.425f),milk);
            flowers(readingPot(),.233f,4);
        }else if(key==2){
            clothRiver({x,h+.741f,2.228f},true);
            tableTop({x,h,2.228f},2.317f,.893f,.741f);
            skiff(p,false);
        }else if(key%3==1){
            volume(p+along(.32f),paintwork());teaAt(p-along(.39f),milk);
        }else{
            for(int j=0;j<2+key%3;j++)
                box(p+V(.08f,.033f+j*.067f,.238f),.86f,.066f,.68f,fabric(j));
            shuttle(p-along(.46f),paintwork());
        }
        pendant({-w+1.119f,h-.764f,8.283f},.758f);
        cot({-w+1.37f,h,d-2.05f},fabric(0),false,0);
        cot({-w+3.128f,h,d-2.05f},fabric(1),key==0,1);
        bookshelf({w*.567f,h,d-.575f},1.684f,4,key);
        box({-w+1.373f,h+.019f,d-4.428f},1.665f,.038f,1.162f,rose);
        if(key!=2){
            tableTop({x,h,2.054f},1.97f,.896f,.734f);
            volume({x,h+.736f,2.054f},berry);
            stool({x,h,2.912f});
        }
        pendant({-w+1.051f,2*h-.949f,d-4.512f},.95f);
    }
    void tenement(){
        // A shared landing, four actual thresholds and four independent households.
        for(int floor=0;floor<=1;floor++)for(float t:{-1.f,1.f}){
            float y=h*floor,x=t*1.99f,mid=(w+1.99f)*.5f*t;
            int id=floor*2+(t>0);
            Paint c=fabric(id);
            box({x,y+h*.5f,.525f},.157f,h,1.05f,vellumWall);
            box({x,y+h*.5f,(2.65f+d)*.5f},.157f,h,d-2.65f,vellumWall);
            box({x,y+.346f,(2.65f+d)*.5f},.197f,.692f,d-2.65f,paintwork());
            box({x,y+.701f,(2.65f+d)*.5f},.218f,.079f,d-2.65f,honey);
            box({x,y+h-.466f,1.85f},.158f,.932f,1.607f,c);
            for(float z:{1.067f,2.633f})box({x,y+1.201f,z},.241f,2.402f,.103f,frameWood);
            V leaf(x+t*.737f,y+1.146f,2.598f);
            box(leaf,1.48f,2.292f,.093f,paintwork());
            box(leaf+V(.574f*t,0,-.083f),.092f,.17f,.087f,brass);
            V mat(x-.469f*t,y+.012f,1.839f);
            box(mat,.709f,.024f,1.136f,c);
            box(mat+up(.015f),.547f,.012f,.993f,hemp);
            // Passage beside the table, a curtain at the bed, light to mend by.
            meal({mid+.466f*t,y,5.036f},1.766f,2+(id%2)*2,id);
            pendant({mid+t*.466f,y+h-.983f,5.021f},.983f);
            V bed(t*(w-1.406f),y,d-1.824f);
            cot(bed,c,false,id);
            V screen=bed+V(0,0,-1.796f);
            beam(screen+V(-1.092f,2.342f,0),screen+V(1.092f,2.342f,0),.076f,honey);
            for(float r:{-1.f,1.f})pin(screen+side(r*1.052f),screen+V(r*1.052f,2.344f,0),.04f,bronze);
            for(int j=0;j<8;j++)box(screen+V(t*(.94f-j*.127f),1.236f,.035f*(j%2)),.134f,2.139f,.051f,j%2?c:c*.78f);
            chest({t*2.728f,y,d-1.021f},.986f,.534f,.554f);
            V desk(t*2.69f,y,d-2.663f);
            tableTop(desk,1.046f,.687f,.891f);
            // One flue on each side of the landing serves the two levels.
            V stove(t*2.397f,y,6.741f);
            box(stove+up(.375f),.584f,.75f,.761f,iron);
            box(stove+up(.796f),.664f,.092f,.829f,bronze);
            pin(stove+V(0,.819f,.241f),stove+V(0,h,.241f),.116f,iron,9);
            V pot=stove+V(0,.843f,-.144f);
            pin(pot,pot+up(.27f),.193f,copper,10,.206f);
            pin(pot+up(.27f),pot+up(.333f),.218f,bronze,10,.114f);
            pin(pot+up(.33f),pot+up(.406f),.045f,honey,8);
            box(stove+V(0,.384f,-.395f),.428f,.319f,.063f,bronze);
            box(stove+V(0,.419f,-.441f),.213f,.044f,.039f,honey);
            if(id==0)shuttle(desk+up(.891f),mint);
            if(id==1)skiff(desk+up(.891f),false);
            if(id==2)volume(desk+up(.891f),berry);
            if(id==3)teaAt(desk+up(.891f),milk);
        }
        for(int floor=0;floor<=1;floor++){
            pendant({0,h*(floor+1)-.784f,1.668f},.79f);
            box({0,floor*h+1.62f,d-.321f},2.741f,1.498f,.096f,frameWood);
            for(int j=0;j<6;j++){
                V p(.391f*(j-2.5f),floor*h+1.682f+.137f*sinf(j*7.f),d-.388f);
                box(p,.335f,.576f,.022f,milk);
                box(p+V(.082f,.203f,-.017f),.078f,.073f,.028f,fabric(j));
            }
        }
    }
    void harp(V p){
        pin(p,p+up(.136f),.677f,frameWood,12);
        pin(p+up(.136f),p+up(.181f),.568f,brass,12);
        V root=p+V(-.482f,.178f,0),neck=p+V(-.482f,2.12f,0);
        pin(root,neck,.069f,brass,10,.116f);
        beam(root,p+V(.369f,.176f,0),.122f,honey);
        auto crest=[&](float u){return neck+V(1.257f*u,-.763f*u-.166f*sinf(tau*u),0);};
        for(int j=0;j<18;j++)beam(crest(j/18.f),crest((j+1)/18.f),.123f,honey);
        beam(p+V(-.188f,.221f,0),crest(1),.162f,honey);
        for(int j=0;j<16;j++){
            float u=(j+1)/18.f;
            beam(crest(u),p+V(-.482f+1.257f*u,.212f+fmaxf(0,u-.23f)*1.491f,0),.015f,j%3?sun:rose);
        }
        pin(neck,neck+up(.176f),.122f,bronze,10,.048f);
        stool(p+V(-1.076f,0,.268f));
    }
    void salon(){
        float z=(house->start()+house->end())*.5f;
        box({0,.009f,z},6.606f,.018f,7.471f,berry);
        box({0,.024f,z},6.287f,.012f,7.179f,wine);
        for(float t:{-1.f,1.f}){
            box({3.034f*t,.037f,z},.041f,.014f,6.961f,strawGold);
            box({0,.037f,z+t*3.471f},6.105f,.014f,.042f,strawGold);
            for(float u:{-1.f,1.f}){
                V p(t*3.813f,0,z+u*(house->end()-house->start())*.5f);
                pin(p,p+up(h-.194f),.166f,limestone,10);
                for(float y:{0.f,h-.564f})pin(p+up(y),p+up(y+.361f),.299f,slab,9);
                beam(p+up(h-1.311f),p+V(-t*1.381f,h-.224f,0),.196f,frameWood);
            }
            settle({t*2.273f,.034f,z-.873f},1.546f,malachite);
            settle({t*2.273f,.034f,z-2.093f},1.546f,malachite);
            bookshelf({t*3.811f,0,d-.608f},3.611f,6,t<0?1:2);
            pendant({t*3.124f,h-.983f,2.472f},.97f);
            pendant({t*4.976f,2*h-.957f,z},.939f);
            for(float a:{.536f,h+.536f}){
                V b(t*5.152f,a, .258f);
                for(float r:{-1.f,1.f}){
                    V q=b+side(r*1.095f);
                    for(int i=0;i<5;i++)box(q+V(.134f*r*i,1.472f,.086f*(i%2)),.169f,2.944f,.136f,i%2?wine:rose);
                    box(q+V(.291f*r,.927f,.152f),.788f,.168f,.195f,strawGold);
                }
            }
        }
        V hub(0,h+.961f,z);
        pin(hub,{0,2*h,z},.043f,bronze,8);
        halo(hub,side(),along(),1.462f,.076f,brass,24);
        halo(hub+up(.292f),side(),along(),1.181f,.048f,honey,24);
        for(int i=0;i<12;i++){
            V a=disk(tau*i/12),p=hub+a*1.457f;
            if(i%2==0)beam(p,hub+up(1.581f),.036f,brass);
            beam(p,hub+a*1.181f+up(.292f),.042f,brass);
            pendant(p-up(.421f),.421f);
        }
        for(float s:{-.483f,.483f})halo(hub-up(.503f),up(),side()*cosf(s)+along()*s,.601f,.037f,brass,24);
        pin(hub-up(.839f),hub,.145f,lampGlass,12);
        harp({0,.031f,z+1.357f});
        hearth({0,0,d-.966f},3.445f);
        V o(0,2.712f,d-1.018f);
        pin(o,o-along(.117f),.849f,lapis,22);
        ring(o-along(.152f),.831f,.05f,brass,24);star(o-along(.161f),.581f,sun);
        meal({-w+2.242f,0,z},2.653f,4,2);
        cot({-w+1.82f,h,d-1.868f},mint,false,0);
        cot({-w+3.261f,h,d-1.868f},mint,false,1);
        bookshelf({-w+1.121f,h,4.226f},1.037f,4,2);
        V b(-w+2.293f,h,z);
        tableTop(b,2.143f,1.171f,.825f);records(b+up(.825f),2);
        stool(b-along(1.143f));
        box({-w+1.726f,h+1.416f,d-3.797f},2.857f,2.832f,.165f,frameWood);
    }
    void orient(const housing::House& r){
        house=&r;a.o=r.room({});a.x=r.x;a.z=r.z;w=r.half;d=r.depth;h=r.storey();
    }
    void furnish(){
        if(manor())salon();else if(flats())tenement();else cottage();
    }
    #include "weavers_yards.hpp"
    void facade(const housing::Recipe& rule,int layer){
        bool mid=layer==housing::Joinery;
        for(auto& p:rule.windows)
            daylight(p.sill,p.axis,p.width,p.height,p.panes,mid?Transoms:Muntins);
        for(auto& p:rule.roses)tracery(p.centre,p.radius,mid,!mid);
        for(auto& p:rule.rails)balusters(p.l,p.r,p.divisions,p.height,mid?Spacing:Infill);
        if(mid){
            for(auto p:rule.shutters)ties(p);
        }else{
            if(flats())linenLine(true);
            yards(true);
        }
    }
    // Replay in an isolated block. The old seed reproduces the indoor
    // planter, but its moving cards are already part of the permanent city.
    static void replay(const Mesh& scene,int id,std::vector<Tri>& result){
        const auto& rule=static_cast<const Block&>(scene).dwellings.at(id%housing::n);
        Block local;
        local.tris.reserve(scene.roomIndex.at(id).faceCount()+16);
        Housing draw(local);
        draw.key=id%housing::n;draw.orient(rule.house);
        if(id>=housing::n)draw.facade(rule,id/housing::n);
        else for(auto& f:rule.blooms)draw.bloom(f.base,f.radius,f.palette);
        const size_t inside=local.tris.size();
        local.seed=rule.seed;
        if(id<housing::n)draw.furnish();
        size_t write=0;
        for(size_t j=0;j<local.tris.size();++j){
            auto& t=local.tris[j];auto& kind=t.mat.mode;
            if(kind>=Card)continue;
            int owner=j<inside&&rule.house.annex>=0?rule.house.annex:rule.house.address;
            if(structural(kind)||kind==Glass)kind=withHouse(owner,kind);
            if(write!=j)local.tris[write]=t;
            ++write;
        }
        local.tris.resize(write);
        result.swap(local.tris);
    }
    void build(){
        size_t from=m.tris.size();auto old=m.seed;
        m.dwellings.resize(housing::n);
        for(key=0;key<housing::n;key++){
            auto& r=housing::homes[key];orient(r);
            if(r.address<0)throw std::runtime_error("Missing dwelling address");
            auto& rule=m.dwellings[key];
            rule.house=r;exterior=&rule;
            size_t first=m.tris.size();
            shell();porchHouse();flight();lane();
            yards(false);
            if(!m.splitRooms)yards(true);
            exterior=nullptr;rule.seed=m.seed;
            if(m.splitRooms&&!m.fromCatalogue()){
                for(auto level:{housing::Joinery,housing::Fittings}){
                    size_t start=m.tris.size();
                    facade(rule,level);
                    m.roomSpans.push_back({start,m.tris.size(),housing::page(key,level)});
                }
            }
            if(r.annex>=0){m.assignLot(first,r.annex);first=m.tris.size();}
            if(m.fromCatalogue()){
                // Only moving foliage belongs to the global simulation.
                // It consumes the very same random draws as a full build.
                if(key==1)potLeaves(readingPot(),.233f);
                if(first<m.tris.size())m.assignLot(first,r.address);
                else m.frontage.push_back({first,first,r.address}); // exclusively in the room
                ++r.built;continue;
            }
            size_t inside=m.tris.size(),outer=m.roomSpans.size();
            furnish();
            // Interior pots also call flowers(). Collect them only once.
            // Registered plant cards keep their immutable global indices.
            m.roomSpans.resize(outer);
            for(size_t j=inside;j<=m.tris.size();j++){
                if(j<m.tris.size()&&m.tris[j].mat.mode<Card)continue;
                if(j>inside)m.roomSpans.push_back({inside,j,key});
                inside=j+1;
            }
            m.assignLot(first,r.address);
            ++r.built;
        }
        m.seed=old;
        printf("HOUSING %d buildings, %zu triangles\n",housing::n,m.tris.size()-from);
    }
};
