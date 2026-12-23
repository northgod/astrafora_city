// The two trades meet at the head of the sloping road. The dispatch
// awning is down on the landing so that a water cask makes only one trip.
struct Seafarers : RiverPort {
    const Paint plum{0x88352c,Wood},rust{0xa5422e,Wall},sand{0xf1c986,Wall},
      tide{0x27696b,Wood},paleSea{0x659d93,Wall},ink{0x1d3747,Wood},
      tile{0x33485b,Shingle},putty{0xf3d89f,Wood},sage{0x6e824a,Wood},
      ash{0x574544,Brick},marl{0xb29b81,Stone},
      deep{0x34242a,Wood},tableTop{0x91542d,Wood},porcelain{0xf7dfb3,Marble},
      hops{0xbd6b2d,Wood},blanket{0xa03a33,Fabric},bottleGreen{0x2b6752,Metal};
    Seafarers(Block& town):RiverPort(town,ports::Sea){}
    void base(V p){a.o=b.point(p);}
    void timed(size_t start,V p,float power,int use){
        if(m.staticExport)return;
        int id=int(m.lamps.size());
        m.lamps.push_back({a.w(p),power});
        m.hands.push_back({start,m.tris.size(),a.w(p),up(),float(id),float(use),0,haven::lampRig,true});
    }
    void lantern(V p,int use,float strength=1.f){
        pin(p-up(.308f),p-up(.226f),.205f,lead,8);
        pin(p+up(.231f),p+up(.444f),.284f,bronze,8,.057f);
        pin(p+up(.195f),p+up(.241f),.211f,lead,8);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
            box(p+V(.136f*s,0,.136f*t),.028f,.466f,.029f,iron);
        pin(p-up(.22f),p+up(.185f),.161f,Paint(0x704e34,Metal),7);
        auto first=m.tris.size();
        pin(p-up(.219f),p+up(.19f),.181f,lampGlass,7);
        timed(first,p,strength,use);
    }
    void bunch(V p,float w,bool pot=false){
        if(pot){
            pin(p,p+up(.47f),.257f,brick,8,.404f);
            pin(p+up(.419f),p+up(.51f),.444f,rust,8);
        }else{
            box(p+up(.14f),w,.28f,.425f,plum);
            box(p+up(.262f),w+.038f,.073f,.457f,honey);
            for(float s:{-1.f,1.f})box(p+V(.36f*w*s,.12f,0),.069f,.323f,.464f,lead);
        }
        m.leaves(a.w(p+up(pot?.768f:.404f)),{w*.498f,pot?.36f:.21f,.283f},56,5);
    }
    // Repeated on the store fascia, the small-keg stamps and the dispatch post.
    void badge(V p,float r,bool moon){
        pin(p+along(.061f),p-along(.076f),r,moon?ink:tide,28);
        p=p-along(.096f);
        ring(p,.946f*r,.066f*r,brass,26);
        auto q=[&](float x,float y){return p+V(x*r,y*r,-.033f*r);};
        if(moon){
            // A golden crescent hull carrying a single ivory sail.
            for(int i=0;i<16;i++){
                auto edge=[&](int j,float depth){
                    float x=(j-8)/8.f;
                    return q(x*.746f,-.072f-depth*(1-x*x));
                };
                quad(edge(i,.181f),edge(i,.529f),edge(i+1,.529f),edge(i+1,.181f),gold);
            }
            beam(q(-.061f,-.243f),q(-.061f,.661f),.052f*r,ochre);
            tri(q(-.109f,.546f),q(-.109f,-.122f),q(-.576f,-.039f),putty);
            tri(q(.006f,.508f),q(.035f,-.109f),q(.49f,-.038f),putty);
            V t=q(.436f,.397f);
            for(int i=0;i<4;i++){
                float f=i*pi*.5f;
                tri(t+V(.178f*r*sinf(f),.178f*r*cosf(f),0),
                    t+V(.045f*r*cosf(f),-.045f*r*sinf(f),0),t-V(.045f*r*cosf(f),-.045f*r*sinf(f),0)+up(.002f),gold);
            }
        }else{
            ring(q(0,.47f),.162f*r,.086f*r,putty,12);
            beam(q(0,-.613f),q(0,.325f),.098f*r,putty);
            beam(q(-.368f,.154f),q(.368f,.154f),.097f*r,gold);
            for(float s:{-1.f,1.f}){
                beam(q(0,-.594f),q(s*.372f,-.481f),.102f*r,putty);
                beam(q(s*.372f,-.481f),q(s*.579f,-.197f),.108f*r,putty);
                tri(q(s*.693f,-.029f),q(s*.346f,-.129f),q(s*.621f,-.358f),gold);
            }
        }
    }
    void fanlight(V p,float w,float h,bool front=true){
        // True openings backed by leaded glass. No painted view stands
        // between a seated guest and the quay.
        V x=front?side():along(),z=front?along():side();
        auto rail=[&](float t,float q){return p+x*(t*w)+up(q*h);};
        clearPane(rail(-.5f,-.5f),rail(-.5f,.5f),rail(.5f,.5f),rail(.5f,-.5f));
        for(int i=-2;i<=2;i++)
            beam(rail(.25f*i,-.514f),rail(.25f*i,.514f),i%2?.043f:.12f,i%2?brass:oak);
        for(float y:{-.5f,-.14f,.19f,.5f})beam(rail(-.53f,y),rail(.53f,y),fabsf(y)==.5f?.134f:.058f,oak);
        beam(rail(-.57f,-.54f),rail(.57f,-.54f),.186f,honey);
        for(float s:{-1.f,1.f}){
            beam(rail(.49f*s,.276f),rail(.289f*s,.49f),.073f,honey);
            if(front)box(p+V(s*(w*.5f+.181f),0,-.173f),.268f,h+.14f,.136f,tide);
        }
    }
    void gabled(V centre,float hw,float depth,float rise,Paint roofTile,Paint face,Paint wood){
        roof(centre,hw+.52f,depth+1.38f,rise+.35f,roofTile);
        for(float s:{-1.f,1.f}){
            V p=centre+along(depth*.5f*s);
            tri(p-side(hw),p+up(rise+.19f),p+side(hw),face);
            beam(p-side(hw),p+side(hw),.222f,wood);
            for(int j=-3;j<=3;j++){
                float r=j*.25f;V t=p+side(hw*r);
                beam(t,t+up((1-fabsf(r))*rise),.141f,wood);
            }
            for(float t:{-1.f,1.f}){
                beam(p+side(hw*t),p+up(rise),.215f,wood);
                beam(p+side(hw*.46f*t),p+side(.07f*t)+up(rise*.74f),.169f,wood);
            }
        }
    }
    void yard(){
        base({});
        // Continue the swept 2.92 m cart route beyond the end of the old ramp.
        for(int j=40;j<54;j++)for(int i=-15;i<15;i++){
            auto step=[&](int x,int z){return V(float(x),haven::approach(float(x),float(z)),float(z));};
            quad(step(i,j),step(i,j+1),step(i+1,j+1),step(i+1,j),slab*(.93f+.017f*((i+j)%5)));
        }
        float floor=haven::square;
        box({9,floor-.884f,66.5f},54,1.768f,25,slab);
        for(float s:{-1.f,1.f}){
            float a0=s<0?-17.99f:15.f,a1=s<0?-15.f:36.f;
            box({(a0+a1)/2,floor-.884f,50},a1-a0,1.768f,7.99f,slab);
            box({(a0+a1)/2,floor-.094f,46.11f},a1-a0,.255f,.263f,limestone);
            for(int j=40;j<78;j++){
                float x=9.4f+s*.83f;
                auto track=[&](float d,int j){float z=float(j);return V(x+d,.016f+(z<54?haven::approach(x,z):floor),z);};
                quad(track(-.122f,j),track(-.122f,j+1),track(.122f,j+1),track(.122f,j),marl*(j%7==0?1.13f:.86f));
            }
            // The stone repairs follow the grade too, including the sunken
            // end of the western run where the old cart road fans out.
            for(int i=0;i<7;i++)for(int j=0;j<18;j++){
                float x=(s<0?-14.9f:17.7f)+j*.5f,z=49.12f+.706f*i;
                auto seam=[&](float x,float z){
                    float y=x<0?haven::approach(x,z):floor;
                    return V(x,y+.019f,z);
                };
                quad(seam(x,z),seam(x+.5f,z),seam(x+.5f,z+.092f),seam(x,z+.092f),stone*.93f);
            }
        }
        for(float x:{-16.1f,34.51f}){
            for(float z:{49.1f,60.35f}){
                V p(x,floor,z);
                box(p+up(.28f),2.51f,.56f,2.55f,brick);
                box(p+up(.57f),2.686f,.136f,2.729f,limestone);
                box(p+up(.636f),2.28f,.059f,2.23f,husk);
                m.treeAt(a.w(p+up(.62f)),z<50?8.82f:10.75f);
                m.leaves(a.w(p+up(.923f)),{1.12f,.658f,1.119f},96,5);
            }
        }
        // Turn out to the old high road between the tree pits. Paving and
        // wheel wear on the threshold follow the same slope to the east.
        auto out=[&](float x,float z){return V(x,haven::exitGrade(x,z),z);};
        for(float x=36;x<49;x++)for(float z=52;z<58;z++)
            quad(out(x,z),out(x,z+1),out(x+1,z+1),out(x+1,z),slab*.94f);
        for(float s:{-1.f,1.f}){
            float edge=55+3*s;
            for(float x=36;x<49;x++){
                V l=out(x,edge),r=out(x+1,edge);
                quad(l,l-up(.64f),r-up(.64f),r,a.old);
            }
            float z=55+.83f*s;
            for(float x=15;x<49;x++){
                auto line=[&](float u,float v){return out(u,z+v)+up(.018f);};
                quad(line(x,-.11f),line(x+1,-.11f),line(x+1,.11f),line(x,.11f),marl*.89f);
            }
            auto arc=[&](int i,float wide){
                float t=pi*.5f*i/16.f,r=5.6f+.83f*s+wide;
                float x=15.f-r*cosf(t),v=49.4f+r*sinf(t);
                return V(x,haven::approach(x,v)+.024f,v);
            };
            for(int i=0;i<16;i++)quad(arc(i,-.11f),arc(i+1,-.11f),arc(i+1,.11f),arc(i,.11f),marl*.91f);
        }
        // Seven cloth signals between the two merchants, above the cart lane.
        auto line=[](float t){return mix(V(5.057f,9.202f,59.828f),V(14.169f,9.527f,61.f),t)-up(4.79f*t*(1-t));};
        for(int i=0;i<28;i++)pin(line(i/28.f),line((i+1)/28.f),.03f,tar,5);
        Paint signals[]={madder,sail,ocean,linen,madder,ocean,sail};
        for(int i=0;i<7;i++){
            float u=.122f+.126f*i;
            m.festival(a.w(line(u-.043f)),a.w(line(u+.043f)),a.w(line(u)+V(.092f,-1.043f,-.156f)),signals[i]);
        }
        // The bench faces the returning crew; wear gathers round the ends.
        for(float x:{-13.91f,29.71f}){
            V p(x,floor,x<0?55.614f:47.33f);
            for(float s:{-1.f,1.f}){
                box(p+V(s*.958f,.245f,0),.249f,.49f,.417f,tide);
                box(p+V(s*.958f,.73f,-.242f),.112f,.774f,.12f,oak);
            }
            box(p+up(.501f),2.75f,.117f,.556f,plank);
            box(p+V(0,.928f,-.264f),2.76f,.232f,.122f,honey);
        }
    }
    void innShell(){
        const float y=haven::loft;
        // Three ground-floor bays. Keep a continuous route to the stairs.
        box({0,-.38f,6.4f},15.976f,.76f,12.996f,brick);
        for(int i=0;i<26;i++)
            box({0,.017f,.246f+.49f*i},15.63f,.034f,.485f,i%4?plank:plank*.891f);
        box({0,2.08f,12.65f},15.84f,4.18f,.32f,sand);
        for(float s:{-1.f,1.f}){
            for(float x:{1.69f,6.727f})box({s*x,2.05f,0},x<2?1.16f:2.16f,4.11f,.38f,rust);
            box({3.93f*s,.555f,0},3.42f,1.11f,.38f,brick);
            box({3.93f*s,3.721f,0},3.42f,.753f,.38f,rust);
            fanlight({3.93f*s,2.226f,-.013f},3.42f,2.24f);
            bunch({3.93f*s,.737f,-.4f},3.44f);
            for(float x:{1.19f,2.19f,5.67f,7.722f})
                box({s*x,2.127f,-.131f},.235f,4.254f,.419f,deep);
            for(float z:{.36f,4.51f,8.57f,12.283f})box({s*7.753f,2.07f,z},.32f,4.16f,.927f,rust);
            for(float z:{2.449f,6.54f,10.513f}){
                box({s*7.753f,.607f,z},.32f,1.216f,3.28f,brick);
                box({s*7.753f,3.644f,z},.32f,1.032f,3.28f,rust);
                fanlight({s*7.734f,2.164f,z},3.23f,1.95f,false);
            }
            if(s>0)for(int i=0;i<3;i++){
                V t(0,-.48f+.08f*(i+1),-1.256f+.423f*i);
                box(t,3.46f,.16f*(i+1),.44f,stone*(i==1?.84f:1.f));
                box(t+up(.08f*(i+1)),1.74f,.018f,.371f,marl);
            }
            bunch({s*2.036f,-.48f,-.729f},.695f,true);
            // Door leaves folded back inside, brass kick plates facing the room.
            box({s*.999f,1.567f,.651f},.12f,3.121f,1.066f,tide);
            box({s*.998f,.289f,.672f},.154f,.33f,.941f,bronze);
            for(float h:{.862f,2.77f})box({s*.999f,h,.632f},.158f,.126f,1.15f,oak);
            pin({s*.791f,1.328f,1.04f},{s*1.085f,1.328f,1.04f},.064f,brass);
        }
        box({0,3.651f,0},2.3f,.913f,.43f,deep);
        arch({0,3.13f,-.219f},1.146f,.731f,honey);
        box({0,.05f,0},2.156f,.108f,.391f,husk);
        for(int j=0;j<=10;j++){
            float x=1.5f*(j-5);
            if(x>5.6f&&x<7.1f)box({x,4.041f,.78f},.201f,.291f,3.37f,oak);
            else box({x,4.041f,5.84f},.201f,.291f,13.51f,oak);
            beam({x,3.29f,-.118f},{x,4.057f,-.974f},.162f,oak);
        }
        // Keep a full-height slot over the stair on the east end.
        box({-1.173f,y-.117f,5.908f},13.694f,.234f,13.642f,husk);
        for(float z:{.772f,11.08f})box({6.837f,y-.117f,z},2.328f,.234f,z<2?3.342f:3.264f,husk);
        for(float h:{y,7.912f})box({0,h,-.87f},16.12f,.29f,.374f,deep);
        box({0,y+1.884f,12.539f},15.97f,3.777f,.372f,lime);
        for(float s:{-1.f,1.f}){
            box({s*7.864f,y+1.9f,5.9f},.354f,3.818f,13.6f,sand);
            for(float h:{y,7.921f})box({s*7.935f,h,5.87f},.337f,.268f,13.786f,oak);
            for(float z:{-.8f,2.53f,5.87f,9.31f,12.58f}){
                box({s*7.97f,y+1.89f,z},.292f,3.7f,.198f,oak);
                if(z<11)beam({s*8.021f,y+.07f,z+.161f},{s*8.021f,7.79f,z+3.21f},.173f,husk);
            }
        }
        for(int j=-1;j<=1;j++){
            float x=j*5.26f;
            for(float s:{-1.f,1.f}){
                box({x+1.96f*s,6.11f,-.827f},1.34f,3.716f,.281f,lime);
                box({x+1.423f*s,6.116f,-.995f},.211f,3.72f,.199f,oak);
                beam({x+2.577f*s,4.481f,-1.012f},{x+1.4f*s,5.692f,-1.012f},.166f,husk);
                beam({x+2.577f*s,7.795f,-1.012f},{x+1.4f*s,6.566f,-1.012f},.166f,husk);
            }
            box({x,4.782f,-.827f},2.66f,1.014f,.28f,lime);
            box({x,7.539f,-.827f},2.66f,.9f,.28f,lime);
            fanlight({x,6.184f,-1.015f},2.612f,1.831f);
            box({x,5.20f,-1.12f},3.518f,.158f,.478f,honey);
            if(j!=0)bunch({x,5.28f,-1.389f},2.21f);
        }
        for(float x:{-7.86f,-2.63f,2.63f,7.86f})box({x,6.115f,-.98f},.223f,3.739f,.242f,deep);
        box({0,8.03f,5.895f},15.994f,.19f,13.546f,oak);
        gabled({0,8.092f,5.889f},7.992f,13.561f,5.34f,tile,lime,oak);
        badge({0,10.086f,-1.24f},1.474f,true);
        box({3.688f,9.3975f,11.823f},1.287f,10.635f,1.19f,brick);
        // Carry the flue down through the gallery to the throat below.
        for(float y:{4.442f,7.708f})box({3.688f,y,11.823f},1.433f,.272f,1.344f,stone);
        box({3.688f,5.057f,11.21f},.524f,.633f,.075f,iron);
        for(float s:{-1.f,1.f})box({3.688f+.207f*s,5.067f,11.154f},.045f,.447f,.064f,bronze);
        for(float h:{13.67f,14.85f})box({3.688f,h,11.823f},1.581f,.259f,1.543f,limestone);
        for(float x:{3.376f,4.f})pin({x,14.881f,11.823f},{x,15.648f,11.823f},.237f,rust,9,.193f);
        // Copper pipes. Brackets carry the projecting upper storey.
        for(float s:{-1.f,1.f}){
            V e(s*7.56f,8.1f,-1.225f);
            pin(e,e-up(8.126f),.082f,copper);
            pin(e-up(8.126f),e+V(0,-8.412f,-.319f),.089f,bronze);
            for(int j=0;j<5;j++)pin(e-up(1.86f*j),e-up(1.86f*j+.076f),.121f,lead);
            V post(s*6.68f,-.48f,-2.82f);
            box(post+up(2.03f),.226f,4.06f,.23f,ivy);
            box(post+up(.252f),.381f,.521f,.384f,stone);
            beam(post+up(2.866f),post+V(-s*.93f,3.9f,0),.17f,oak);
            V l=post+V(-s*.9f,3.071f,0);
            pin(l+up(.375f),l+up(.817f),.033f,iron);
            lantern(l,haven::Tap,1.27f);
        }
        for(int i=-9;i<9;i++){
            float x=.78f*i;
            V p(x,4.009f,-.627f),q(x,3.47f,-3.042f);
            Paint c=i%2?linen:madder;
            quad(p,q,q+side(.78f),p+side(.78f),c);
            quad(q,q-up(.218f),q+V(.78f,-.218f,0),q+side(.78f),c);
            tri(q-up(.214f),q+V(.391f,-.352f,0),q+V(.78f,-.214f,0),c);
        }
        beam({-7.066f,3.442f,-3.019f},{7.066f,3.442f,-3.019f},.151f,oak);
        // A smaller sign under the eave reads at street level.
        for(float x:{1.821f,2.379f})pin({x,3.48f,-3.113f},{x,2.931f,-3.113f},.038f,bronze);
        badge({2.1f,2.38f,-3.12f},.694f,true);
        for(float s:{-1.f,1.f}){
            V place(s*4.12f,-.48f,-1.874f);
            box(place+up(.461f),2.526f,.118f,.52f,honey);
            for(float t:{-1.f,1.f})box(place+V(t*.913f,.21f,0),.215f,.421f,.441f,ivy);
        }
    }
    void mug(V p,Paint glaze){
        pin(p,p+up(.166f),.076f,glaze,10,.081f);
        pin(p+up(.163f),p+up(.177f),.087f,porcelain,11);
        pin(p+up(.177f),p+up(.179f),.068f,hops,10);
        ring(p+V(.091f,.092f,0),.052f,.021f,glaze,8);
    }
    void meal(V p){
        pin(p,p+up(.046f),.189f,porcelain,12,.246f);
        pin(p+up(.047f),p+up(.127f),.113f,ivy,12,.176f);
        pin(p+up(.126f),p+up(.134f),.171f,porcelain,12);
        pin(p+up(.134f),p+up(.136f),.155f,hops,12);
        for(int i=0;i<6;i++){
            V f=p+V(.105f*cosf(1.07f*i),.136f,.079f*sinf(i*4.6f));
            box(f,.041f,.016f,.038f,i%2?sage:putty);
        }
        beam(p+V(.27f,.021f,-.14f),p+V(.261f,.023f,.192f),.022f,bronze);
    }
    void bottle(V p,float scale,Paint hue){
        pin(p,p+up(scale*.193f),.069f*scale,hue,8);
        pin(p+up(scale*.19f),p+up(scale*.257f),.069f*scale,hue,8,.032f*scale);
        pin(p+up(scale*.25f),p+up(scale*.36f),.031f*scale,hue,7);
        pin(p+up(scale*.35f),p+up(scale*.383f),.037f*scale,plank,7);
        pin(p+up(scale*.05f),p+up(scale*.136f),.071f*scale,linen,8);
    }
    void table(V p,float w,float d){
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
            box(p+V(s*(w*.5f-.161f),.401f,t*(d*.5f-.159f)),.123f,.802f,.132f,oak);
        box(p+up(.713f),w-.16f,.168f,d-.133f,husk);
        for(int i=-2;i<=2;i++)box(p+V(0,.841f,d*i/5),w,.09f,d/5-.007f,tableTop*(1.f+.039f*i));
        for(float s:{-1.f,1.f})box(p+V(0,.84f,s*d*.5f),w,.095f,.049f,honey);
    }
    void story(){
        // One traveler has unfolded a river chart between three cups.
        V p(2.37f,.036f,6.52f);
        table(p,2.86f,1.691f);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})stool(p+V(.904f*s,0,1.217f*t));
        p+=up(.895f);
        for(int i=-2;i<=2;i++){
            box(p+V(.298f*i,0,0),.297f,.012f,.914f,i%2?sail:linen);
        }
        // Ink on the chart has no thickness. Thin strokes stay flat, including
        // the two channels round the walled island and the surveyor's compass.
        auto stroke=[&](V u,V v,float r,Paint c){
            V d=unit(cross(up(),v-u))*r;
            quad(u-d,v-d,v+d,u+d,c);
        };
        V map=p+up(.01f);
        for(float s:{-1.f,1.f}){
            stroke(map+V(-.69f,0,s*.419f),map+V(.69f,0,s*.419f),.0034f,husk);
            stroke(map+V(s*.682f,0,-.412f),map+V(s*.682f,0,.416f),.0034f,husk);
        }
        auto at=[&](int i){
            float x=(i-24)*.028f;
            return map+V(x,.002f,.176f*sinf(7.64f*x)-.21f*x+.009f*sinf(i*2.181f));
        };
        for(int i=0;i<48;i++){
            stroke(at(i),at(i+1),.011f,tide);
            if(i%3==0)stroke(at(i)-along(.036f),at(i+1)-along(.036f),.0037f,plum);
            if(i>6&&i<28){
                auto spur=[&](int j){return at(j)+V(0,.001f,.26f*sinf((j-7)*pi/21.f));};
                stroke(spur(i),spur(i+1),.006f,tide);
            }
            if(i%13==5)pin(at(i)+up(.001f),at(i)+up(.008f),.024f,plum,8);
        }
        V city=map+V(-.149f,.006f,.016f),compass=map+V(.507f,.006f,.225f);
        for(int i=0;i<24;i++){
            auto ray=[](int n){return V(sinf(pi*n/12.f),0,cosf(pi*n/12.f));};
            for(float r:{.049f,.082f})stroke(city+ray(i)*r,city+ray(i+1)*r,.003f,husk);
            stroke(compass+ray(i)*.111f,compass+ray(i+1)*.111f,.004f,plum);
            if(i%3==0){
                stroke(city,city+ray(i)*.098f,.003f,husk);
                tri(compass+ray(i+3)*.021f,compass+ray(i)*(i%2?.068f:.139f),compass-ray(i+3)*.021f,i%2?honey:ink);
            }
        }
        for(int i=0;i<8;i++){
            V peak=map+V(-.604f+.076f*i,.006f,.287f+.035f*sinf(3.84f*i));
            V top=peak+along(.046f+.019f*sinf(i*1.35f));
            stroke(peak-side(.029f),top,.003f,husk);stroke(top,peak+side(.046f),.003f,husk);
            tri(peak,top,peak+side(.043f),honey);
        }
        // Scale bar and three shoal marks below the last meander.
        V scale=map+V(.082f,.006f,-.354f);
        for(int i=0;i<6;i++){
            V left=scale+side(i*.05f);
            stroke(left,left+side(.05f),.007f,i%2?plum:husk);
            stroke(left-along(.016f),left+along(.016f),.0022f,husk);
        }
        for(int i=0;i<3;i++){
            V shoal=map+V(.094f*i+.109f,.005f,-.196f-.024f*i);
            stroke(shoal,shoal+V(.035f,0,.019f),.004f,tide);
            stroke(shoal+V(.035f,0,.019f),shoal+side(.07f),.004f,tide);
        }
        for(float s:{-1.f,1.f})pin(p+V(s*.739f,.036f,-.474f),p+V(s*.739f,.036f,.475f),.041f,linen);
        mug(p+V(-1.028f,0,.438f),tide);mug(p+V(1.113f,0,.484f),plum);
        mug(p+V(.601f,0,-.63f),honey);
        bottle(p+V(-1.147f,0,-.057f),1.22f,bottleGreen);
        meal(p+V(-.955f,0,-.478f));
        V wax=p+V(-.326f,0,.641f);
        pin(wax,wax+up(.055f),.102f,brass,9,.084f);
        pin(wax+up(.055f),wax+up(.313f),.051f,putty,9);
        size_t start=m.tris.size();
        pin(wax+up(.314f),wax+up(.42f),.036f,lampGlass,6,.002f);
        timed(start,wax+up(.381f),.43f,haven::Tap);
    }
    void tavern(){
        // Window seats are away from the stair and the service aisle.
        for(V p:{V(-4.45f,.038f,2.21f),V(-4.86f,.038f,5.281f),V(3.35f,.038f,3.664f)}){
            table(p,2.91f,1.223f);
            for(float s:{-1.f,1.f}){
                if(p.x<0)for(float t:{-1.f,1.f})stool(p+V(.753f*s,0,.981f*t));
                else stool(p+side(1.772f*s));
                meal(p+V(.721f*s,.888f,.294f*s));
                mug(p+V(-.934f*s,.891f,s*.382f),s<0?putty:tide);
            }
            bottle(p+up(.889f),1.f,bottleGreen);
        }
        // Oak bar with a service aisle on the left and casks on the stillage behind.
        V bar=haven::service;
        box(bar-up(.617f),7.152f,1.12f,.862f,husk);
        for(int i=-4;i<=4;i++){
            V p=bar+V(.784f*i,-.59f,-.45f);
            box(p,.722f,.91f,.058f,oak);box(p-along(.049f),.6f,.727f,.052f,plum);
            box(p+V(.38f,0,-.068f),.056f,.988f,.073f,honey);
            if(i%2==0)stool({p.x,.04f,p.z-.619f});
            if(i%3==1||i==-2)mug(bar+V(.763f*i,.008f,.04f),tide);
        }
        box(bar-up(.062f),7.557f,.124f,1.094f,tableTop);
        beam(bar+V(-3.78f,-.059f,-.545f),bar+V(3.78f,-.059f,-.545f),.108f,honey);
        pin(bar+V(-3.43f,-.897f,-.669f),bar+V(3.43f,-.897f,-.669f),.037f,brass);
        for(float x:{-3.24f,0.f,3.24f})beam(bar+V(x,-.897f,-.471f),bar+V(x,-.897f,-.673f),.063f,bronze);
        box({-2.48f,.489f,11.82f},7.96f,.947f,1.28f,oak);
        for(int j=0;j<4;j++){
            V p(-5.795f+1.196f*j,1.478f,11.829f);
            pin(p,p-along(.66f),.531f,plank,12,.451f);
            ring(p-along(.673f),.441f,.066f,iron,12);
            pin(p+V(0,-.194f,-.665f),p+V(0,-.194f,-.885f),.048f,brass);
            box(p+V(0,-.146f,-.855f),.134f,.081f,.052f,ochre);
        }
        for(int i=0;i<3;i++){
            V t(-2.421f,2.169f+.52f*i,12.08f);
            box(t,8.016f,.102f,.672f,tableTop);
            for(int j=-11;j<=11;j++){
                if((j*3+i)%7==0)continue;
                V p=t+V(.321f*j,.051f,-.124f);
                if(j>5&&i!=1)mug(p,j%3?putty:ivy);
                else bottle(p,.844f+.08f*((j+12+i)%4),j%4?bottleGreen:bronze);
            }
        }
        for(float x:{-6.34f,-1.64f,1.49f})box({x,2.35f,11.954f},.181f,2.81f,.517f,oak);
        // Small things left at the end of the counter: a jug, the change
        // tray and a pair of guest keys, each with a different wooden tag.
        V tray=bar+V(-1.032f,.012f,-.069f);
        pin(tray,tray+up(.032f),.204f,bronze,14,.238f);
        for(int i=0;i<4;i++){
            V chip=tray+V(.13f*sinf(i*3.306f),.035f,.11f*cosf(i*4.35f));
            pin(chip,chip+up(.016f),.043f,i%2?brass:pewter,8);
        }
        bottle(bar+side(-2.438f),1.369f,bottleGreen);
        box({.135f,1.781f,12.071f},1.963f,.172f,.197f,husk);
        for(float x:{-.334f,.404f}){
            pin({x,1.763f,12.08f},{x,1.763f,11.729f},.037f,brass);
            ring({x,1.648f,11.81f},.126f,.024f,brass,10);
            box({x,1.396f,11.813f},.14f,.267f,.049f,x<0?tide:plum);
            box({x+.099f,1.41f,11.811f},.036f,.251f,.035f,bronze);
        }
        // The fire sits in an actual recess with a blackened throat.
        V f=haven::fire;
        box(f+V(0,-.162f,-.293f),3.586f,.324f,1.991f,ash);
        box(f+along(.351f),2.669f,3.312f,.426f,ash);
        for(float s:{-1.f,1.f}){
            for(int j=0;j<6;j++)box(f+V(1.314f*s,.154f+.316f*j,-.19f),.624f,.305f,1.385f,j%3?marl:stone);
            beam(f+V(1.281f*s,2.17f,-.779f),f+V(.641f*s,3.733f,.091f),.119f,plank);
        }
        box(f+V(0,1.981f,-.196f),3.592f,.303f,1.653f,oak);
        box(f+V(0,2.946f,-.019f),2.427f,1.708f,1.111f,brick);
        arch(f+V(0,1.249f,-.815f),1.121f,.537f,ash);
        for(int j=0;j<3;j++)pin(f+V(-.923f,.114f,.05f-j*.251f),f+V(.967f,.153f,-.132f-j*.257f),.124f,tar);
        for(int j=-4;j<=4;j++)pin(f+V(j*.23f,.004f,-.786f),f+V(j*.23f,.462f,-.786f),.024f,iron,5);
        beam(f+V(-.989f,.428f,-.793f),f+V(.989f,.428f,-.793f),.05f,iron);
        auto first=m.tris.size();
        quad(f-side(.947f),f+side(.947f),f+V(.947f,1.386f,0),f+V(-.947f,1.386f,0),lampGlass);
        timed(first,f+V(0,.656f,-.824f),1.713f,haven::Tap);
        // A sailor's keepsake on the mantel. The crescent silhouette repeats
        // the sign outside, with a second, smaller sail on the after mast.
        V hull=f+V(0,2.192f,-.806f);
        box(hull,1.232f,.119f,.253f,husk);
        for(float s:{-1.f,1.f}){
            beam(hull+side(.486f*s),hull+V(.849f*s,.208f,0),.113f,oak);
            beam(hull+V(.204f*s,.875f,0),hull+V(.747f*s,.145f,0),.012f,brass);
        }
        for(float s:{-1.f,1.f}){
            V foot=hull+side(s*.186f);
            float rise=s<0?.932f:.766f;
            pin(foot,foot+up(rise),.018f,brass);
            tri(foot+up(.151f),foot+up(rise-.102f),foot+V(s*.461f,.229f,-.035f),s<0?sail:linen);
            tri(foot+up(rise),foot+up(rise-.123f),foot+V(.243f,rise-.043f,0),madder);
        }
        story();
        for(V p:{V(-4.458f,2.946f,3.519f),V(1.931f,3.044f,5.32f),V(-2.487f,2.862f,8.423f)}){
            pin(p+up(.376f),p+up(1.232f),.034f,lead);
            halo(p+up(.031f),side(),along(),.729f,.073f,bronze,14);
            for(int i=0;i<4;i++){
                V d=V(.715f*cosf(i*pi/2),0,.715f*sinf(i*pi/2));
                beam(p+d,p+up(.816f),.044f,iron);
                pin(p+d,p+d+up(.159f),.053f,putty,7);
            }
            lantern(p,haven::Tap,1.264f);
        }
    }
    void upper(){
        // The stair climbs north of the tables to a gallery; upstairs doors
        // face that gallery, allowing a guest to come up without crossing a bed.
        float y=haven::loft;
        for(int j=0;j<22;j++){
            V t(6.665f,(j+1)*(y/22.f),2.57f+.32f*j);
            box(t-up(.108f),1.793f,.216f,.323f,oak);
            box(t+V(0,-.024f,-.031f),1.821f,.053f,.317f,j%6==0?plank:husk);
            if(j%2==0)box(t+V(-.817f,.449f,0),.064f,.94f,.071f,green);
        }
        for(float s:{-1.f,1.f}){
            beam({6.665f+.858f*s,.977f,2.49f},{6.665f+.858f*s,5.225f,9.45f},.114f,honey);
            beam({6.665f+.858f*s,.051f,2.49f},{6.665f+.858f*s,4.207f,9.45f},.217f,oak);
        }
        for(int j=0;j<=14;j++)box({5.624f,y+.486f,2.387f+.5f*j},.084f,.972f,.077f,oak);
        beam({5.624f,y+.99f,2.34f},{5.624f,y+.99f,9.442f},.109f,plank);
        box({-1.33f,y+.023f,8.82f},12.884f,.046f,1.469f,blanket);
        for(float z:{8.24f,9.401f})box({-1.33f,y+.05f,z},12.868f,.016f,.076f,ochre);
        for(float x:{-2.63f,2.63f})box({x,y+1.818f,3.15f},.16f,3.636f,7.86f,sand);
        box({5.495f,y+1.818f,4.619f},.16f,3.636f,4.922f,sand);
        box({6.563f,y+1.818f,2.15f},2.263f,3.636f,.16f,sand);
        for(int i=-1;i<=1;i++){
            float x=i*5.26f;
            // The third bay is narrower because of the stair.
            float cx=i==1?4.038f:x,half=i==1?1.484f:2.63f;
            for(float s:{-1.f,1.f}){
                box({cx+s*(half+.603f)*.5f,y+1.82f,7.09f},half-.598f,3.64f,.227f,lime);
                box({cx+s*.602f,y+1.25f,7.079f},.106f,2.5f,.282f,oak);
            }
            box({cx,y+3.f,7.09f},1.234f,1.237f,.241f,oak);
            if(i)box({cx,y+1.214f,7.184f},1.137f,2.422f,.117f,tide);
            V p(cx+(i==1?-.561f:-1.25f),y,2.223f);
            box(p+up(.251f),1.389f,.501f,2.311f,oak);
            box(p+up(.561f),1.332f,.222f,2.259f,linen);
            box(p+V(0,.695f,.34f),1.37f,.106f,1.58f,i==1?ocean:blanket);
            for(float z:{-.31f,.796f,.94f})box(p+V(0,.749f,z),1.387f,.019f,.072f,linen);
            box(p+V(0,.746f,-.786f),.962f,.15f,.442f,salt);
            box(p+V(0,.706f,-1.156f),1.408f,.863f,.127f,husk);
            chest({p.x,y,4.166f},1.28f,.593f,.714f);
            // Narrow curtain folds, an oak dado and a runner by the bunk.
            pin({x-1.81f,7.268f,-.451f},{x+1.81f,7.268f,-.451f},.048f,bronze);
            for(float s:{-1.f,1.f})for(int j=0;j<6;j++){
                V t(x+s*(.976f+.109f*j),7.239f,-.437f+.069f*(j%2));
                V knot(x+s*(1.353f+.052f*j),5.71f,-.379f+.061f*(j%2));
                V u=t+side(.111f*s)-along(.047f);
                quad(t,u,knot+side(.064f*s),knot,i?felt:madder*(1+.054f*j));
                quad(knot,knot+side(.077f*s),u-up(2.49f),t-up(2.49f),i?felt:madder);
                box(knot,.105f,.103f,.129f,honey);
            }
            if(i==1)continue;
            for(float s:{-1.f,1.f}){
                box({cx+s*2.532f,y+.47f,3.066f},.07f,.94f,7.842f,oak);
                for(float z:{.12f,1.32f,2.52f,3.72f,4.92f,6.12f})
                    box({cx+s*2.47f,y+.471f,z},.081f,.75f,1.04f,husk);
                box({cx+s*2.461f,y+.958f,3.072f},.221f,.123f,7.842f,honey);
                box({cx,y+.024f,3.821f+s*1.061f},1.44f,.022f,.083f,linen);
            }
            box({cx,y+.012f,3.821f},1.46f,.024f,2.474f,blanket);
            table({cx+1.479f,y,1.49f},1.408f,.698f);
            V page(cx+1.275f,y+.898f,1.522f);
            box(page,.537f,.023f,.396f,sail);
            for(int j=-2;j<=2;j++)box(page+V(.069f,.014f,.056f*j),.294f,.005f,.009f,husk);
            V inkpot=page+V(-.284f,-.007f,-.191f);
            pin(inkpot,inkpot+up(.139f),.093f,ink,8,.06f);
            beam(inkpot,inkpot+V(-.201f,.51f,-.046f),.012f,honey);
            tri(inkpot+V(-.097f,.22f,0),inkpot+V(-.277f,.574f,0),inkpot+V(-.099f,.409f,0),sail);
            stool({cx+1.325f,y,2.346f});
            if(!i)lantern({cx+1.932f,y+1.193f,1.388f},haven::Guest,.822f);
        }
    }
    void stamped(V p,float r){
        cask(p,r);
        badge(p+V(0,1.304f*r,-r),.444f*r,false);
    }
    void hawser(V p,float radius){
        for(int i=-1;i<2;i++)ring(p+along(i*.074f),radius+.008f*i,.079f,i==0?honey:rope,17);
        for(float s:{-1.f,1.f}){
            box(p+up(radius*s),.123f,.127f,.261f,tide);
            beam(p+side(s*radius),p+V(s*.79f*radius,-.65f*radius,0),.072f,linen);
        }
        pin(p+V(0,radius,.23f),p+V(0,radius,-.168f),.041f,bronze);
    }
    void chandlery(){
        // The dry loft spans the two open bays. A recessed bench keeps
        // lamp oil and folded sailcloth under cover, ropes hang clear of feet.
        box({0,-.284f,6},16.64f,.568f,12.118f,stone);
        box({0,2.07f,8.185f},16.41f,4.14f,7.63f,ochre);
        box({0,6.058f,6},16.41f,4.05f,12.029f,paleSea);
        box({0,4.043f,1.75f},16.727f,.254f,4.49f,ink);
        box({0,7.913f,0},16.682f,.257f,.38f,husk);
        gabled({0,8.015f,6},8.24f,12,4.258f,redRoof,chalk,tide);
        badge({0,9.315f,-.294f},1.453f,false);
        for(float s:{-1.f,1.f}){
            box({s*8.038f,2.057f,2.17f},.341f,4.124f,4.406f,russet);
            for(int j=0;j<5;j++){
                V p(8.21f*s,4.f,2.926f*j+.152f);
                box(p,.22f,8.f,.222f,ink);
                if(j<4)beam(p,p+V(0,3.92f,2.839f),.167f,tide);
            }
            for(float x:{1.427f,5.543f})windowAt({s*x,6.064f,-.094f},2.069f,2.204f,putty);
            for(float x:{.078f,3.537f,7.961f}){
                V p(s*x,0,-.195f);
                if(x!=.078f)box(p+up(5.979f),.198f,3.766f,.221f,ink);
                if(x<2||x>7){
                    box(p+up(2.039f),.288f,4.095f,.35f,tide);
                    box(p+up(.378f),.448f,.756f,.464f,stone);
                    beam(p+up(2.947f),p+V(x<2?s*1.026f:-s*1.026f,4,0),.186f,tide);
                }
            }
            V t(7.628f*s,-.16f,-3.166f);
            box(t+up(1.788f),.221f,3.6f,.238f,ink);
            box(t+up(.314f),.363f,.628f,.353f,limestone);
            beam(t+up(2.41f),t+V(-.86f*s,3.43f,0),.129f,tide);
            beam(t+up(3.454f),t+V(0,4.169f,3.12f),.155f,oak);
            V l=t+V(-s*1.164f,2.824f,0);
            pin(l+up(.324f),l+up(.668f),.035f,iron);
            lantern(l,haven::Stores,1.098f);
        }
        for(int j=-10;j<10;j++){
            float x=.796f*j;
            V p(x,4.162f,-.274f),q(x,3.294f,-3.378f);
            Paint c=j%5==2||j%5==-3?sail:felt*(1+.065f*(j%2));
            quad(p,q,q+side(.796f),p+side(.796f),c);
            quad(q,q-up(.233f),q+V(.796f,-.233f,0),q+side(.796f),c);
            beam(q-up(.222f),q+V(.796f,-.222f,0),.043f,ochre);
        }
        beam({-8,3.287f,-3.331f},{8,3.287f,-3.331f},.138f,oak);
        pin({0,3.301f,-3.396f},{0,2.842f,-3.396f},.032f,strap);
        badge({0,2.243f,-3.415f},.731f,false);
        box({-3.98f,.476f,2.127f},6.596f,.921f,.952f,tide);
        box({-3.98f,1.002f,2.127f},6.744f,.14f,1.109f,plank);
        for(int j=0;j<3;j++){
            V p(-3.938f,1.105f+.876f*j,3.898f);
            box(p,7.131f,.135f,.861f,husk);
            for(int i=0;i<7;i++){
                V t=p+V(-3.035f+1.013f*i,.068f,-.06f);
                if(i<2&&j!=2)for(int g=-1;g<=1;g++)bottle(t+side(.269f*g),1.415f,g%2?bottleGreen:bronze);
                else if(i>3&&j==1)coil(t,.31f,6);
                else chest(t,.869f,.525f,.698f,j!=2);
            }
        }
        for(int j=0;j<7;j++){
            V p(.98f+j*1.028f,0,3.975f);
            stamped(p,.462f);
            hawser(p+up(2.112f+.183f*(j%2)),.414f);
            float hook=2.52f+.183f*(j%2);
            pin(p+up(hook),p+V(0,hook,.466f),.036f,iron);
        }
        for(float x:{-5.32f,3.929f}){
            V q(x,3.136f,1.44f);
            pin(q+up(.348f),q+up(.814f),.043f,iron);
            lantern(q,haven::Stores,1.341f);
        }
        for(int i=0;i<3;i++){
            stamped({6.984f-i*1.31f,-.16f,-1.45f},.571f);
            coil({6.984f-i*1.31f,1.35f,-1.45f},.302f);
            chest({-6.799f+i*1.405f,-.16f,-1.271f},1.297f,.792f,1.316f,i==1);
            V p(-6.799f+i*1.405f,.646f,-1.273f);
            for(int j=0;j<3;j++)pin(p+V(-.364f+.366f*j,.18f,.64f),p+V(-.364f+.366f*j,.18f,-.653f),.179f,
                i==2?ocean:i==1?sail:madder,9);
            for(float s:{-1.f,1.f})box(p+along(.394f*s)+up(.18f),1.106f,.39f,.071f,strap);
        }
        for(float x:{-5.541f,-4.656f})coil({x,1.075f,2.115f},.327f);
        box({-2.274f,1.104f,2.11f},.814f,.051f,.642f,sail);
        bottle({-1.309f,1.074f,2.09f},1.16f,bottleGreen);
        for(int j=0;j<2;j++)hawser({.01f,1.333f+j*1.37f,-.498f},.469f);
    }
    void dispatch(){
        // A raised stock platform behind the through lane. Extend the coping
        // flush with the old one. Nothing is built across the shipping channel.
        base({});
        for(int i=-58;i<-47;i++){
            for(float j=0;j<21;j+=3){
                float x=float(i);
                quad(grade(x,j),grade(x,j+3),grade(x+1,j+3),grade(x+1,j),slab);
            }
            box({i+.5f,w*.5f-.477f,.24f},1.f,-w+.774f,.73f,a.old);
            box({i+.5f,-.14f,.161f},.99f,.28f,.815f,limestone);
            if(i%3==0)box({i+.5f,w*.5f,-.296f},.32f,-w+.267f,.285f,tar);
        }
        for(int j=0;j<21;j++)box({-57.726f,ports::apron(k,j+.5f)-2.331f,j+.5f},.54f,4.651f,1.f,a.old);
        base(haven::stage);
        box({-.485f,-.743f,.081f},10.99f,1.486f,7.991f,stone);
        for(int j=0;j<2;j++)box({.131f,-.412f+j*.188f,-4.699f+j*.463f},3.94f,.192f,.479f,stone);
        for(float s:{-1.f,1.f}){
            for(float z:{-2.916f,2.936f}){
                V p(3.832f*s,0,z);
                box(p+up(1.951f),.274f,3.902f,.275f,tide);
                box(p+up(.32f),.396f,.64f,.398f,lead);
                beam(p+up(2.713f),p+V(-s,3.792f,0),.178f,husk);
            }
            for(int i=0;i<2;i++)stamped({s*(2.276f+1.174f*i),0,-1.861f},.539f);
            V l(s*2.654f,2.871f,-2.923f);
            pin(l+up(.405f),l+up(.985f),.028f,iron);
            lantern(l,haven::Stores,1.08f);
        }
        gabled({0,3.803f,0},4.218f,5.965f,2.594f,clay,paleSea,tide);
        badge({0,4.736f,-3.246f},.958f,false);
        beam({-3.966f,3.762f,2.92f},{3.966f,3.762f,2.92f},.248f,oak);
        for(int j=-2;j<=2;j++){
            V p(1.391f*j,0,1.928f);
            chest(p,1.274f,.944f,1.206f,j%2==0);
            coil(p+up(.961f),.443f,6);hawser({p.x,2.57f,2.593f},.519f);
            beam({p.x,3.119f,2.619f},{p.x,3.745f,2.906f},.08f,bronze);
        }
        base({});
        // A low two-wheel handcart with a water cask, waiting beside the lane.
        V axle=grade(-55.915f,10.905f)+up(.477f);
        pin(axle-side(1.018f),axle+side(1.018f),.064f,oak);
        for(float s:{-1.f,1.f}){
            V c=axle+side(.843f*s);
            halo(c,up(),along(),.428f,.084f,husk,14);
            halo(c,up(),along(),.473f,.036f,strap,14);
            for(int j=0;j<8;j++)beam(c,c+V(0,.421f*sinf(j*pi/4),.421f*cosf(j*pi/4)),.046f,oak);
            pin(c-side(.128f),c+side(.128f),.122f,bronze,8);
            V t=axle+V(.51f*s,.113f,-.702f);
            beam(t,t+V(0,.553f,2.331f),.108f,oak);
            box(t+V(0,-.244f,.179f),.089f,.53f,.123f,oak);
        }
        box(axle+up(.135f),1.37f,.152f,1.497f,tide);
        stamped(axle+up(.216f),.421f);
        for(float x:{-56.3f,-49.94f}){
            pin({x,.085f,1.216f},{x,.757f,1.216f},.173f,tar);
            pin({x,.637f,1.216f},{x,.801f,1.216f},.304f,iron);
            stamped({x,.14f,2.791f},.467f);
            coil({x,.141f,3.897f},.417f,5);
        }
    }
    void waymark(){
        // The warehouse hides the inn from the river. Repeat its moon at the
        // foot of the ramp, on the opposite side from the weighing scales.
        V foot=grade(-4.661f,13.123f);
        box(foot+up(.367f),.654f,.819f,.637f,stone);
        box(foot+up(.729f),.76f,.179f,.764f,limestone);
        pin(foot+up(.764f),foot+up(4.784f),.167f,tide,8,.11f);
        for(float y:{.871f,3.25f,4.129f,4.537f})pin(foot+up(y),foot+up(y+.098f),.185f,brass,8);
        pin(foot+up(4.767f),foot+up(5.081f),.221f,bronze,8,.047f);
        beam(foot+V(-.352f,4.328f,0),foot+V(2.61f,4.328f,0),.162f,husk);
        beam(foot+up(3.497f),foot+V(.84f,4.313f,0),.123f,iron);
        for(float dx:{.966f,1.626f})
            pin(foot+V(dx,4.299f,0),foot+V(dx,3.792f,0),.034f,bronze);
        badge(foot+V(1.296f,3.101f,0),.824f,true);
        V l=foot+V(2.432f,3.619f,0);
        pin(l+up(.352f),l+up(.666f),.031f,iron);
        lantern(l,haven::Tap,1.06f);
    }
    void build(){
        auto seed=m.seed;
        auto start=m.triangleCount();
        m.seed=825037;
        yard();base(haven::inn);innShell();tavern();upper();
        base(haven::store);chandlery();dispatch();base({});waymark();
        m.seed=seed;
        printf("HAVEN inn, chandlery and landing %zu triangles\n",m.triangleCount()-start);
    }
};
