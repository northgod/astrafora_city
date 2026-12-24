// Three independent addresses on the hill and by the bridge.
// Shelves, sash windows and turned brass share the craftsmen of the book court.
struct Care : BookCourt {
    Care(Block& town):BookCourt(town){}
    const Paint milk{0xf4e8d1,Fabric}, rose{0xb75555,Fabric}, mint{0x467e76,Fabric},
        forget{0x5474a7,Fabric}, faded{0xcbb793,Fabric}, strawGold{0xebaf50,Fabric},
        scrub{0xa7d4c5,Wall}, skyBlue{0x345e89,Wood}, berry{0x963e35,Wood},
        limeStone{0xe9d7b8,Stone}, hemp{0xb48a58,Fabric}, sun{0xffdb82,Gilt},
        stoneBlue{0x334453,Stone}, linenWhite{0xfff8eb,Fabric}, sea{0x64e2d5,Bulb};
    bool home()const{return site==care::Home;}
    bool watch()const{return site==care::Watch;}
    Paint stain()const{return watch()?berry:home()?malachite:skyBlue;}
    template<class F>void shiftAt(int k,F draw){
        if(m.staticExport){if(care::visible(k,12.4f))draw();}
        else show(k,draw,care::shiftTag);
    }
    void helper(V p,V dir,int cloth,meridian::noon::Activity act,int k){
        if(m.staticExport)return;
        V q=a.w(p),f=unit(a.x*dir.x+a.z*dir.z);
        meridian::noon::Resident person{meridian::local(q),{dot(f,E),0,dot(f,N)},1.681f,cloth,act,-1};
        show(k,[&]{meridian::Close<Block>{m}.person(person,true);},care::staffTag);
        m.hands.back().hub=q;
    }
    // A patch with three stitched edges and one gold cross-stitch.
    void patch(V q,Paint c,float s=1){
        box(q,.217f*s,.175f*s,.012f,c);
        for(float t:{-1.f,1.f}){
            beam(q+V(-.052f*s,.051f*t*s,-.009f),q+V(.052f*s,-.051f*t*s,-.009f),.016f*s,strawGold);
            for(int j=-1;j<=1;j++)
                box(q+V(.084f*s*t,j*.049f*s,-.009f),.008f*s,.026f*s,.007f,milk);
        }
    }
    void ramp(){
        const auto& s=care::sites[site];
        float w=s.half,d=s.depth,e=s.edge;
        box({0,-2.06f,(d+care::lip)*.5f},w*2+.34f,3.98f,d-care::lip+.16f,stoneBlue);
        box({0,-.066f,care::lip*.5f},w*2+.42f,.132f,-care::lip,slab);
        box({0,-.055f,d*.5f},w*2+.313f,.11f,d,home()?plank:watch()?scree:limestone);
        box({0,-.235f,care::lip-.106f},2*w+.419f,.147f,.151f,limestone);
        auto pt=[&](float x,float z){return V(x,care::approach(site,x,z).y-a.o.y,z);};
        for(int j=0;j<12;j++){
            auto row=[&](float x,int k){return pt(x,care::toe+(care::lip-care::toe)*k/12.f);};
            V l=row(-e,j),r=row(e,j),u=row(-e,j+1),v=row(e,j+1);
            quad(l,u,v,r,j==8?slab*.94f:slab);
            for(float t:{-1.f,1.f}){
                V p=t<0?l:r,q=t<0?u:v;
                quad(p,q,q-up(2.06f),p-up(2.06f),stoneBlue);
                beam(p,q,.114f,bone);
                if(!watch()){
                    if(j%3==0)pin(p,p+up(.907f),.042f,bronze);
                    if(j==11)pin(q,q+up(.907f),.042f,bronze);
                    pin(p+up(.903f),q+up(.903f),.056f,honey);
                }
                for(int k=0;k<(watch()?2:1);k++){
                    float x=(watch()?2.58f+(k?-.717f:.717f):.595f)*t;
                    V b=row(x,j)+up(.007f),c=row(x,j+1)+up(.007f);
                    quad(b-side(.072f),c-side(.089f),c+side(.075f),b+side(.084f),slab*.84f);
                }
            }
        }
        for(float t:{-1.f,1.f}){
            float x=t*(w-.9f);
            V b(x,0,-.867f);
            if(!watch()){
                pin(b,b+up(.671f),.298f,home()?rust:celadon,10,.435f);
                pin(b+up(.642f),b+up(.725f),.469f,home()?honey:skyBlue,10);
                m.leaves(a.w(b+up(.781f)),{.508f,.339f,.441f},35,5);
                for(int k=0;k<7;k++)box(b+V(.314f*sinf(k*2.019f),1.01f,.304f*cosf(k*2.019f)),.118f,.088f,.139f,k%2?rose:milk);
            }
            box({x*.656f,.016f,-.851f},.884f,.024f,1.528f,slab*.923f);
        }
    }
    // Wait alongside the ramp. Bench seats face the door and remain clear of
    // the stretcher line. Each footing uses the street level under that tree.
    void shade(){
        for(float t:{-1.f,1.f}){
            V q=on(a.w({t*8.68f,0,t>0?-9.417f:-7.726f}));
            V b(t*8.68f,q.y-a.o.y,t>0?-9.417f:-7.726f);
            box(b-up(.122f),2.46f,.919f,2.032f,stoneBlue);
            box(b+up(.36f),2.628f,.17f,2.16f,limestone);
            box(b+up(.454f),2.242f,.051f,1.845f,soot);
            m.treeAt(q+up(.475f),t>0?7.216f:6.171f);
            m.leaves(q+up(.514f),{1.071f,.364f,.831f},44,4);
            V bench=b+V(0,.473f,1.376f);
            for(float k:{-1.f,1.f}){
                box(bench+along(k*.132f),2.53f,.112f,.248f,honey);
                box(bench+V(k*.923f,-.426f,0),.177f,.813f,.415f,frameWood);
                box(bench+V(k*.923f,.192f,-.213f),.143f,.529f,.123f,stain());
            }
            box(bench+V(0,.379f,-.19f),2.532f,.238f,.09f,stain());
            box(bench+V(.381f,.499f,-.188f),.669f,.018f,.097f,honey);
        }
    }
    // One civic emblem per service, shared by the main gable and its outbuildings.
    // Smaller plaques keep the same silhouette with shallower relief.
    void crest(V c,float r){
        const float relief=fminf(1.f,r/.94f);
        pin(c+along(.19f*relief),c,r,stain(),24);
        ring(c-along(.019f*relief),r*.946f,r*.074f,brass,28);
        c=c-along(.064f*relief);
        if(watch()){
            for(float t:{-1.f,1.f})
                beam(c+V(t*.273f*r,.384f*r,0),c+V(t*.463f*r,-.293f*r,0),.103f*relief,sun);
            pin(c+up(.442f*r),c-up(.289f*r),.241f*r,sun,10,.472f*r);
            pin(c-up(.277f*r),c-up(.38f*r),.54f*r,stamped,12);
            pin(c-up(.37f*r),c-up(.5f*r),.117f*r,brass);
        }else if(home()){
            for(float t:{-1.f,1.f}){
                V l=c+V(0,.25f*r,-.069f*relief),u=l+side(.584f*t*r);
                tri(l,u,c+V(.532f*t*r,.613f*r,0),milk);
                beam(c-up(.52f*r),u,.059f*relief,sun);
            }
            star(c-along(.121f*relief),.421f*r,stamped);
        }else{
            star(c,.52f*r,milk);
            for(float t:{-1.f,1.f}){
                V p=c-up(.573f*r);
                for(int j=1;j<=8;j++){
                    float u=j*.123f;
                    V q=c+V(sinf(2.52f*u)*t*.658f*r,(u-.558f)*r,0);
                    beam(p,q,.039f*relief,brass);
                    if(j%2==1)tri(q,q+V(t*.031f,.28f,0)*relief,q+V(t*.152f,.185f,0)*relief,milk);
                    p=q;
                }
            }
        }
    }
    void roof(float w,float d,Paint wall){
        float e=5.62f,h=watch()?9.037f:home()?10.457f:8.544f;
        Paint tile=home()?redRoof:watch()?slate:blueSlate;
        for(float t:{-1.f,1.f}){
            V ridge(0,h,-.774f),end(t*(w+.706f),e-.706f*(h-e)/w,-.774f);
            V run=along(d+1.555f);
            quad(end,ridge,ridge+run,end+run,tile);
            beam(end,end+run,.257f,verdigris);
            for(float z:{0.f,d}){
                float front=z==0?-.797f:d+.797f;
                tri({0,e,z},{t*w,e,z},{0,h,z},wall);
                beam({0,h,front},{end.x,end.y,front},.351f,stain());
                beam({0,h+.156f,front},{end.x,end.y+.156f,front},.082f,brass);
                for(int j=1;j<=4;j++){
                    float x=t*j*w/5,y=(h-e)*(1.f-j*.2f);
                    box({x,e+y*.5f,z},.183f,y,.412f,stain());
                }
            }
            for(float z:{.276f,d/3,d*2/3,d-.241f}){
                V q(t*(w-.241f),5.293f,z);
                beam(q,{0,h-.118f,z},.302f,frameWood);
                beam(q,{0,5.293f,z},.281f,honey);
                beam(q-up(1.914f),q-side(t*2.143f),.224f,frameWood);
                pin({0,5.31f,z},{0,h-.189f,z},.083f,frameWood);
            }
            // Downpipe follows the eave to a worn collector at the plinth.
            V foot(t*(w+.257f),0,-.325f);
            pin(foot,foot+up(4.987f),.081f,verdigris);
            pin(foot+up(4.987f),end+along(.45f),.094f,verdigris);
            for(float y:{.43f,1.374f,4.34f})pin(foot+up(y),foot+up(y+.113f),.107f,bronze);
            box(foot-up(.04f),.405f,.187f,.509f,basalt);
        }
        beam({0,h,-.959f},{0,h,d+.95f},.252f,verdigris);
        box({0,e-.072f,0},w*2+.404f,.296f,.468f,stain());
        box({0,e-.072f,d},w*2+.404f,.296f,.468f,frameWood);
        for(float z:{0.f,d})box({0,(h+e)/2,z},.237f,h-e,.432f,stain());
        if(home()){
            box({6.723f,6.483f,d-2.272f},1.284f,5.142f,1.263f,brick);
            for(float y:{8.69f,9.093f})box({6.723f,y,d-2.272f},1.587f,.186f,1.591f,bone);
        }
        crest({0,watch()?6.68f:6.409f,-.394f},watch()?.941f:1.17f);
    }
    void openings(float w,float d,Paint wall){
        float span=watch()?5.03f:1.88f;
        for(float t:{-1.f,1.f}){
            flank(w*t,d,5.62f,wall);
            V post(span*t,0,0);
            box(post+up(2.811f),.312f,5.622f,.604f,stain());
            box(post+up(.334f),.484f,.668f,.69f,stoneBlue);
            float x=(w+span)*.5f*t,l=w-span;
            box({x,.55f,0},l,1.1f,.339f,wall);
            box({x,.267f,-.023f},l,.534f,.439f,stoneBlue);
            box({x,4.865f,0},l,1.51f,.349f,wall);
            for(int k:{-1,1}){
                float u=x+k*l*.25f;
                sash({u,1.108f,0},side(),l*.5f-.457f,3.005f,home()?7:5);
                for(float v:{-1.f,1.f})box({u+v*(l*.25f-.116f),2.6f,0},.246f,3.103f,.343f,wall);
                box({u,1.088f,-.198f},l*.5f-.255f,.124f,.593f,limestone);
                if(home()){
                    const bool turn=care::hasBower()&&t>0&&k<0;
                    float center=u+(turn?.583f:0.f),length=l*.439f-(turn?1.166f:0.f);
                    box({center,1.166f,-.56f},length,.296f,.391f,malachite);
                    if(care::hasBower()){
                        // The leaf patches use world axes. Lay small tufts along
                        // the real sill so they cannot extend over the porch.
                        auto original=m.seed;
                        int n=turn?6:9;
                        for(int j=0;j<n;j++){
                            float x=center+length*((j+.5f)/n-.5f);
                            m.leaves(a.w({x,1.362f,-.536f}),{.174f,.165f,.147f},4,6);
                        }
                        // Keep the random stream of all other plantings intact.
                        m.seed=original;m.pick(7);m.oldSpray(31,6);
                    }else m.leaves(a.w({u,1.362f,-.536f}),{l*.195f,.19f,.187f},31,6);
                }
            }
            for(float k:{-1.f,0.f,1.f}){
                V b(x+k*(l*.5f-.209f),0,-.114f);
                box(b+up(2.82f),.188f,5.626f,.387f,stain());
                if(k!=0)beam(b+up(4.177f),b+V(-k*1.106f,5.409f,-.015f),.144f,stain());
            }
            box({x,4.115f,-.134f},l,.18f,.358f,stain());
            box({x,1.001f,d},l,2.002f,.334f,wall);
            sash({x,2.018f,d},side(),l-.486f,2.341f,8);
            box({x,4.99f,d},l,1.269f,.321f,wall);
            for(float u:{-1.f,1.f})box({x+u*(l*.5f-.121f),3.136f,d},.251f,2.454f,.318f,frameWood);
            if(!watch()){
                // Tuck the south post into the edge of the new porch rail.
                V b(t*2.24f,0,home()&&t>0&&care::hasBower()?-1.661f:-1.427f);
                box(b+up(1.838f),.232f,3.68f,.239f,stain());
                box(b+up(.265f),.381f,.53f,.381f,stoneBlue);
                beam(b+up(2.64f),b+V(-t*.933f,3.636f,0),.161f,honey);
                pendant(b+V(-t*.46f,2.836f,.474f),.914f);
            }
        }
        box({0,2.801f,d},span*2,5.609f,.332f,wall);
        if(watch()){
            box({0,2.42f,0},.338f,4.858f,.526f,stoneBlue);
            box({0,5.053f,0},10.14f,1.153f,.441f,wall);
            for(float t:{-1.f,1.f}){
                arch({t*2.566f,2.103f,-.213f},2.401f,wall,limeStone);
                for(int j=0;j<5;j++)box({t*(4.629f-.141f*j),1.386f,.187f},.112f,2.771f,.362f,berry);
                pendant({t*5.488f,3.04f,-.593f},1.1f);
                beam({5.417f*t,4.16f,-.24f},{5.488f*t,4.16f,-.68f},.1f,bronze);
            }
        }else{
            box({0,4.406f,0},span*2,2.429f,.338f,wall);
            box({0,3.611f,-.901f},5.92f,.201f,2.019f,stain());
            box({0,3.525f,-1.911f},5.999f,.141f,.103f,brass);
            auto openDoors=[&](){
                for(float t:{-1.f,1.f}){
                    box({1.973f*t,1.6f,1.086f},.168f,3.197f,1.811f,stain());
                    for(float y:{.634f,2.547f})box({1.973f*t,y,1.093f},.189f,.113f,1.798f,bronze);
                }
            };
            if(home())shiftAt(care::HomeOpen,openDoors);
            else openDoors();
            if(home())shiftAt(care::HomeNight,[&](){
                for(float t:{-1.f,1.f}){
                    box({t*.911f,1.632f,.012f},1.813f,3.264f,.162f,malachite);
                    ring({t*.228f,1.338f,-.131f},.097f,.022f,brass,10);
                }
            });
        }
    }
    void cot(V b,Paint cover,bool childBed,int k){
        float l=childBed?1.944f:2.232f,w=childBed?.98f:1.102f;
        for(float t:{-1.f,1.f})for(float u:{-1.f,1.f}){
            float h=u>0?1.112f:.726f;
            box(b+V(t*w*.488f,h*.5f,u*l*.49f),.083f,h,.083f,frameWood);
            pin(b+V(t*w*.488f,h,u*l*.49f),b+V(t*w*.488f,h+.088f,u*l*.49f),.055f,brass);
        }
        box(b+up(.374f),w,.151f,l,home()?honey:skyBlue);
        box(b+up(.538f),w-.05f,.202f,l-.069f,linenWhite);
        box(b+V(0,.644f,-.189f),w+.046f,.089f,l-.544f,cover);
        box(b+V(0,.857f,l*.49f),w,.38f,.071f,stain());
        box(b+V(.028f,.721f,l*.358f),w*.786f,.149f,.389f,milk);
        for(float t:{-1.f,1.f}){
            box(b+V(t*w*.519f,.491f,-.177f),.049f,.382f,l-.576f,cover);
            box(b+V(0,.698f,-.614f+t*.068f),w+.044f,.013f,.037f,childBed?milk:mint);
        }
        box(b+V(0,.532f,-l*.477f),w,.185f,.067f,honey);
        if(childBed){
            V c=b-along(l*.5f+.399f);
            box(c+up(.207f),w*.755f,.414f,.475f,stain());
            box(c+up(.454f),w*.792f,.081f,.492f,honey);
            patch(c+V(0,.244f,-.245f),cover);
            if(k%2)volume(c+up(.496f),k%3?lapis:ivy);
            else{
                pin(c+up(.495f),c+up(.648f),.092f,honey,8);
                pin(c+up(.646f),c+up(.787f),.112f,cover,8,.03f);
            }
        }
    }
    void threadTable(){
        V b(-5.39f,.878f,4.923f);
        tableTop(b-up(b.y),3.842f,1.597f,b.y);
        workStool({-6.116f,0,3.808f});
        workStool({-4.591f,0,6.173f});
        box(b+up(.02f),1.575f,.04f,1.108f,faded);
        box(b+V(.157f,.053f,.018f),1.045f,.025f,.838f,mint);
        for(float s:{-1.f,1.f}){
            box(b+V(.157f+s*.462f,.076f,.018f),.127f,.024f,.858f,forget);
            for(int j=0;j<11;j++)box(b+V(.157f+s*.393f,.087f,-.344f+.071f*j),.011f,.011f,.048f,milk);
        }
        volume(b+V(.131f,.067f,.042f),claret);
        for(int j=0;j<6;j++){
            V p=b+V(-1.578f+.32f*(j%3),0,-.368f+.339f*(j/3));
            pin(p,p+up(.32f),.037f,honey);
            for(int u=0;u<2;u++)pin(p+up(u*.214f),p+up(.048f+u*.214f),.117f,honey);
            pin(p+up(.049f),p+up(.218f),.091f,j%3==0?rose:j%3==1?mint:strawGold,10);
        }
        for(int j=0;j<4;j++){
            V p=b+V(1.37f,.048f+.099f*j,.133f);
            box(p,.813f,.096f,.842f,j%2?forget:rose);
            patch(p-along(.428f),mint,.461f);
        }
        box(b+V(-.798f,.014f,-.769f),.355f,.035f,.372f,rose);
        box(b+V(-.798f,-.239f,-.946f),.355f,.535f,.031f,rose);
        // A mend to the work surface, and the chalk line from today's cut.
        box(b+V(1.136f,.008f,-.513f),1.102f,.016f,.151f,endWood);
        pin(b+V(.708f,.042f,-.538f),b+V(.972f,.043f,-.496f),.027f,milk);
        for(int i=0;i<5;i++){
            V p(-8.601f+i*1.227f,0,8.893f);
            chest(p,1.113f,.71f,.919f);
            box(p+up(.814f),1.07f,.204f,.819f,i%2?rose:forget);
        }
        for(int j=0;j<2;j++){
            V p(-5.946f+j*1.827f,0,8.844f);
            box(p+up(1.752f),.103f,3.502f,.116f,frameWood);
        }
        beam({-8.972f,2.912f,8.833f},{-3.22f,2.912f,8.833f},.083f,honey);
        for(int j=0;j<7;j++){
            V p(-8.519f+j*.798f,2.326f,8.773f);
            box(p,.667f,1.143f,.026f,j%3==0?rose:j%3==1?mint:forget);
            box(p+up(.563f),.071f,.228f,.112f,honey);
            patch(p-along(.018f),milk,1.47f);
            box(p-up(.466f)-along(.02f),.67f,.046f,.013f,strawGold);
        }
        helper({-6.781f,0,5.988f},-along(),14,meridian::noon::Serve,care::Regular);
    }
    void classroom(){
        V b(5.036f,.688f,5.109f);
        tableTop(b-up(b.y),3.46f,1.233f,b.y);
        for(float t:{-1.f,1.f})for(float k:{-1.f,1.f}){
            V p=b+V(t*.892f,0,k*.974f);
            box(p-up(.321f),1.176f,.079f,.418f,honey);
            for(float j:{-1.f,1.f})box(p+V(j*.421f,-.521f,0),.125f,.335f,.322f,malachite);
            if(k<0)shiftAt(care::Lessons,[&](){
                volume(b+V(t*1.427f,0,k*.191f),t<0?lapis:claret);
            });
        }
        // Tabletop lesson: a brass model at rest, suspended points of light
        // during the tutor's visit. No daily fire or injury is implied.
        // The globe is moved to the sideboard for supper.
        V centrepiece=b;
        auto globe=[&](V b){
        pin(b,b+up(.085f),.39f,honey,16);
        pin(b+up(.084f),b+up(.297f),.053f,brass);
        V q=b+up(.722f);
        ring(q,.457f,.039f,stamped,24);
        halo(q,side(),unit(up()+along()),.448f,.023f,bronze,22);
        halo(q,unit(up()-along()),along(),.443f,.018f,brass,22);
        pin(q-up(.098f),q+up(.096f),.111f,brass,12);
        };
        shiftAt(care::Lessons,[&](){globe(centrepiece);});
        shiftAt(care::Evening,[&](){globe({-3.461f,1.061f,.682f});});
        V q=b+up(.722f);
        shiftAt(care::Class,[&](){
            for(int j=0;j<8;j++){
                float x=(j-3.5f)*.266f;
                V h=q+V(x,.65f+.257f*cosf(5*x),.053f*sinf(x*7));
                star(h,j==5?.166f:.085f,j%3?lampGlass:sea);
                pin(h-up(.021f),h+up(.026f),.034f,lampGlass);
            }
        });
        helper({6.926f,0,5.121f},-side(),12,meridian::noon::Point,care::Class);
        V slateBoard(5.366f,2.182f,9.517f);
        box(slateBoard,5.672f,2.32f,.151f,frameWood);
        box(slateBoard-along(.092f),5.451f,2.122f,.054f,Paint(0x234340));
        V centre=slateBoard-along(.13f);
        ring(centre,.718f,.028f,milk,26);
        star(centre,.364f,strawGold);
        for(int j=0;j<7;j++){
            V p=centre+V(-2.22f+j*.719f,.197f+.483f*sinf(j*2.66f),-.041f);
            if(j!=3)star(p,.116f,milk);
        }
        box(slateBoard-up(1.169f),5.821f,.105f,.461f,honey);
        for(float x:{3.f,7.711f})box({x,.521f,9.544f},.125f,1.1f,.16f,oak);
        shiftAt(care::HomeNight,[&](){box({0,1.471f,10.106f},2.727f,2.942f,.079f,forget);});
        shiftAt(care::Evening,[&](){
            for(int j=0;j<8;j++){
                V p=b+V((j%4-1.5f)*.823f,.002f,j<4?.347f:-.347f);
                pin(p,p+up(.084f),.117f,celadon,10,.166f);
                pin(p+up(.084f),p+up(.096f),.153f,ochreLime,10);
                V cup=p+V(.257f,0,j<4?-.093f:.093f);
                pin(cup,cup+up(.135f),.064f,j%3?milk:mint,10,.081f);
                pin(cup+up(.134f),cup+up(.139f),.069f,oak,10);
                pin(p+side(-.217f),p+V(-.217f,.012f,j<4?.164f:-.164f),.017f,honey);
            }
            for(float t:{-1.f,1.f}){
                V tray=b+side(.68f*t);
                box(tray+up(.016f),.704f,.032f,.31f,oak);
                for(int j=-1;j<=1;j++){
                    V bun=tray+V(j*.211f,.033f,.014f*j);
                    pin(bun,bun+up(.043f),.095f,honey,9,.109f);
                    pin(bun+up(.043f),bun+up(.109f),.109f,ochreLime,9,.054f);
                }
            }
        });
    }
    void family(){
        // The private rooms are reached through a separate curtain behind
        // the shared room. Low chests are individual, the table is shared.
        for(float t:{-1.f,1.f}){
            box({6.017f*t,2.71f,10.24f},9.272f,5.417f,.205f,home()?vellumWall:scrub);
            box({1.433f*t,1.511f,10.203f},.253f,3.022f,.395f,frameWood);
            for(int j=0;j<4;j++){
                V b(t*(2.096f+j*2.186f),0,13.869f);
                cot(b,j%3==0?forget:j%3==1?rose:mint,true,j+(t<0?1:0));
                V p=b+V(.074f,1.584f,1.245f);
                box(p,.572f,.663f,.078f,oak);
                plate(p-along(.049f),side(.246f),up(.293f),j%2?loom::Sketch:loom::Folio);
            }
            pendant({4.881f*t,3.217f,12.651f},2.162f);
        }
        box({0,4.187f,10.24f},2.951f,2.54f,.218f,malachite);
        box({0,2.979f,10.073f},3.7f,.153f,.187f,honey);
        threadTable();classroom();
        // A shared cupboard at children's height with everyday crockery.
        box({-5.88f,.53f,.626f},5.693f,1.06f,.82f,frameWood);
        for(int j=0;j<6;j++){
            V q(-8.173f+j*.914f,.589f,1.057f);
            box(q,.827f,.835f,.063f,malachite);
            pin(q,q+along(.103f),.047f,brass);
            V p=q+V(0,.471f,-.322f);
            if(j<5)for(int k=0;k<3;k++)pin(p+up(k*.058f),p+up(k*.058f+.054f),.178f,k%2?milk:celadon,10,.209f);
        }
    }
    void litter(V b,bool raised){
        float y=raised?.834f:.504f;
        for(float t:{-1.f,1.f}){
            V p=b+side(t*.451f)+up(y);
            pin(p-along(1.488f),p+along(1.488f),.041f,honey);
            for(float k:{-1.f,1.f}){
                pin(p+along(k*1.197f),p+along(k*1.418f),.054f,frameWood);
                box(b+V(t*.347f,y*.5f,k*.76f),.092f,y,.092f,stain());
            }
        }
        box(b+up(y),.88f,.094f,2.185f,linenWhite);
        box(b+V(0,y+.105f,.79f),.662f,.126f,.411f,milk);
        if(!raised)for(float z:{-.72f,.432f})box(b+V(0,y+.061f,z),1.001f,.042f,.11f,hemp);
    }
    void clinic(){
        // A common sheet, seen from the receiving desk and again at the
        // bedside. Colour and a cut corner distinguish the duty team.
        tableTop({-3.891f,0,3.47f},3.799f,1.429f,.939f);
        box({-3.931f,.428f,2.899f},3.421f,.846f,.094f,skyBlue);
        V b(-3.34f,.939f,3.436f);
        spread(b,.453f,loom::Logbook);
        packet(b+V(-1.33f,0,.111f),.862f,.711f,.289f,mint);
        patch(b+V(-1.33f,.139f,-.258f),forget,.813f);
        bottle(b+V(.741f,0,.319f),bottleGreen,.715f);
        V lamp=b+V(.669f,0,-.313f);
        pin(lamp,lamp+up(.066f),.152f,brass);
        pin(lamp+up(.066f),lamp+up(.58f),.028f,bronze);
        pin(lamp+up(.486f),lamp+up(.533f),.127f,lampGlass);
        pin(lamp+up(.532f),lamp+up(.743f),.237f,skyBlue,12,.11f);
        shiftAt(care::Relief,[&](){
            V tag=b+V(.523f,.023f,.181f);
            box(tag,.184f,.043f,.27f,forget);
            box(tag+up(.026f),.152f,.01f,.186f,milk);
            pin(tag+up(.033f),tag+up(.047f),.047f,sealing);
        });
        litter({-7.883f,0,3.799f},false);
        litter({0,0,6.907f},true);
        // Open frame, with no crossbar at the approaching end of the litter.
        for(float t:{-1.f,1.f}){
            V p(t*1.13f,0,7.168f);
            pin(p,p+up(2.987f),.073f,brass);
            pin(p,p+up(.175f),.219f,bronze);
            for(float y:{.553f,1.513f,2.748f})pin(p+up(y),p+up(y+.133f),.11f,skyBlue);
            beam(p+up(2.94f),{0,2.94f,7.168f},.102f,bronze);
        }
        V c(0,2.247f,7.167f);
        ring(c,.687f,.049f,stamped,28);
        ring(c,.554f,.019f,brass,24);
        for(int j=0;j<12;j++){
            float y=j*tau/12;
            V u(cosf(y),sinf(y),0);
            beam(c+u*.496f,c+u*.69f,.038f,brass);
        }
        shiftAt(care::Relief,[&](){
            star(c,.431f,sea);
            for(int i=0;i<8;i++){
                float t=i*tau/8;
                V q=c+V(cosf(t)*.614f,sinf(t)*.614f,-.071f);
                pin(q,q+along(.073f),.045f,sea);
            }
        });
        for(float t:{-1.f,1.f}){
            for(int k=0;k<2;k++){
                V p(t*(4.975f+2.988f*k),0,11.285f);
                cot(p,linenWhite,false,k);
                V q=p+side(.961f*t);
                box(q+up(.363f),.572f,.726f,.588f,skyBlue);
                box(q+up(.736f),.625f,.077f,.641f,honey);
                bottle(q+up(.78f),bottleGreen,.708f);
                V curtain=p-side(1.35f*t);
                pin(curtain+V(0,2.441f,-1.483f),curtain+V(0,2.441f,1.431f),.03f,brass);
                pin(curtain+V(0,2.441f,-1.483f),curtain+V(0,5.34f,-1.483f),.026f,bronze);
                for(int j=0;j<(k?13:6);j++){
                    V h=curtain+V(.061f*(j%2),.293f,1.36f-.187f*j);
                    V l=curtain+V(.061f*((j+1)%2),.293f,1.36f-.187f*(j+1));
                    quad(h,l,l+up(2.147f),h+up(2.147f),j%2?mint:mint*.888f);
                    beam(h+up(.131f),l+up(.131f),.049f,faded);
                }
            }
        }
        // A bench against the windows leaves the central passage completely clear.
        for(float x:{4.963f,7.653f}){
            box({x,.495f,2.046f},2.574f,.127f,.681f,honey);
            box({x,.839f,1.743f},2.548f,.451f,.093f,skyBlue);
            for(float t:{-1.f,1.f})box({x+t*.959f,.228f,2.046f},.144f,.456f,.53f,frameWood);
        }
        for(int j=0;j<3;j++){
            V p(5.12f,1.302f+j*.629f,.421f);
            box(p,3.97f,.096f,.431f,frameWood);
            for(int k=0;k<8;k++)bottle(p+V((k-3.5f)*.44f,.048f,0),k%2?bottleGreen:lapis,.841f);
        }
        for(float t:{-1.f,1.f})box({5.122f+t*1.874f,1.455f,.295f},.121f,2.91f,.123f,frameWood);
        for(int j=0;j<2;j++)shelves({-1.052f+2.104f*j,0,12.183f},10+j);
        helper({-3.057f,0,4.617f},-along(),15,meridian::noon::Read,care::Regular);
        helper({-2.729f,0,4.699f},V(.66f,0,.731f),10,meridian::noon::Read,care::Relief);
        helper({1.252f,0,6.263f},V(-1,0,.24f),11,meridian::noon::Point,care::Relief);
        helper({6.283f,0,9.138f},along(),14,meridian::noon::Read,care::Evening);
    }
    void spoked(V c,float r,bool reel){
        halo(c,up(),along(),r,.069f,reel?brass:iron,20);
        halo(c,up(),along(),r-.059f,.079f,honey,20);
        pin(c-side(.117f),c+side(.117f),.122f,bronze);
        for(int j=0;j<10;j++){
            float t=j*tau/10;
            beam(c,c+(up()*cosf(t)+along()*sinf(t))*(r-.072f),.046f,honey);
        }
    }
    void wagon(V b,bool tank){
        box(b+up(.801f),1.43f,.206f,3.472f,berry);
        box(b+up(.909f),1.56f,.112f,3.58f,honey);
        for(float t:{-1.f,1.f}){
            V c=b+V(0,.581f,t*1.193f);
            pin(c-side(1.006f),c+side(1.006f),.084f,iron);
            for(float k:{-1.f,1.f})spoked(c+side(k*.887f),.56f,false);
            V p=b+V(t*.491f,.77f,-1.581f);
            beam(p,p+V(0,-.233f,-1.675f),.097f,frameWood);
            pin(p+V(0,-.189f,-1.377f),p+V(0,-.242f,-1.711f),.068f,honey);
        }
        if(tank){
            V c=b+V(0,1.728f,.393f);
            pin(c-along(1.226f),c+along(1.226f),.742f,malachite,20);
            for(float z:{-1.178f,-.57f,.543f,1.178f})
                pin(c+along(z-.036f),c+along(z+.036f),.793f,stamped,20);
            V head=c-along(1.244f);
            pin(head,head+along(.029f),.673f,skyBlue,20);
            for(float r:{.628f,.434f})ring(head-along(.038f),r,.048f,brass,24);
            star(head-along(.062f),.362f,stamped);
            pin(c+up(.672f),c+up(.887f),.261f,bronze,12);
            pin(c+up(.874f),c+up(.961f),.322f,brass,12);
            V reel=b+V(0,1.439f,-1.338f);
            pin(reel-side(.52f),reel+side(.52f),.32f,hemp,14);
            for(int j=-5;j<=5;j++)
                pin(reel+side(j*.092f-.033f),reel+side(j*.092f+.033f),.333f,faded,14);
            for(float t:{-1.f,1.f}){
                spoked(reel+side(.562f*t),.468f,true);
                box(reel+V(t*.647f,-.238f,0),.106f,.538f,.151f,bronze);
            }
        }else{
            for(float t:{-1.f,1.f}){
                for(float y:{1.023f,1.362f})box(b+V(t*.714f,y,.07f),.078f,.209f,3.401f,berry);
                for(float z:{-1.462f,1.407f})box(b+V(t*.697f,1.296f,z),.115f,.761f,.107f,iron);
                beam(b+V(.51f*t,1.557f,-2.073f),b+V(.51f*t,2.231f,2.516f),.116f,honey);
            }
            for(int j=0;j<13;j++){
                V p=b+V(0,1.586f+j*.052f,-1.937f+j*.354f);
                pin(p-side(.549f),p+side(.549f),.047f,plank);
            }
            box(b+V(0,1.221f,-1.332f),1.174f,.503f,.721f,hemp);
            for(float t:{-1.f,1.f})box(b+V(t*.349f,1.221f,-1.335f),.073f,.561f,.757f,forget);
            patch(b+V(0,1.237f,-1.701f),berry);
        }
    }
    void belfry(){
        V c(-7.72f,0,2.829f);
        box(c+up(7.799f),4.319f,5.161f,4.344f,brick);
        for(float y:{7.239f,10.237f,13.391f})box(c+up(y),4.723f,.308f,4.77f,limestone);
        for(int i=0;i<4;i++){
            V f=disk(i*tau/4),u=rightOf(f);
            V p=c+f*2.19f+up(8.628f);
            for(float t:{-1.f,0.f,1.f}){
                V q=p+u*(.897f*t);
                for(int k=0;k<6;k++)beam(q+V(0,k*.229f-.604f,0)-u*.331f,q+V(0,k*.229f-.604f,0)+u*.331f,.173f,stain());
            }
            V a=c+f*2.664f+up(13.642f);
            tri(a+u*2.665f,a-u*2.665f,c+up(17.92f),slate);
            beam(a+u*2.665f,c+up(17.92f),.158f,verdigris);
            beam(a+u*2.665f,a-u*2.665f,.165f,brass);
            V b=c+(f+u)*1.897f;
            box(b+up(11.846f),.438f,3.144f,.445f,frameWood);
            beam(b+up(12.32f),b+up(13.281f)-u*1.014f,.198f,honey);
        }
        pin(c+up(11.126f),c+up(12.417f),1.015f,brass,18,.508f);
        pin(c+up(10.971f),c+up(11.127f),1.072f,stamped,18);
        pin(c+up(10.771f),c+up(13.374f),.143f,bronze);
        pin(c+up(17.712f),c+up(19.572f),.074f,brass);
        star(c+up(18.957f),.54f,stamped);
        // Bell pull descends to the watch desk, separate from the water bay.
        pin(c+V(1.1f,1.337f,-.749f),c+V(1.1f,12.767f,-.749f),.034f,hemp);
        ring(c+V(1.1f,1.3f,-.749f),.161f,.039f,brass);
    }
    void wheelTracks(){
        // Two pale worn strips through the backs of the shops. No posts or
        // loose equipment on either side of the bend.
        for(int i=0;i+1<int(std::size(care::bellWay));++i){
            int count=1+int(len(care::bellWay[i+1]-care::bellWay[i])*2.56f);
            for(float s:{-1.f,1.f}){
                auto point=[&](int j,float offset){
                    V p=care::path(i,float(j)/count,s*.863f+offset);
                    return care::local(site,p)+up(.018f);
                };
                for(int j=0;j<count;++j){
                    auto width=[&](int k){
                        float tail=i==0?float(k)/count:i+2==int(std::size(care::bellWay))?1.f-float(k)/count:1.f;
                        return (.115f+.016f*sinf((k+i)*1.798f))*(.17f+.83f*tail);
                    };
                    quad(point(j,-width(j)),point(j,width(j)),point(j+1,width(j+1)),point(j+1,-width(j+1)),
                         (j+i)%4?scree*.926f:slab*.857f);
                }
            }
        }
    }
    void fireHall(){
        belfry();
        wagon({-2.58f,0,4.646f},true);
        wagon({2.58f,0,4.646f},false);
        // Three buckets and a second supply vessel under the rear windows.
        for(int j=0;j<3;j++){
            V p(-8.247f+1.47f*j,0,10.246f);
            pin(p,p+up(1.946f),.651f,malachite,12);
            for(float y:{.152f,.919f,1.784f})pin(p+up(y),p+up(y+.128f),.69f,brass,12);
            pin(p+up(1.941f),p+up(2.213f),.654f,bronze,12,.202f);
            pin(p+V(0,.52f,-.61f),p+V(0,.52f,-.95f),.078f,brass);
            pin(p+V(0,0,-1.017f),p+V(0,.38f,-1.017f),.175f,rust,9,.254f);
        }
        tableTop({-7.393f,0,3.393f},3.787f,1.338f,.943f);
        plate({-7.431f,.948f,3.342f},side(.812f),along(.551f),loom::FieldMap);
        for(int j=0;j<5;j++)pin({-7.74f+.243f*j,.959f,3.411f-.091f*j},{-7.74f+.243f*j,1.048f,3.411f-.091f*j},.048f,berry);
        volume({-8.781f,.949f,3.416f},claret);
        // Posts, folded stretchers and rope are accessible without moving
        // the pump cart. The coloured bands identify the traffic kit.
        V rack(6.874f,0,4.611f);
        chest(rack,2.571f,.893f,1.094f);
        for(int j=0;j<5;j++){
            V p=rack+V(-.851f+.416f*j,.931f,.212f);
            for(int k=0;k<4;k++)
                halo(p+up(.059f*k),side(),along(),.172f,.056f,hemp,12);
            pin(p+V(0,.129f,-.129f),p+V(0,.223f,-.213f),.043f,brass);
        }
        for(int j=0;j<7;j++){
            V c(6.087f+.493f*j,0,6.163f);
            pin(c,c+up(.103f),.213f,iron,8);
            pin(c+up(.087f),c+up(1.676f),.048f,honey);
            for(float y:{1.16f,1.43f,1.677f})pin(c+up(y),c+up(y+.118f),.069f,berry);
            ring(c+up(1.863f),.075f,.019f,brass,9);
        }
        litter({7.472f,0,8.758f},false);
        for(int k=0;k<2;k++){
            V c(1.143f+k*2.673f,0,10.924f);
            for(float t:{-1.f,1.f})beam(c+side(.48f*t),c+V(.48f*t,4.614f,.553f),.14f,frameWood);
            for(int j=0;j<12;j++)box(c+V(0,.297f+.371f*j,.035f+.044f*j),1.098f,.081f,.12f,honey);
        }
        helper({-6.953f,0,4.271f},V(-.422f,0,-1),11,meridian::noon::Trace,care::Inventory);
        helper({-7.881f,0,2.437f},V(.393f,0,1),10,meridian::noon::Read,care::Inventory);
        helper({-8.09f,0,4.527f},-along(),19,meridian::noon::Read,care::Evening);
    }
    void build(){
        auto seed=m.seed;auto start=m.tris.size();m.seed=109422;
        for(site=0;site<care::Outside;site++){
            auto first=m.tris.size();
            auto s=care::sites[site];
            a.o=care::base[site];a.x=care::axisX(site);a.z=care::axisZ(site);
            auto wall=home()?ochreLime:watch()?brick:scrub;
            ramp();openings(s.half,s.depth,wall);roof(s.half,s.depth,wall);
            if(!watch())shade();
            for(float x:{-5.4f,5.4f})for(float z:{3.33f,8.38f}){
                V p(x,3.51f,z);
                pendant(p,1.777f);
                beam(p+up(1.765f),{x,5.275f,s.depth*(z<5?1:2)/3},.104f,frameWood);
            }
            if(home())family();else if(watch())fireHall();else clinic();
            int id=keepAddress(a.w({0,0,s.depth*.5f}),-a.z,s.half*2,5.62f,s.depth,-2,-1,-1);
            properties.at(id).care=watch()?.746f:.889f;properties.at(id).use=.93f;
            m.assignLot(first,id);
            if(watch())wheelTracks();
        }
        m.seed=seed;
        printf("CARE hill home, clinic and watch, %zu triangles\n",m.tris.size()-start);
    }
};
