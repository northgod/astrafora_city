// River produce and the timber business use separate stages. The customer
// aisle runs through the hall, the dispatch lane round the end of it.
struct NorthFair : RiverPort {
    const Paint claret{0x932f30,Wood},oxblood{0x9e382a,Wall},fir{0x165553,Wood},
        jade{0x307668,Shingle},blueSlate{0x314b61,Shingle},sprig{0x648e37},
        butter{0xffcb61},fruit{0xcf3421},citrus{0xe99324},skin{0xeac187},
        leafGreen{0x42732f},canopy{0x28695e,Fabric},saffron{0xe69825,Fabric},
        plum{0x673657,Fabric},twine{0xc3a26f,Wood},ink{0x233644,Wood},
        chalkWall{0xf3d397,Wall},straw{0xd5a365,Fabric},scree{0x968777,Stone},
        corn{0xe9b34f,Wood},basalt{0x635358,Stone};
    NorthFair(Block& city):RiverPort(city,ports::Timber){}
    void at(V p=V(),int quarter=0){
        a.o=northfair::point(p);
        a.x=quarter==1?b.z:quarter==-1?-b.z:quarter==2?-b.x:b.x;
        a.z=quarter==1?-b.x:quarter==-1?b.x:quarter==2?-b.z:b.z;
    }
    template<class Shape>void show(int event,Shape draw,int tag=northfair::goods){
        if(m.staticExport&&(tag==northfair::staff||!northfair::visible(event,8.4f)))return;
        auto first=m.tris.size();
        draw();
        if(!m.staticExport&&first<m.tris.size())
            m.hands.push_back({first,m.tris.size(),a.o,up(),float(event),1,0,tag,true});
    }
    void lampAt(V p,float drop=.593f,float strength=1){
        if(drop>.425f)pin(p+up(.377f),p+up(drop),.03f,iron);
        light(p);
        if(!m.staticExport)m.lamps.push_back({a.w(p),strength});
    }
    void garden(V p,float w){
        box(p+up(.132f),w,.264f,.451f,claret);
        box(p+up(.252f),w+.06f,.08f,.488f,honey);
        for(float s:{-1.f,1.f})box(p+V(w*.362f*s,.139f,0),.063f,.307f,.505f,iron);
        m.leaves(a.w(p+up(.407f)),{.51f*w,.273f,.338f},54,5);
    }
    // A brass balance cut out against dark green. The centre stem is an ear
    // of wheat. The same two pans reappear on the real scale below.
    void seal(V p,float r){
        pin(p+along(.077f),p-along(.035f),r,fir,28);
        p=p-along(.065f);
        ring(p,.961f*r,.071f*r,gold,28);
        ring(p,.848f*r,.025f*r,chalkWhite,24);
        auto pt=[&](float x,float y){return p+V(x*r,y*r,-.059f);};
        beam(pt(-.575f,.14f),pt(.575f,.14f),.061f*r,gold);
        beam(pt(0,-.58f),pt(0,.721f),.046f*r,gold);
        beam(pt(-.23f,-.552f),pt(.23f,-.552f),.048f*r,corn);
        for(float s:{-1.f,1.f}){
            float x=s*.476f;
            for(float t:{-1.f,1.f})beam(pt(x,.127f),pt(x+.205f*t,-.255f),.025f*r,chalkWhite);
            quad(pt(x-.232f,-.217f),pt(x+.232f,-.217f),pt(x+.124f,-.383f),pt(x-.124f,-.383f),gold);
            for(int j=0;j<3;j++){
                float h=.161f+.135f*j;
                quad(pt(0,h),pt(.147f*s,h+.049f),pt(s*(.249f-.028f*j),h+.22f),pt(.072f*s,h+.143f),corn);
            }
        }
    }
    void groundWork(){
        at();
        using namespace northfair;
        auto row=[&](float x,float z){return northfair::floor(x,z);};
        // Continuous north quay under the old transverse cart lanes.
        for(int i=-28;i<28;i++){
            float x=float(i);
            for(int j=0;j<67;j++){
                float z=float(j);
                quad(row(x,z),row(x,z+1),row(x+1,z+1),row(x+1,z),
                     slab*(.92f+.022f*((j*3+i+28)%6)));
            }
            box({x+.5f,w*.47f-.241f,.28f},.999f,-w+.42f,.746f,a.old);
            box({x+.5f,w-1.59f,.27f},1,4.59f,.75f,a.wet);
            box({x+.5f,-.141f,.207f},.996f,.292f,.934f,limestone*.84f);
            if(i%4==0){
                box({x+.498f,w*.465f,-.249f},.312f,-w+.43f,.266f,tar);
                for(float y:{-.246f,w+.354f})box({x+.498f,y,-.25f},.364f,.151f,.31f,iron);
            }
        }
        for(float s:{-1.f,1.f})for(int j=s<0?0:21;j<67;j++){
            float z=j+.5f,x=s*27.82f;
            if(s>0&&j>=58&&j<66)continue;
            box({x,apron(x,z)-2.388f,z},.347f,4.7f,1,stone);
        }
        // A rebated joint under the last slab. The two tessellations use
        // different row lengths and origins, so a single butt joint can
        // open sub-millimetre cracks where the two local frames round.
        for(float z=0;z<21;z++){
            auto joint=[](float x,float h){return V(x,.05f*h-.019f,h);};
            quad(joint(27.59f,z),joint(28.41f,z),joint(28.41f,z+1),joint(27.59f,z+1),stone);
        }
        // Join the diagonal road surveyed on the way to the North Gate.
        for(float x=28;x<54;x++)for(float z=58;z<66;z++)
            quad(row(x,z),row(x+1,z),row(x+1,z+1),row(x,z+1),slab*.948f);
        for(float s:{-1.f,1.f}){
            auto scar=[&](V p,V q,float wide){
                V d=unit(cross(q-p,up()))*wide,h=up(.013f);
                quad(p+d+h,p-d+h,q-d+h,q+d+h,scree*.893f);
            };
            for(int i=-28;i<28;i++)
                scar(row(float(i),7.96f+s*.829f),row(i+1.f,7.96f+s*.829f),.107f);
            for(int j=7;j<54;j++){
                float x=lane+.829f*s;
                scar(row(x,float(j)),row(x,j+1.f),j%7?.118f:.16f);
            }
            for(int i=0;i<24;i++)scar(northfair::turn(i/24.f,s*.829f),northfair::turn((i+1)/24.f,s*.829f),.115f);
            for(float x=bend;x<54;x++)scar(row(x,62+.829f*s),row(x+1,62+.829f*s),.11f);
            for(float z=23;z<49;z++)
                box({-4.f+s*2.42f,paving+.006f,z+.5f},.18f,.015f,.978f,stone*.82f);
        }
        // Mooring planks and the submerged bed meet the last old column at x=-51.
        for(float x=-103;x< -51;x+=2)for(float z=-46;z<0;z+=2){
            auto bottom=[&](float u,float v){return b.point({u,ports::bed(k,u,v),v});};
            m.quad(bottom(x,z),bottom(x,z+2),bottom(x+2,z+2),bottom(x+2,z),Paint(0x786651,RiverRock));
        }
        for(int i=-99;i< -43;i++){
            float x=i-offset;
            for(int j=0;j<2;j++)box({x+.251f+.5f*j,deck-.087f,-1.52f},.491f,.172f,2.55f,j?plank:husk);
            for(float z:{-.49f,-2.53f})box({x+.5f,deck-.29f,z},1,.296f,.221f,oak);
            if(i%4)continue;
            for(float z:{-.63f,-2.68f}){
                V head(x,deck+.397f,z);
                pin(head-up(5.68f),head,.177f,tar);
                pin(head-up(.196f),head-up(.061f),.192f,strap);
                pin(head,head+up(.042f),.159f,plank);
            }
        }
        for(int j=0;j<9;j++){
            V t(-9.17f+.336f*j,deck*(j+1)/9.f,-1.082f);
            box(t-up(.091f),.341f,.184f,1.53f,j%3?oak:plank);
        }
        for(float x:{-24.f,-10.5f,-.66f,17.76f,24.8f}){
            V p=row(x,1.283f);
            pin(p,p+up(.581f),.196f,tar,9);
            pin(p+up(.503f),p+up(.65f),.284f,iron,9);
            coil(p+side(.807f),.369f);
        }
    }
    // Use two low-poly profiles for a piece of fruit, with the stem and a
    // tilted leaf only on the exposed layer. No per-fruit rigs or lamps.
    void apple(V p,float r,Paint c,bool stem){
        V top=p+up(.825f*r),heel=p-up(.792f*r);
        V last=p+side(r)+up(.234f*r);
        for(int i=1;i<=6;i++){
            float angle=tau*i/6.f;
            V next=p+V(cosf(angle)*r,.234f*r,sinf(angle)*r);
            V l=mix(last,heel,.38f)+flat(last-p)*.221f;
            V n=mix(next,heel,.38f)+flat(next-p)*.221f;
            tri(last,top,next,c*1.062f);quad(last,next,n,l,c);tri(l,n,heel,c*.81f);last=next;
        }
        if(stem){
            tri(top-side(.011f),top+side(.012f),top+V(.018f,.069f,0),husk);
            V q=top+up(.024f);
            quad(q,q+V(.045f,.048f,.029f),q+V(.116f,.063f,-.031f),q+V(.051f,.009f,-.042f),sprig);
        }
    }
    void mark(V p){
        // A red apple and two leaves branded on the two carrying faces.
        pin(p,p-along(.009f),.119f,fruit,9);
        tri(p+up(.099f),p+V(.1f,.094f,0),p+V(.155f,.18f,0),leafGreen);
        tri(p+up(.098f),p+V(-.089f,.105f,0),p+V(-.113f,.196f,0),sprig);
    }
    void crate(V p,bool full,bool lid=false,Paint crop=Paint(0xc42b1e)){
        box(p+up(.061f),1.033f,.122f,.811f,husk);
        for(float s:{-1.f,1.f}){
            for(float t:{-1.f,1.f})box(p+V(.457f*s,.254f,.339f*t),.092f,.508f,.088f,oak);
            for(int j=0;j<3;j++){
                float h=.145f+.128f*j;
                box(p+V(0,h,.39f*s),1.045f,.106f,.062f,honey*(1.f-.066f*j));
                box(p+V(.49f*s,h,0),.059f,.106f,.736f,plank);
            }
            box(p+V(0,.268f,.437f*s),.447f,.352f,.041f,linen);
            mark(p+V(0,.244f,.463f*s));
        }
        if(lid){box(p+up(.511f),1.03f,.077f,.822f,plank);return;}
        if(!full)return;
        box(p+up(.251f),.93f,.27f,.694f,crop*.712f);
        for(int j=-1;j<=1;j++)for(int i=-2;i<=2;i++){
            float h=.438f+.024f*cosf(i*12.83f+j*3.241f);
            apple(p+V(.179f*i+.021f*j,h,.209f*j),.111f,crop*(1.f+.09f*i),i==j||i==-1);
        }
        for(int j=0;j<3;j++)apple(p+V(.186f*(j-1),.579f,-.066f+.11f*(j%2)),.112f,crop*1.04f,true);
    }
    void grain(V p,float r,bool tied){
        V belly=p+up(r*1.047f),top=p+up(r*2.036f);
        pin(p,belly,.769f*r,straw,9,r);pin(belly,top,r,linen,9,r*(tied?.36f:.851f));
        pin(belly-up(.057f),belly+up(.049f),1.013f*r,tied?madder:canopy,9);
        if(tied){
            pin(top,top+up(.31f*r),r*.31f,salt,8,r*.51f);
            pin(top-up(.031f),top+up(.028f),.415f*r,rope,8);
        }else{
            pin(top-up(.077f),top+up(.037f),.92f*r,salt,10);
            pin(top+up(.04f),top+up(.156f),r*.815f,corn,11,.066f);
            V scoop=top+V(.062f,.196f,.054f);
            pin(scoop-up(.089f),scoop,.1f,plank,8,.145f);
            beam(scoop,scoop+V(.19f,.237f,.076f),.035f,oak);
        }
    }
    void berth(){
        // The upriver lighter has the same depth, cleats and gunwale as
        // the port's other small craft. Two cargo bays clear the lifting sling.
        a.o=b.o;a.x=b.x;a.z=b.z;
        hull(-68,-5.16f,9.68f,1.955f,claret,false);
        lift(-68,-5.16f,7.16f,false);
        at();
        box({7,w+.459f,-5.16f},11.16f,.16f,2.91f,husk);
        for(float x:{2.42f,11.62f})for(float d:{-.68f,.68f})grain({x,w+.539f,-5.16f+d},.44f,true);
        show(northfair::Arrival,[&]{
            for(int i=-3;i<=3;i++)for(int j=-1;j<=1;j++){
                if(!i||i==1||(!j&&i==-1))continue;
                V p(7+1.233f*i,w+.55f,-5.16f+j*.918f);
                crate(p,true,j==1||i==3);
                if(j==1||i==3)crate(p+up(.557f),true);
            }
            V p(7,.43f,-5.16f);
            box(p-up(.081f),1.517f,.159f,1.274f,oak);
            crate(p,true);
            for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
                pin(p+V(.718f*s,0,.59f*t),V(7,2.339f,-5.16f),.037f,rope,5);
            for(int i=0;i<3;i++)crate({2.771f+i*1.162f,.261f,5.09f},true,i==0);
        });
        for(float x:{-21.f,20.f}){
            V p=northfair::floor(x,3.28f);
            box(p+up(.417f),.594f,.834f,.612f,stone);
            pin(p+up(.688f),p+up(4.234f),.159f,fir,8,.094f);
            beam(p+up(4.109f),p+V(0,4.109f,-1.496f),.11f,husk);
            beam(p+up(3.358f),p+V(0,4.109f,-.795f),.087f,bronze);
            lampAt(p+V(0,3.513f,-1.265f),.588f,1.1f);
        }
    }
    void awning(V p,float width,Paint c,float drop=1.992f){
        V d(0,-.598f,-drop);
        constexpr int n=10;
        for(int i=0;i<n;i++){
            Paint tint=i%2?c:sail;
            m.canvasStrip(a.w(p),a.x,up(d.y)+a.z*d.z,-a.z,width*(i/10.f-.5f),width*((i+1)/10.f-.5f),
                tint,4,-.192f,.124f,.116f,3,false,width);
        }
        for(float s:{-1.f,1.f})beam(p+side(s*width*.48f),p+d+side(s*width*.48f),.102f,oak);
        beam(p+d-side(width*.509f),p+d+side(width*.509f),.098f,honey);
    }
    void hall(){
        using namespace northfair;
        at({-4,paving,38.75f});
        // Twin ranks of piers support a raised open nave. An oiled timber
        // truss spans each bay; daylight enters between nave and aisle tiles.
        const float height=8.674f,run=22.5f;
        roof({0,height,0},5.62f,24.52f,4.976f,jade);
        for(float s:{-1.f,1.f}){
            V e(10.26f*s,4.576f,0),high(4.716f*s,6.425f,0);
            m.beam(a.w(e),a.w(high),.23f,24.5f,redRoof,a.z);
            for(int i=0;i<9;i++){
                V l=mix(e,high,i/9.f)+up(.141f);
                beam(l-along(12.24f),l+along(12.24f),.053f,clay*.73f);
            }
            for(V r:{e,high,V(4.912f*s,height,0)})beam(r-along(12.26f),r+along(12.26f),.255f,fir);
            for(int j=0;j<6;j++){
                float z=-11.25f+4.5f*j;
                for(float x:{4.912f,9.685f}){
                    V p(s*x,0,z);
                    float h=x<5?height:4.608f;
                    box(p+up(h*.5f),.318f,h,.339f,x<5?husk:fir);
                    box(p+up(.495f),.582f,.99f,.602f,brick);
                    for(float y:{.13f,.978f})box(p+up(y),.661f,.189f,.671f,limestone);
                    box(p+up(h-.172f),.509f,.298f,.516f,honey);
                    for(float sideZ:{-1.f,1.f})if(z*sideZ<11)
                        beam(p+up(3.086f),p+V(0,4.398f,1.44f*sideZ),.212f,oak);
                }
                V foot(4.912f*s,0,z);
                beam(foot+up(3.243f),foot+V(-1.571f*s,5.55f,0),.248f,oak);
                beam(e+along(z)-up(.194f),high+along(z)-up(.198f),.19f,honey);
                if(j==5)continue;
                V clerestory=foot+V(0,7.429f,2.25f);
                clearPane(clerestory+V(0,-1,-2.21f),clerestory+V(0,-1,2.21f),
                          clerestory+V(0,1,2.21f),clerestory+V(0,1,-2.21f));
                for(float d:{-1.116f,0.f,1.116f})box(clerestory+along(d),.161f,2.187f,.11f,oak);
                beam(clerestory-along(2.24f),clerestory+along(2.24f),.1f,oak);
                if(j==1||j==3){
                    box({9.736f*s,.687f,z+2.25f},.258f,1.374f,4.5f,brick);
                    box({9.736f*s,1.383f,z+2.25f},.41f,.146f,4.5f,limestone);
                }
            }
            for(float z:{-11.4f,11.4f}){
                V r(4.918f*s,5.513f,z),q(9.715f*s,4.468f,z);
                tri(r+up(.834f),q,r-up(1.044f),chalkWall);
                beam(r-up(1.044f),q,.198f,husk);
                beam(r+up(.821f),q,.28f,husk);
                if(z<0)awning({s*7.32f,4.405f,z},4.79f,s<0?madder:canopy);
            }
        }
        for(int i=0;i<6;i++){
            float z=-11.25f+i*4.5f;
            V top(0,13.473f,z),tie(0,5.651f,z);
            beam(tie-side(5.075f),tie+side(5.075f),.287f,husk);
            beam(tie,top,.216f,oak);
            for(float s:{-1.f,1.f}){
                V e(s*5.347f,height,z);
                beam(e,top,.256f,husk);beam(e,tie,.175f,honey);
                beam(tie+side(2.683f*s),V(0,9.385f,z),.18f,fir);
                beam(tie+side(2.673f*s),V(3.88f*s,9.89f,z),.142f,husk);
            }
            if(i%2==0)lampAt(tie-up(1.445f),1.451f,1.365f);
        }
        for(float s:{-1.f,1.f}){
            V front(0,5.775f,11.764f*s),tip=front+up(7.791f);
            for(float t:{-1.f,1.f}){
                V q=front+side(t*5.007f);
                quad(front,q,q+up(3.074f),front+up(3.074f),chalkWall);
                tri(front+up(3.066f),q+up(3.066f),tip,oxblood);
                beam(q,q+up(3.149f),.261f,fir);
                beam(q+up(3),tip,.235f,husk);
                for(int j=1;j<5;j++){
                    V p=front+side(j*t);
                    beam(p,p+up(7.694f-.943f*j),.166f,husk);
                }
                beam(q,front+V(2*t,2.911f,0),.208f,fir);
                beam(q+up(3.f),front+V(.87f*t,5.476f,0),.196f,honey);
            }
            for(float y:{0.f,3.f})beam(front+V(-5.116f,y,0),front+V(5.116f,y,0),.283f,fir);
            V pivot(0,2.52f,11.719f*s);
            arch(pivot,4.672f,3.124f,oak);
            for(int i=1;i<8;i++){
                float t=i*pi/8.f;
                V from=pivot+V(4.702f*cosf(t),3.087f*sinf(t),0);
                if(i!=4)beam(from,{from.x,5.791f,from.z},.14f,oak);
            }
        }
        seal({0,9.135f,-12.031f},2.265f);
        // A vent over the central bay. The open bell has a real clapper.
        V o(0,13.572f,-6.013f);
        box(o-up(.826f),3.256f,2.31f,3.245f,brick);
        box(o+up(.36f),3.691f,.32f,3.748f,corn);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
            V foot=o+V(s*1.362f,.48f,t*1.36f);
            box(foot+up(1.526f),.236f,3.174f,.238f,fir);
            beam(foot+up(2.008f),foot+V(-.83f*s,3.026f,0),.138f,oak);
        }
        box(o+up(3.564f),3.648f,.223f,3.638f,honey);
        pin(o+up(3.55f),o+up(6.77f),2.654f,jade,8,.249f);
        pin(o+up(6.69f),o+up(7.667f),.257f,gold,8,.043f);
        pin(o+up(1.357f),o+up(2.842f),.891f,bronze,14,.494f);
        pin(o+up(1.193f),o+up(1.432f),1.023f,gold,14,.829f);
        pin(o+up(.966f),o+up(3.59f),.137f,iron);
        for(float s:{-1.f,1.f}){
            V p(4.883f*s,0,-11.779f);
            beam(p+up(4.821f),p+V(0,4.821f,-1.382f),.139f,husk);
            lampAt(p+V(0,3.965f,-1.104f),.872f);
            garden(p+V(0,.034f,-.427f),1.342f);
        }
    }
    void counter(V p,float width,Paint face,float h=.863f){
        box(p+up(.5f*h),width-.176f,h,1.147f,husk);
        for(int j=0;j<7;j++){
            V q=p+V(width*(j-3)*.136f,.499f*h,-.596f);
            box(q,width*.13f,h*.82f,.058f,face*(.874f+.033f*j));
        }
        box(p+up(h-.066f),width,.132f,1.329f,plank);
        for(float y:{.12f,h-.092f})box(p+V(0,y,-.626f),width,.09f,.092f,honey);
        for(float s:{-1.f,1.f})box(p+V(s*(width*.5f-.135f),.49f*h,0),.15f,h,1.36f,oak);
    }
    void balance(){
        // Set a flat stone dais into the gradient. Its upper side is
        // flush with the hall, and the pass-through on the left stays clear.
        at({7.064f,northfair::paving,15.578f});
        box({0,-.763f,1.973f},7.29f,1.526f,10.898f,stone);
        for(int i=0;i<5;i++){
            V p(0,-.177f*(i+1),-3.658f-.369f*i);
            box(p-up(.127f),3.862f,.254f,.411f,i%3?limestone:stone);
        }
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
            V f(s*3.09f,0,t*2.875f);
            box(f+up(1.943f),.236f,3.886f,.238f,claret);
            box(f+up(.317f),.482f,.634f,.49f,brick);
            beam(f+up(2.864f),f+V(-s*.99f,3.765f,0),.163f,husk);
        }
        roof({0,3.942f,0},3.826f,7.361f,2.776f,blueSlate);
        for(float z:{-2.918f,2.918f}){
            beam({-3.381f,3.842f,z},{3.381f,3.842f,z},.25f,honey);
            tri({-3.181f,3.976f,z},{3.181f,3.976f,z},{0,6.483f,z},chalkWall);
            for(int j=-2;j<=2;j++)box({j*1.006f,5.206f-.404f*abs(j),z},.155f,2.61f-.824f*abs(j),.182f,claret);
        }
        seal({0,4.893f,-3.181f},1.079f);
        lampAt({-2.532f,3.149f,-2.799f},.712f,.864f);
        counter({0,0,-1.549f},5.158f,fir);
        V o(-.63f,.871f,-1.637f),axis=o+up(1.433f);
        pin(o,o+up(.131f),.399f,iron,10,.261f);
        pin(o,axis+up(.359f),.093f,brass,9,.061f);
        halo(axis+up(.182f),side(),up(),.189f,.046f,gold,13);
        beam(axis-side(1.088f),axis+side(1.088f),.078f,bronze);
        pin(axis+along(.106f),axis-along(.168f),.131f,gold);
        for(float s:{-1.f,1.f}){
            V hook=axis+side(.965f*s),pan=hook-up(1.029f);
            for(int i=0;i<3;i++){
                V lip=pan+V(.395f*cosf(tau*i/3),0,.395f*sinf(tau*i/3));
                pin(hook,lip,.012f,iron,5);
            }
            pin(pan-up(.113f),pan,.267f,bronze,16,.408f);
            halo(pan,side(),along(),.398f,.024f,gold,18);
            show(northfair::Arrival,[&]{
                if(s<0){
                    apple(pan+up(.079f),.103f,fruit,true);
                    for(int j=0;j<6;j++)apple(pan+V(.207f*cosf(j*pi/3.f),.061f,.207f*sinf(j*pi/3.f)),.102f,fruit,true);
                }else for(int j=-1;j<=1;j++){
                    V p=pan+side(j*.19f);
                    pin(p,p+up(.152f),.09f,iron,9,.066f);
                    ring(p+up(.18f),.047f,.023f,gold,8);
                }
            });
        }
        V book(1.563f,.895f,-1.688f);
        box(book,1.011f,.074f,.68f,claret);
        for(float s:{-1.f,1.f}){
            V q=book+V(.238f*s,.061f,0);
            box(q,.467f,.048f,.628f,sail);
            for(int j=-3;j<=3;j++)for(float c:{-.104f,.098f})
                box(q+V(c,.027f,j*.07f),.119f+.032f*sinf(j*4.83f+c*32),.005f,.01f,j==0?claret:ink);
        }
        V pot(1.824f,.874f,-1.196f);
        pin(pot,pot+up(.174f),.132f,ink,9,.071f);
        beam(pot,pot+V(.204f,.528f,0),.015f,honey);
        tri(pot+V(.099f,.291f,0),pot+V(.28f,.651f,0),pot+V(.235f,.324f,0),sail);
        show(northfair::Arrival,[&]{for(int i=0;i<4;i++)crate({-2.042f+1.254f*i,0,1.827f},true,i==3);});
    }
    void basket(V p,int kind){
        pin(p,p+up(.245f),.281f,twine,10,.441f);
        for(int j=0;j<=3;j++){
            V q=p+up(.073f*j+.022f);
            pin(q,q+up(.026f),.309f+.048f*j,plank,10);
        }
        if(kind<0){
            pin(p+up(.248f),p+up(.251f),.399f,husk,10);
            return;
        }
        for(int i=0;i<7;i++){
            V t=p+V(.264f*sinf(i*tau/7),.288f,.265f*cosf(i*tau/7));
            apple(t,.127f,kind==1?butter:kind==2?leafGreen:fruit,i%2==0);
            if(kind==2)for(int j=0;j<3;j++){
                V v(.163f*sinf(j*2.55f),.234f,.168f*cosf(j*2.55f));
                V w(.076f,0,-.046f);
                quad(t,t+v*.7f+w,t+v*1.31f,t+v*.56f-w,j%2?sprig:leafGreen);
            }
        }
        for(int j=0;j<3;j++)apple(p+V(.124f*cosf(j*2.1f),.399f,.121f*sinf(j*2.1f)),.142f,
            kind==1?citrus:kind==2?sprig:fruit,true);
    }
    void cheeseBoard(V p){
        // A cut wheel and two portions pulled forward, waxed rind outside.
        box(p+up(.026f),1.018f,.052f,.963f,plank);
        auto cut=[&](V c,float r,float angle,float span,int count){
            V h=up(.184f);
            auto rim=[&](int i){float t=angle+span*i/count;return c+V(cosf(t)*r,0,sinf(t)*r);};
            quad(c,rim(0),rim(0)+h,c+h,skin);
            quad(c,c+h,rim(count)+h,rim(count),butter);
            for(int j=0;j<count;j++){
                V u=rim(j),v=rim(j+1);
                quad(u,v,v+h,u+h,Paint(0xd47521));
                tri(c+h,v+h,u+h,Paint(0xffdf87));
                tri(c,u,v,butter);
            }
        };
        cut(p+V(-.083f,.052f,.086f),.371f,-.724f,4.527f,14);
        for(int i=0;i<2;i++)cut(p+V(-.131f+.336f*i,.052f,-.086f),.332f,-1.93f+.105f*i,.743f,3);
        beam(p+V(.227f,.079f,.21f),p+V(.43f,.079f,.325f),.041f,iron);
        beam(p+V(.398f,.079f,.31f),p+V(.524f,.087f,.383f),.059f,oak);
    }
    void provisions(V p,int kind){
        if(kind==0){crate(p,true);return;}
        if(kind==1||kind==2){basket(p,kind);return;}
        if(kind==3){grain(p,.393f,false);return;}
        if(kind==4){
            // Stacked wheels in paper bands.
            for(int i=0;i<2;i++){
                V c=p+V(.062f*i,.239f*i,0);
                pin(c,c+up(.226f),.47f-.059f*i,citrus,15);
                pin(c+up(.226f),c+up(.239f),.444f-.052f*i,butter,15);
                pin(c+up(.069f),c+up(.126f),.477f-.059f*i,i?madder:sail,15);
            }
            return;
        }
        for(int i=-1;i<2;i++)for(float z:{-.201f,.167f}){
            V c=p+V(.314f*i,0,z);
            pin(c,c+up(.287f),.134f,Paint(0xa45119,Metal),8,.147f);
            pin(c+up(.139f),c+up(.231f),.15f,salt,8);
            pin(c+up(.284f),c+up(.356f),.165f,i?madder:sail,8,.145f);
            pin(c+up(.285f),c+up(.308f),.17f,twine,8);
        }
    }
    void stand(int kind,float width,Paint c,bool fullRoof){
        counter({},width,c);
        for(float s:{-1.f,1.f}){
            V post(s*(width*.5f-.101f),0,1.097f);
            box(post+up(1.706f),.14f,3.412f,.133f,fir);
            beam(post+up(2.53f),post+V(0,3,-1.559f),.099f,husk);
            if(fullRoof){
                box(post+up(.324f),.316f,.648f,.336f,brick);
                V f=post-along(2.31f);
                box(f+up(1.445f),.118f,2.889f,.122f,oak);
            }
        }
        beam({-width*.5f,3.373f,1.12f},{width*.5f,3.373f,1.12f},.167f,husk);
        Paint tint=kind==0?madder:kind==1?saffron:kind==2?canopy:kind==3?ocean:kind==4?plum:madder;
        awning({0,3.443f,1.119f},width+.335f,tint,2.503f);
        if(fullRoof){
            for(float s:{-1.f,1.f})beam({s*width*.48f,3.382f,1.106f},{s*width*.48f,2.936f,2.489f},.108f,oak);
            quad({-width*.5f,3.389f,1.065f},{width*.5f,3.389f,1.065f},{width*.5f,2.997f,2.524f},{-width*.5f,2.997f,2.524f},tint);
        }
        show(northfair::Sale,[&]{
            for(int i=-1;i<=1;i++){
                V q(i*1.138f,.874f,-.058f);
                if(kind==4&&!i)cheeseBoard(q);
                else provisions(q,kind==0&&i==1?1:kind);
                if(i!=0){
                    V tag=q+V(.064f,.037f,-.559f);
                    box(tag,.379f,.197f,.054f,oak);
                    box(tag-along(.029f),.323f,.151f,.023f,ink);
                    for(int t=-1;t<=kind%2;t++)box(tag+V(.061f*t,0,-.046f),.012f,.081f,.011f,salt);
                }
            }
            if(kind<3)basket({width*.5f-.384f,0,-1.176f},kind);
            if(kind==3)grain({-1.173f,0,-1.089f},.388f,true);
            // Exchange samples hang under the eave, above the scales.
            if(kind==3||kind==5)for(int j=-1;j<2;j++){
                V knot(j*.536f,2.549f,.881f);
                beam(knot,knot+up(.819f),.021f,twine);
                for(int l=-2;l<=2;l++)pin(knot,knot+V(.064f*l,-.41f-.041f*l,.041f*(l%2)),.027f,corn,5,.061f);
                pin(knot,knot+up(.086f),.081f,claret,7);
            }
        });
        show(northfair::Empties,[&]{
            if(kind<2)crate({.63f,.872f,.022f},false);
            else basket({-.876f,.871f,0},-1);
        });
    }
    void pitches(){
        float y=northfair::paving;
        for(int i=0;i<3;i++){
            float z=33+i*4.51f;
            at({-7.653f,y,z},1);stand(i,3.713f,i%2?fir:claret,false);
            at({-.349f,y,z},-1);stand(i+3,3.713f,i%2?claret:fir,false);
        }
        for(float s:{-1.f,1.f}){
            at({-4+7.805f*s,y,24.892f});
            // Clear line through the vaulted centre to the city-side exit.
            stand(s<0?0:3,4.868f,s<0?claret:fir,true);
        }
        at();
        for(float i:{-18.f,20.853f})for(float z:{24.961f,47.866f}){
            V q(i,y,z);
            box(q+up(.376f),3.374f,.752f,3.451f,brick);
            box(q+up(.741f),3.495f,.144f,3.582f,limestone);
            box(q+up(.809f),3.106f,.064f,3.193f,husk);
            m.treeAt(a.w(q+up(.801f)),z<30?10.213f:12.853f);
            m.leaves(a.w(q+up(1.074f)),{1.471f,.582f,1.481f},118,5);
            for(float t:{-1.f,1.f}){
                box(q+V(t*.913f,.273f,-1.997f),.231f,.547f,.458f,oak);
                box(q+V(t*.913f,.721f,-1.761f),.091f,.898f,.086f,fir);
            }
            box(q+V(0,.543f,-1.996f),2.902f,.128f,.553f,plank);
            box(q+V(0,1.006f,-1.783f),2.836f,.25f,.1f,honey);
        }
        // Strings of fabric above the weigh-in and the front two stalls.
        for(float s:{-1.f,1.f}){
            V p(-4+4.87f*s,y+5.33f,26.908f),q(-4+6.018f*s,northfair::apron(-4+6.018f*s,17.85f)+1.171f,17.85f);
            box(q+up(2.049f),.209f,5.627f,.206f,fir);
            box(q-up(.649f),.601f,1.15f,.619f,stone);
            pin(q+up(4.775f),q+up(5.221f),.186f,brass,7,.01f);
            auto line=[&](float t){return mix(p,q+up(4.502f),t)-up(2.363f*t*(1-t));};
            for(int j=0;j<16;j++)pin(line(j/16.f),line((j+1)/16.f),.023f,tar,5);
            for(int j=1;j<8;j++){
                float u=j/8.f;
                m.festival(a.w(line(u-.044f)),a.w(line(u+.044f)),a.w(line(u)+V(.132f*s,-.852f,.038f)),
                           j%3==0?canopy:j%3==1?madder:saffron);
            }
        }
    }
    void warehouse(){
        float y=northfair::paving;
        // The far side of the retail court is reserved for dry stock.
        at({-21.f,y,37.f},1);
        box({0,3.16f,2.627f},17.9f,6.319f,6.141f,oxblood);
        box({0,.478f,2.643f},18.189f,.956f,6.292f,brick);
        roof({0,6.344f,2.628f},9.388f,7.511f,4.814f,blueSlate);
        for(float z:{-.506f,5.757f}){
            tri({-9.03f,6.36f,z},{9.03f,6.36f,z},{0,11.023f,z},chalkWall);
            beam({-9.052f,6.341f,z},{9.052f,6.341f,z},.217f,oak);
            for(int j=-4;j<=4;j++)box({j*1.808f,8.652f-.461f*abs(j),z},.154f,4.589f-.923f*abs(j),.204f,oak);
        }
        for(float x:{-8.85f,-3.067f,3.067f,8.85f})box({x,3.174f,-.528f},.261f,6.351f,.27f,husk);
        for(float x:{-6.f,0.f,6.f}){
            windowAt({x,5.137f,-.58f},2.823f,1.585f,oak);
            box({x,1.951f,-.539f},4.132f,3.95f,.22f,fir);
            for(float s:{-1.f,1.f}){
                beam({x+.071f*s,.117f,-.718f},{x+1.947f*s,3.663f,-.718f},.161f,honey);
                for(float h:{.721f,3.428f})box({x+1.057f*s,h,-.744f},2.039f,.139f,.107f,husk);
            }
            awning({x,4.16f,-.529f},5.369f,saffron);
        }
        seal({0,8.142f,-.729f},1.394f);
        for(int i=0;i<5;i++)grain({-7.f+.819f*i,0,-1.514f},.402f,true);
        for(int i=0;i<4;i++)cask({4.f+i*1.141f,0,-1.555f},.487f);
    }
    void distribution(){
        using namespace northfair;
        at();
        V d(7.811f,paving,38.6f);
        for(float s:{-1.f,1.f}){
            for(int j=-2;j<=2;j++){
                V q=d+V(1.808f*s,0,4.496f*j);
                box(q+up(1.821f),.221f,3.644f,.237f,fir);
                box(q+up(.324f),.428f,.654f,.41f,limestone);
                beam(q+up(2.588f),q+V(-.89f*s,3.504f,0),.132f,husk);
            }
            beam(d+V(1.811f*s,3.545f,-9.614f),d+V(1.811f*s,3.545f,9.614f),.178f,oak);
        }
        roof(d+up(3.692f),2.412f,19.214f,2.289f,clay);
        for(int i=0;i<4;i++){
            V p=d+along((i-1.5f)*4.49f);
            for(float s:{-1.f,1.f})box(p+V(s*.814f,.111f,0),.242f,.222f,3.172f,husk);
            box(p+up(.24f),2.817f,.164f,3.132f,plank);
            show(northfair::Dispatch,[&]{
                for(int j=-1;j<=1;j++)for(float t:{-1.f,1.f}){
                    V t0=p+V(.649f*t,.331f,1.003f*j);
                    if(i==0||i==2)crate(t0,true,i==2);
                    else grain(t0,.443f,true);
                }
            });
            show(northfair::Empties,[&]{crate(p+up(.329f),false);});
        }
        // A short dray, parked on the dispatch side, clear of the swept path.
        V p(18.842f,paving,38.478f);
        for(float t:{-1.f,1.f}){
            V axle=p+V(0,.538f,1.24f*t);
            pin(axle-side(1.202f),axle+side(1.202f),.071f,oak);
            for(float s:{-1.f,1.f}){
                V hub=axle+side(1.045f*s);
                halo(hub,up(),along(),.471f,.107f,plank,14);
                halo(hub,up(),along(),.535f,.046f,iron,14);
                for(int i=0;i<8;i++)
                    beam(hub,hub+V(0,.452f*cosf(i*pi/4),.452f*sinf(i*pi/4)),.061f,honey);
                pin(hub-side(.158f),hub+side(.158f),.149f,bronze);
            }
        }
        box(p+up(.746f),1.797f,.213f,4.429f,husk);
        for(float s:{-1.f,1.f}){
            beam(p+V(.739f*s,.568f,-2.17f),p+V(.739f*s,.778f,4.137f),.115f,oak);
            for(float v:{-1.927f,0.f,1.927f})box(p+V(.867f*s,1.19f,v),.095f,.988f,.106f,oak);
            for(float h:{1.156f,1.464f})box(p+V(.882f*s,h,0),.069f,.122f,4.316f,fir);
        }
        show(northfair::Dispatch,[&]{
            for(int i=0;i<4;i++){
                V r=p+V(0,.863f,-1.676f+.996f*i);
                if(i==3)grain(r,.398f,true);
                else{crate(r,true,true);crate(r+up(.564f),true);}
            }
        });
    }
    void crowd(){
        namespace n=meridian::noon;
        using namespace northfair;
        if(m.staticExport)return;
        at();
        meridian::Close<Block> model{m};
        auto standIn=[&](float x,float z,float dx,float dz,int dress,n::Activity act,int shift,float y=paving){
            V p=meridian::local(a.w({x,y,z})),f=unit(b.x*dx+b.z*dz);
            n::Resident r{p,{dot(f,E),0,dot(f,N)},1.557f+.043f*(dress%6),dress,act,-1};
            show(shift,[&]{model.person(r,true);},northfair::staff);
            m.hands.back().hub=a.w({x,y,z}); // actual foot position for clearance tests
        };
        // The signalman stays to the left of the sling. His mate tends
        // the inshore wheel, never standing under the lifted crate.
        standIn(4.27f,-1.536f,.714f,-1,14,n::Point,Arrival,deck);
        standIn(5.30f,2.991f,1,-.116f,9,n::Chat,Arrival,apron(5.30f,2.991f));
        standIn(9.311f,15.239f,-.52f,-1,6,n::Read,Arrival);
        standIn(4.747f,15.207f,.54f,-1,9,n::Serve,Arrival);
        standIn(9.066f,12.647f,-.56f,1,4,n::Chat,Arrival);
        standIn(-12.436f,25.891f,.35f,-1,12,n::Serve,Sale);
        standIn(-11.15f,22.863f,-.47f,1,28,n::Basket,Sale);
        standIn(3.198f,25.922f,.2f,-1,21,n::Serve,Sale);
        standIn(.993f,23.455f,1,.71f,5,n::Chat,Sale);
        standIn(-8.693f,33.616f,1,-.13f,13,n::Serve,Sale);
        standIn(-5.885f,33.228f,-1,.13f,24,n::Basket,Sale);
        standIn(.686f,33.062f,-1,-.024f,10,n::Serve,Sale);
        standIn(-1.821f,32.965f,1,-.4f,26,n::Basket,Sale);
        standIn(.68f,38.089f,-1,-.19f,8,n::Serve,Sale);
        standIn(-8.741f,37.149f,1,.58f,3,n::Serve,Sale);
        standIn(-6.014f,37.86f,-1,.03f,7,n::Chat,Sale);
        standIn(-5.887f,39.421f,-.593f,-1,18,n::Basket,Sale);
        standIn(-8.74f,41.877f,1,.29f,29,n::Serve,Sale);
        standIn(-1.644f,42.631f,1,-.424f,12,n::Cradle,Sale);
        standIn(.751f,41.395f,-1,.34f,17,n::Serve,Sale);
        standIn(-5.699f,46.81f,1,.22f,39,n::Chat,Sale);
        standIn(-4.389f,47.38f,-1,-.77f,41,n::Basket,Sale);
        standIn(16.803f,37.55f,1,.29f,11,n::Read,Dispatch);
        standIn(11.164f,40.323f,-1,.27f,16,n::Notice,Dispatch);
        standIn(17.263f,41.644f,.64f,-1,19,n::Chat,Dispatch);
    }
    void build(){
        auto original=m.seed;
        size_t n=m.triangleCount(),h=m.hands.size();
        m.seed=913431;
        groundWork();berth();balance();hall();pitches();warehouse();distribution();crowd();
        m.seed=original;
        printf("FAIR landing, two rows of stalls, scales and dray: %zu triangles, %zu timed groups\n",
               m.triangleCount()-n,m.hands.size()-h);
    }
};
