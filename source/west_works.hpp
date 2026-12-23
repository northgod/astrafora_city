// Included inside Block. Both waterworks are drawn in surveyed local metres.
// +x downstream, +z towards the left bank. All moving water is on the river
// mesh itself. Neither the bridge nor the scow occupies the mid-channel run.
struct WestWorks {
    Block& m;
    V o=intake::gate,x=intake::D,z=intake::L;
    const Paint old{0x948473,Stone},wet{0x53574a,Stone},moss{0x566341,Leaf},
        ash{0xd5c7ab,Stone},tar{0x342826,Wood},wood{0x855035,Wood},rope{0xbe9864,Wood},
        patina{0x397371,Metal},brass{0xbe8444,Metal},rust{0x9e4b31,Shingle},
        cut{0x696762,Stone},milk{0xf1d9a8,Wall},sand{0xd6b073,Plain};
    V w(V p)const{return o+x*p.x+up(p.y)+z*p.z;}
    void box(V p,float a,float h,float b,Paint c){m.box(w(p),x*(a/2),up(h/2),z*(b/2),c);}
    void bar(V a,V b,float r,Paint c){m.beam(w(a),w(b),r,r,c);}
    void pin(V a,V b,float r,Paint c,int n=7,float endRadius=-1){m.rod(w(a),w(b),r,c,n,endRadius);}
    void link(V a,V b,float sag,float r,Paint c){
        V p=a;
        for(int j=1;j<=9;j++){
            float u=j/9.f;
            V q=mix(a,b,u)-up(4*sag*u*(1-u));pin(p,q,r,c,5);p=q;
        }
    }
    void wheel(V p,float r,int n,Paint paint){
        V a=p+along(r);
        for(int i=1;i<=n;i++){
            float f=tau*i/n;
            V b=p+(up(sinf(f))+along(cosf(f)))*r;
            bar(a,b,r*.121f,paint);
            if(i%2==0)bar(p,b,r*.078f,paint);
            m.rod(w(b-side(.078f)),w(b+side(.078f)),r*.045f,brass,5);
            a=b;
        }
        pin(p-side(.136f),p+side(.136f),r*.182f,iron,10);
        pin(p+side(.131f),p+side(.19f),r*.111f,brass,8);
    }
    // Ridge parallel to x. Timber verge boards, copper ridge and staggered
    // cross ties visible looking up from a boat.
    void roof(V p,float a,float b,float rise,Paint tile){
        V ridge=p+up(rise);
        for(float sign:{-1.f,1.f}){
            V e=p+along(sign*b/2);
            m.beam(w(e),w(ridge),.136f,a,tile,x);
            bar(e-side(a/2),e+side(a/2),.135f,tar);
            for(float end:{-1.f,1.f})bar(e+side(end*a/2),ridge+side(end*a/2),.165f,wood);
            for(int j=0;j<=int(a);j++){
                V t=side(a*(j/float(int(a))-.5f))-up(.132f);
                bar(e+t,ridge+t,.11f,oak);
            }
        }
        pin(ridge-side(a*.52f),ridge+side(a*.52f),.112f,patina,8);
        for(float sign:{-1.f,1.f}){
            V top=ridge+side(sign*a*.49f);
            pin(top,top+up(.88f),.031f,iron);
            m.globe(w(top+up(.53f)),V(.102f),brass,7,4);
        }
    }
    void pane(V p,float a,float h){
        box(p,.12f,h+.26f,a+.22f,tar);box(p+side(.067f),.061f,h,a,Paint(0x46717a,Glass));
        for(int j=-1;j<=1;j++)box(p+V(.117f,0,j*.47f*a),.075f,h+.08f,.052f,wood);
        for(int j=-1;j<=1;j++)box(p+V(.114f,j*h*.25f,0),.06f,.055f,a,j==0?oak:wood);
        box(p+V(.09f,-h/2-.104f,0),.24f,.15f,a+.36f,ash);
    }
    void lodge(V base,float a,float b,float h,Paint tile){
        box(base+up(h/2),a,h,b,milk);
        for(float sign:{-1.f,1.f}){
            V centre=base+side(sign*(a/2+.018f));
            V e=centre+up(h);
            m.triangle(w(e-along(b/2)),w(e+along(b/2)),w(e+up(b*.58f)),milk);
            for(float d:{-.49f,0.f,.49f}){
                V u=centre+along(b*d);
                bar(u,u+up(h+(d==0?b*.58f:0)),.177f,oak);
                if(d!=0)bar(u+up(.2f),centre+along(d*b*.48f)+up(h*.68f),.132f,wood);
            }
            for(float y:{.14f,h*.7f,h})box(centre+up(y),.17f,.16f,b+.14f,tar);
            for(float d:{-.49f,0.f,.49f}){
                V u=base+V(d*a,0,sign*b/2);
                bar(u,u+up(h),.16f,oak);
            }
            box(base+V(0,h-.074f,sign*b/2),a,.19f,.19f,tar);
            pane(base+V(a/2+.04f,h*.462f,sign*b*.237f),b*.241f,h*.392f);
            box(base+V(0,h*.43f,sign*(b/2+.026f)),1.42f,1.1f,.099f,tar);
            for(float d:{-.32f,.32f})box(base+V(d,h*.43f,sign*(b/2+.078f)),.556f,.95f,.034f,Paint(0x5b7a83,Glass));
        }
        roof(base+up(h-.26f),a+.94f,b+.92f,b*.58f+.33f,tile);
        V stack=base+V(-a*.26f,h+.36f,b*.26f);
        box(stack,.76f,b*.98f,.78f,Paint(0x914c37,Brick));
        box(stack+up(b*.46f),.87f,.24f,.93f,cut);
    }
    void door(V p,float sideZ){
        auto set=[&](float a,float h,float d,float width,float height,float depth,Paint v){
            box(p+V(a,h,d*sideZ),width,height,depth,v);
        };
        set(0,1.41f,0,1.98f,2.82f,.215f,tar);
        for(int j=-3;j<=3;j++)set(j*.226f,1.298f,.112f,.215f,2.565f,.06f,j%3?wood:oak);
        for(float y:{.46f,2.31f})set(0,y,.161f,1.66f,.125f,.081f,iron);
        set(0,.053f,.2f,2.15f,.106f,.67f,stone);
        set(0,2.756f,.095f,2.28f,.24f,.341f,wood);
        set(.54f,1.29f,.243f,.126f,.134f,.113f,brass);
        m.beam(w(p+up(3.27f)),w(p+V(0,2.92f,sideZ*1.04f)),.168f,2.58f,patina,x);
        for(float s:{-1.f,1.f})bar(p+V(s,2.44f,.16f*sideZ),p+V(s,2.97f,.86f*sideZ),.123f,oak);
    }
    void pier(float y){
        // Old submerged base, later pale cap and projecting cutwater.
        box({-.46f,1.75f,y},4.16f,4.94f,1.02f,old);
        for(int row=0;row<10;row++){
            float h=.16f+.404f*row;
            Paint c=row<2?wet:row==2?cut:row==8?ash:old*(.88f+.045f*((row+int(fabsf(y)))%5));
            float a=row<3?1.39f:1.16f;
            box({-.47f,h,y},4.38f,.394f,a,c);
            for(float sign:{-1.f,1.f}){
                V p(sign>0?1.72f:-2.66f,h,y);
                V u=x*(sign*a*.26f)+z*(a*.253f),v=x*(sign*a*.26f)-z*(a*.253f);
                m.box(w(p),u,up(.194f),v,c);
                if(row<4&&row%2==0)
                    box(p+V(sign*a*.35f,.04f,.024f),.19f,.082f,.45f,moss);
            }
        }
        box({-.46f,3.95f,y},4.64f,.23f,1.37f,cut);
        box({-.46f,4.12f,y},4.76f,.18f,1.54f,ash);
        for(float sideZ:{-.61f,.61f}){
            box({-.46f,2.52f,y+sideZ},.26f,4.15f,.129f,iron);
            box({1.39f,2.55f,y+sideZ},.216f,3.41f,.11f,wood);
        }
        // Two downstream gauges, with zero at the city datum. The first
        // two decimetres are submerged at the ordinary lower-pool level.
        if(fabsf(y)>9&&fabsf(y)<10){
            for(float h:{.74f,2.84f})box({2.367f,h,y},.36f,.161f,.29f,iron);
            box({2.474f,1.6f,y},.106f,3.48f,.311f,tar);
            for(int k=0;k<=32;k++)
                box({2.54f,k*.1f,y+.023f},.03f,.03f,k%5?.127f:.249f,k%5?milk:gold);
        }
    }
    void leaf(float c){
        for(int i=0;i<7;i++)box({-.45f,1.294f+i*.336f,c},.244f,.327f,4.59f,i%3?wood:oak);
        for(float sign:{-1.f,1.f}){
            V centre(-.29f,2.23f,c+sign*1.79f);
            box(centre,.127f,2.38f,.156f,iron);
            for(int j=-3;j<=3;j++)pin(centre+up(j*.336f),centre+V(.112f,j*.336f,0),.048f,brass);
            bar({-.2f,3.29f,c+sign*1.74f},{-.2f,1.27f,c},.144f,tar);
            V bearing(-.44f,5.74f,c+sign*1.79f);
            box(bearing-up(.745f),.29f,1.84f,.252f,tar);
            pin(bearing-along(.291f),bearing+along(.291f),.232f,iron,12);
            for(int i=-2;i<=2;i++){
                V q=bearing+along(i*.059f);
                pin(q,q+along(.043f),.246f,brass,10);
            }
            pin(bearing+side(.225f),centre+up(.77f),.043f,iron);
        }
        box({-.42f,1.146f,c},.36f,.115f,4.63f,tar);
        pin({-.44f,5.74f,c-2.16f},{-.44f,5.74f,c+2.16f},.124f,oak,10);
        box({-.42f,5.65f,c},.51f,.53f,.45f,patina);
        pin({-.43f,5.7f,c},{.421f,5.7f,c},.082f,iron);
        wheel({.43f,5.7f,c},.772f,16,patina);
        pin({.46f,5.7f,c+.695f},{.749f,5.7f,c+.695f},.052f,wood);
    }
    #include "keeper_set.hpp"
    #include "backwater_set.hpp"
    #include "bed_garden.hpp"
    void gateWorks(){
        for(float sign:{-1.f,1.f}){
            for(float v:{3.72f,9.48f,15.24f})pier(sign*v);
            for(float v:{6.6f,12.36f})leaf(sign*v);
            box({-.62f,.038f,sign*9.48f},1.28f,1.19f,11.58f,wet);
            // A crown of steep slate above each side of the boat passage.
            float s=sign*3.72f;
            for(float i:{-1.f,1.f}){
                V post(i*1.43f-.49f,4.26f,s);
                box(post+up(1.38f),.31f,3.f,.31f,oak);
                bar(post+up(1.86f),post+V(-i,2.71f,0),.18f,wood);
                bar(post+up(1.86f),post+V(0,2.73f,sign*1.26f),.158f,wood);
            }
            box({-.5f,7.11f,s},3.74f,.36f,2.12f,wood);
            box({-.5f,7.42f,s},3.13f,.49f,1.84f,milk);
            roof({-.5f,7.59f,s},4.3f,3.28f,2.34f,slate);
            for(float e:{-1.f,1.f}){
                V centre(-.5f+1.56f*e,7.67f,s);
                m.triangle(w(centre-along(1.48f)),w(centre+along(1.48f)),w(centre+up(2.17f)),milk);
                for(float h:{0.f,.77f})box(centre+up(h),.172f,.116f,2.96f-1.51f*h,oak);
                bar(centre,centre+up(2.17f),.146f,tar);
                for(float d:{-1.f,1.f})bar(centre+along(d*1.48f),centre+up(2.17f),.145f,wood);
            }
            for(float v:{3.72f,15.24f})m.lantern(w({1.586f,4.202f,sign*v}),2.58f);
            for(float u:{-1.96f,1.17f}){
                box({u,4.061f,sign*9.42f},.271f,.338f,11.68f,tar);
                for(float v:{3.72f,9.48f,15.24f}){
                    for(float dir:{-1.f,1.f})
                        if((v>4||dir==1)&&(v<15||dir==-1))
                            bar({u,2.679f,sign*v},{u,4.02f,sign*(v+2.09f*dir)},.237f,wood);
                }
            }
            // Long retaining wall and alternating tie courses.
            box({.25f,1.622f,sign*17.85f},34.7f,5.394f,4.55f,old);
            for(int j=0;j<14;j++){
                V p((j-6.5f)*2.46f,0,sign*15.55f);
                box(p+up(.32f),2.45f,1.78f,.281f,wet);
                box(p+up(1.36f),2.437f,.324f,.264f,j%3==0?moss:cut);
                box(p+up(4.324f),2.448f,.367f,.66f,ash);
                if(j%3==0)box(p+up(2.02f),.716f,4.53f,.55f,old);
            }
            box({0,4.49f,sign*19.59f},12.9f,.59f,8.1f,Paint(0xb0a18b,Street));
            for(int j=0;j<5;j++)box({0,4.677f-j*.084f,sign*(23.8f+.34f*j)},6.43f,.229f,.362f,ash);
        }
        // A clear span of over six metres with a shallow segmental arch.
        for(float u:{-1.93f,1.166f}){
            V last(u,2.97f,-3.328f);
            for(int j=1;j<=16;j++){
                float d=(j-8)/8.f;
                V b(u,3.976f-d*d*1.006f,3.328f*d);
                m.beam(w(last),w(b),.358f,.414f,j==8||j==9?ash:old,x);
                last=b;
            }
        }
        box({-.43f,4.175f,0},3.59f,.25f,31.3f,oak);
        for(int i=-56;i<=56;i++)box({-.43f,4.374f,i*.284f},3.82f,.16f,.275f,i%7?wood:plank);
        for(float u:{-2.185f,1.296f}){
            for(int i=-18;i<=18;i++){
                float v=i*.844f;
                box({u,4.938f,v},.104f,1.084f,.104f,tar);
                if(i%3==0)box({u,5.495f,v},.154f,.166f,.151f,brass);
            }
            for(float h:{4.64f,5.36f})box({u,h,0},.141f,.133f,30.55f,wood);
            for(int i=-6;i<6;i++)bar({u,4.67f,i*2.532f},{u,5.36f,(i+1)*2.532f},.068f,iron);
        }
        for(float v:{-1.f,1.f})for(int i=0;i<3;i++)
            box({-.43f,4.403f+i*.116f,v*(15.07f+i*.38f)},3.54f,.301f,.395f,ash);
        box({-.46f,7.05f,0},.36f,.29f,7.9f,oak);
        wheel({-.192f,7.11f,0},.669f,12,brass);
        watchHouse();
        lodge({-.67f,4.785f,-20.91f},5.48f,4.17f,4.76f,slate);
        for(float sign:{-1.f,1.f}){
            if(sign<0)door({-.53f,4.789f,18.85f*sign},-sign);
            crate({3.86f,4.797f,20.78f*sign});
            crate({4.31f,4.797f,21.94f*sign},.893f);
            m.barrel(w({3.26f,4.801f,18.573f*sign}));
            for(int i=0;i<4;i++){
                V a(4.31f+i*3.05f,4.477f,15.61f*sign);
                bollard(a,.98f);
                if(i)link(a-side(3.05f)+up(.74f),a+up(.74f),.38f,.032f,rope);
            }
        }
    }
    void crate(V p,float a=1.2f){
        box(p+up(.425f*a),a,.849f*a,.961f*a,wood);
        for(float i:{-.46f,.46f}){
            box(p+V(i*a,.43f*a,0),.124f,.89f*a,1.04f*a,plank);
            box(p+V(0,(.42f+i*.74f)*a,0),1.065f*a,.105f,1.05f*a,tar);
        }
        bar(p+V(-.39f,.12f,-.52f)*a,p+V(.39f,.76f,-.52f)*a,.083f,plank);
    }
    void bollard(V p,float h=1.12f){
        pin(p-up(1.4f),p+up(h),.169f,tar,9);
        for(float u:{.12f,.23f,.46f})
            pin(p+up(h-u),p+up(h-u+.074f),.193f,u==.12f?iron:rope,9);
        pin(p+up(h-.025f),p+up(h+.048f),.18f,wood,9);
    }
    void dredger(){
        // Shallow open hold, water-stained strakes and a cargo of wet spoil.
        V mid(-20,.21f,28.65f);
        auto hull=[&](float u,float v,float s){
            float end=fabsf(u*u*u);
            return mid+V((6.31f+.47f*v)*u,.87f*v+.35f*end,s*(1.62f+.29f*v)*(1-.68f*end));
        };
        for(float s:{-1.f,1.f}){
            for(int j=-7;j<7;j++){
                float a=j/7.f,b=(j+1)/7.f;
                for(int k=-1;k<4;k++){
                    float y=k*.25f;
                    V p=hull(a,y,s),q=hull(b,y,s),r=hull(b,y+.25f,s),t=hull(a,y+.25f,s);
                    m.quad(w(p),w(q),w(r),w(t),k<=0?tar:k==3?patina:wood);
                    bar(t,r,k==3?.126f:.035f,k==3?plank:oak);
                }
                bar(hull(a,.08f,s),hull(a,1.02f,s),.092f,tar);
                if(s>0)m.quad(w(hull(a,.07f,1)),w(hull(b,.07f,1)),
                    w(hull(b,.07f,-1)),w(hull(a,.07f,-1)),oak);
                if(s>0&&riverbed::enabled){
                    V p0=hull(a,-.25f,1),p1=hull(b,-.25f,1),p2=hull(b,-.25f,-1),p3=hull(a,-.25f,-1);
                    m.quad(w(p0),w(p1),w(p2),w(p3),tar);
                    for(int rib=-2;rib<=2;rib++)
                        bar(mix(p0,p3,.5f+.177f*rib),mix(p1,p2,.5f+.177f*rib),.063f,wood*.71f);
                }
            }
            V a=hull(s,-.25f,-1),b=hull(s,-.25f,1),c=hull(s,1,1),d=hull(s,1,-1);
            m.quad(w(a),w(b),w(c),w(d),oak);bar(c,d,.14f,plank);
            bar(hull(s*.72f,.82f,-1),hull(s*.72f,.82f,1),.181f,plank);
            V hook=hull(s*.81f,.94f,1);
            V tie=V(-20+s*7.31f,.19f,32.31f);
            bollard(tie,1.39f);link(hook,tie+up(1.03f),.54f,.034f,rope);
        }
        for(int j=-1;j<=1;j++){
            V p=mid+V(j*2.21f,.114f,j*.12f);
            Paint cargo=sand*(.72f+.09f*j);
            if(!riverbed::enabled)m.globe(w(p),V(1.667f,.83f-.17f*j,1.438f),cargo,10,6);
            else{
                // Only the exposed heap, down to the planks. A full ellipsoid
                // used to continue through the keel when seen from below.
                auto crest=[&](int k,int i){
                    float a=tau*i/12,r=cosf(k*pi/8);
                    return w(p+V(1.667f*cosf(a)*r,(.83f-.17f*j)*sinf(k*pi/8),1.385f*sinf(a)*r));
                };
                for(int k=0;k<4;k++)for(int i=0;i<12;i++)
                    m.quad(crest(k,i),crest(k,i+1),crest(k+1,i+1),crest(k+1,i),cargo);
            }
        }
        pin(mid+V(-5.61f,1.14f,-.94f),mid+V(.54f,.95f,-1.38f),.071f,plank);
        m.barrel(w(mid+V(4.87f,.251f,0)));
    }
    void derrick(){
        V b(-20,7.65f,35.81f);
        // Stone footing, swing post, braced jib, windlass and two-part hoist.
        pin(b,b+up(.53f),1.21f,cut,12);
        pin(b+up(.53f),b+up(.75f),1.02f,ash,12);
        pin(b+up(.75f),b+up(6.71f),.37f,oak,10);
        for(float h:{.79f,1.1f,5.66f,6.51f})pin(b+up(h),b+up(h+.165f),.405f,patina,10);
        for(float s:{-1.f,1.f}){
            V c=b+side(s*.32f);
            bar(c+V(0,5.61f,1.47f),c+V(0,5.61f,-7.61f),.323f,wood);
            bar(c+up(1.35f),c+V(0,5.6f,-5.12f),.291f,oak);
            pin(c+up(6.62f),c+V(0,5.74f,-7.15f),.043f,iron);
            pin(c+up(6.62f),c+V(0,1.04f,3.15f),.055f,iron);
            box(c+V(0,.54f,3.15f),.52f,1.13f,.65f,cut);
        }
        V spool=b+V(0,2.13f,1.21f),tip=b+V(0,5.61f,-7.17f);
        wheel(spool+side(1.16f),1.216f,16,oak);
        pin(spool-side(.92f),spool+side(1.2f),.219f,iron,9);
        for(int i=-5;i<=5;i++)pin(spool+side(.105f*i),spool+side(.105f*i+.097f),.387f,rope,10);
        for(float s:{-1.f,1.f})bar(spool+side(.84f*s),spool+V(.84f*s,-2.13f,0),.239f,oak);
        pin(tip-side(.45f),tip+side(.45f),.329f,iron,12);
        pin(spool+side(.246f),b+V(.246f,5.96f,1.21f),.042f,rope);
        pin(b+V(.246f,5.96f,1.21f),tip+up(.33f),.042f,rope);
        V bucket(-20,2.57f,28.64f);
        for(float s:{-1.f,1.f}){
            pin(tip+along(s*.246f),bucket+up(2.28f),.039f,rope);
            pin(bucket+up(2.28f),bucket+V(.79f*s,1.12f,0),.046f,iron);
        }
        pin(bucket+up(2.08f),bucket+up(2.43f),.153f,iron);
        m.rod(w(bucket),w(bucket+up(1.13f)),.59f,wood,12,.84f);
        for(float h:{.11f,.29f,.94f,1.07f})pin(bucket+up(h),bucket+up(h+.083f),.64f+h*.22f,iron,12);
        m.globe(w(bucket+up(1.13f)),V(.81f,.23f,.805f),sand*.81f);
    }
    void stair(){
        // 36 rises from +1.17 m to +7.65 m. A landing after every 12.
        // Recess in the exposed face still reads across the repaired stones.
        float start=-41.36f;
        const float tread=(-25.02f-start-2*1.79f)/34;
        V prev;
        for(int i=0;i<36;i++){
            float end=start+((i%12==11&&i<35)?1.79f:tread);
            float dx=end-start,h=1.17f+(i+1)*.18f,mid=(start+end)/2;
            box({mid,h*.5f-.244f,36.17f},dx+.005f,h+.486f,4.86f,i<8?wet:old);
            box({mid-.022f,h-.061f,36.2f},dx+.04f,.122f,4.8f,i<3?cut:i==18||i==21?ash:stone);
            float v=fminf(2.384f,h);
            box({mid,v/2,33.69f},dx-.006f,v,.34f,i%4?wet:cut);
            if(h>2.44f){
                box({mid,2.422f,33.69f},dx,.076f,.245f,tar);
                box({mid,(h+2.46f)*.5f,33.69f},dx-.006f,h-2.46f,.34f,i%7?old:ash);
                box({mid,2.481f,33.69f},dx-.007f,.043f,.357f,trim);
            }
            box({mid,h+.043f,33.65f},dx-.006f,.132f,.497f,i%6==3?ash:stone);
            if(i%4==0||i%12==11||i==35){
                V foot(mid,h+.096f,33.64f);
                pin(foot,foot+up(.89f),.049f,iron);
                pin(foot+up(.77f),foot+up(.93f),.069f,brass);
                if(i)bar(prev,foot+up(.9f),.086f,oak);
                prev=foot+up(.9f);
            }
            start=end;
        }
        for(int j=0;j<53;j++)box({-41.56f+j*.32f,.988f,32.17f},.311f,.36f,2.95f,wood*(j%8?.96f:1.15f));
        for(int j=0;j<11;j++){
            V foot(-41.5f+j*1.65f,1.167f,30.99f);
            float y;
            if(riverbed::level(riverbed::local(w(foot)),y))pin({foot.x,y-.18f,foot.z},foot+up(.15f),.153f,tar);
            else pin(foot-up(1.83f),foot+up(.15f),.153f,tar);
            if(j%3==0&&j!=9)bollard(foot,.68f);
        }
        box({-44.26f,.29f,34.9f},5.74f,1.76f,7.55f,cut);
        for(float u:{-41.85f,-33.77f,-25.12f})m.lantern(w({u,1.169f,31.25f}),2.82f);
        m.barrel(w({-43.62f,1.174f,36.23f}));crate({-44.64f,1.174f,35.19f});
    }
    void wharf(){
        o=intake::pond;x=intake::A;z=intake::B;
        // The raised forecourt projects out of the old bank. The planked
        // strip at its foot is replaceable independently of the stone stair.
        box({-27,3.15f,47.11f},40,8.5f,17.21f,old);
        box({-16.11f,3.23f,36.14f},17.82f,8.35f,5.03f,old);
        box({-27,7.51f,47.12f},40.56f,.28f,17.64f,Paint(0xb5a58a,Street));
        box({-16.11f,7.51f,35.83f},17.82f,.28f,4.94f,Paint(0xb5a58a,Street));
        for(int i=0;i<10;i++){
            V p(-24.1f+i*1.784f,0,33.54f);
            box(p+up(.834f),1.777f,3.15f,.37f,i%4?wet:cut);
            box(p+up(2.423f),1.777f,.098f,.23f,tar);
            box(p+up(2.51f),1.777f,.067f,.38f,ash);
            box(p+up(7.442f),1.769f,.404f,.89f,ash);
            if(i%3==0){
                box(p+up(3.39f),1.12f,7.53f,.92f,old);
                box(p+up(.76f),1.26f,2.65f,1.21f,wet);
                box(p+up(2.36f),1.25f,.36f,1.25f,cut);
                box(p+up(6.87f),1.36f,.542f,1.34f,stone);
                V brace=p+V(0,6.7f,-.82f);
                for(float s:{-1.f,1.f})bar(brace,brace+V(s*1.31f,.61f,0),.27f,wood);
            }
        }
        for(int i=0;i<18;i++){
            V p(-46.4f+i*1.22f,0,38.56f);
            box(p+up(7.44f),1.2f,.38f,.64f,ash);
            if(i%3==0){
                box(p+up(6.41f),.49f,1.64f,.49f,cut);
                box(p+up(8.08f),.456f,1.1f,.452f,stone);
            }
        }
        bar({-46.5f,8.62f,38.53f},{-28.09f,8.62f,38.53f},.17f,wood);
        stair();dredger();derrick();
        lodge({-38.4f,7.65f,44.68f},9.62f,6.63f,4.47f,rust);
        lodge({-13.67f,7.65f,46.96f},6.55f,8.21f,6.81f,slate);
        for(int j=0;j<4;j++){
            V p(-41.5f+2.1f*j,9.97f,41.29f);
            box(p,1.66f,2.85f,.164f,tar);
            for(int k=-1;k<2;k++)box(p+side(.471f*k),.411f,2.51f,.188f,Paint(0x537987,Glass));
            box(p,1.76f,.13f,.26f,oak);
            box(p-up(1.51f),1.79f,.162f,.54f,ash);
        }
        door({-13.68f,7.65f,42.821f},-1);
        // The loft opens onto the weighing yard. Short projecting lintel
        // for hoisting sacks up to the store and an iron strap on each leaf.
        V hatch(-17.01f,11.45f,46.96f);
        box(hatch,.154f,3.21f,2.97f,tar);
        for(int i=-4;i<=4;i++)box(hatch+V(-.091f,0,i*.296f),.078f,2.91f,.285f,i%3?wood:plank);
        for(float h:{-1.08f,.98f})box(hatch+V(-.151f,h,0),.069f,.163f,2.73f,iron);
        box(hatch-up(1.66f),.738f,.17f,3.31f,ash);
        box(hatch+V(-.61f,2.39f,0),2.38f,.242f,.254f,tar);
        bar(hatch+V(-1.52f,2.4f,0),hatch+V(.22f,3.53f,0),.126f,wood);
        pin(hatch+V(-1.41f,2.33f,0),hatch+V(-1.41f,1.1f,0),.024f,rope);
        for(float sideZ:{-1.f,1.f}){
            V p=hatch+along(2.78f*sideZ);
            box(p,.148f,2.12f,1.07f,oak);
            for(float u:{-.223f,.223f})box(p+V(-.09f,0,u),.081f,1.9f,.394f,Paint(0x537987,Glass));
            box(p-side(.127f),.081f,.105f,1.11f,wood);
        }
        for(float u:{-16.02f,-11.51f}){
            box({u,10.13f,42.8f},1.18f,2.86f,.188f,tar);
            for(float e:{-1.f,1.f})box({u+.24f*e,10.14f,42.68f},.422f,2.596f,.083f,Paint(0x385c6e,Glass));
            box({u,10.14f,42.62f},1.23f,.09f,.11f,wood);
        }
        // Covered scales and open bins for draining sand.
        for(float j:{-1.f,1.f})for(float i:{-1.f,1.f})
            box({-26+i*3.32f,9.57f,45.5f+j*2.21f},.268f,3.84f,.26f,tar);
        roof({-26,11.4f,45.5f},8.43f,5.83f,2.03f,rust);
        for(int i=0;i<3;i++){
            V p(-28.29f+i*2.32f,7.65f,45.37f);
            box(p+up(.4f),2.22f,.82f,3.4f,wood);
            m.globe(w(p+up(.76f)),V(1.14f,.75f+i*.15f,1.51f),sand*(.78f+.1f*i),9,5);
        }
        for(int i=0;i<6;i++){
            V p(-14.56f+1.41f*(i%3),7.65f,35.78f+1.49f*(i/3));
            crate(p);if(i>=4)crate(p+up(1.045f),1.f);
        }
        for(int i=0;i<5;i++)m.barrel(w({-32.5f+.88f*i,7.658f,40.4f+.141f*(i%2)}));
        for(float u:{-46.1f,-26.15f,-8.33f})
            m.lantern(w({u,7.655f,u<-25?38.99f:34.7f}),3.4f);
        for(int i=0;i<20;i++)m.copse(w({-82+5.55f*i,0,61+4.3f*sinf(i*4.7f)}),9.61f+2.54f*cosf(i*.95f));
        for(int i=0;i<15;i++){
            float u=-3.2f+i*4.93f;
            float bankZ=52*sqrtf(1-u*u/(92*92));
            m.copse(w({u,0,bankZ+3.97f+1.62f*sinf(2.61f*i)}),8.56f+2.29f*cosf(4.2f*i));
            V p=w({u,0,bankZ+1.18f});
            float h=on(p).y;
            V a=p+up(h+.09f);
            m.rod(a-up(.36f),a+up(1.02f),.132f,oak,7);
            if(i>0){
                V b=w({u-4.93f,0,52*sqrtf(1-(u-4.93f)*(u-4.93f)/(92*92))+1.18f});
                b=on(b)+up(.09f);
                for(float v:{.31f,.91f})m.beam(b+up(v),a+up(v),.119f,.121f,wood,up());
            }
        }
        for(int i=0;i<10;i++){
            float u=-85+i*3.9f;
            m.copse(w({u,0,52*sqrtf(1-u*u/(92*92))+2.75f+1.12f*cosf(i*2.6f)}),8.32f+2.12f*cosf(i*1.93f));
        }
    }
    void build(){
        auto saved=m.seed;m.seed=81217;
        gateWorks();fishLanding();riverGarden();
        submergedGarden();
        for(int i=0;i<18;i++){
            float s=i%2?1.f:-1.f;
            float u=-33+4.4f*i;
            float offset=fabsf(u)<7?5.37f:0;
            m.copse(w({u,0,s*(26+offset+3.73f*sinf(i*2.54f))}),8.78f+2.63f*sinf(i*2.1f));
        }
        wharf();m.seed=saved;
    }
};
