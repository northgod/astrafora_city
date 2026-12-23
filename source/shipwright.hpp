// One boat hauled on a cradle. The bay beyond the purchase remains clear
// for the next hull. The tools and both benches belong to the same crew.
struct Shipwright : SailLoft {
    const Paint claret{0x953f2b,Wood},fresh{0xe9bb7b,Wood},keel{0x52382b,Wood},
        sea{0x225c5a,Wood},sea2{0x347671,Wood},golden{0xda9040,Wood},
        willow{0x99beb2,Wood},umber{0x65422c,Wood},rust{0xab482d,Shingle},
        shellac{0xad6436,Wood},soot{0x272329,Metal},chalked{0xe7d19c,Wood};
    Shipwright(Block& owner):SailLoft(owner){a.o=slip::point({});}
    void plankRun(V p,V q,float h,float width,Paint c){
        m.beam(a.w(p),a.w(q),h,width,c,a.z);
    }
    void drain(){
        // Join at the turnover in the old quay. There is no wall or curb
        // across the cart route. Replace two caps on the outer corner.
        for(int i=0;i<30;i++)for(int k=-13;k<18;k++){
            float x=i+.5f,z=k+.5f;
            box({x,-.141f,z},1.f,.282f,1.f,slab*(.946f+.026f*((k+i*7+13)%4)));
        }
        for(int i=0;i<16;i++){
            float t=float(i);
            for(int k=-25;k<-13;k++){
                float z=float(k);
                auto finish=[](float x,float z){
                    float h=(1-smooth(-15.85f,-13,z))*sail::path(x+slip::offset.x,z+slip::offset.z);
                    return V(x,h,z);
                };
                if(k==-25)z=-25.42f;
                float next=float(k+1);
                quad(finish(t,z),finish(t+1,z),finish(t+1,next),finish(t,next),slab*(.957f+.021f*(i%4)));
            }
            box({t+.5f,-1.906f,-25.59f},1,3.59f,.57f,a.old);
            box({t+.5f,-.248f,-25.55f},.996f,.271f,.741f,i==5||i==6?limestone:stone);
        }
        // The new apron and the old quay change grade at different
        // intervals. A transverse row of dressed stone laps both edges.
        for(int j=-25;j<-15;j++){
            float z=j==-25?-25.42f:float(j);
            auto lip=[](float x,float z){
                return V(x,.006f+sail::path(x+slip::offset.x,z+slip::offset.z),z);
            };
            quad(lip(15.71f,z),lip(16.29f,z),lip(16.29f,j+1.f),lip(15.71f,j+1.f),
                 j==-21?a.ash:stone);
        }
        // A rubbed run past the left bench, clear of the turning handles.
        box({7.64f,-.008f,-3.559f},14.67f,.029f,.947f,slab*1.07f);
        // Water-facing masonry. Wet fenders stop at the two outer skids.
        for(int j=-26;j<14;j++){
            float z=j+.5f;
            box({.186f,-2.139f,z},.548f,3.94f,1.f,a.old);
            box({.181f,-3.316f,z},.564f,1.38f,.999f,a.wet);
            float h=-.113f*smooth(-17,-25,z);
            box({.144f,h-.156f,z},.752f,.31f,.997f,j==11||j==-8?a.ash:stone);
            if(j%3==0&&abs(j)>4){
                box({-.31f,-1.955f,z},.281f,3.84f,.264f,tar);
                for(float y:{-.29f,-2.4f})box({-.314f,y,z},.32f,.114f,.31f,bronze);
            }
        }
        for(int k=0;k<6;k++)box({.5f+k,-1.93f,16},1,3.82f,4,a.old);
        for(int k=0;k<7;k++)box({k+.5f,-.121f,17.91f},.992f,.242f,.62f,k==4?a.ash:stone);
        for(int j=0;j<20;j++)box({.34f+j*.24f,-.149f,14.07f},.236f,.276f,.423f,stone);
        for(int j=0;j<20;j++)box({16.25f+j*.5f,-.159f,-14.425f},.50f,.318f,2.85f,slab);
        for(float z:{-18.6f,-10.f,11.8f}){
            V b(.82f,z<-14?-.082f:0.f,z);
            pin(b,b+up(.75f),.194f,oak,10,.15f);
            pin(b+up(.599f),b+up(.704f),.197f,bronze,10);
            coil(b+side(.82f),.309f);
        }
        // The floor under the slip is independent of the main channel.
        auto bed=[](float x,float z){return V(x,slip::bed(x,z),z);};
        for(int i=-54;i<0;i+=2)for(int j=-48;j<32;j+=2){
            float x=float(i),z=float(j);
            quad(bed(x,z),bed(x+2,z),bed(x+2,z+2),bed(x,z+2),Paint(0x887558,RiverRock));
        }
        // Match the loft bed at x=8 (one-metre spacing). No exposed end
        // or overlapping triangles beneath the shipping lane.
        for(int x=0;x<8;x+=2)for(int j=-44;j< -24;j++){
            float u=float(x),v=float(j);
            quad(bed(u,v),bed(u+2,v),bed(u+2,v+1),bed(u,v+1),Paint(0x92876b,RiverRock));
        }
        for(int j=0;j<13;j++)box({j+.5f,-4.91f,-25.61f},1.024f,4.66f,.387f,a.wet);
        for(int j=-26;j<18;j++)box({.2f,-5.14f,j+.5f},.57f,4.21f,1.01f,a.wet);
        // The end of the timber run deliberately sinks beneath the water.
        // Keep the carriage way free, with a boarded catwalk on both sides.
        using slip::track;
        for(int i=0;i<13;i++){
            float x=-.87f-i*2.f;
            for(float z:{-3.12f,-slip::rail,slip::rail,3.12f}){
                V p=track(x,z,-.41f);
                pin({x,-7.28f,z},p,.18f,keel,8,.158f);
                if(p.y>-3.52f)pin({x,-4.01f,z},{x,-3.1f,z},.183f,Paint(0x3c4b33,Wood),8);
            }
            beam(track(x,-3.57f,-.4f),track(x,3.57f,-.4f),.29f,keel);
            if(i>0)for(float s:{-1.f,1.f})
                beam(track(x,s*3.12f,-1.75f),track(x+2,s*3.12f,-.45f),.179f,umber);
        }
        for(float s:{-1.f,1.f}){
            for(float z:{1.24f,2.26f,3.31f})
                plankRun(track(-26,z*s,-.207f),track(.03f,z*s,-.207f),.203f,.252f,keel);
            for(float z:{.82f,1.71f})
                plankRun(track(-26,z*s,-.207f),track(.03f,z*s,-.207f),.209f,.218f,oak);
            for(int i=0;i<79;i++){
                float x=-.164f-.329f*i;
                Paint c=x<-17?a.wet:x<-12?tar:((i==23||i==31)&&s<0?fresh:plank*(.843f+.031f*(i%6)));
                plankRun(track(x-.163f,s*2.72f,-.059f),track(x+.163f,s*2.72f,-.059f),.118f,1.62f,c);
            }
            for(int i=0;i<8;i++){
                V p=track(-.29f-i*2.473f,s*3.44f);
                box(p+up(.208f),.168f,1.36f,.168f,keel);
                pin(p+up(.76f),p+up(.865f),.137f,bronze,8);
                if(i>0)a.link(p+up(.733f),track(p.x+2.473f,p.z,.733f),.212f,.032f,rope);
            }
        }
        for(int j=0;j<43;j++){
            float x=-.266f-j*.604f;
            plankRun(track(x-.126f,0,-.055f),track(x+.126f,0,-.055f),.121f,3.872f,j%6?umber:plank);
        }
        for(float s:{-1.f,1.f}){
            float z=slip::rail*s;
            // Scarf the iron cap across the grade break. Otherwise the cut
            // ends of the canted and flat sections leave a gap under the rollers.
            box({0,.151f,z},.116f,.046f,.147f,iron);
            for(float x:{-26.f,0.f}){
                float b=x<0?0.f:15.f;
                plankRun(track(x,z,.059f),track(b,z,.059f),.131f,.245f,tar);
                plankRun(track(x,z,.14f),track(b,z,.14f),.052f,.139f,lead);
                for(int i=0;i<(x<0?25:14);i++){
                    float u=x+i+.66f;
                    box(track(u,z,.171f),.045f,.019f,.061f,bronze);
                }
            }
        }
    }
    // The timber sole and all the moulds are measured normal to the ways.
    // +s is uphill (stem), t runs from garboard to sheer. No boxes for planks.
    static V boat(float s,float h,float z){
        constexpr float inv=.9834903f;
        return slip::track(-10.37f)+V((s-h*slip::slope)*inv,(s*slip::slope+h)*inv,z);
    }
    static V strake(float s,float t,float f,float out=0.f){
        float u=s/7.f,r=fabsf(u),toe=smooth(.62f,1.f,r);
        float run=s*(1-.139f*toe*(1-t));
        float rise=.28f*u*u+.22f*toe+(u>0?.155f*toe:0.f);
        float width=2.04f*(1.f-(u>0?.973f:.622f)*powf(r,u>0?2.22f:3.38f));
        float depth=2.04f+.133f*toe;
        float half=width*(.089f+.927f*sinf(1.47f*powf(t,.69f))-.057f*t*t*t);
        return boat(run,.84f+rise+t*depth,f*fmaxf(.015f,half+out));
    }
    static bool removed(int j,int i,float f){
        return f<0&&((j==4&&i>=9&&i<19)||(j==5&&i>=11&&i<18)||(j==6&&i>=11&&i<16));
    }
    void hull(){
        auto timber=[&](float s,float t,float f,float bias=0.f){return strake(s,t,f,bias);};
        // Two iron-bound shoes and the chocks on which the keel rests.
        for(float f:{-1.f,1.f}){
            float z=f*slip::rail;
            plankRun(boat(-5.6f,.398f,z),boat(5.6f,.398f,z),.247f,.327f,keel);
            for(int j=-2;j<=2;j++){
                float k=j*2.55f;
                V w=boat(k,.269f,z);
                pin(w-along(.17f),w+along(.17f),.101f,iron,12);
                pin(w+along(.171f*f),w+along(.213f*f),.076f,bronze,9);
                V p=boat(k,.563f,z+.118f*f);
                beam(p,boat(k,.563f,-z*.034f),.196f,oak);
                beam(p,timber(k,.223f,f,-.028f),.155f,umber);
                beam(boat(k,.572f,z),timber(k,.401f,f),.144f,fresh);
                plankRun(timber(k-.24f,.411f,f,.043f),timber(k+.24f,.411f,f,.043f),.125f,.172f,oak);
            }
        }
        for(int i=0;i<28;i++){
            float l=-7+i*.5f,r=l+.5f;
            auto sole=[&](float s){return mix(timber(s,0,-1),timber(s,0,1),.5f);};
            plankRun(sole(l)-up(.04f),sole(r)-up(.04f),.238f,.349f,tar);
            for(float f:{-1.f,1.f}){
                for(int j=0;j<11;j++){
                    if(removed(j,i,f))continue;
                    float t=j/11.f,e=(j+1)/11.f;
                    bool splice=f<0&&j==3&&i>=8&&i<=19;
                    Paint c=splice?fresh:j>=9?sea:j==8?claret:j<2?tar:
                        (j%3==0?plank:shellac)*(.789f+.16f*sinf(j*32.15f)+.052f*(i/7));
                    V p=timber(l,t,f,.045f),q=timber(r,t,f,.045f),v=timber(r,e,f),w=timber(l,e,f);
                    quad(p,q,v,w,c);
                    quad(p,q,timber(r,t,f,-.031f),timber(l,t,f,-.031f),splice?honey:keel);
                    if(j==3||j==4||j==5||j==6)
                        quad(w,v,timber(r,e,f,-.048f),timber(l,e,f,-.048f),j==3?honey:umber);
                    if(j>=4&&j<=6)for(int k:{-1,1})if(removed(j,i+k,f)){
                        float x=k<0?l:r;
                        quad(timber(x,t,f,.046f),timber(x,e,f),timber(x,e,f,-.061f),timber(x,t,f,-.041f),honey);
                    }
                    if(i%2==0&&j>2&&j<10){
                        V nail=timber(l+.065f,t+.019f,f,.039f);
                        pin(nail-along(f*.026f),nail+along(f*.025f),.023f,j==9?brass:iron,6);
                    }
                }
                for(float t:{8.98f/11.f,1.f})
                    beam(timber(l,t,f,.044f),timber(r,t,f,.044f),t==1?.105f:.054f,t==1?chalked:golden);
                if(i>0&&i<27){
                    // Steam-bent ribs. Through the opening the upper edge
                    // remains pegged to the bronze rubbing strip.
                    for(int j=0;j<8;j++){
                        float t=float(j)/8;
                        beam(timber(l,t,f,-.071f),timber(l,t+.125f,f,-.071f),.128f,
                             i==14?fresh:i%2?oak:umber);
                    }
                }
            }
        }
        for(float s:{-7.f,7.f}){
            for(int j=0;j<11;j++){
                float t=j/11.f,v=(j+1)/11.f;
                quad(timber(s,t,-1),timber(s,t,1),timber(s,v,1),timber(s,v,-1),j<8?keel:sea);
            }
            V p=mix(timber(s,0,1),timber(s,0,-1),.5f);
            V q=mix(timber(s,1,1),timber(s,1,-1),.5f);
            if(s>0){
                beam(p,q+V(.172f,.46f,0),.172f,oak);
                pin(q+V(.124f,.34f,0),q+V(.194f,.53f,0),.117f,brass,8,.08f);
            }else{
                beam(timber(s,1,-1),timber(s,1,1),.132f,oak);
                for(float y:{.32f,.61f})pin(mix(p,q,y),mix(p,q,y)-side(.157f),.094f,bronze);
            }
        }
        // Open hold. Leave the floorboards clear of the new rib.
        for(int i=-2;i<=2;i++){
            float s=2.23f*i;
            if(i!=0)plankRun(boat(s-.19f,2.49f,0),boat(s+.19f,2.49f,0),.117f,
                fabsf(timber(s,.79f,1).z)*1.94f,plank);
        }
        for(int i=-2;i<=2;i++)
            plankRun(boat(-4.86f,1.32f,i*.291f),boat(4.99f,1.32f,i*.291f),.091f,.277f,i==1?fresh:oak);
        // A two-legged bridle meets the pull below the stem, out of the
        // way of the fresh hood ends and the ladders.
        V join=boat(7.24f,.395f,0);
        for(float s:{-1.f,1.f})pin(boat(5.52f,.36f,s*slip::rail),join,.041f,rope);
        pin(join,slip::track(.1f,0,.58f),.045f,rope);
        pin({.1f,.58f,0},{14.69f,.685f,0},.045f,rope);
        pin({.05f,.452f,-.39f},{.05f,.452f,.39f},.088f,iron,11);
        // A light staging plank reaches the opening in the port side.
        for(float x:{-12.64f,-8.39f}){
            for(float z:{-2.28f,-3.05f})box(slip::track(x,z,.23f),.092f,.481f,.11f,plank);
            beam(slip::track(x,-2.14f,.48f),slip::track(x,-3.19f,.48f),.103f,oak);
        }
        for(float z:{-2.38f,-2.85f})
            plankRun(slip::track(-13.1f,z,.571f),slip::track(-7.98f,z,.571f),.11f,.451f,honey);
    }
    void archRoof(float front,float rear,float centre,float span,float eave,float rise,Paint tiles){
        V peak(front,eave+rise,centre),d=side(rear-front);
        float hip=span+.53f;
        for(float s:{-1.f,1.f}){
            V b(front,eave-rise*.53f/span,centre+s*hip);
            V r=peak+d*.5f;
            m.beam(a.w(b+d*.5f),a.w(r),.231f,rear-front,tiles,a.x);
            beam(b,b+d,.215f,sea);
            for(int i=0;i<7;i++){
                V v=side(i*(rear-front)/6.f);
                beam(b+v-up(.157f),peak+v-up(.157f),.181f,umber);
            }
            // A copper drip edge with cap seams. Paint stops above the end grain.
            pin(b-up(.11f),b+d-up(.11f),.117f,copper,8);
            for(V v:{-side(.11f),d+side(.11f)}){
                beam(b+v,peak+v,.357f,sea);
                beam(b+v+up(.185f),peak+v+up(.185f),.122f,golden);
            }
            for(int j=1;j<12;j++){
                V p=mix(b,peak,j/12.f)+up(.136f);
                beam(p,p+d,.055f,j==1?bronze:tiles*.74f);
            }
        }
        pin(peak+up(.15f)-side(.23f),peak+d+up(.15f)+side(.23f),.186f,copper,8);
    }
    void crown(){
        // Painted gable and a pair of crossed shipwright's adzes. Daylight
        // enters through two high, narrow lights either side of the king post.
        V peak(1.93f,12.28f,0);
        tri(peak,{1.93f,6.18f,-8.5f},{1.93f,6.18f,8.5f},lime);
        beam({1.79f,6.17f,-8.64f},{1.79f,6.17f,8.64f},.312f,sea);
        beam({1.75f,6.31f,0},peak,.248f,oak);
        for(float f:{-1.f,1.f}){
            for(int i=1;i<=5;i++){
                float z=i*1.404f*f,top=12.26f-.723f*fabsf(z);
                box({1.86f,(top+6.26f)*.5f,z},.221f,top-6.26f,.153f,oak);
            }
            beam({1.81f,6.27f,8.376f*f},{1.81f,12.27f,0},.208f,oak);
            beam({1.77f,6.32f,7.13f*f},{1.77f,8.08f,4.21f*f},.149f,oak);
            for(int i=0;i<2;i++){
                V p(1.765f,7.53f,(2.117f+1.418f*i)*f);
                box(p,.155f,2.171f,1.297f,blue);
                box(p-side(.083f),.065f,1.96f,1.10f,pane);
                for(int j:{-1,1})box(p+V(-.14f,0,j*.181f),.066f,1.99f,.044f,sea);
                for(int j=-2;j<=2;j++)box(p+V(-.145f,j*.34f,0),.066f,.058f,1.118f,sea);
                box(p+V(-.061f,-1.125f,0),.444f,.111f,1.416f,golden);
            }
        }
        V p(1.63f,8.347f,0);
        pin(p,p-side(.166f),1.485f,sea,30);
        halo(p-side(.192f),along(),up(),1.39f,.105f,golden,30);
        for(float s:{-1.f,1.f}){
            V l=p+V(-.263f,-.83f,.67f*s),r=p+V(-.274f,.87f,-.62f*s);
            beam(l,r,.117f,chalked);
            beam(r+V(0,-.32f,-s*.306f),r+V(0,.203f,s*.223f),.183f,brass);
            beam(r+V(0,-.42f,-s*.207f),r+V(0,-.217f,-s*.41f),.094f,limestone);
        }
        pin(p-side(.24f),p-side(.41f),.095f,brass,9);
        pin(peak-up(.09f),peak+up(2.33f),.057f,iron,8);
        V pivot=peak+up(1.82f);
        beam(pivot-along(1.26f),pivot+along(1.29f),.058f,brass);
        tri(pivot+V(0,.266f,-.71f),pivot+V(0,-.266f,-.71f),pivot-along(1.36f),golden);
        quad(pivot+V(0,.222f,.76f),pivot+V(0,.39f,1.477f),pivot+V(0,-.39f,1.477f),pivot+V(0,-.222f,.76f),copper);
        m.globe(a.w(peak+up(2.34f)),V(.135f),brass);
    }
    void shed(){
        archRoof(1.08f,24.58f,0,8.55f,6.3f,6.18f,rust);
        crown();
        for(int i=0;i<6;i++){
            float x=2.24f+i*4.245f;
            for(float s:{-1.f,1.f}){
                V b(x,0,8.364f*s);
                box(b+up(.373f),.817f,.743f,.785f,stone);
                box(b+up(.77f),.873f,.154f,.849f,a.ash);
                box(b+up(3.54f),.46f,5.52f,.46f,oak);
                box(b+up(1.23f),.498f,.959f,.48f,sea);
                for(float y:{1.68f,5.17f,5.93f})box(b+up(y),.505f,.123f,.512f,bronze);
                beam(b+up(6.17f),{x,12.17f,0},.282f,oak);
                beam(b+up(3.86f),b+V(0,6.03f,-2.218f*s),.254f,oak);
                beam({x,6.15f,0},{x,9.18f,s*4.175f},.198f,oak);
                if(i==5)continue;
                V h=b+side(2.128f);
                beam(b+up(4.51f),b+V(1.48f,5.75f,0),.172f,oak);
                beam(h+V(.616f,5.75f,0),b+V(4.25f,4.51f,0),.172f,oak);
                if(i==0||i==2)continue;
                box(h+up(.64f),4.194f,1.28f,.331f,brick2);
                box(h+up(1.32f),4.221f,.16f,.436f,limestone);
                for(float y:{1.59f,4.64f})box(h+up(y),4.21f,.24f,.178f,sea);
                for(int j=-3;j<=3;j++)box(h+V(.512f*j,3.09f,0),.071f,3.16f,.148f,sea);
                for(int j=0;j<3;j++)box(h+up(2.33f+.741f*j),4.19f,.058f,.14f,oak);
                if(!m.staticExport){
                    V w=h+up(1.68f);
                    clearPane(w-side(2),w+side(2),w+side(2)+up(2.93f),w-side(2)+up(2.93f));
                }
            }
            beam({x,6.024f,-8.63f},{x,6.024f,8.63f},.318f,oak);
            box({x,9.04f,0},.256f,6.28f,.227f,oak);
            if(i%2==0)for(float s:{-1.f,1.f}){
                V lamp(x,4.78f,4.24f*s);
                pin(lamp+up(.48f),lamp+up(1.27f),.03f,iron);
                light(lamp);m.lamps.push_back({a.w(lamp),.71f});
            }
        }
        for(float s:{-1.f,1.f}){
            float z=8.39f*s;
            box({12.79f,5.91f,z},21.77f,.315f,.297f,oak);
            box({12.79f,5.57f,z},21.77f,.252f,.225f,sea);
            // A low tool rail each side, intentionally outside the carriage.
            box({23.64f,3.08f,4.165f*s},.26f,6.19f,8.42f,brick);
            for(int k=1;k<4;k++)box({23.46f,3.04f,2.08f*k*s},.23f,6.1f,.19f,oak);
            box({23.44f,3.01f,4.151f*s},.203f,.233f,8.31f,oak);
            V elbow(2.474f,5.88f,s*9.10f),foot(2.739f,.32f,s*8.79f);
            pin(elbow,foot+up(4.82f),.113f,copper,8);
            pin(foot+up(4.82f),foot,.113f,copper,8);
            pin(foot,foot+V(-.34f,-.19f,.138f*s),.118f,bronze,8);
            box(foot+V(-.5f,-.309f,0),.621f,.028f,.583f,a.wet);
            for(int j=-3;j<=3;j++)box(foot+V(-.5f+j*.074f,-.294f,0),.025f,.014f,.53f,iron);
        }
        tri({23.67f,12.34f,0},{23.67f,6.11f,8.49f},{23.67f,6.11f,-8.49f},lime);
        for(int i=-4;i<=4;i++){
            float z=i*1.61f,ht=6.04f-.721f*fabsf(z);
            box({23.56f,6.07f+ht/2,z},.31f,ht,.206f,oak);
        }
        // The annex masks the striking bench from a direct view of the quay.
        archRoof(3.27f,22.11f,12.373f,3.672f,4.17f,2.73f,slate);
        box({12.84f,2.04f,15.91f},17.82f,4.08f,.302f,brick2);
        box({21.54f,2.08f,12.41f},.32f,4.16f,7.24f,oak);
        for(float x:{4.17f,21.54f}){
            tri({x,6.83f,12.38f},{x,4.03f,8.62f},{x,4.03f,16.03f},lime);
            for(int j=-2;j<=2;j++){
                float z=12.37f+1.43f*j,h=2.585f-1.43f*fabsf(float(j))*.689f;
                box({x-.116f,4.11f+.5f*h,z},.251f,h,.137f,oak);
            }
            box({x,4.03f,12.37f},.372f,.216f,7.666f,sea);
        }
        for(float s:{-1.f,1.f}){
            float z=12.37f+1.793f*s;
            box({4.131f,2.04f,z},.33f,4.08f,3.59f,sea);
            for(int j=-4;j<=4;j++)box({3.932f,2.03f,z+j*.381f},.114f,3.92f,.357f,j%2?sea2:sea);
            for(float h:{.37f,2.18f,3.8f})box({3.831f,h,z},.139f,.15f,3.54f,sea);
            beam({3.831f,.41f,z+1.628f*s},{3.831f,2.22f,z-1.628f*s},.118f,willow);
            for(int k=-1;k<=1;k++)box({3.839f,3.04f,z+k*.869f},.093f,.98f,.714f,pane);
            halo({3.68f,1.49f,12.37f+.299f*s},along(),up(),.148f,.036f,brass);
            pin({3.91f,1.62f,12.37f+.299f*s},{3.67f,1.62f,12.37f+.299f*s},.062f,bronze);
        }
    }
    void windlass(){
        V o(14.69f,1.26f,0);
        // Horizontal haul drum. A fairlead under the drum prevents the
        // hauling rope chafing on the stone lip at the change of grade.
        for(float s:{-1.f,1.f}){
            V b=o+along(1.31f*s);
            box(b-up(.98f),2.89f,.548f,.731f,a.old);
            box(b-up(.262f),.46f,1.28f,.426f,oak);
            for(float t:{1.f,-1.f})beam(b+side(1.192f*t)-up(.712f),b,.26f,umber);
            box(b+up(.051f),.718f,.52f,.512f,lead);
            pin(o+along(.95f*s),o+along(1.084f*s),.785f,sea,24);
            halo(o+along(.92f*s),side(),up(),.721f,.066f,brass,24);
            V p=o+along(1.957f*s);
            for(int i=0;i<12;i++){
                V spoke(cosf(i*pi/6),sinf(i*pi/6),0);
                beam(p,p+spoke*1.041f,.081f,oak);
                pin(p+spoke*1.003f,p+spoke*1.003f+along(.277f*s),.046f,honey);
            }
            halo(p,side(),up(),1.028f,.14f,sea,30);
            halo(p+along(.077f*s),side(),up(),.997f,.047f,brass,30);
            pin(p,p+along(.157f*s),.239f,bronze,15);
            box({14.63f,.049f,2.697f*s},3.47f,.093f,.743f,plank);
            box({14.68f,.102f,2.69f*s},2.731f,.014f,.407f,honey*.8f);
        }
        pin(o-along(2.07f),o+along(2.07f),.141f,iron,10);
        pin(o-along(.978f),o+along(.978f),.541f,plank,18);
        for(int j=-10;j<=10;j++)halo(o+along(j*.086f),side(),up(),.575f,.084f,
                                          rope*(.84f+.14f*cosf(j*3.1f)),18);
        // The cable enters tangentially under the outer turn of the drum.
        pin(o-up(.579f)-along(.067f),o-up(.579f)+along(.07f),.048f,rope);
    }
    void sawbench(V p,bool dressed){
        for(float s:{-1.f,1.f}){
            V end=p+side(1.48f*s);
            for(float t:{-1.f,1.f}){
                box(end+V(0,.46f,.45f*t),.153f,.922f,.169f,oak);
                box(end+V(0,.071f,.45f*t),.163f,.143f,.18f,tar);
                beam(end+V(0,.247f,.45f*t),p+V(.933f*s,.88f,.45f*t),.083f,umber);
            }
            box(end+up(.35f),.14f,.13f,1.038f,oak);
        }
        box(p+up(.344f),3.06f,.123f,.14f,keel);
        for(int i=-2;i<=2;i++)box(p+V(0,.927f,i*.245f),3.64f,.134f,.243f,i==1?fresh:honey);
        if(!dressed)return;
        // The new plank is being planed to the curve of the old one.
        for(int i=-7;i<=7;i++){
            float x=i*.275f;
            auto b=[&](float t,float z){return p+V(t,1.061f,z+.061f*t*t);};
            quad(b(x-.14f,-.266f),b(x+.14f,-.266f),b(x+.14f,.177f),b(x-.14f,.177f),fresh);
            beam(b(x-.14f,.168f)-up(.03f),b(x+.14f,.168f)-up(.03f),.071f,honey);
            beam(b(x-.14f,-.249f)-up(.03f),b(x+.14f,-.249f)-up(.03f),.071f,honey);
        }
        V plane=p+V(.21f,1.068f,-.046f);
        box(plane+up(.066f),.537f,.125f,.168f,umber);
        box(plane+up(.009f),.568f,.017f,.178f,lead);
        beam(plane+V(-.058f,.04f,0),plane+V(.053f,.195f,0),.091f,iron);
        pin(plane+side(-.17f)+up(.11f),plane-side(.17f)+up(.193f),.034f,oak,8);
        m.globe(a.w(plane+V(-.161f,.193f,0)),V(.058f),honey);
        for(float s:{-1.f,1.f})beam(plane+V(.139f,.111f,.051f*s),plane+V(.179f,.234f,0),.037f,oak);
        beam(plane+V(.128f,.226f,0),plane+V(.236f,.236f,0),.052f,honey);
        V maul=p+V(-.626f,1.055f,.426f);
        pin(maul-side(.362f),maul+side(.071f),.031f,plank,8);
        pin(maul-along(.129f),maul+along(.129f),.082f,oak,10);
        for(float s:{-1.f,1.f})
            pin(maul+along(.119f*s),maul+along(.146f*s),.074f,honey,9);
        box(p+V(-1.15f,1.017f,-.37f),1.06f,.03f,.104f,bronze);
        box(p+V(-1.596f,1.02f,-.211f),.101f,.032f,.418f,iron);
        for(int i=0;i<16;i++)
            box(p+V(-1.479f+i*.049f,1.036f,-.38f),.009f,.009f,i%4?.026f:.053f,tar);
        // Fresh curls on top, a small swept bank below. Keep the aisle clean.
        uint32_t seed=88119;
        for(int i=0;i<51;i++){
            V origin=i<16?p+V(.643f+.613f*rnd(seed),1.032f,.29f+.251f*rnd(seed)):
                          p+V(-1.1f+.862f*rnd(seed),.031f,.547f+.255f*rnd(seed));
            float angle=rnd(seed)*tau;
            V t(cosf(angle),0,sinf(angle)),w(-t.z*.012f,0,t.x*.012f);
            V last=origin-up(.027f);
            for(int j=1;j<10;j++){
                float u=j*.784f;
                V next=origin+(t*sinf(u)-up(cosf(u)))*(.027f+.001f*j)+w*(j*.219f);
                quad(last-w,last+w,next+w,next-w,i%4==0?honey:fresh);
                last=next;
            }
        }
        for(float s:{-1.f,1.f}){
            V stop=p+V(s*1.44f,1.19f,.49f);
            pin(stop-up(.412f),stop,.026f,lead);
            beam(stop,stop-along(.244f),.052f,iron);
            pin(stop-along(.23f),stop-along(.23f)-up(.132f),.028f,bronze);
        }
    }
    void yard(){
        sawbench({8.31f,0,-5.81f},true);
        sawbench({7.52f,0,10.84f},false);
        // A few caulking irons and two bow saws at arm's reach.
        for(float x:{6.71f,9.83f})box({x,1.216f,-6.73f},.116f,2.454f,.165f,oak);
        for(int k=0;k<5;k++)box({8.256f,1.88f+.137f*k,-6.729f},3.423f,.131f,.125f,k==2?plank:umber);
        for(int j=0;j<7;j++){
            V p(6.992f+.18f*j,2.122f,-6.61f);
            pin(p+up(.134f),p,.036f,j==2||j==6?claret:honey,9,.047f);
            pin(p-up(.009f),p+up(.024f),.049f,bronze);
            float h=.35f+.079f*sinf(1.2f*j);
            pin(p,p-up(h),.018f,iron,6);
            box(p-up(h),.074f,.107f,.018f,pewter);
        }
        for(int j=0;j<2;j++){
            V p(8.97f,2.27f-.422f*j,-6.566f);
            float r=j?.56f:.718f;
            for(float s:{-1.f,1.f}){
                beam(p+V(r*s,-.27f,0),p+V((r-.042f)*s,.132f,0),.061f,honey);
                pin(p+V(r*s,.024f,0),p+V(r*s,.024f,-.132f),.022f,iron);
            }
            box(p+up(.093f),2*r-.079f,.024f,.022f,rope);
            box(p-up(.046f),2*r,.056f,.052f,oak);
            box(p-up(.219f),2*r,.041f,.016f,pewter);
        }
        for(int i=0;i<4;i++){
            float z=i<2?-6.41f:6.45f;
            float x=i%2==0?15.11f:20.53f;
            box({x,1.712f,z},.202f,3.43f,.219f,oak);
            for(int j=0;j<4;j++)box({x,.357f+.787f*j,z},.143f,.118f,1.883f,umber);
        }
        for(float s:{-1.f,1.f})for(int k=0;k<4;k++)for(int i=0;i<3;i++){
            float x=17.51f+.211f*sinf(i+k*2.f);
            float z=6.44f*s+(i<1?-.632f:.393f+(i-1)*.33f);
            for(int j=0;j<=i+1;j++)box({x-.067f*j,.464f+.787f*k+.083f*j,z},7.9f+.126f*j,.08f,.291f,
                    (j+i+k)%3?fresh:honey);
        }
        for(float s:{-1.f,1.f}){
            chest({3.28f,.012f,6.74f*s},1.281f,.716f,1.32f,true);
            coil({3.31f,.743f,6.747f*s},.417f);
            // Spare frames hang in the shade, a few bent to the same mould
            // as the gunwales outside.
            for(int k=0;k<4;k++){
                V p(23.167f,1.19f+1.196f*k,4.142f*s);
                for(int i=0;i<16;i++){
                    auto arc=[&](int j){return p+V(0,-.611f*cosf((j-8)*.205f),.288f*(j-8));};
                    beam(arc(i),arc(i+1),.155f,k==1?fresh:shellac);
                }
                for(float f:{-1.f,1.f})pin(p+V(-.223f,-.313f,f*1.77f),p+V(.36f,-.313f,f*1.77f),.042f,iron);
            }
        }
        for(float x:{6.3f,13.4f,22.3f})m.treeAt(on(a.w({x,0,21.62f})),x>20?9.2f:11.32f);
        for(V pt:{V(1.51f,-.061f,-17.6f),V(.84f,0,-6.82f),V(2.14f,0,14.19f)})m.lantern(a.w(pt),3.45f);
        // The boarding ladder stands at the far, intact side.
        for(float s:{-1.f,1.f}){
            V p=slip::track(-7.31f+s*.317f,3.08f);
            beam(p,p+V(0,3.373f,-1.364f),.081f,plank);
            if(s<0)for(int j=1;j<=10;j++){
                V r=p+V(0,.283f*j,-.114f*j);
                beam(r,r+V(.634f,.634f*slip::slope,0),.056f,honey);
            }
        }
    }
    void forecourt(){
        // A wet plank came off the port side. Its bolt holes are the pattern
        // for the new blank on the adjoining horse. Do not block the corner.
        for(float x:{2.77f,6.58f}){
            for(float z:{-11.84f,-10.81f}){
                for(float s:{-1.f,1.f})
                    beam({x,.88f,z},{x+.07f,.02f,z+.346f*s},.099f,oak);
                box({x,.34f,z},.083f,.083f,.482f,plank);
            }
            box({x,.911f,-11.325f},.155f,.144f,1.57f,umber);
        }
        for(int j=0;j<2;j++){
            for(int i=0;i<14;i++){
                float x=1.31f+.46f*i;
                auto piece=[&](float u){return V(u,.998f+.015f*(u-4.66f)*(u-4.66f),j?-11.72f:-10.97f);};
                plankRun(piece(x),piece(x+.46f),.091f,.332f,j?tar:fresh);
                if(j){
                    for(float f:{-1.f,1.f}){
                        V h=piece(x+.138f)+along(.101f*f);
                        pin(h+up(.043f),h+up(.055f),.026f,soot,7);
                    }
                }
            }
        }
        for(int i=0;i<3;i++){
            V p(9.31f+i*.827f,0,-11.073f+.5f*cosf(3.f*i));
            pin(p,p+up(.781f),.304f,oak,14,.359f);
            pin(p+up(.781f),p+up(.861f),.361f,plank,14);
            pin(p+up(.862f),p+up(.889f),.325f,i==0?tar:oak,14);
            for(float y:{.126f,.68f,.832f}){
                pin(p+up(y),p+up(y+.064f),.323f+.067f*y,i==1?bronze:iron,14);
            }
            if(!i)pin(p+up(.845f),p+V(.31f,1.26f,.14f),.031f,honey,7);
        }
        for(float z:{-15.86f,-9.33f,-4.57f,4.57f}){
            for(int i=0;i<6;i++){
                float w=i*.063f;
                box({1.412f+w,.004f,z},.041f,.009f,.71f-.04f*(i%3),i==3?iron:a.cut);
            }
        }
    }
    void build(){
        auto n=m.triangleCount();auto seed=m.seed;m.seed=60602;
        drain();hull();shed();windlass();yard();forecourt();
        m.seed=seed;
        printf("SLIP shipwright and slipway %zu triangles\n",m.triangleCount()-n);
    }
};
