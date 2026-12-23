// The wagon lane behind the wholesalers. All four fronts share the same
// iron ties, sill heights and oak, but each opens onto a different trade.
struct Mews : NorthGate {
    Mews(Block& city):NorthGate(city){}
    const Paint tealDoor{0x266967,Wood}, soot{0x40383c,Brick}, rust{0xa3442e,Brick},
        frameWood{0x643b27,Wood}, plaster{0xf5d8a1,Wall},skyDoor{0x436c83,Wood},
        hay{0xdbac49,Fabric}, oat{0xecd294,Fabric},bowl{0xeae1c6,Plain};
    #include "draught.hpp"
    int job=0;
    void turnTo(V p,bool north=false){
        a.o=ostler::yard(p.x,p.z,p.y);
        a.z=north?northgate::Z:northgate::X;
        a.x=north?northgate::X:-northgate::Z;
    }
    V contact(float x,float z){
        V p(x,0,z);p.y=on(a.w(p)).y-a.o.y;return p;
    }
    template<class F>void when(int shift,F draw){
        if(m.staticExport){if(ostler::awake(shift,8))draw();}
        else show(shift,draw,ostler::shiftTag);
    }
    void figure(int shift,V p,V f,int cloth,meridian::noon::Activity act){
        if(m.staticExport)return;
        V pos=a.w(p),d=a.x*f.x+a.z*f.z;
        meridian::noon::Resident person{meridian::local(pos),{dot(d,E),0,dot(d,N)},1.68f+.027f*(cloth%4),cloth,act,-1};
        show(shift,[&]{meridian::Close<Block>{m}.person(person,true);},ostler::staffTag);
        m.hands.back().hub=pos;
    }
    void number(size_t start,float width,float depth,float ht,float care){
        V c=a.o+a.z*(.5f*depth);
        int id=job<int(m.stableLots.size())?m.stableLots[job]:keepAddress(c,-a.z,width,ht,depth,-2,-1,-1);
        auto& h=properties.at(id);
        h.p=c;h.f=-a.z;h.width=width;h.height=ht;h.depth=depth;h.use=.91f;h.care=care;
        m.assignLot(start,id);++job;
    }
    void chimney(V p,float height,bool black){
        box(p+up(height*.5f),1.429f,height,1.33f,black?rust:brick);
        for(int j=0;j<2;j++)box(p+up(height-.117f-.525f*j),1.607f,.171f,1.522f,black?soot:cream);
        for(float s:{-1.f,1.f}){
            pin(p+V(s*.346f,height,0),p+V(s*.346f,height+.716f,0),.276f,black?soot:brick,9,.19f);
            pin(p+V(s*.346f,height+.647f,0),p+V(s*.346f,height+.766f,0),.275f,tar,9);
        }
    }
    // All shed dimensions refer to the front sill. Open front, roof with
    // a real underside, projecting eave, braced gables and reused oak.
    void span(float width,float depth,float floorY,float eave,float rise,int bays,Paint wall,Paint tiles,Paint trim){
        float h=width*.5f,z=depth*.5f;
        box({0,(floorY-1.13f)*.5f,z},width,floorY+1.095f,depth,grey);
        box({0,floorY-.058f,z},width,.116f,depth,scree);
        box({0,floorY-.205f,-.05f},width,.37f,.168f,grey);
        box({0,(eave-.76f)*.5f,depth},width,eave+.76f,.21f,wall);
        for(float s:{-1.f,1.f}){
            V g(h*s,eave,z);
            box({s*h,(eave-.88f)*.5f,z},.19f,eave+.88f,depth,wall);
            box({s*(h-.126f),floorY+.434f,z},.153f,.873f,depth,rust);
            tri(g-along(z),g+along(z),g+up(rise),wall);
            beam(g-along(z),g+along(z),.226f,oak);
            beam(g+up(rise),g,.227f,oak);
            for(float f:{-1.f,1.f}){
                beam(g+along(f*z),g+up(rise),.198f,oak);
                beam(g+along(z*f*.68f),g+up(rise*.637f),.112f,oak);
            }
            V top(0,eave+rise+.168f,z),end(0,eave-.369f,z+s*(z+1.12f));
            m.beam(a.w(top),a.w(end),.231f,width+.92f,tiles,a.x);
            box(end-up(.106f),width+1.02f,.274f,.207f,frameWood);
            for(float u:{-1.f,1.f})beam(top+side(u*(h+.476f)),end+side(u*(h+.476f)),.235f,trim);
            for(int k=1;k<=4;k++)box(mix(top,end,.2f*k)+up(.134f),width+.91f,.047f,.087f,tiles*.84f);
        }
        box({0,eave+rise+.299f,z},width+1,.196f,.357f,tiles*.84f);
        for(float f:{0.f,depth})box({0,eave-.19f,f},width+.53f,.376f,.39f,oak);
        for(int i=0;i<=bays;i++){
            V toe((float(i)/bays-.5f)*width,0,0);
            box(toe+up(eave*.5f),.281f,eave,.324f,frameWood);
            box(toe+up(floorY-.114f),.406f,1.223f,.461f,grey);
            box(toe+up(floorY+.49f),.439f,.135f,.489f,wash);
            box(toe+up(floorY+1.133f)-along(.178f),.25f,1.196f,.081f,i==1?honey:trim);
            for(float y:{.712f,1.566f})pin(toe+V(0,y+floorY,-.219f),toe+V(0,y+floorY,-.244f),.035f,iron);
            for(int end:{-1,1})if((end>0&&i<bays)||(end<0&&i>0))
                beam(toe+up(eave-1.345f),toe+V(end*1.339f,eave-.185f,0),.153f,oak);
            beam(toe+up(eave-.327f),toe+V(0,eave-.327f,depth),.167f,frameWood);
            beam(toe+up(eave-.34f),toe+V(0,eave+rise-.224f,z),.167f,oak);
        }
        // One repaired downpipe drains into the back corner of each shed.
        V c(h+.209f,0,depth+.171f);
        pin(c-up(.51f),c+up(eave-.393f),.089f,copper);
        pin(c+up(eave-.39f),c+up(eave-.186f),.116f,copper,8,.221f);
        for(int i=1;i<eave-1;i+=2)pin(c+up(float(i)),c+up(i+.125f),.116f,i==1?brass:iron);
    }
    void brow(float w,float y,Paint c){
        box({0,y,0},w,.403f,.468f,c);
        box({0,y+.221f,-.062f},w+.214f,.066f,.478f,honey);
        for(float s:{-1.f,1.f})for(int i=0;i<4;i++){
            float x=(w*.49f-.293f*i)*s;
            pin({x,y,-.22f},{x,y,-.251f},.038f,brass);
        }
    }
    void cobbleRamp(float x,float y,float length,float w){
        V u(x-w*.5f,y+.013f,.016f),v=u+side(w);
        V l=contact(u.x,-length)+up(.021f),r=contact(v.x,-length)+up(.021f);
        quad(u,v,r,l,scree);
        for(float s:{-1.f,1.f}){
            V t=s<0?u:v,b=s<0?l:r;
            tri(t,b,t-up(.981f),mortar);
            beam(t,b,.077f,grey);
        }
    }
    void horseshoe(V p,V u,V v,float d,Paint color){
        auto at=[&](float t){return p+(u*sinf(t)-v*cosf(t))*d;};
        for(int j=0;j<14;j++){
            float t=(j-7)*.289f;beam(at(t),at(t+.289f),.273f*d,color);
        }
        for(int s:{-1,1})beam(at(s*2.023f),at(s*2.023f)+v*(d*.53f)-u*(s*.16f*d),d*.27f,color);
    }
    void spokeWheel(V p,float r,bool finished=true){
        halo(p,up(),side(),r*.91f,.135f*r,honey,20);
        if(finished)halo(p,up(),side(),r,.073f*r,iron,20);
        for(int i=0;i<12;i++){
            if(!finished&&i>=7)continue;
            float t=i*pi/6;
            beam(p,p+V(sinf(t)*r*.9f,cosf(t)*r*.9f,0),.099f*r,i==3?endWood:plank);
        }
        pin(p-along(.269f*r),p+along(.23f*r),.216f*r,oak,11);
        pin(p-along(.309f*r),p-along(.226f*r),.156f*r,iron,11);
        pin(p-along(.338f*r),p-along(.31f*r),.086f*r,brass);
    }
    void badge(V p,int kind){
        Paint face=kind==0?skyDoor:kind==1?claret:kind==2?tealDoor:pine;
        pin(p+along(.113f),p,.857f,face,24);
        p=p-along(.054f);
        halo(p,side(),up(),.799f,.077f,brass,24);
        if(kind==0)spokeWheel(p,.579f);
        if(kind==1||kind==2){
            horseshoe(p,side(),up(),.472f,kind==2?gold:chalkWhite);
            for(int i=-1;i<2;i++)pin(p+V(i*.163f,.18f,0),p+V(i*.163f,.18f,-.083f),.052f,brass);
        }
        if(kind==3){
            for(int i=0;i<12;i++){
                float s=pi*i/12,t=pi*(i+1)/12;
                tri(p,p+V(.523f*cosf(s),-.411f*sinf(s),0),p+V(.523f*cosf(t),-.411f*sinf(t),0),chalkWhite);
            }
            box(p+up(.011f),1.169f,.088f,.072f,chalkWhite);
            for(int i=-1;i<=1;i++){
                V x=p+V(i*.245f,.167f,0);
                beam(x,x+V(-.056f,.119f,0),.047f,gold);
                beam(x+V(-.056f,.119f,0),x+up(.282f),.047f,gold);
            }
        }
    }
    void workbench(V p,float w){
        for(float s:{-1.f,1.f})for(float f:{-1.f,1.f}){
            V leg=p+V((w*.5f-.184f)*s,.444f,f*.358f);
            box(leg,.142f,.872f,.157f,oak);
        }
        box(p+up(.878f),w,.166f,.974f,plank);
        box(p+up(.291f),w-.18f,.112f,.612f,husk);
        box(p+V(-.27f*w,.881f,-.488f),w*.316f,.143f,.056f,honey);
    }
    void workshop(bool hot){
        using namespace ostler;
        turnTo(hot?smith:wheel);
        size_t start=m.tris.size();
        float y=.481f,w=hot?14.4f:16.2f;
        span(w,10,y,7.82f,3.48f,2,hot?rust:plaster,hot?slateBlue:tileRed,hot?claret:skyDoor);
        box({0,6.162f,0},w,3.123f,.297f,hot?brick:chalk);
        box({0,4.69f,4.94f},w,.246f,9.87f,frameWood);
        for(float s:{-1.f,1.f}){
            float x=w*.249f*s;
            sash({x,6.123f,-.192f},1.637f,1.82f,hot?claret:skyDoor,true);
            cobbleRamp(x,y,3.756f,4.611f);
            lampAt({x*1.472f,3.658f,.537f},.97f,1.04f);
            for(float f:{-1.f,1.f})
                beam({x+f*1.963f,4.819f,-.132f},{x+f*3.186f,7.498f,-.132f},.169f,oak);
            box({x,2.742f,9.81f},5.41f,.171f,.496f,oak);
            for(int i=-3;i<=3;i++){
                V r(x+i*.618f,2.732f,9.52f);
                if(hot)horseshoe(r,side(),up(),.187f,iron);
                else beam(r,r+V(.17f,.974f+i*.062f,0),.084f,honey);
            }
        }
        brow(w+.42f,4.736f,hot?claret:skyDoor);
        badge({0,5.785f,-.388f},hot?1:0);
        if(!hot){
            // A failed wheel, its replacement and the bare hub on trestles.
            for(int i=0;i<6;i++){
                box({3.981f,y+.127f+i*.255f,7.473f},5.68f,.211f,.946f,i%2?honey:plank);
            }
            for(int j=0;j<3;j++)
                spokeWheel({1.825f+1.89f*j,y+.874f,4.858f},.849f);
            workbench({2.857f,y,1.543f},4.856f);
            spokeWheel({2.336f,y+1.714f,1.54f},.739f,false);
            spokeAt=a.w({2.336f,y+1.714f,1.54f});
            for(int t=0;t<7;t++)box({4.083f,y+1.006f,1.178f+.105f*t},1.173f,.085f,.074f,endWood);
            for(float s:{-1.f,1.f}){
                V c(-3.894f+s*1.04f,y+.713f,2.132f);
                box(c,1.412f,.151f,.598f,oak);
                for(float f:{-1.f,1.f})beam(c+side(f*.455f),c+V(f*.612f,-.742f,.146f),.165f,plank);
                pin(c+up(.83f),c+up(1.179f),.248f,honey,12);
            }
            pin({-5.51f,y+.97f,2.132f},{-2.39f,y+.97f,2.132f},.166f,husk,10);
            for(float s:{-1.f,1.f}){
                V wood(-3.894f+1.04f*s,y,2.132f);
                box(wood+up(.806f),.532f,.139f,.401f,honey);
            }
            spokeWheel({-1.737f,y+.82f,.503f},.783f);
            spokeWheel({-5.687f,y+.764f,.441f},.729f,false);
            for(int j=0;j<5;j++)beam({-5.58f+j*.432f,y,4.78f},{-6.81f+j*.451f,y+3.36f+.073f*j,4.95f},.213f,honey);
        }else{
            // The hearth and chimney sit behind the anvil. A solid masonry
            // cheek separates hot work from the open-sided shoeing bay.
            chimney({2.91f,3.578f,3.339f},9.7f,true);
            coalAt=a.w({2.88f,y+1.34f,2.43f});
            rackAt=a.w({5.377f,y+1.962f,1.214f});
            box({2.91f,y+.483f,3.01f},3.063f,.967f,2.651f,soot);
            box({2.91f,y+1.01f,3.01f},3.253f,.153f,2.705f,a.cut);
            box({2.91f,y+2.137f,4.063f},2.916f,2.11f,.483f,soot);
            for(int i=0;i<7;i++)box({2.91f,y+2.34f+i*.161f,3.126f},3.31f-i*.253f,.183f,2.7f-.192f*i,i%2?soot:tar);
            for(int i=0;i<13;i++)pin({1.679f+i*.206f,y+1.079f,1.933f},{1.708f+i*.198f,y+1.248f,1.931f},.162f,soot,6,.101f);
            box({.065f,y+1.998f,4.76f},.452f,4.058f,7.468f,rust);
            V c(2.767f,y,.241f);
            pin(c,c+up(.641f),.394f,husk,11,.364f);
            for(float v:{.117f,.517f})pin(c+up(v),c+up(v+.076f),.387f,iron,11);
            box(c+up(.691f),.624f,.104f,.42f,iron);
            pin(c+up(.716f),c+up(.899f),.188f,iron,7);
            box(c+up(.924f),.687f,.157f,.302f,iron);
            box(c+up(1.011f),.699f,.026f,.32f,pewter);
            pin(c+V(-.326f,.923f,0),c+V(-.793f,.996f,0),.122f,iron,8,.009f);
            pin(c+V(.126f,1.066f,-.016f),c+V(.516f,1.073f,-.416f),.034f,honey);
            box(c+V(.114f,1.084f,-.011f),.131f,.109f,.248f,iron);
            box({5.377f,y+2.19f,1.446f},2.716f,1.491f,.18f,husk);
            for(float s:{-1.f,1.f})box({5.377f+s*1.178f,y+1.965f,1.621f},.137f,2.131f,.187f,oak);
            for(int i=-2;i<=2;i++)for(int j:{0,1}){
                V nail(5.372f+i*.488f,y+1.767f+j*.612f,1.141f);
                pin(nail,nail+along(.316f),.021f,iron,5);
            }
            for(int j=-2;j<=2;j++)for(int i:{0,1})
                horseshoe({5.372f+j*.488f,y+1.891f+i*.612f,1.214f},side(),up(),.178f,pewter);
            workbench({5.377f,y,1.446f},2.71f);
            for(int j=-1;j<2;j++)pin({5.32f+.212f*j,y+1,1.183f},{5.51f+.21f*j,y+1,1.75f},.023f,iron);
            for(float x:{-5.32f,-1.85f}){
                pin({x,y,2.272f},{x,y+1.398f,2.272f},.114f,oak);
                halo({x,y+1.18f,2.11f},up(),side(),.097f,.03f,pewter,9);
            }
            cask({-5.89f,y,.673f},.414f);
            for(float t:{1.06f,1.51f,1.96f,2.41f})horseshoe({0,t,-.273f},side(),up(),.141f,iron);
        }
        number(start,w,10,7.82f,hot?.51f:.64f);
        if(hot){
            when(Forge,[&]{
                for(int i=0;i<29;i++){
                    float x=2.865f+.96f*cosf(i*2.34f),h=.23f+.217f*sinf(i*4.2f);
                    V ember(x,y+1.208f+.241f*h,2.126f+.207f*(i%4));
                    roundel(ember,{.199f,.123f,.181f},i%2?Paint(0xd9350c,Coke):Paint(0xf68b0a,Coke),7);
                    if(i%3==0){
                        V tip=ember+V(.084f,.27f+h*.24f,.067f);
                        pin(ember,tip,.109f,Paint(0xffa423,Coke),6,.047f);
                        pin(tip,tip+V(-.089f,.126f+h*.28f,.082f),.054f,Paint(0xfa5b0e,Coke),6,.006f);
                    }
                }
                horseshoe({2.531f,y+1.052f,.26f},side(),along(),.119f,Paint(0xff6933,Coke));
            });
            figure(Forge,{3.046f,y,.967f},-along(),29,meridian::noon::Serve);
        }else figure(Woodshop,{3.36f,y,2.423f},-along(),17,meridian::noon::Serve);
    }
    void hayBale(V p){
        box(p+up(.271f),1.047f,.542f,.639f,hay);
        for(int i=0;i<6;i++)box(p+V(0,.05f+.08f*i,-.333f),1.037f+(i%2)*.117f,.048f,.072f,i%2?oat:hay);
        for(float f:{-1.f,1.f})box(p+V(f*.328f,.269f,0),.037f,.567f,.704f,husk);
    }
    void looseBoxes(int row){
        using namespace ostler;
        turnTo({64,0,stallZ(row)});
        size_t start=m.tris.size();
        float y=.231f;
        Paint c=row==1?pine:tealDoor;
        span(8.32f,6.73f,y,4.917f,2.889f,2,plaster,greenRoof(row),c);
        box({0,y+1.687f,3.4f},.128f,3.374f,6.773f,oak);
        box({0,4.27f,0},8.116f,1.173f,.151f,plaster);
        brow(8.34f,3.672f,c);
        for(int i=0;i<2;i++){
            int k=2*row+i;
            float x=i?-2.08f:2.08f;
            box({x,4.27f,.01f},1.411f,.94f,.233f,tar);
            for(int t=-2;t<=2;t++)box({x+t*.251f,4.27f,-.124f},.079f,.983f,.089f,honey);
            for(float s:{-1.f,1.f}){
                V post(x+s*1.401f,1.942f,-.017f);
                box(post,.132f,3.412f,.211f,c);
                box(post+side(s*.265f),.468f,3.47f,.172f,oak);
                for(int j=0;j<3;j++)box(post+V(s*.255f,(j-1)*1.243f,-.148f),.446f,.084f,.071f,frameWood);
                halo({x+s*1.466f,1.479f,-.202f},side(),up(),.087f,.032f,iron,10);
            }
            if(k!=1&&k!=4){
                box({x,y+.582f,-.038f},2.657f,1.164f,.119f,c);
                for(int l=-5;l<=5;l++)box({x+.237f*l,y+.601f,-.103f},.219f,1.094f,.035f,c*(.95f+.052f*(l&1)));
                box({x,y+1.165f,-.056f},2.753f,.103f,.227f,honey);
                beam({x-1.162f,y+.079f,-.128f},{x+1.18f,y+1.086f,-.128f},.127f,frameWood);
                for(float f:{.23f,.91f})box({x+1.085f,y+f,-.18f},.693f,.089f,.06f,iron);
            }else{
                box({x+1.28f,y+.57f,1.36f},.108f,1.138f,2.693f,c);
                box({x+1.28f,y+1.14f,1.36f},.181f,.094f,2.693f,honey);
            }
            cobbleRamp(x,y,2.426f,2.733f);
            box({x,y+.025f,3.382f},3.864f,.063f,6.438f,hay*.73f);
            for(int j=0;j<23;j++){
                float l=x+1.63f*sinf(j*2.277f),d=.416f+1.03f*cosf(j*7.32f);
                if(d<.211f)continue;
                beam({l,y+.062f,d},{l+.207f,y+.068f,d-.083f},.024f,oat);
            }
            box({x,3.664f,-.277f},.726f,.415f,.131f,frameWood);
            for(int t=0;t<=k;t++)pin({x+(t-.5f*k)*.088f,3.664f,-.328f},{x+(t-.5f*k)*.088f,3.664f,-.368f},.027f,brass,7);
            box({x,1.37f,6.38f},2.66f,.151f,.681f,plank);
            hayBale({x,y+.069f,5.19f});
        }
        lampAt({0,3.029f,-.331f},.603f,.789f);
        if(row==1){
            box({0,4.14f,-.747f},.189f,.235f,1.53f,oak);
            badge({0,4.25f,-1.57f},2);
        }
        number(start,8.32f,6.73f,4.917f,.718f);
        when(DayRest,[&]{
            draught({row==1?-2.08f:2.08f,y+.062f,row==2?1.985f:1.034f},row==2?3:row+1);
        });
    }
    Paint greenRoof(int row)const{return row==1?jade:verdigris;}
    // Fit the kitchen's broth atlas inside the rolled lip. Stay in the
    // same world-space radial frame as Mesh::rod, even on the sloping road.
    static constexpr float stewLevel=.536f;
    void stockPot(V p){
        constexpr int n=16;
        constexpr float fill=stewLevel,r=.412f;
        V c=a.w(p);
        pin(p,p+up(.521f),.374f,copper,n,.436f);
        auto ring=[&](int i,float y,float radius){
            float angle=tau*(i%n)/n;
            return c+up(y)+V(cosf(angle),0,sinf(angle))*radius;
        };
        auto uv=[](float x,float z){return ignis::Lodge::atlasUV(6,.5f+.5f*x,.5f+.5f*z);};
        auto edge=[&](int i){float t=tau*(i%n)/n;return uv(cosf(t),sinf(t));};
        for(int i=0;i<n;++i){
            auto strip=[&](float y,float a0,float h,float a1,Paint mat){
                m.quad(ring(i,y,a0),ring(i,h,a1),ring(i+1,h,a1),ring(i+1,y,a0),mat);
            };
            strip(.514f,.432f,.523f,.451f,brass);
            strip(.523f,.451f,.563f,.451f,brass);
            strip(.563f,.451f,.569f,r,brass);
            strip(.569f,r,.519f,r,copper);
            m.triangle(c+up(fill),ring(i+1,fill,r),ring(i,fill,r),
                loom::encode(loom::Broth,{uv(0,0),edge(i+1),edge(i)}));
        }
        for(float s:{-1.f,1.f})halo(p+V(.447f*s,.417f,0),side(),up(),.121f,.029f,brass,10);
        pin(p+up(fill-.02f),p+V(-.448f,1.129f,.178f),.026f,plank);
    }
    // Soup, a heel of bread and a handled mug. The breakfast counter faces
    // the open yard, so the driver can see the animal over the half door.
    void breakfast(V p,int i){
        pin(p,p+up(.032f),.204f,bowl,12,.221f);
        pin(p+up(.031f),p+up(.146f),.098f,tealDoor,14,.174f);
        pin(p+up(.141f),p+up(.158f),.178f,bowl,14);
        pin(p+up(.156f),p+up(.161f),.156f,Paint(0xbc5721),14);
        for(int j=0;j<6;j++)box(p+V(.107f*cosf(j*2.1f),.167f,.091f*sinf(j*3.81f)),.043f,.019f,.039f,
            j%3==0?leafGreen:j%3==1?oat:butter);
        V grip=p+V(.174f,.297f,-.083f);
        pin(p+V(.051f,.163f,-.049f),grip,.011f,plank);
        V mug=p+V(.369f,0,.16f);
        pin(mug,mug+up(.199f),.079f,i?claret:fir,10,.084f);
        halo(mug+V(.083f,.113f,0),side(),up(),.06f,.017f,bowl,9);
        pin(mug+up(.195f),mug+up(.209f),.085f,bowl,10);
        pin(mug+up(.208f),mug+up(.212f),.071f,tar,10);
        V bread=p+V(-.361f,.071f,-.016f);
        roundel(bread,{.153f,.083f,.091f},Paint(0xce712c),10);
        for(int j=-1;j<=1;j++)beam(bread+V(j*.067f-.017f,.069f,-.048f),bread+V(j*.067f+.016f,.078f,.032f),.017f,oat);
    }
    void serviceLamp(V p,float drop,float strength){
        pin(p+up(.34f),p+up(drop),.027f,iron);
        box(p+up(.24f),.389f,.079f,.4f,lead);
        box(p-up(.243f),.397f,.092f,.415f,lead);
        pin(p+up(.264f),p+up(.417f),.309f,bronze,6,.078f);
        pin(p-up(.211f),p+up(.217f),.162f,Paint(0x795743,Metal),7);
        for(float s:{-1.f,1.f})for(float f:{-1.f,1.f})box(p+V(s*.141f,0,f*.141f),.028f,.462f,.028f,iron);
        if(m.staticExport)return;
        size_t begin=m.tris.size();
        pin(p-up(.212f),p+up(.216f),.182f,lampGlass,7);
        int lightNo=int(m.lamps.size());
        m.lamps.push_back({a.w(p),strength});
        m.hands.push_back({begin,m.tris.size(),a.w(p),up(),float(lightNo),0,0,ostler::lanternTag,true});
    }
    void diner(){
        using namespace ostler;
        turnTo(kitchen,true);
        auto start=m.tris.size();
        constexpr float y=.684f;
        span(17.4f,10.62f,y,8.02f,3.74f,3,plaster,slateBlue,claret);
        box({0,6.359f,0},17.4f,3.142f,.21f,plaster);
        box({0,4.732f,5.267f},17.4f,.243f,10.498f,oak);
        for(int j=-1;j<=1;j++){
            float x=j*5.8f;
            sash({x,6.199f,-.195f},1.969f,1.861f,claret,true);
            if(j)garden({x,5.126f,-.532f},2.236f);
            for(float s:{-1.f,1.f}){
                box({x+2.822f*s,6.358f,-.139f},.169f,3.09f,.167f,frameWood);
                beam({x+2.69f*s,5.114f,-.17f},{x+1.839f*s,7.546f,-.17f},.143f,oak);
            }
            serviceLamp({x,3.47f,1.58f},1.223f,1.243f);
            serviceLamp({x+1.01f,3.52f,6.806f},1.169f,1.38f);
            if(j)awning({x,4.507f,-.169f},5.689f,wine,2.837f);
        }
        brow(17.7f,4.698f,tealDoor);
        badge({0,4.57f,-.537f},3);
        chimney({-6.957f,2.02f,5.858f},11.521f,false);
        // The flue lands on a brick range with a swept iron hotplate.
        V stove(-6.957f,y,5.858f);
        box(stove+up(.506f),2.45f,1.012f,1.508f,rust);
        box(stove+up(1.04f),2.6f,.126f,1.646f,iron);
        box(stove+up(1.239f),1.78f,.311f,1.353f,soot);
        box(stove+V(0,.51f,-.78f),1.791f,.683f,.103f,tar);
        for(int i=-4;i<=4;i++)box(stove+V(.198f*i,.51f,-.871f),.057f,.687f,.07f,iron);
        for(int j=-1;j<2;j++){
            V v=stove+V(.505f*j,2.084f,-.781f);
            pin(v,v+along(.179f),.211f,j?copper:brass,11);
            box(v+up(.354f),.046f,.366f,.052f,iron);
            halo(v+up(.569f),up(),side(),.066f,.03f,brass,8);
        }
        box({0,y-.152f,-1.351f},17.66f,.302f,2.821f,plank);
        box({0,y-.79f,-1.351f},17.6f,1.016f,2.751f,rust);
        for(int j=0;j<6;j++){
            V p(0,y-.093f-.165f*j,-2.88f-.403f*j);
            box(p-up(.634f),5.314f,1.39f,.49f,mortar);
            box(p,5.44f,.182f,.454f,j==2?wash:grey);
        }
        for(float s:{-1.f,1.f}){
            for(float t:{-1.f,1.f})box({s*5.934f+t*2.561f,y+.456f,-2.64f},.103f,.984f,.119f,oak);
            for(int i=0;i<3;i++)box({s*5.934f,y+.287f+i*.331f,-2.64f},5.386f,.084f,.089f,i==2?honey:oak);
            box({s*5.814f,y+.667f,.046f},5.524f,1.34f,.138f,pine);
            for(int i=-2;i<=2;i++){
                V x(5.814f*s+1.046f*i,2.88f,-.05f);
                if(m.staticExport)box(x,1.006f,1.772f,.145f,dusk);
                else clearPane(x+V(-.521f,-.893f,0),x+V(-.521f,.893f,0),x+V(.521f,.893f,0),x+V(.521f,-.893f,0));
                for(float t:{-.49f,0.f,.49f})box(x+V(t,0,-.098f),.063f,1.934f,.091f,honey);
                box(x+V(0,.26f,-.096f),1.073f,.064f,.072f,honey);
                box(x+V(0,-1.409f,-.038f),.937f,.897f,.107f,tealDoor);
            }
            box({s*5.8f,1.986f,-.201f},5.625f,.142f,.637f,oak);
            lampAt({s*2.81f,3.22f,-.512f},.677f,1.162f);
            box({s*2.81f,3.884f,-.256f},.184f,.148f,.718f,iron);
            V seat(s*5.888f,y,-1.289f);
            box(seat+up(.461f),4.299f,.123f,.599f,honey);
            for(float t:{-1.f,1.f})box(seat+V(t*1.746f,.235f,0),.192f,.468f,.564f,oak);
            for(float z:{1.569f,4.775f}){
                V c(s*5.77f,y,z+.313f);
                box(c+up(.814f),4.628f,.127f,1.039f,honey);
                for(float u:{-1.f,1.f}){
                    box(c+V(0,.469f,.927f*u),4.78f,.106f,.366f,plank);
                    for(float f:{-1.f,1.f}){
                        box(c+V(1.916f*f,.231f,.92f*u),.132f,.478f,.244f,oak);
                        box(c+V(1.89f*f,.394f,.381f*u),.143f,.79f,.138f,oak);
                    }
                }
            }
        }
        V bar(0,y,5.437f);
        box(bar+up(.536f),5.729f,1.068f,1.123f,pine);
        box(bar+up(1.12f),5.898f,.14f,1.262f,honey);
        box(bar+V(0,.212f,-.611f),5.745f,.143f,.102f,plank);
        for(int j=-3;j<4;j++)box(bar+V(j*.795f,.669f,-.588f),.052f,.747f,.062f,oak);
        for(int j=0;j<3;j++){
            V shelf(0,y+1.062f+j*.698f,9.49f);
            box(shelf,10.979f,.132f,.779f,honey);
            for(int i=0;i<8;i++)jar(shelf+V(i*.551f-3.135f,.071f,0),.172f,i);
            for(int l=0;l<4;l++)for(int k=0;k<=l;k++){
                V plate=shelf+V(1.77f+l*.685f,.073f+k*.066f,-.048f);
                pin(plate,plate+up(.071f),.1f,bowl,10,.206f);
            }
        }
        for(float s:{-1.f,1.f}){
            pin({s*2.923f,y,5.436f},{s*2.923f,4.689f,5.436f},.128f,oak,8);
            serviceLamp({s*1.768f,3.685f,4.969f},.932f,1.583f);
        }
        workbench({-6.227f,y,8.944f},3.537f);
        cask({6.392f,y,8.437f});cask({7.609f,y,8.376f});
        number(start,17.4f,10.62f,8.02f,.844f);
        V pot=bar+V(-1.963f,1.213f,.097f);
        brothAt=a.w(pot+up(stewLevel));
        cupAt=a.w(bar+V(.941f,1.241f,-.124f));
        when(Breakfast,[&]{
            for(int i=-1;i<=1;i++)breakfast(bar+V(i*.947f,1.194f,-.124f),i);
            for(float s:{-1.f,1.f})for(int j=0;j<2;j++)
                breakfast({s*(4.53f+j*1.493f),y+.882f,1.791f},j);
            for(int i=-3;i<4;i++)box(stove+V(.194f*i,.475f,-.841f),.144f,.23f+.082f*(i%3),.026f,Paint(0xe1551c,Bulb));
            stockPot(pot);
            for(int j=0;j<6;j++)roundel(bar+V(1.596f+.378f*(j%3),1.301f,.364f*(j/3)-.251f),{.205f,.118f,.133f},Paint(0xc7752a));
        });
        figure(Breakfast,{-.337f,y,6.56f},-along(),17,meridian::noon::Serve);
        figure(Breakfast,{1.261f,y,4.322f},along(),22,meridian::noon::Chat);
        figure(Breakfast,{-2.088f,y,-1.025f},-along(),14,meridian::noon::Cradle);
    }
    void hoofmarks(){
        axis();
        auto soilAt=[&](float x,float z,float y){return groundAt(x,z)+up(y);};
        // The moist area is shaded on the soil itself, anchored to the basin.
        for(int track=0;track<3;track++)for(int i=0;i<=23;i++){
            float angle=track==0?.57f:track==1?-.32f:1.16f;
            float x=track==0?50.2f+i*.491f:track==1?51.183f+i*.451f:54.317f+i*.26f;
            float z=track==0?84.976f+i*.317f:track==1?86.4f-i*.289f:81.442f+i*.419f;
            if(i%7==2||(track==2&&i>18))continue;
            V p=soilAt(x+.102f*sinf(i*2.581f),z+.138f*(i%2?1:-1),.016f);
            V d(cosf(angle),0,sinf(angle)),u(-d.z,0,d.x);
            // Broken crescents embedded in the surface, open at the heel.
            for(int j=-4;j<4;j++){
                float t=.528f*j;
                auto print=[&](float v,float r){return p+(d*cosf(v)+u*sinf(v))*r;};
                quad(print(t,.061f),print(t,.102f),print(t+.529f,.102f),print(t+.529f,.061f),
                     Paint(i%2?0x8b6749:0x987250,PackedEarth));
            }
        }
        for(int j=0;j<6;j++)for(int i=0;i<24;i++){
            V p=soilAt(60.171f+1.219f*sinf(i*1.593f+j),75.735f+j*4.2f+1.64f*cosf(i*1.263f),.013f);
            V dir(.11f*sinf(i*5.261f),0,.087f*cosf(i*5.261f));
            tri(p-dir,p+dir,p+V(dir.z*.166f,.011f,-dir.x*.166f),i%3?hay:oat);
        }
    }
    void horseYard(){
        using namespace ostler;
        hoofmarks();
        turnTo({59.3f,0,92.1f});
        V trough(0,0,-1.761f);
        waterAt=a.w(trough);
        box(trough-up(.289f),3.623f,1.25f,1.001f,grey);
        for(float s:{-1.f,1.f}){
            box(trough+V(0,.518f,s*.501f),3.676f,.451f,.116f,stone);
            box(trough+V(s*1.776f,.518f,0),.136f,.44f,.927f,grey);
            halo(trough+V(s*1.313f,.593f,-.605f),up(),side(),.101f,.023f,iron,10);
        }
        box(trough+up(.692f),3.414f,.05f,.875f,Paint(0x438b98,Glass));
        pin(trough+V(-1.954f,-.35f,.04f),trough+V(-1.954f,.972f,.04f),.08f,copper);
        pin(trough+V(-1.954f,.962f,.04f),trough+V(-1.412f,.962f,.04f),.065f,brass);
        when(Watering,[&]{draught({},0,true);});
        figure(Watering,contact(.772f,1.549f),-along(),22,meridian::noon::Chat);
        axis();
        // Leave a broad break in the rail at the cross-alley and again
        // opposite the steps, with two unimpeded paths to the stalls.
        for(float begin:{74.1f,90.6f}){
            V last;
            for(int i=0;i<4;i++){
                V p=groundAt(49.16f,begin+i*2.633f);
                pin(p-up(.372f),p+up(1.393f),.137f,oak,8);
                pin(p+up(1.332f),p+up(1.416f),.142f,brass,8);
                for(float h:{.456f,1.168f})if(i)beam(last+up(h),p+up(h),.118f,i==2?honey:plank);
                last=p;
            }
        }
        for(float z:{73.8f,98.49f}){
            V p=groundAt(51.264f,z);
            pin(p-up(.269f),p+up(.218f),1.349f,mortar,11);
            pin(p+up(.216f),p+up(.257f),1.203f,oak,11);
            m.treeAt(a.w(p+up(.266f)),z>90?8.32f:9.21f);
            m.leaves(a.w(p+up(.26f)),{1.075f,.28f,1.134f},45);
        }
        for(int i=0;i<4;i++)hayBale(groundAt(64.779f+1.133f*(i%2),72.041f)+up(i/2*.56f));
    }
    void backLane(){
        using namespace ostler;
        axis();
        // Chocks and repairs stay in a lay-by, off the marked through path.
        wagon(groundAt(50.68f,34.512f),1);
        wagon(groundAt(50.68f,45.283f),3);
        for(int i=0;i<6;i++){
            V p=groundAt(55.738f,40.194f+.752f*(i%3));
            chest(p+up((i/3)*.662f),1.19f,.662f,.709f,i%2==0);
        }
        for(float s:{-1.f,1.f}){
            auto path=[&](float d,float f){
                V p=course(d,.978f*s+f);return groundAt(p.x,p.z)+up(.019f);
            };
            for(float d=-15;d<endRun+15;d+=.83f){
                float j=d+.83f;
                quad(path(d,-.093f),path(d,.093f),path(j,.093f),path(j,-.093f),Paint(0x99826c,Street));
            }
        }
        for(int j=0;j<5;j++){
            V p=groundAt(46.575f,27.2f+j*24.317f);
            for(int i=0;i<5;i++){
                V l=groundAt(p.x-.213f,p.z+i*.109f),r=groundAt(p.x+.217f,p.z+i*.109f);
                beam(l+up(.022f),r+up(.022f),.058f,iron);
            }
            m.lantern(a.w(groundAt(47.556f,p.z-.857f)),3.816f);
        }
        // Service doors, worn rollers, sash lights and a pulley under the
        // otherwise blind rear gable of each merchant on the eastern side.
        for(auto h:northgate::houses)if(h.sign>0){
            float depth=14+(h.trade%3)*1.6f;
            a.o=northgate::shopfront(h)+northgate::X*depth;
            a.x=northgate::Z;a.z=-northgate::X;
            float y=contact(0,-.2f).y+.237f,w=h.width*.5f;
            for(float f:{-1.f,1.f}){
                box({f*1.004f,y+1.693f,-.151f},1.977f,3.394f,.273f,h.trade%2?skyDoor:claret);
                beam({f*.181f,y+.217f,-.326f},{f*1.801f,y+3.137f,-.326f},.153f,plank);
                for(float j:{.211f,3.193f})box({f*1.006f,y+j,-.301f},1.994f,.131f,.116f,oak);
                halo({f*.206f,y+1.376f,-.383f},up(),side(),.103f,.03f,brass,9);
                for(int j=0;j<2;j++)sash({f*w*.638f,y+2.247f+4.471f*j,-.121f},1.268f,1.716f,tealDoor,j==1);
                box({f*2.144f,y+1.629f,-.142f},.221f,3.778f,.468f,oak);
            }
            box({0,y+3.523f,-.346f},4.943f,.214f,1.217f,plank);
            box({0,y-.272f,-.688f},4.711f,.578f,1.421f,grey);
            box({0,y-.018f,-1.396f},4.716f,.124f,.131f,honey);
            box({0,y+5.928f,-.129f},2.721f,2.677f,.356f,husk);
            for(float s:{-1.f,1.f})box({0,y+5.919f+s*1.108f,-.349f},2.822f,.116f,.098f,iron);
            box({0,y+7.591f,-1.258f},.172f,.212f,2.648f,oak);
            pin({-.201f,y+7.423f,-2.262f},{.201f,y+7.423f,-2.262f},.232f,brass,9);
            pin({0,y+7.377f,-2.482f},{0,y+4.762f,-2.482f},.021f,rope);
            halo({0,y+4.631f,-2.482f},side(),up(),.133f,.033f,iron);
            if(h.trade%2==0)cask(contact(4.383f,-1.179f),.483f);
            else crate(contact(4.217f,-1.183f),false);
        }
        axis();
        // Way marker at the north fork. Horse and wheel share one post.
        V post=groundAt(24.819f,22.692f);
        box(post+up(2.381f),.239f,5.11f,.236f,oak);
        box(post+up(4.637f)-side(1.073f),2.498f,.173f,.171f,plank);
        beam(post+up(3.653f),post+V(-.889f,4.631f,0),.129f,oak);
        pin(post+V(-1.291f,4.645f,0),post+V(-1.291f,4.21f,0),.042f,iron);
        badge(post+V(-1.291f,3.389f,-.188f),2);
    }
    void build(){
        size_t n=m.triangleCount();
        auto seed=m.seed;m.seed=442739;
        backLane();workshop(false);workshop(true);
        for(int i=0;i<3;i++)looseBoxes(i);
        horseYard();diner();
        m.seed=seed;
        printf("MEWS %d spans on %zu plots, %zu triangles\n",job,m.stableLots.size(),m.triangleCount()-n);
    }
};
