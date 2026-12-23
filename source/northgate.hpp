// The grain road and the trading street. Dimensions are local metres.
// The old curtain bends south very sharply on the west side of the gate.
struct NorthGate : Wholesale {
    NorthGate(Block& town):Wholesale(town){}
    const Paint mortar{0x80766c,Stone}, grey{0xafa394,Stone}, wash{0xdbc9a8,Stone},
        verdigris{0x337076,Shingle}, slateBlue{0x29425c,Shingle},tileRed{0xb1442d,Shingle},
        umber{0x64372b,Wood},shadow{0x232933,Wood},painted{0x245366,Wood};
    void axis(){
        a.o=northgate::gate;a.x=northgate::X;a.z=northgate::Z;
    }
    V groundAt(float x,float z){return northgate::local(northgate::floor(x,z));}
    // Clear spans in the masonry. The soffit is continuous, with deep ribs
    // of dressed stone around the two faces. No flat wall hidden behind it.
    void vault(float x,float radius,float spring,float rise,int slices){
        const float depth=5.2f,cap=13.8f;
        auto rim=[&](float t,float band,float z){
            return V(x+(radius+band)*cosf(t),spring+(rise+band)*sinf(t),z);
        };
        float band=radius>3?.72f:.44f;
        for(int i=0;i<slices;i++){
            float t=pi*i/slices,u=pi*(i+1)/slices;
            quad(rim(t,0,-depth),rim(t,0,depth),rim(u,0,depth),rim(u,0,-depth),grey*.87f);
            for(float s:{-1.f,1.f}){
                float f=s*depth;
                V p=rim(t,0,f),q=rim(u,0,f);
                quad(p,q,V(q.x,cap,f),V(p.x,cap,f),grey);
                float r=i==slices/2?band*1.43f:band;
                float b0=t+.002f,b1=u-.002f,z=f+s*(i==slices/2?.41f:.263f);
                V l=rim(b0,r,z),h=rim(b1,r,z);
                Paint y=i%4==1?limestone:wash;
                quad(rim(b0,0,z),l,h,rim(b1,0,z),y);
                quad(l,h,rim(b1,r,f),rim(b0,r,f),y*.87f);
                quad(rim(b0,0,z),rim(b1,0,z),q,p,y*.86f);
            }
        }
        for(float s:{-1.f,1.f})for(float j:{-1.f,1.f}){
            int n=int(ceilf(spring/.54f));
            for(int i=0;i<n;i++)
                box({x+j*(radius+band*.5f),spring*(i+.5f)/n,s*(depth+.138f)},band,spring/n-.014f,.292f,
                    i<2?mortar:i%5==1?limestone:wash);
            box({x+j*(radius+band*.5f),spring,s*(depth+.21f)},band+.26f,.28f,.58f,pale);
        }
        // The plank curtains retract into the loft. The lower iron shoe and
        // guide channels stay visible from the ground on an ordinary day.
        for(float s:{-1.f,1.f}){
            float z=s*3.58f;
            for(float t:{-1.f,1.f})box({x+t*(radius-.035f),spring*.49f,z},.13f,spring*1.14f,.45f,iron);
            float shoe=northgate::shut?-.16f:spring+rise-.38f;
            int boards=int(ceilf(radius*4.6f));
            float w=2*radius/boards,h=spring+rise+.45f-shoe;
            // A recessed continuous tongue behind the joints seals the
            // meeting line of adjacent planks in each of the three openings.
            box({x,shoe+h*.5f,z},radius*2,h,.191f,oak);
            for(int i=0;i<boards;i++)
                box({x-radius+(i+.5f)*w,shoe+h*.5f,z},w-.009f,h,.254f,i%3==1?plank:oak);
            for(float dy=.18f;dy<h;dy+=1.49f){
                box({x,shoe+dy,z},radius*2,.246f,.33f,strap);
                for(int j=1;j<boards;j+=2){
                    V p(x-radius+j*w,shoe+dy,z+s*.163f);
                    pin(p,p+along(s*.06f),.051f,brass,6);
                }
            }
        }
    }
    void compass(V p,float r){
        pin(p,p+along(.135f),r,midnight,32);
        p=p+along(.166f);
        ring(p,r,.087f,gold,32);ring(p,r*.86f,.044f,brass,32);
        for(int i=0;i<8;i++){
            float t=i*pi/4;
            V f(cosf(t),sinf(t),0),u(-f.y,f.x,0);
            V top=p+f*(r*(i%2?.546f:i==2?.998f:.8f)),q=p+along(.12f);
            tri(q,p+u*(.141f*r)+f*(.158f*r),top,pale);
            tri(q,p-u*(.141f*r)+f*(.158f*r),top,gold);
        }
        pin(p+along(.112f),p+along(.22f),r*.136f,gold,12);
    }
    void turret(float s){
        // The old west stair is taller and carries the bell. Louvered lookouts
        // face the river, with an unobstructed view above the slate roofs.
        V base(s*16.85f,0,s<0?2.45f:-1.24f);
        float h=s<0?23.9f:21.2f;
        pin(base-up(2.4f),base+up(h),5.37f,grey,12);
        pin(base-up(1.5f),base+up(2.23f),5.84f,mortar,12,5.42f);
        for(float y:{2.24f,8.34f,14.11f,h-1.1f,h-.61f})
            pin(base+up(y),base+up(y+.31f),y>17?5.74f:5.515f,wash,12);
        for(int i=0;i<12;i++){
            float f=tau*(i+.5f)/12;
            V d(sinf(f),0,cosf(f)),l(d.z,0,-d.x);
            for(float y:{5.12f,11.32f,h-3.78f}){
                V p=base+d*5.218f+up(y);
                auto window=[&](V u,float wide,float height,Paint tint){
                    m.box(a.w(u),a.x*(l.x*wide)+a.z*(l.z*wide),up(height),a.x*(d.x*.083f)+a.z*(d.z*.083f),tint);
                };
                window(p,.507f,1.24f,wash);window(p+d*.125f,.331f,1.02f,dusk);
                window(p+d*.231f,.039f,1.028f,oak);window(p+d*.232f+up(.28f),.331f,.05f,oak);
                window(p+d*.25f-up(1.164f),.58f,.09f,limestone);
            }
            V p=base+up(h)+d*4.82f;
            pin(p-up(.48f),p+up(3.19f),.196f,oak,8);
            for(float t:{-1.f,1.f})beam(p+up(1.59f),p+up(3.05f)+l*(t*1.12f),.16f,oak);
            for(float y:{.37f,.98f,3.06f})beam(p+up(y)-l*1.32f,p+up(y)+l*1.32f,.172f,oak);
        }
        V p=base+up(h);
        pin(p-up(.462f),p,5.83f,limestone,12);
        pin(p+up(2.978f),p+up(3.54f),5.71f,oak,12);
        pin(p+up(3.47f),p+up(4.6f),6.1f,verdigris,12,4.73f);
        pin(p+up(4.59f),p+up(15),4.73f,slateBlue,12,.32f);
        pin(p+up(14.83f),p+up(17),.25f,brass,8,.059f);
        pin(p+up(15.3f),p+up(15.96f),.445f,gold,9,.27f);
        if(s<0){
            pin(p+up(1.01f),p+up(2.21f),1.28f,brass,16,.663f);
            pin(p+up(2.18f),p+up(3.02f),.654f,bronze,12,.419f);
            pin(p+up(.64f),p+up(1.2f),.22f,iron,9);
        }
    }
    void lintel(){
        namespace ng=northgate;
        axis();
        // Tie the drums back into the two oblique runs of the old wall.
        for(auto& edge:island.curtain){
            V u=world(edge[0],edge[1]),v=world(edge[2],edge[3]);
            if(!ng::joinBay(u,v))continue;
            V ends=on(sq(u-ng::gate)>sq(v-ng::gate)?u:v);
            V drum=ng::point(ng::local(ends).x<0?V(-16.85f,0,2.45f):V(16.85f,0,-1.24f));
            m.parapet(ends,drum,14.5f);
        }
        for(float s:{-1.f,1.f}){
            box({s*7.264f,6.395f,0},1.528f,14.81f,10.4f,grey);
            box({s*12.95f,6.395f,0},3.044f,14.81f,10.4f,grey);
            vault(s*9.728f,1.7f,3.32f,1.7f,13);
            turret(s);
        }
        vault(0,6.5f,5.92f,4.07f,25);
        box({0,14.055f,0},28.29f,.58f,10.98f,limestone);
        box({0,15.955f,0},28.83f,3.31f,10.63f,brick2);
        for(float s:{-1.f,1.f}){
            for(int j=-7;j<=7;j++){
                V p(j*1.821f,15.941f,s*5.38f);
                box(p,1.141f,2.26f,.227f,oak);
                box(p+along(.157f*s),.919f,1.96f,.124f,shade);
                box(p+along(.245f*s),.077f,2,.104f,pewter);
                box(p+along(.242f*s)+up(.346f),.976f,.083f,.118f,pewter);
                box(p-up(1.108f),1.35f,.147f,.59f,wash);
                beam(p+V(.82f,.95f,s*.028f),p+V(.82f,2.18f,s*1.094f),.15f,oak);
            }
            for(float y:{13.7f,17.48f})box({0,y,s*5.395f},30,.33f,.666f,oak);
            for(float r:{-1.f,1.f}){
                V p(s*9.71f,10.226f,r*5.311f);
                box(p,2.47f,6.32f,.18f,painted);
                for(float t:{-1.f,1.f})box(p+side(t*1.09f),.069f,6.32f,.218f,gold);
                for(int j=0;j<3;j++)box(p+up(-2.71f+j*.22f),2.41f,.068f,.22f,ochre);
            }
            m.beam(a.w({0,17.68f,s*6.64f}),a.w({0,22.88f,0}),.33f,31.38f,slateBlue,a.x);
        }
        // Crown on the outer and inner face. The archway itself stays clear.
        for(float f:{-1.f,1.f}){
            if(f<0){a.x=-ng::X;a.z=-ng::Z;}
            else axis();
            pin({0,12.305f,5.18f},{0,12.305f,5.959f},1.409f,mortar,32);
            compass({0,12.305f,5.947f},1.446f);
            for(float s:{-1.f,1.f}){
                pin({s*9.71f,11.107f,5.369f},{s*9.71f,11.107f,5.574f},.881f,oak,24);
                compass({s*9.71f,11.107f,5.552f},.93f);
            }
            for(float s:{-1.f,1.f}){
                V p(s*7.27f,4.16f,5.93f);
                box(p+up(.36f),.111f,.142f,1.52f,iron);lampAt(p,.42f,1.87f);
            }
        }
        axis();
        for(float s:{-1.f,1.f}){
            lampAt({s*5.84f,5.06f,0},1.71f,1.8f);
            lampAt({s*9.728f,3.61f,0},1.74f,1.25f);
        }
    }
    // Goods change hands on the long counters, under the hoist rather
    // than across the through lane. Full casks become jars and bales bolts.
    void jar(V p,float r,int i){
        Paint c=i%2?Paint(0xc34e12,Wall):Paint(0xe6971e,Wall);
        pin(p,p+up(r*1.52f),r*.86f,c,9,r);pin(p+up(r*1.52f),p+up(r*2.04f),r,c,9,.62f*r);
        pin(p+up(2*r),p+up(2.24f*r),.75f*r,salt,9);
        pin(p+up(1.98f*r),p+up(2.05f*r),.782f*r,wine,9);
        box(p+V(0,.93f*r,-r*.964f),.95f*r,.69f*r,.066f*r,sail);
        pin(p+V(0,.981f*r,-r),p+V(0,.981f*r,-r*1.041f),r*.232f,claret,6);
        pin(p+up(1.66f*r),p+up(1.71f*r),.936f*r,brass,9);
    }
    void display(V p,int id,Paint frame){
        // Narrow leaded lights over a dark timber back and a shallow shelf.
        box(p,4.44f,3.15f,.262f,frame);
        for(int j=0;j<4;j++){
            V u=p+V(1.044f*(j-1.5f),.44f,-.149f);
            box(u,.93f,1.92f,.104f,dusk);
            for(float s:{-1.f,1.f})box(u+V(s*.222f,0,-.069f),.034f,1.963f,.037f,brass);
            for(int k=-1;k<=1;k++)box(u+V(0,.595f*k,-.073f),.935f,.043f,.042f,plank);
            V lower=p+V(1.032f*(j-1.5f),-1.034f,-.159f);
            box(lower,.957f,.829f,.113f,oak);
            box(lower-along(.071f),.784f,.67f,.06f,frame);
        }
        box(p+V(0,-.63f,-.236f),4.56f,.129f,.453f,honey);
        if(id%3==2||id==7)for(int j=-2;j<=2;j++){
            V u=p+V(j*.748f,-.556f,-.318f);
            if(id==2)jar(u,.152f,j);
            else for(int k=0;k<=1;k++)
                box(u+up(.068f+k*.139f),.588f,.125f,.198f,k?plum:saffron);
        }
    }
    void sort(V p,int id){
        // West side handles the longer bundles, east side the perishables.
        if(id==0||id==5){crate(p,true,false,id==0?fruit:citrus);crate(p+side(1.2f),true,true);}
        else if(id==1||id==3){grain(p,.437f,false);grain(p+side(1.03f),.512f,true);}
        else if(id==2||id==10){cask(p,.493f);cask(p+side(1.073f),.405f);}
        else if(id==6){for(int j=0;j<4;j++)box(p+V(.627f,.078f+j*.156f,0),2.51f,.15f,.84f,j%2?honey:plank);}
        else {bale(p+side(.55f),id%3);if(id!=8)bale(p+side(.55f)+up(.736f),2);}
        V counter(3.63f,.932f,-1.57f);
        for(int j=-1;j<2;j++){
            V u=counter+side(j*1.136f);
            if(id==0||id==5)basket(u,id==0?(j==0?2:0):1);
            else if(id==1||id==3)grain(u,.265f,j!=0);
            else if(id==2){
                // A little barrel on a cradle, a brass tap and an empty
                // measuring cup beneath it. Full jars go to the other end.
                if(j>0){
                    V c=u+up(.623f);
                    for(float t:{-1.f,1.f}){
                        pin(c,c+along(t*.394f),.364f,plank,12,.301f);
                        pin(c+along(.27f*t),c+along(.32f*t),.343f,strap,12);
                        box(u+V(.235f*t,.161f,0),.11f,.326f,.65f,husk);
                    }
                    pin(c-along(.394f),c-along(.416f),.264f,honey,12);
                    V tap=c+V(0,-.122f,-.41f);
                    pin(tap,tap-along(.199f),.047f,brass,8);
                    pin(tap-along(.168f)-up(.091f),tap-along(.168f)+up(.107f),.037f,gold,8);
                    box(tap+V(0,.112f,-.168f),.16f,.032f,.044f,oak);
                    box(u+V(0,.043f,-.516f),.58f,.08f,.61f,plank);
                    pin(u+V(0,.081f,-.575f),u+V(0,.241f,-.575f),.095f,brass,9,.142f);
                    pin(u+V(0,.242f,-.575f),u+V(0,.248f,-.575f),.118f,husk,9);
                }else{
                    for(int t=-1;t<=1;t++)jar(u+side(t*.304f)-along(.242f),.127f+.009f*(t+1),t+j);
                    for(float t:{-1.f,1.f})jar(u+side(t*.197f)+along(.147f),.174f,j);
                }
            }
            else if(id==9)coil(u,.367f,5);
            else if(id==10)basket(u,2);
            else if(id==6)chest(u,.969f,.47f,.663f,true);
            else if(id==8){
                for(int g=0;g<4;g++)
                    box(u+up(.039f+g*.074f),.807f,.072f,.593f,g==3?salt:sail);
                box(u+up(.154f),.044f,.33f,.634f,madder);
            }else{
                Paint dye=j<0?plum:j==0?canopy:saffron;
                for(int g=0;g<3;g++){
                    V s=u+V(-.269f+.261f*g,.024f,0);
                    pin(s,s+up(.971f+g*.12f),.132f,dye,10);
                    pin(s+up(.936f+g*.12f),s+up(.999f+g*.12f),.1f,linen,10);
                }
            }
        }
    }
    void signboard(V p,int id){
        if(id<2||id==6||id==7||id==4||id==3||id==5){
            emblem(p,id==6?2:id==7||id==4?3:id==3?1:id==5?0:id,.91f);return;
        }
        pin(p,p-along(.112f),.954f,painted,24);
        p=p-along(.159f);ring(p,.902f,.057f,gold,24);
        if(id==2){
            for(int i=-1;i<=1;i++){
                V j=p+V(i*.312f,i==0?-.314f:.228f,-.02f);
                pin(j,j-along(.064f),.289f,ochre,6);
                pin(j-along(.07f),j-along(.109f),.194f,midnight,6);
            }
        }else if(id==8){
            for(float s:{-1.f,1.f}){
                V k=p+V(.587f*s,.125f,0);
                quad(p-up(.483f),p+up(.21f),k+up(.295f),k-up(.38f),s<0?linen:chalkWhite);
            }
            beam(p-up(.538f),p+up(.267f),.066f,gold);
        }else if(id==9){
            for(float s:{-1.f,1.f})ring(p+side(s*.21f),.367f,.093f,s>0?gold:chalkWhite,14);
        }else{
            for(float s:{-1.f,1.f})for(int g=0;g<2;g++){
                V q=p+up(-.345f+g*.41f),d(s*(.592f-g*.13f),.398f,0);
                quad(q,q+side(s*.324f),q+d,q+up(.385f),g?gold:lime);
            }
            beam(p-up(.668f),p+up(.544f),.081f,gold);
        }
    }
    void sash(V p,float width,float height,Paint trimPaint,bool slats){
        box(p,width+.263f,height+.24f,.203f,trimPaint);
        box(p-along(.121f),width,height,.087f,shade);
        box(p-along(.176f),.097f,height,.065f,cream);
        box(p+V(0,height*.126f,-.18f),width,.071f,.075f,cream);
        box(p+V(0,-height*.5f-.13f,-.102f),width+.493f,.216f,.473f,wash);
        if(slats)for(float s:{-1.f,1.f}){
            V q=p+side((width*.71f+.154f)*s);
            box(q,.4f*width,height,.132f,trimPaint);
            for(float f:{-.33f,.33f})box(q+V(0,f*height,-.082f),.42f*width,.076f,.058f,oak);
        }
    }
    void handcart(V p,int id){
        // Narrow two-wheel carts stop beside the doors, clear of the walk.
        V axle=p+up(.51f);
        pin(axle-side(1.01f),axle+side(1.01f),.08f,iron,8);
        for(float s:{-1.f,1.f}){
            V h=axle+side(.821f*s);
            halo(h,up(),along(),.478f,.078f,iron,14);
            halo(h,up(),along(),.413f,.092f,oak,14);
            for(int i=0;i<5;i++){
                V r(0,.391f*sinf(i*pi/5),.391f*cosf(i*pi/5));
                beam(h-r,h+r,.043f,honey);
            }
            pin(h-side(.164f),h+side(.164f),.127f,oak,9);
            beam(p+V(s*.53f,.519f,1.11f),p+V(s*.53f,.892f,-2.43f),.091f,plank);
            box(p+V(s*.59f,.334f,-.88f),.079f,.76f,.107f,oak);
            box(p+V(s*.636f,.958f,.06f),.065f,.507f,2.237f,plank);
            box(p+V(0,.961f,.06f+s*1.083f),1.281f,.498f,.077f,honey);
        }
        box(p+V(0,.698f,.06f),1.33f,.127f,2.21f,oak);
        for(int k=0;k<2;k++){
            V pos=p+V(0,.766f,-.422f+k*.997f);
            if(id==1||id==3)grain(pos,.462f,true);
            else if(id==2||id==10)cask(pos,.393f);
            else chest(pos,1.014f,.54f,.791f,true);
        }
    }
    void business(northgate::Premises h){
        namespace ng=northgate;
        int i=h.trade;
        a.o=ng::shopfront(h);a.z=ng::X*h.sign;a.x=-ng::Z*h.sign;
        float b0=h.width*.5f,t=h.height,rise=4.442f+(i%3)*1.27f,depth=14+(i%3)*1.6f;
        const unsigned colors[]={0xc46746,0xdbad60,0xb95632,0xe1d4ae,0x66988e,0xd99767,
                                 0xad5341,0x5b9394,0xe2c493,0x935145,0xb9a762};
        Paint paint(colors[i],i==3||i==6||i==9?Brick:Wall);
        Paint joinery=i%3==0?fir:i%3==1?claret:painted;
        Paint tiles=i%3==2?tileRed:i%3?slateBlue:verdigris;
        auto first=m.tris.size();
        // Raised oak threshold over the sloping street, with a worn ramp.
        V c(0,t,depth/2);
        box({0,(t-1.93f)*.5f,depth*.5f},h.width,t+1.93f,depth,paint);
        box({0,-.592f,depth*.5f},h.width+.077f,1.819f,depth+.078f,a.old);
        box({0,4.687f,depth*.5f},h.width+.072f,.259f,depth+.354f,oak);
        box({0,.121f,-1.23f},h.width-.076f,.451f,2.53f,scree);
        box({0,-.659f,-1.242f},h.width-.117f,1.331f,2.459f,a.old);
        for(float f:{-1.f,1.f}){
            V u=c+along(depth*.5f*f);
            tri(u-side(b0),u+side(b0),u+up(rise),paint);
            for(float s:{-1.f,1.f}){
                V e=u+side(b0*s)+along(.185f*f);
                beam(e,u+up(rise)+along(.185f*f),.336f,wash);
                box({s*(b0-.21f),t*.5f,f<0?-.075f:depth+.07f},.42f,t,.332f,i%2==1?oak:wash);
            }
            box(u,.069f,rise*.94f,.23f,oak);
            box(u,h.width+.418f,.261f,.317f,oak);
        }
        for(float s:{-1.f,1.f}){
            m.beam(a.w(c+side((b0+.32f)*s)),a.w(c+up(rise+.302f)),.29f,depth+.53f,tiles,a.z);
            box(c+side(b0*s),.481f,.312f,depth+.48f,oak);
        }
        box(c+up(rise+.401f),.273f,.199f,depth+.55f,tiles);
        box({b0*.564f,t+rise*.445f,depth*.731f},1.146f,rise*1.37f,.954f,brick2);
        box({b0*.564f,t+rise*1.13f,depth*.731f},1.354f,.33f,1.133f,limestone);
        if(i==1||i==4||i==6||i==8)for(float s:{-1.f,1.f}){
            // Brick steps rising above the eaves on the older stores.
            for(int j=0;j<5;j++){
                float x=b0*(.9f-j*.2f);
                float y=t+rise*(.2f+j*.2f)+.55f;
                box({x*s,(y+t)*.5f,-.15f},.201f*b0,y-t,.551f,paint);
                box({x*s,y,-.15f},.204f*b0,.199f,.659f,wash);
            }
        }else{
            for(int j=-3;j<=3;j++){
                float x=j*b0*.208f,l=rise*(1-fabsf(x)/b0);
                box({x,t+.48f*l,-.09f},.153f,l,.171f,oak);
            }
            for(float s:{-1.f,1.f})beam({s*b0*.736f,t+.082f,-.126f},{s*.19f*b0,t+rise*.505f,-.126f},.139f,oak);
        }
        // Double plank doors, loading hatch and projecting pulley.
        float dock=-2.21f;
        for(float s:{-1.f,1.f}){
            V p(dock+s*1.199f,2.31f,-.127f);
            box(p,2.36f,3.913f,.163f,joinery);
            for(float y:{-1.474f,.03f,1.47f})box(p+V(0,y,-.123f),2.331f,.136f,.106f,oak);
            beam(p+V(s*1.04f,-1.4f,-.127f),p+V(-s*1.04f,1.4f,-.127f),.166f,oak);
            box(p+V(s*1.264f,0,-.071f),.214f,4.233f,.298f,oak);
            pin(p+V(-s*.975f,-.4f,-.221f),p+V(-s*.975f,-.4f,-.33f),.091f,brass);
        }
        box({dock,4.361f,-.181f},5.288f,.276f,.475f,honey);
        for(int j=-2;j<=2;j++)box({dock+j*.97f,.376f,-.491f},.953f,.076f,.586f,j==1?wash:mortar);
        for(int j=-2;j<=2;j++)for(int k=0;k<2;k++){
            float w=b0*.394f,ht=(t-4.79f)*.5f;
            sash({w*j,4.783f+(k+.5f)*ht,-.08f},1.265f,ht*.637f,joinery,(i+j+k)%3!=0);
        }
        if(i%2){
            for(int j=-2;j<=2;j++)box({b0*.394f*(j+.5f),.5f*(t+4.78f),-.108f},.137f,t-4.78f,.209f,oak);
            box({0,(t+4.78f)*.5f,-.139f},h.width,.18f,.23f,oak);
        }
        if(i==0||i==7||i==10)garden({0,(t+4.78f)*.5f+.263f,-.427f},2.07f);
        V hoist(dock,t-.14f,-.124f);
        box(hoist-along(1.43f),.269f,.294f,3.64f,oak);
        beam(hoist-up(1.493f),hoist-along(1.992f),.196f,oak);
        V sheave=hoist+V(0,-.179f,-2.892f);
        pin(sheave-side(.127f),sheave+side(.127f),.272f,brass,11);
        pin(sheave+along(.218f),sheave+V(0,4.91f-sheave.y,.218f),.032f,rope);
        halo({dock,4.802f,sheave.z+.217f},side(),up(),.136f,.045f,iron,9);
        signboard({0,t+rise*.418f,-.547f},i);
        display({3.594f,2.293f,-.052f},i,joinery);
        box({3.63f,.866f,-1.57f},3.78f,.13f,1.02f,plank);
        for(float s:{-1.f,1.f})for(float f:{-1.f,1.f})
            box({3.63f+1.639f*s,.59f,-1.57f+f*.401f},.098f,.557f,.098f,oak);
        awning({3.565f,4.18f,-.19f},5.332f,i%4==0?wine:i%4==1?canopy:i%4==2?saffron:plum,2.87f);
        box({.76f,4.324f,-.659f},.112f,.135f,1.54f,iron);
        lampAt({.762f,3.694f,-1.287f},.615f,.98f);
        // Keep the original parcel IDs stable on other streets. Infill
        // workshops get addresses after the old survey, with their own wear.
        V center=a.o+a.z*(depth*.5f);
        int address=i<int(m.laneLots.size())?m.laneLots[i]:keepAddress(center,-a.z,h.width,t,depth,-2,-1,-1);
        auto& owner=properties.at(address);
        owner.p=center;owner.f=-a.z;owner.width=h.width;owner.height=t;owner.depth=depth;
        owner.use=.888f;owner.care=.54f+.097f*(i%5);
        m.assignLot(first,address);
        for(float s:{-1.f,1.f}){
            V q={dock+s*1.353f,.357f,-2.505f};
            V low=on(a.w(q-along(1.525f)));
            V v=q-along(1.525f);v.y+=low.y-a.w(v).y+.024f;
            box(q+up(.079f),.114f,.149f,.164f,iron);
            rampPts[s>0?1:0]=v;
        }
        V lip(dock,.356f,-2.508f);
        quad(lip-side(1.36f),lip+side(1.36f),rampPts[1],rampPts[0],scree);
        auto openStall=[&]{
            sort({dock-.61f,.349f,-1.276f},i);
            if(i%2==0){
                V u(-5.88f,0,-3.39f);u.y=on(a.w(u)).y-a.o.y;
                handcart(u,i);
            }
        };
        if(!m.staticExport)show(i,openStall,ng::bushels);else if(ng::serving(i,9))openStall();
        if(!m.staticExport){
            V p(2.816f,0,-3.361f);p.y=on(a.w(p)).y-a.o.y;
            namespace n=meridian::noon;
            auto who=[&](V u,V f,int cloth,n::Activity act){
                V o=a.w(u);
                n::Resident person{meridian::local(o),{dot(f,E),0,dot(f,N)},1.64f+.034f*(cloth%4),cloth,act,-1};
                show(i,[&]{meridian::Close<Block>{m}.person(person,true);},ng::staff);
                m.hands.back().hub=o;
            };
            who(p,a.z,11+i,i%2?n::Read:n::Chat);
            if(i%2==0)who({i==2?2.58f:4.67f,.348f,-.714f},-a.z,20+i,n::Serve);
        }
    }
    V rampPts[2];
    void wagon(V p,int kind){
        // Stopped in the former approach, not on the new curve. Chock the
        // four wheels independently on the slight crossfall of the old road.
        box(p+up(.769f),1.915f,.171f,4.594f,oak);
        for(float s:{-1.f,1.f}){
            for(float t:{-1.f,1.f}){
                V hub=p+V(1.107f*s,.563f,1.392f*t);
                hub.y+=on(a.w(hub)).y-a.w(p).y;
                pin(hub-side(.163f),hub+side(.163f),.144f,honey);
                halo(hub,up(),along(),.494f,.119f,oak,14);
                halo(hub,up(),along(),.546f,.047f,iron,14);
                for(int g=0;g<5;g++){
                    V spoke=V(0,.49f*sinf(g*pi/5),.49f*cosf(g*pi/5));
                    beam(hub-spoke,hub+spoke,.077f,plank);
                }
                box(hub+V(0,-.451f,t*.398f),.18f,.227f,.214f,husk);
            }
            box(p+V(.914f*s,1.064f,0),.134f,.495f,4.572f,color(kind));
            beam(p+V(.737f*s,.72f,1),p+V(.737f*s,.876f,4.032f),.116f,husk);
        }
        box(p+V(0,1.059f,-2.198f),1.718f,.473f,.102f,honey);
        for(int j=-1;j<=1;j++){
            V q=p+V(0,.864f,j*1.362f);
            if(kind==1)for(float s:{-1.f,1.f})grain(q+side(s*.404f),.393f,true);
            else bale(q,j+1);
        }
    }
    void turn(){
        namespace ng=northgate;
        // A short lay-by on the original track and a place to return crates.
        // Neither the arch nor the through traffic is obstructed.
        for(float x:{-58.f,-42.f}){
            a.o=ng::floor(x,-2.317f);a.z=ng::X;a.x=-ng::Z;
            if(!m.staticExport)show(3,[&]{wagon({},x<-45?1:3);},ng::bushels);
            else if(!ng::shut)wagon({},3);
        }
        axis();
        for(float x:{-68.f,-49.f,-30.f}){
            V u=groundAt(x,4.627f);
            m.treeAt(a.w(u),8.417f-.043f*x);
            m.leaves(a.w(u+up(.114f)),{1.276f,.42f,1.183f},66);
            m.lantern(a.w(groundAt(x+2.26f,3.67f)),3.61f);
        }
        for(int i=0;i<3;i++){
            V p=groundAt(-46.6f+1.33f*i,1.56f);
            crate(p,false);if(i==2)crate(p+up(.519f),false);
        }
        // Short groups of windbreaks. Leave the two market exits and the
        // bridge junction open for sight lines from the driver's seat.
        for(int i=1;i<=3;i++){
            V h=ng::node(i),d=flat(ng::node(i+1)-h);
            for(int j=0;j<6;j++){
                V r=on(h+d*(.201f+j*.108f)+rightOf(unit(d))*(j<3?13.22f:-13.71f));
                if(wholesale::lot(r))continue;
                if(j==1||j==4)m.treeAt(r,9.271f+i*.861f);
                else m.copse(r,8.78f+.678f*j,false);
            }
        }
    }
    void avenue(){
        using namespace northgate;
        axis();
        float walked=0,post=33;
        for(int i=0;i<roadPoints-1;i++){
            V p=node(i),q=node(i+1);
            float length=len(flat(q-p));
            for(;post<walked+length;post+=28){
                float d=(post-walked)/length;
                V t=mix(p,q,d),f=unit(flat(q-p));
                if(sq(t-gate)<48*48||sq(t-node(1))<19*19||sq(t-world(-1207,1305))<19*19)continue;
                for(float sign:{-1.f,1.f}){
                    // Keep the outer shoulder free where long carts begin
                    // their approach to the turn and the former road forks.
                    V root=on(t+rightOf(f)*(sign*(sq(t-gate)<165*165?12.81f:10.62f)));
                    if(wholesale::lot(root))continue;
                    m.rod(root-up(.271f),root+up(.778f),.218f,stone,7,.173f);
                    m.rod(root+up(.713f),root+up(.809f),.188f,iron,7);
                    if(int(post/28)%3==0&&sign>0)m.lantern(root,3.891f);
                }
            }
            walked+=length;
        }
        for(float s:{-1.f,1.f})for(int j=0;j<6;j++){
            V u=groundAt(s*10.939f,23+j*21.f);
            if(s<0&&j==0)continue;
            pin(u-up(.114f),u+up(.526f),.162f,mortar,7,.181f);
            pin(u+up(.498f),u+up(.602f),.203f,iron,7);
            if((j+(s>0))%3==0)m.lantern(a.w(u),3.65f);
        }
        // A rest on the old diagonal. The water trough is off the cart line.
        V p=groundAt(-15.933f,33.2f);
        box(p-up(.163f),2.57f,.758f,5.91f,mortar);
        box(p+up(.473f),1.52f,.491f,4.91f,grey);
        box(p+up(.727f),1.296f,.095f,4.73f,Paint(0x568587,Glass));
        for(float s:{-1.f,1.f}){
            box(p+V(.821f*s,.628f,0),.256f,.741f,5.31f,wash);
            box(p+V(0,.629f,2.534f*s),1.792f,.735f,.201f,wash);
        }
        pin(p-along(2.14f),p+V(0,2.27f,-2.14f),.227f,teal);
        pin(p+V(0,1.76f,-2.14f),p+V(0,1.76f,-1.25f),.085f,brass);
        pin(p+V(0,1.76f,-1.25f),p+V(0,1.559f,-1.25f),.086f,brass);
        // The lever, pivot and retaining rings belong to a hand pump.
        V pump=p-along(2.14f);
        for(float y:{.971f,1.052f,1.95f,2.248f})
            pin(pump+up(y),pump+up(y+.056f),.251f,brass,11);
        pin(pump+up(2.304f),pump+up(2.497f),.238f,teal,11,.051f);
        pin(pump+V(.069f,2.117f,0),pump+V(.462f,2.117f,0),.114f,brass,8);
        beam(pump+V(.341f,2.117f,0),pump+V(.997f,1.369f,0),.092f,iron);
        pin(pump+V(.97f,1.387f,0),pump+V(1.309f,1.29f,0),.086f,honey,8);
        for(int j=0;j<5;j++)for(float s:{-1.f,1.f}){
            V q=p+V(.949f*s,.655f,j-1.99f);
            box(q,.021f,.613f,.026f,mortar);
            if(j%2)halo(q+side(s*.092f),up(),along(),.118f,.031f,iron,9);
        }
        for(float z:{27.5f,41.8f}){
            V u=groundAt(-17.393f,z);
            pin(u-up(.63f),u+up(.39f),1.54f,grey,10);
            pin(u+up(.389f),u+up(.419f),1.319f,oak,10);
            m.treeAt(a.w(u+up(.408f)),z<30?8.93f:10.34f);
            m.leaves(a.w(u+up(.486f)),{1.06f,.34f,1.09f},98,7);
            V seat=u+side(1.947f);
            box(seat+up(.534f),.622f,.128f,2.82f,plank);
            box(seat+V(-.29f,.977f,0),.126f,.291f,2.82f,honey);
            for(float s:{-1.f,1.f}){
                box(seat+V(0,.115f,s*1.06f),.521f,.719f,.157f,oak);
                box(seat+V(-.263f,.739f,s*1.06f),.086f,.741f,.106f,iron);
            }
            if(z>40)basket(seat+up(.608f)-along(.789f),-1);
        }
    }
    void build(){
        size_t count=m.triangleCount();
        auto original=m.seed;m.seed=231121;
        avenue();turn();lintel();
        for(auto h:northgate::houses)business(h);
        m.seed=original;
        printf("GRAIN ROAD %zu miter sections, %zu former lots, %zu merchants, %zu triangles\n",
            std::size(northgate::highway),m.laneLots.size(),std::size(northgate::houses),m.triangleCount()-count);
    }
};
