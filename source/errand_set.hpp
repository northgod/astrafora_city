// Inside Block. Same scarred bentwood carrier at each handover. Separate
// visibility spans avoid a city-wide swept BVH for a 42 cm prop.
struct BreakfastRun : Mews {
    explicit BreakfastRun(Block& town):Mews(town){}
    const Paint redTin{0xad3121,Wood}, enamel{0x1686a2,Plain}, shell{0xffedc6,Plain},
        corkWood{0xedbe77,Wood}, signalRed{0xff4823,Plain}, wick{0xffba39,Fabric};
    void station(errand::Place s,V local){
        a.o=errand::point(s,local);
        if(s==errand::Mill||s==errand::Wharf){a.x=intake::D;a.z=intake::L;}
        else if(s==errand::Shop){a.x=-northgate::Z;a.z=northgate::X;}
        else{a.x=northgate::X;a.z=northgate::Z;}
    }
    template<class F>void piece(int id,F draw){show(id,draw,errand::propertyTag);}
    // The blue band belongs to the workshop. Only the keeper paints the
    // waterline and the red tip. The line passes through the upper eyelet.
    void floatBody(V p,V axis,bool marked){
        auto part=[&](float lo,float hi,float u,float v,Paint c){
            pin(p+axis*lo,p+axis*hi,u,c,10,v);
        };
        part(-.149f,-.082f,.009f,.012f,oak);
        part(-.082f,-.019f,.012f,.046f,corkWood);
        part(-.019f,.041f,.046f,.053f,enamel);
        part(.041f,.059f,.053f,.053f,marked?shell:corkWood);
        part(.059f,.103f,.053f,.019f,marked?signalRed:corkWood);
        part(.103f,.143f,.019f,.012f,marked?signalRed:corkWood);
        part(.143f,.159f,.012f,.011f,shell);
        part(.159f,.177f,.011f,.011f,marked?signalRed:corkWood);
        part(.177f,.189f,.011f,.004f,marked?signalRed:corkWood);
        if(marked)part(-.117f,-.083f,.016f,.016f,brass);
    }
    void carrier(bool serving,bool empty){
        auto layer=[&](float y,float h,float r,Paint paint,float top){
            pin(up(y),up(y+h),r,paint,16,top);
        };
        layer(0,.021f,.16f,oak,.178f);
        layer(.019f,.245f,.177f,redTin,.204f);
        layer(.034f,.022f,.183f,brass,.186f);
        layer(.214f,.029f,.204f,brass,.207f);
        layer(.259f,.014f,.206f,shell,.206f);
        // The little wheel on the catch is echoed by the stool on the quay.
        V catchAt(0,.139f,-.196f);
        pin(catchAt,catchAt-along(.021f),.071f,tealDoor,12);
        halo(catchAt-along(.023f),side(),up(),.056f,.009f,brass,12);
        for(int k=0;k<4;k++){
            V d=V(cosf(pi*k/4),sinf(pi*k/4),0)*.056f;
            pin(catchAt-d-along(.024f),catchAt+d-along(.024f),.005f,shell,5);
        }
        for(float s:{-1.f,1.f}){
            pin(side(.18f*s)+up(.226f),side(.228f*s)+up(.226f),.027f,brass,9);
            box({s*.169f,.141f,-.086f},.021f,.165f,.049f,frameWood);
        }
        for(int i=0;i<5;i++){
            V spot(-.076f+.008f*i,.073f+.007f*i,-.169f-.004f*i);
            pin(spot,spot+V(.024f,.002f,-.01f),.0028f,honey,4);
        }
        // A bail that folds away from the spoon when the lid is off.
        V dir=serving?along():up(),pivot=up(.226f);
        for(float s:{-1.f,1.f}){
            V q=pivot+side(.217f*s),end=q+dir*.202f;
            pin(q,end,.014f,iron);
            pin(end,pivot+side(.116f*s)+dir*.316f,.014f,iron);
        }
        V grip=pivot+dir*.316f;
        pin(grip-side(.128f),grip+side(.128f),.026f,honey,10);
        pin(grip-side(.065f),grip+side(.074f),.027f,plank,10);
        if(serving){
            layer(.273f,.002f,.187f,Paint(0xb85917),.187f);
            for(int j=0;j<11;j++){
                float t=j*2.4f,r=.037f*sqrtf(float(j+1));
                box({r*cosf(t),.275f,r*sinf(t)},.028f+.007f*(j%2),.012f,.023f,j%4==0?leafGreen:j%4==1?butter:oat);
            }
            pin({.036f,.268f,0},{.212f,.478f,.051f},.012f,plank);
            V lid(-.409f,.018f,-.036f);
            pin(lid-up(.017f),lid+up(.014f),.203f,tealDoor,16);
            halo(lid+up(.013f),side(),along(),.196f,.01f,brass,16);
            roundel(lid+up(.078f),{.134f,.072f,.117f},honey,10);
            for(int j=-1;j<=1;j++)beam(lid+V(j*.054f-.023f,.137f,-.061f),lid+V(j*.054f+.023f,.137f,.052f),.012f,oat);
        }else{
            layer(.271f,.024f,.213f,tealDoor,.213f);
            layer(.292f,.016f,.207f,green,.144f);
            layer(.307f,.018f,.045f,brass,.037f);
            if(!empty){
                // A napkin and loaf under the strap. Nothing balanced on top
                // during the ride back from the river.
                box({.058f,.347f,.022f},.203f,.054f,.244f,wick);
                pin({.051f,.35f,-.098f},{.047f,.349f,.111f},.074f,oat,9,.064f);
                box({.044f,.422f,-.022f},.17f,.019f,.047f,sail);
                box({.076f,.342f,-.129f},.055f,.163f,.012f,sail);
            }
        }
    }
    void meal(int id,int dry,bool done=false){
        bool served=id==errand::Breakfast;
        piece(id,[&]{carrier(served,done);});
        if(dry<0)return;
        auto pocket=[&](bool painted){
            if(served){
                floatBody({-.039f,.057f,-.266f},side(),painted);
                return;
            }
            // A shallow cradle under the napkin cord keeps the cork from
            // rolling off the lid at the turns behind the wholesalers.
            V centre(-.113f,.374f,.009f);
            floatBody(centre,along(-1),painted);
            for(float s:{-1.f,1.f}){
                V pad=centre+V(s*.034f,-.062f,-.031f);
                box(pad,.025f,.049f,.11f,honey);
                pin(centre+V(s*.054f,-.049f,-.016f),centre+V(s*.047f,.028f,-.016f),.007f,rope,5);
                pin(centre+V(s*.047f,.028f,-.016f),centre+V(0,.057f,-.016f),.007f,rope,5);
            }
        };
        piece(dry,[&]{pocket(done);});
        if(served)piece(errand::Marked,[&]{pocket(true);});
    }
    void stool(){
        // An offcut from a wheel rim and three splayed spokes, held by a hoop.
        for(int i=0;i<3;i++){
            float t=i*tau/3+.39f;
            V d(cosf(t),0,sinf(t));
            pin(d*.249f,d*.164f+up(.417f),.037f,honey,9,.046f);
            pin(d*.249f,d*.24f+up(.047f),.039f,tealDoor,9);
        }
        halo(up(.185f),side(),along(),.209f,.021f,brass,14);
        pin(up(.399f),up(.445f),.261f,oak,16);
        pin(up(.444f),up(.473f),.272f,enamel,16);
        pin(up(.473f),up(.486f),.253f,honey,16);
        halo(up(.487f),side(),along(),.183f,.012f,tealDoor,18);
        for(int j=0;j<8;j++){
            V d(cosf(tau*j/8),0,sinf(tau*j/8));
            pin(up(.486f),up(.486f)+d*.181f,.009f,tealDoor,6);
            pin(up(.485f)+d*.231f,up(.49f)+d*.231f,.011f,brass,7);
        }
        pin(up(.486f),up(.498f),.043f,brass,10);
    }
    void invitation(){
        using namespace angling;
        V start(13.39f,deck+.564f,12.558f),end(14.12f,2.205f,8.89f);
        auto rod=[&](float t){return mix(start,end,t)+up(.48f*t*(1-t));};
        piece(errand::Lesson,[&]{
            for(int i=0;i<13;i++){
                float t=i/13.f,q=(i+1)/13.f;
                pin(rod(t),rod(q),.026f-.017f*t,i<3?tealDoor:honey,7,.026f-.017f*q);
                if(i%3==2)pin(rod(q-.014f),rod(q),.03f-.017f*q,redTin,7);
            }
            for(float t:{.018f,.32f}){
                V p=rod(t);
                pin({p.x,deck,p.z},p-up(.078f),.031f,oak);
                for(float s:{-1.f,1.f})pin(p-up(.133f),p+V(.072f*s,.027f,0),.017f,brass);
            }
            V reel=rod(.125f)-up(.074f);
            pin(reel-side(.057f),reel+side(.057f),.064f,rope,11);
            for(float s:{-1.f,1.f})pin(reel+side(s*.051f),reel+side(s*.067f),.083f,brass,11);
        });
        Cast c=Cast::Apprentice;
        for(int i=0;i<=sections;++i){
            size_t from=m.tris.size();
            V p=i?rest(i-1,c):bob(0,0,c);
            if(i)m.rod(p,rest(i,c),.0017f,shell,5);
            else floatBody({14.63f,p.y,8.31f},up(),true);
            m.hands.push_back({from,m.tris.size(),p,up(),float(i),1,0,guestTackle,false,travel});
        }
    }
    void build(){
        using namespace errand;
        auto first=m.triangleCount();
        // Counter extension above the empty end panel, clear of the bread.
        station(errand::Kitchen,{3.301f,1.874f,5.317f});
        box({-.083f,.019f,0},.714f,.037f,.697f,plank);
        for(float z:{-.224f,.224f}){
            beam({-.394f,-.311f,z},{.153f,-.021f,z},.059f,iron);
            box({-.117f,-.016f,z},.622f,.057f,.056f,brass);
        }
        a.o+=up(.038f);
        meal(Ready,Packed);meal(Returned,-1,true);
        station(errand::Cart,{-.16f,1.299f,-2.191f});
        box(up(.032f),.648f,.068f,.55f,oak);
        for(float s:{-1.f,1.f}){
            box({.297f*s,.127f,0},.047f,.154f,.551f,plank);
            beam({.222f*s,.003f,-.224f},{.222f*s,-.222f,-.056f},.046f,iron);
        }
        a.o+=up(.067f);meal(Loaded,OnWagon);
        // The empty sixth space on the miller's two-wheel sack cart.
        station(errand::Mill,{20.735f,5.21f,-9.887f});meal(AtMill,AtSacks);
        // On the keeper's chest. Keep food off the measuring book.
        station(Wharf,{15.031f,angling::deck+.61f,12.527f});
        meal(Breakfast,Unwrapped);
        station(errand::Shop,{1.026f,1.444f,1.493f});
        meal(Back,Answer,true);
        piece(Blank,[&]{
            box(up(.034f),.517f,.068f,.221f,honey);
            floatBody({0,.123f,0},side(),false);
            for(int i=0;i<7;++i){
                V p(-.237f+.068f*i,.011f,-.164f-.018f*(i%4));
                pin(p,p+V(.077f,.002f,.025f-.011f*i),.01f,corkWood,4,.002f);
            }
        });
        piece(Built,[&]{stool();});
        piece(Kept,[&]{
            box({.354f,.036f,-.215f},.16f,.072f,.159f,tealDoor);
            floatBody({.354f,.195f,-.215f},up(),true);
        });
        station(Wharf,{13.838f,angling::deck,12.598f});
        piece(Lesson,[&]{stool();});
        station(Wharf,{});invitation();
        printf("ERRAND %zu triangles, 5 stops on the mill run\n",m.triangleCount()-first);
    }
};
