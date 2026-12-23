// One joined workshop, three roof spans. Loading and despatch share the
// paved apron but have their own doors. All dimensions in relay's frame.
struct RelayWorks {
    Block& m;
    WestWorks a;
    const Paint brick{0xb55e44,Brick},russet{0x904331,Brick},limestone{0xdec397,Stone},
        joint{0x625346,Stone},slab{0x9f9589,Street},chalk{0xedd29c,Wall},tar{0x322932,Wood},
        pine{0x27605d,Wood},green{0x43847a,Wood},honey{0xc4884a,Wood},copper{0x488580,Metal},
        brass{0xd69a46,Metal},pewter{0x88969a,Metal},pane{0xb6977b,Glass},shade{0x626f7d,Glass},
        sail{0xf4dfb5,Fabric},wine{0x97362d,Fabric},felt{0x244851,Fabric},rope{0xc3a070,Wood};
    RelayWorks(Block& b):m(b),a{b}{
        a.o=relay::origin;a.x=relay::upstream;a.z=relay::inland;
    }
    void box(V p,float w,float h,float d,Paint c){a.box(p,w,h,d,c);}
    void beam(V p,V q,float w,Paint c){a.bar(p,q,w,c);}
    void pin(V p,V q,float r,Paint c,int n=7,float end=-1){a.pin(p,q,r,c,n,end);}
    void quad(V p,V q,V r,V s,Paint c){m.quad(a.w(p),a.w(q),a.w(r),a.w(s),c);}
    void tri(V p,V q,V r,Paint c){m.triangle(a.w(p),a.w(q),a.w(r),c);}
    void clearPane(V p,V q,V r,V s){
        if(!m.staticExport)quad(p,q,r,s,Paint(clearSash,LeadLight));
    }
    void halo(V p,V u,V v,float r,float width,Paint c,int n=16){
        V prev=p+u*r;
        for(int i=1;i<=n;i++){
            float t=i*tau/n;
            V next=p+(u*cosf(t)+v*sinf(t))*r;
            beam(prev,next,width,c);prev=next;
        }
    }
    void chest(V p,float w,float h,float d,bool seal=false){
        // p is the centre of the underside. Wooden cleats and short side grips.
        box(p+up(h/2),w,h,d,seal?plank:honey);
        for(float s:{-1.f,1.f}){
            box(p+V(s*w*.34f,h*.52f,0),.085f,h+.047f,d+.039f,seal?pine:oak);
            box(p+V(s*(w*.5f+.018f),h*.66f,0),.049f,.079f,d*.5f,tar);
        }
        if(seal){
            box(p+V(0,h*.57f,-d*.5f-.009f),w*.28f,h*.52f,.016f,sail);
            pin(p+V(.074f,h*.48f,-d*.5f-.014f),p+V(.074f,h*.48f,-d*.5f-.04f),.051f,wine,8);
        }
    }
    void court(){
        using namespace relay;
        // No overlay on the wheel ruts. The stones themselves are dished,
        // smoothed by the two tyres, with a slight fall to the river outside.
        box({0,-.317f,26.8f},39.6f,.301f,35.9f,joint);
        for(float lane:{-1.f,1.f}){
            constexpr float ribs[]={-1.26f,-.83f,-.687f,-halfAxle,-.49f,-.35f,.35f,.49f,halfAxle,.687f,.83f,1.26f};
            for(int i=0;i<49;i++){
                float z0=i<=15?edge+(front-edge)*i/15:front+25.7f*(i-15)/34;
                float z1=i<15?edge+(front-edge)*(i+1)/15:front+25.7f*(i-14)/34;
                auto at=[&](int j,float z){
                    float x=j<0?(lane<0?-19.8f:0):j==12?(lane<0?0:19.8f):track(lane,z)+ribs[j];
                    return V(x,paving(z,x-track(lane,z)),z);
                };
                for(int j=-1;j<12;j++){
                    float wear=(j==2||j==3||j==7||j==8)?1.f:(j==1||j==4||j==6||j==9)?.4f:0;
                    wear*=smooth(10,14,z0)*smooth(34,23,z0);
                    float tint=.988f+.028f*cosf(i*7.67f+j*.391f);
                    Paint p(mix(slab.albedo,V(.77f,.69f,.54f),wear*.81f)*tint,Street);
                    quad(at(j,z0),at(j,z1),at(j+1,z1),at(j+1,z0),p);
                }
            }
        }
        for(int j=-22;j<=22;j++){
            float x=.88f*j;
            box({x,-1.85f,9.11f},.88f,3.41f,.65f,j%4==0?a.cut:a.old);
            box({x,-.257f,8.89f},.867f,.289f,.58f,j==-17?limestone:stone);
            if(j%3==0){
                box({x,-3.067f,8.728f},.875f,.94f,.13f,a.wet);
                box({x,-2.22f,8.564f},.22f,2.81f,.25f,tar);
            }
            if(j%7==0){
                V b(x,-.12f,9.38f);
                pin(b,b+up(.57f),.13f,iron,9);
                pin(b+up(.49f),b+up(.62f),.201f,pewter,9);
            }
        }
        for(float s:{-1.f,1.f}){
            m.lantern(a.w({s*17.92f,-.09f,10.53f}),3.53f);
            for(int j=0;j<8;j++){
                float z=19.37f+j*.48f;
                box({s*16.18f,.006f,z},.49f,.014f,.463f,iron);
                for(int k=-2;k<=2;k++)box({s*16.18f,.015f,z+.082f*k},.46f,.013f,.038f,a.old);
            }
            // On the downstream side a short ramp ends in the meadow.
            // The other side continues along the paved route to the bridge.
            if(s>0)continue;
            for(int i=0;i<2;i++){
                float z=9.18f+4.72f*i;
                auto outer=[&](float q){
                    V p(s*27.8f,0,q);
                    p.y=on(a.w(p)).y-relay::floor+.009f;return p;
                };
                quad({s*19.8f,paving(z,2),z},outer(z),outer(z+4.72f),
                     {s*19.8f,paving(z+4.72f,2),z+4.72f},slab);
            }
        }
    }
    void lighter(){
        V o=relay::keel();
        // Flat-bottomed, with tapered ends and a sunken hold.
        auto rib=[&](int j,float s,float y){
            constexpr float x[]={-7.35f,-6,-4.69f,4.72f,6.19f,7.18f};
            constexpr float b[]={.22f,1.12f,1.48f,1.48f,1.18f,.39f};
            float end=(j==0||j==5)?.32f:0.f;
            return o+V(x[j],y+end,s*(b[j]+.112f*y));
        };
        for(float s:{-1.f,1.f}){
            for(int i=0;i<5;i++){
                for(int j=0;j<5;j++){
                    float y=-.22f+j*.224f;
                    quad(rib(i,s,y),rib(i+1,s,y),rib(i+1,s,y+.224f),rib(i,s,y+.224f),
                         j<2?tar:j==4?pine:j==3?plank:oak);
                }
                beam(rib(i,s,.904f),rib(i+1,s,.904f),.15f,honey);
                if(s>0)quad(rib(i,-1,.35f),rib(i,1,.35f),rib(i+1,1,.35f),rib(i+1,-1,.35f),plank);
            }
            int end=s<0?0:5;
            quad(rib(end,-1,-.46f),rib(end,1,-.46f),rib(end,1,.91f),rib(end,-1,.91f),pine);
            for(int j=0;j<2;j++){
                float x=s*(4.68f+.64f*j);
                box(o+V(x,.852f,0),.57f,.129f,2.48f,oak);
            }
            V peg=o+V(s*5.11f,.93f,1.01f);
            pin(peg-up(.19f),peg+up(.39f),.116f,tar);
            a.link(peg+up(.19f),{s<0?-18.48f:0,.22f,9.38f},.43f,.038f,rope);
        }
        for(int j=-4;j<=4;j++){
            box(o+V(1.05f*j,.47f,0),.118f,.19f,2.83f,oak);
            for(float s:{-1.f,1.f})box(o+V(j*1.05f,.66f,s*1.374f),.108f,.56f,.117f,oak);
        }
        for(int i=0;i<4;i++)for(float s:{-1.f,1.f})chest(o+V(-3.39f+1.29f*i,.564f,.641f*s),1.14f,.66f,1.09f);
        // A canvas cover lashed back on the upstream half.
        for(int i=0;i<4;i++){
            float x=1.12f+1.04f*i;
            for(float s:{-1.f,1.f}){
                V p=o+V(x,1.58f,0),q=o+V(x,.75f,1.56f*s);
                quad(p,p+side(1.04f),q+side(1.04f),q,i==2?sail:green);
                pin(p,q,.028f,rope);
            }
        }
        // The post is beside the inbound wheel tracks. The hook hangs
        // above the empty end of the hold, not across the public passage.
        float x=-9.2f;
        V foot(x,-.102f,10.37f),mast=foot+up(5.76f),end(x,4.37f,6.43f);
        box(foot+up(.31f),1.49f,.64f,1.52f,a.old);
        pin(foot+up(.62f),mast,.31f,oak,10,.217f);
        for(float h:{.69f,1.47f,2.33f,4.37f,5.61f})pin(foot+up(h),foot+up(h+.149f),.345f-h*.012f,iron,9);
        for(float s:{-1.f,1.f}){
            V u=side(s*.19f);
            beam(foot+up(4.18f)+u,end+u,.224f,plank);
            beam(foot+up(1.54f)+u,end+u+along(.49f),.194f,oak);
            pin(mast+u,end+u,.043f,iron);
            beam(foot+up(.55f)+side(s*.604f),foot+up(2.33f),.174f,pine);
        }
        V hub=foot+up(1.6f);
        pin(hub-side(.93f),hub+side(.82f),.29f,tar,10);
        for(int j=0;j<9;j++)pin(hub-side(.87f-.061f*j),hub-side(.82f-.061f*j),.31f,rope,10);
        V wheel=hub+side(.887f);
        halo(wheel,up(),along(),.71f,.091f,oak);
        for(int i=0;i<8;i++)beam(wheel,wheel+(up(cosf(i*pi/4))+along(sinf(i*pi/4)))*.84f,.065f,plank);
        pin(end-side(.21f),end+side(.21f),.29f,iron,10);
        pin(hub-side(.48f),mast-side(.34f),.038f,rope);
        pin(mast-side(.34f),end+up(.26f),.039f,rope);
        V block=end-up(3.84f);
        for(float s:{-1.f,1.f})pin(end+along(.164f*s),block+along(.11f*s),.035f,rope);
        pin(block-side(.082f),block+side(.082f),.212f,oak,8);
        halo(block-up(.29f),side(),up(),.127f,.045f,iron,10);
        for(int i=0;i<3;i++)chest({-16.94f+1.32f*i,-.076f,11.36f},1.196f,.89f,1.19f);
        chest({-16.64f,.84f,11.35f},1.21f,.76f,1.12f);
        // Recessed iron rungs for the boatman, outside the swing of the jib.
        for(float x:{-4.93f,-4.31f}){
            pin({x,-3.51f,8.415f},{x,.46f,8.415f},.057f,iron);
            beam({x,.46f,8.415f},{x,.46f,8.93f},.084f,pewter);
            pin({x,.46f,8.93f},{x,-.183f,8.93f},.054f,iron);
        }
        for(int k=0;k<12;k++)
            pin({-4.93f,-.216f-.278f*k,8.415f},{-4.31f,-.216f-.278f*k,8.415f},.042f,pewter,6);
    }
    void way(){
        using namespace relay;
        // Meet the existing bridge landing. Split the bed laterally so that
        // the sloped approach still follows the surveyed terrain.
        for(int i=0;i<79;i++){
            float x=19.8f+i;
            for(int k=-2;k<2;k++){
                float z=k*1.17f;
                quad(approach(x,z),approach(x,z+1.17f),approach(x+1,z+1.17f),approach(x+1,z),slab);
            }
            if(i%2==0&&i<70){
                V p=approach(x,2.37f),q=approach(x+1.98f,2.37f);
                beam(p,q,.152f,a.old);
            }
            if(i<8)for(float sign:{-1.f,1.f}){
                V p=approach(x,sign*2.34f),q=approach(x+1,sign*2.34f);
                quad(p,q,q-up(.4f),p-up(.4f),stone);
            }
        }
        // High shade on the margins. Leave the apron, hoist and turning
        // circle open and keep a sightline from the bridge to the doors.
        for(V t:{V(-22.53f,10.86f,19.14f),V(-29.06f,9.71f,15.76f),
                 V(23.62f,10.93f,21.89f),V(43.2f,8.76f,19.95f)}){
            V p=on(a.w(t));
            m.treeAt(p,t.y);
        }
        for(int j=0;j<7;j++){
            float x=31.f+j*8.84f;
            if(j!=1)m.copse(on(a.w({x,0,21.78f+1.54f*sinf(j*2.6f)})),9.3f+.89f*sinf(x));
            if(j%3==0)m.lantern(a.w(groundAt(x,10.18f)),3.07f,false);
        }
        for(float s:{-1.f,1.f}){
            for(int j=0;j<5;j++){
                float x=s*(24.61f+1.76f*j),z=28.2f+4.48f*j;
                m.copse(on(a.w({x,0,z})),11.7f+2.38f*cosf(1.47f*j+s));
            }
            // A low boundary, patched at the far corner. These are the side
            // yards of this workshop, not an extension onto the island.
            for(int j=0;j<8;j++){
                V p(s*19.67f,0,20.3f+3.12f*j);
                box(p+up(.198f),.344f,1.001f,3.114f,j==4?russet:brick);
                box(p+up(.72f),.44f,.122f,3.106f,stone);
                box(p+V(0,.47f,-1.56f),.523f,1.734f,.52f,russet);
                box(p+V(0,1.362f,-1.56f),.647f,.172f,.632f,limestone);
            }
        }
    }
    void arch(V base,float r,float rise,Paint c){
        V p=base+side(r);
        for(int j=1;j<=16;j++){
            V q=base+side(r*cosf(pi*j/16))+up(rise*sinf(pi*j/16));
            beam(p,q,.218f,j==8||j==9?limestone:c);p=q;
        }
        box(base+up(rise),.33f,.43f,.38f,limestone);
    }
    // The fanlights and skylights use the same daylight-transmitting sheet.
    void gable(float x,float half,float h,float peak,bool main){
        using namespace relay;
        float r=main?4.16f:2.87f;
        for(float z:{front,back}){
            float face=z==front?-1.f:1.f;
            V top(x,h+peak,z),foot(x,h,z);
            tri(foot-side(half),foot+side(half),top,main?chalk:brick);
            for(float s:{-1.f,1.f}){
                V e=foot+side(half*s);
                beam(e,top,.29f,limestone);
                beam(e+along(face*.24f),top+along(face*.24f),.206f,tar);
                if(main||z==front){
                    beam(foot+side(s*.78f),foot+up(peak*.55f),.14f,pine);
                    beam(foot+side(s*.78f),foot+side(s*2.76f)+up(peak*.41f),.12f,pine);
                }
            }
            box(foot,half*2,.23f,.72f,limestone);
            // A broad glazed wheel in the old central pediment. Six spokes,
            // picked up again by the six brass fingers of the little jigs.
            if(main){
                V p=foot+V(0,2.31f,.11f*face);
                pin(p,p+along(face*.06f),1.58f,pane,28);
                p+=along(.118f*face);
                halo(p,side(),up(),1.76f,.28f,limestone,28);
                halo(p,side(),up(),1.547f,.117f,tar,24);
                for(int j=0;j<6;j++){
                    float t=tau*j/6+pi/6;
                    V d=side(cosf(t))+up(sinf(t));
                    beam(p,p+d*1.53f,.083f,pine);
                    halo(p+d*.963f,side(),up(),.451f,.052f,brass,10);
                }
                pin(p,p+along(face*.16f),.306f,copper,12,.146f);
                pin(top,top+up(1.34f),.072f,iron,7,.031f);
                m.globe(a.w(top+up(1.04f)),V(.173f),gold,8,4);
            }else{
                V q=foot+V(0,1.48f,.112f*face);
                box(q,1.74f,1.69f,.153f,tar);
                for(int j=-3;j<=3;j++)box(q+V(0,j*.213f,face*.09f),1.59f,.13f,.17f,green);
                box(q-up(.88f),2.09f,.15f,.48f,limestone);
                beam(q+up(1.29f),q+up(1.29f)+along(1.23f*face),.18f,oak);
                beam(q+up(.71f),q+up(1.26f)+along(.84f*face),.117f,oak);
                pin(q+V(0,1.23f,1.056f*face),q+V(0,.52f,1.056f*face),.029f,iron);
            }
            V spring(x,h-2.53f,z);
            for(float s:{-1.f,1.f}){
                box(spring+V(s*(half+r)/2,1.213f,0),half-r,2.426f,.46f,brick);
                box(spring+V(r*s,1.17f,face*.214f),.15f,2.34f,.17f,limestone);
            }
            // Fill above the curve with brick; the aperture below stays open.
            for(int j=-8;j<8;j++){
                auto v=[&](int k){
                    float t=pi*k/16;
                    return spring+V(sinf(t)*r,2.23f*cosf(t),0);
                };
                V p=v(j),q=v(j+1);
                quad(p,q,{q.x,h,z},{p.x,h,z},brick);
                clearPane(p,q,{q.x,spring.y,z},{p.x,spring.y,z});
            }
            arch(spring+along(face*.101f),r,2.23f,stone);
            for(int j=-4;j<=4;j++){
                float u=j/5.f;
                beam(spring+side(r*u),spring+side(r*u)+up(2.23f*sqrtf(1-u*u)),.065f,iron);
            }
            for(int j=-4;j<=4;j++){
                float t=pi*j/10;
                beam(spring,spring+V(sinf(t)*r,2.23f*cosf(t),0),.04f,brass);
            }
            box(spring,half*2,.235f,.657f,limestone);
        }
        for(float s:{-1.f,1.f}){
            auto roof=[&](float t,float z){return V(x+s*half*(1-t),h+.16f+peak*t,z);};
            auto panel=[&](float lo,float hi,float z0,float z1,Paint c){
                quad(roof(lo,z0),roof(hi,z0),roof(hi,z1),roof(lo,z1),c);
            };
            float start=front-.526f;
            for(int j=0;j<5;j++){
                float end=j==4?back+.514f:front+4.8f*(j+1);
                Paint tile=main?slate:Paint(0xa04932,Shingle);
                if(j==0||j==4)panel(0,1,start,end,tile);
                else{
                    // A continuous roof light with raised sash and crossbars.
                    panel(0,.45f,start,end,tile);panel(.712f,1,start,end,tile);
                    clearPane(roof(.45f,start),roof(.712f,start),roof(.712f,end),roof(.45f,end));
                    beam(roof(.581f,start),roof(.581f,end),.061f,iron);
                    for(float t:{.45f,.712f})beam(roof(t,start),roof(t,end),.135f,copper);
                    for(int i=0;i<5;i++){
                        float z=start+.96f*i;
                        beam(roof(.45f,z),roof(.718f,z),.083f,iron);
                    }
                }
                beam(roof(0,start),roof(1,start),.10f,main?teal:russet);
                start=end;
            }
            beam(roof(0,front-.57f),roof(0,back+.57f),.216f,copper);
        }
        beam({x,h+peak+.17f,front-.61f},{x,h+peak+.17f,back+.61f},.27f,main?copper:russet);
        // Transverse trusses spring above the two unobstructed cartways.
        for(int j=0;j<=5;j++){
            V mid(x,h-.514f,front+j*4.8f);
            beam(mid-side(half),mid+side(half),.255f,oak);
            beam(mid,mid+up(peak+.48f),.19f,oak);
            for(float s:{-1.f,1.f}){
                V e=mid+side(s*half);
                beam(e,mid+up(peak+.34f),.221f,oak);
                beam(e-up(1.92f),e-side(1.812f*s),.183f,plank);
                beam(mid,mid+side(s*half*.5f)+up(peak*.5f),.132f,oak);
            }
        }
    }
    void gates(float s){
        using namespace relay;
        float x=s*gate;
        // Horizontal sliding doors parked in their pockets, patched at axle height.
        for(float j:{-1.f,1.f}){
            float at=x+j*3.41f;
            box({at,2.406f,front},2.68f,4.812f,.48f,brick);
            box({at,.31f,front},2.68f,.62f,.64f,stone);
            box({at,2.24f,18.618f},2.28f,4.42f,.143f,pine);
            for(int k=-4;k<=4;k++)
                box({at+.245f*k,2.24f,18.53f},.231f,4.27f,.037f,k==2&&s<0&&j<0?honey:green);
            for(float h:{.247f,2.32f,4.27f})
                box({at,h,18.47f},2.31f,.148f,.106f,pine);
            beam({at+j,.32f,18.46f},{at-j,2.28f,18.46f},.114f,pine);
            beam({at-j,2.37f,18.46f},{at+j,4.17f,18.46f},.114f,pine);
            box({at,.73f,18.435f},2.21f,.28f,.073f,j<0&&s>0?plank:tar);
            for(float sideSign:{-1.f,1.f}){
                V p(at+sideSign*.79f,4.5f,18.415f);
                box(p,.086f,.42f,.115f,iron);
                pin(p+up(.137f),p+V(0,.137f,-.152f),.118f,iron,8);
            }
            box({x+2.11f*j,2.352f,front},.24f,4.7f,.74f,limestone);
            box({x+1.949f*j,.743f,front},.117f,1.42f,.825f,oak);
            for(float h:{.277f,.968f})box({x+1.928f*j,h,front},.167f,.099f,.862f,iron);
        }
        box({x,4.58f,18.36f},9.218f,.127f,.096f,iron);
        box({x,4.632f,front},4.22f,.417f,.62f,tar);
        // Over the doors, the direction of a timber chevron distinguishes
        // a crate taken into the hall from one leaving it.
        box({x,4.582f,18.21f},1.98f,.69f,.146f,pine);
        for(float j:{-1.f,1.f})for(int k=-1;k<=1;k++)
            beam({x+.52f*k+.18f*j,4.57f+s*.129f,18.12f},{x+.52f*k,4.57f-s*.129f,18.12f},.076f,brass);
    }
    void shell(){
        using namespace relay;
        for(float s:{-1.f,1.f}){
            gable(s*gate,4.75f,7.4f,4.56f,false);gates(s);
            for(float x:{5.75f,15.25f}){
                float h=x<6?9.54f:7.4f;
                for(int k=0;k<=5;k++){
                    float z=front+4.8f*k;
                    V p(s*x,0,z);
                    bool edgePost=x>6||k==0||k==5;
                    box(p+up(h/2),.55f,h,.578f,edgePost?russet:oak);
                    box(p+up(.663f),.82f,1.326f,.815f,stone);
                    if(edgePost)for(float y:{1.35f,4.85f,7.23f})box(p+up(y),.729f,.19f,.74f,limestone);
                    if(k==0){
                        V pipe=p+V(.294f*s,0,-.548f);
                        pin(pipe+up(.317f),pipe+up(7.53f),.101f,copper,8);
                        pin(pipe+up(.317f),pipe-along(.31f)+up(.164f),.124f,teal);
                        for(float y:{.58f,2.95f,5.8f,7.12f})pin(pipe+up(y),pipe+up(y+.1f),.134f,iron,7);
                        box(pipe+V(0,.021f,-.28f),.439f,.057f,.57f,iron);
                    }
                    if(k>0&&k<5&&x<6)for(float dir:{-1.f,1.f})
                        beam(p+up(4.91f),p+V(0,6.45f,dir*1.493f),.18f,oak);
                }
                beam({s*x,6.48f,front},{s*x,6.48f,back},.286f,tar);
            }
            // High strip between the two rooflines and the long side windows.
            for(int j=0;j<5;j++){
                float z=front+2.4f+j*4.8f;
                box({s*5.75f,8.54f,z},.17f,2.002f,4.8f,j==0||j==4?brick:shade);
                for(int k=-2;k<=2;k++)box({s*5.75f,8.56f,z+.86f*k},.241f,2,.092f,oak);
                box({s*15.25f,.61f,z},.42f,1.22f,4.71f,brick);
                box({s*15.25f,1.26f,z},.58f,.152f,4.67f,limestone);
                box({s*15.25f,6.51f,z},.36f,1.64f,4.72f,brick);
                if(!(j%2))clearPane({s*15.25f,1.33f,z-1.235f},{s*15.25f,5.63f,z-1.235f},
                                     {s*15.25f,5.63f,z+1.235f},{s*15.25f,1.33f,z+1.235f});
                for(int k=-2;k<=2;k++){
                    float u=z+.821f*k;
                    box({s*15.25f,3.417f,u},.135f,4.226f,.083f,pine);
                    if(abs(k)==2||j%2)box({s*15.25f,3.473f,u},.058f,4.241f,.813f,k>0?shade:pane);
                }
                for(float y:{2.41f,3.51f,4.63f,5.61f})
                    box({s*15.25f,y,z},.176f,.104f,4.52f,tar);
            }
        }
        gable(0,5.75f,9.54f,5.29f,true);
        // Front measuring-room windows and the separate pedestrian door.
        for(float s:{-1.f,1.f}){
            float x=3.404f*s;
            box({x,.538f,front},4.565f,1.076f,.48f,brick);
            box({x,1.094f,front},4.683f,.154f,.634f,limestone);
            box({x,5.915f,front},4.66f,.46f,.491f,brick);
            clearPane({x-1.28f,1.17f,front},{x+1.28f,1.17f,front},
                      {x+1.28f,5.69f,front},{x-1.28f,5.69f,front});
            for(int k=-2;k<=2;k++){
                float u=x+k*.849f;
                box({u,3.42f,front},.093f,4.49f,.185f,pine);
                if(abs(k)==2)box({u,3.42f,front},.831f,4.5f,.062f,shade);
            }
            for(float y:{2.26f,3.396f,4.53f,5.64f})box({x,y,front},4.445f,.093f,.214f,pine);
            box({s*1.19f,2.923f,front},.247f,5.846f,.565f,limestone);
            box({s*1.036f,1.83f,front+.616f},.149f,3.66f,1.117f,pine);
            for(float y:{.32f,2.93f})box({s*1.036f,y,front+.616f},.202f,.113f,1.115f,iron);
        }
        box({0,4.78f,front},2.22f,1.97f,.41f,brick);
        box({0,3.763f,front},2.64f,.21f,.492f,oak);
        box({0,6.49f,front},11.49f,.872f,.408f,pine);
        for(float y:{6.114f,6.853f})box({0,y,front-.221f},11.39f,.056f,.082f,brass);
        // The old instrument maker's dividers. Leave the fascia and the
        // pediment useful to the same workshop before the relay order.
        V pivot(0,6.718f,front-.33f);
        for(float s:{-1.f,1.f}){
            beam(pivot,pivot+V(s*.306f,-.524f,0),.078f,brass);
            for(int k=0;k<3;k++){
                float h=6.487f+(k-1)*.119f;
                beam({s*(.51f+k*.14f),h,front-.241f},{s*(2.28f-.48f*abs(k-1)),h,front-.241f},.045f,brass);
            }
        }
        pin(pivot-along(.043f),pivot+along(.12f),.113f,gold,10);
        beam(pivot+V(-.336f,-.319f,0),pivot+V(.336f,-.319f,0),.045f,gold);
        // Copper rain shelter. Two braces leave headroom at the foot door.
        for(float x:{-5.39f,-1.33f,1.33f,5.39f}){
            beam({x,4.25f,18.77f},{x,5.61f,17.24f},.126f,oak);
            beam({x,5.91f,18.87f},{x,5.506f,16.69f},.154f,tar);
        }
        quad({-5.64f,5.996f,18.84f},{5.64f,5.996f,18.84f},{5.64f,5.58f,16.53f},{-5.64f,5.58f,16.53f},copper);
        box({0,5.54f,16.55f},11.38f,.185f,.155f,teal);
        for(float x:{-4.85f,4.85f}){
            m.pot(a.w({x,-.015f,17.54f}),1.26f);
            V p(x,3.712f,16.82f);
            pin(p+up(.34f),p+up(1.83f),.032f,iron);
            pin(p-up(.28f),p+up(.28f),.172f,lampGlass,6,.249f);
            pin(p+up(.28f),p+up(.47f),.313f,copper,6,.092f);
            m.lamps.push_back({a.w(p),.74f});
        }
        for(int j=-1;j<=1;j++){
            float x=gate*j,h=j==0?6.92f:4.76f,w=j==0?11.5f:9.5f;
            box({x,h/2,back},w,h,.49f,brick);
            for(int k=-1;k<=1;k++){
                V p(x+2.763f*k,2.96f,back-.26f);
                box(p,2.186f,2.884f,.13f,pane);
                box(p,2.267f,.093f,.205f,pine);
                for(float s:{-1.f,0.f,1.f})box(p+side(s*1.06f),.091f,2.926f,.214f,pine);
                box(p-up(1.417f),2.446f,.17f,.401f,stone);
            }
        }
    }
    // The ten-centimetre hub is still inert. A brass cup leaves six
    // apertures around a polished, banded stone. The cap travels separately.
    void hub(V p,int stage,bool hero=false){
        // No concealed end caps inside the production batch. The cutaway
        // under inspection retains all the fasteners and facet edges.
        if(!hero){
            constexpr int n=9;
            auto shell=[&](float y,float r,float h,float top,Paint c){
                V u=disk(0);
                for(int j=1;j<=n;j++){
                    V v=disk((j%n)*tau/n);
                    quad(p+up(y)+u*r,p+up(y)+v*r,p+up(h)+v*top,p+up(h)+u*top,c);
                    u=v;
                }
            };
            shell(0,.142f,.048f,.131f,brass);
            shell(.048f,.131f,.091f,.092f,pine);
            shell(.091f,.092f,.091f,.061f,brass);
            if(!stage){shell(.091f,.061f,.091f,0,iron);return;}
            shell(.091f,.061f,.121f,.048f,brass);
            shell(.121f,.048f,.163f,.042f,Paint(0x277570,Metal));
            shell(.163f,.042f,.186f,0,Paint(0x4ba89d,Metal));
            for(int i=0;i<6;i++){
                V d=disk(tau*i/6);
                beam(p+d*.113f+up(.074f),p+d*.048f+up(.147f),.013f,brass);
                if(stage>1&&i%2==0)beam(p+d*.048f+up(.147f),p+d*.036f+up(.194f),.014f,brass);
            }
            if(stage>1)shell(.184f,.045f,.197f,.038f,brass);
            return;
        }
        constexpr int n=24;
        pin(p,p+up(.025f),.138f,tar,n,.148f);
        pin(p+up(.025f),p+up(.052f),.149f,brass,n,.131f);
        pin(p+up(.052f),p+up(.091f),.127f,pine,n,.105f);
        if(stage==0){
            pin(p+up(.091f),p+up(.096f),.078f,iron,n);
            halo(p+up(.096f),side(),along(),.078f,.01f,brass);
            return;
        }
        pin(p+up(.091f),p+up(.117f),.071f,brass,n,.059f);
        V c=p+up(.136f);
        // Six bright flutes, divided by deep green facets. The cut and
        // specular response carry the glints, without a luminous material.
        {
            auto gem=[&](int i,int k){
                float t=tau*i/36.f,l=pi*(k*.125f-.5f);
                return c+(disk(t)*cosf(l)+up(sinf(l)))*.05f;
            };
            for(int i=0;i<36;i++)for(int k=2;k<8;k++){
                Paint color=i%6==0?Paint(0xe6ffca,Gilt):
                    Paint(k>=6?0x51baa0:i%3?0x146873:0x07353f,Metal);
                quad(gem(i,k),gem(i,k+1),gem(i+1,k+1),gem(i+1,k),color);
            }
            halo(c-up(.022f),side(),along(),.058f,.007f,gold,24);
            halo(p+up(.055f),side(),along(),.129f,.008f,gold,24);
        }
        for(int k=0;k<6;k++){
            V d=disk(k*pi/3);
            V l=p+d*.101f+up(.086f),r=c+d*.059f;
            beam(l,r,.014f,brass);
            pin(l-up(.026f),l+up(.005f),.013f,gold,6);
            beam(r,r+up(.022f)-d*.013f,.008f,gold);
            pin(p+d*.135f+up(.026f),p+d*.135f+up(.037f),.006f,iron,6);
        }
    }
    void bench(V p,float w,float d){
        box(p+up(.876f),w,.112f,d,plank);
        box(p+up(.782f),w-.14f,.136f,d-.174f,oak);
        for(float s:{-1.f,1.f}){
            V mid=p+side(s*(w*.5f-.173f));
            for(float t:{-1.f,1.f}){
                V leg=mid+along((d*.5f-.149f)*t);
                box(leg+up(.382f),.142f,.764f,.147f,oak);
                box(leg+up(.061f),.162f,.122f,.162f,iron);
            }
            box(mid+up(.236f),.131f,.138f,d-.16f,honey);
        }
        box(p+up(.226f),w-.281f,.121f,.119f,oak);
        for(int i=-1;i<=1;i++){
            V front=p+V(i*w*.253f,.651f,-d*.5f+.071f);
            box(front,w*.241f,.211f,.35f,i==1?honey:plank);
            box(front-along(.204f),.148f,.033f,.044f,brass);
        }
    }
    void stool(V p){
        pin(p+up(.481f),p+up(.55f),.262f,honey,10);
        for(int i=0;i<3;i++){
            V d=disk(i*tau/3);
            beam(p+d*.231f,p+up(.481f)+d*.157f,.054f,oak);
        }
    }
    void tray(V p,int count,int stage){
        box(p+up(.026f),1.632f,.052f,.826f,honey);
        box(p+up(.054f),1.554f,.009f,.783f,felt);
        for(float s:{-1.f,1.f}){
            box(p+V(.8f*s,.088f,0),.035f,.133f,.817f,plank);
            box(p+V(0,.088f,.393f*s),1.58f,.133f,.034f,plank);
        }
        for(int i=-1;i<=1;i++)box(p+V(i*.389f,.077f,0),.017f,.069f,.757f,honey);
        box(p+up(.079f),1.616f,.064f,.016f,honey);
        for(int i=0;i<count;i++)hub(p+V(.389f*(i%4-1.5f),.059f,i<4?.194f:-.194f),stage);
    }
    void measure(V p){
        // The counted tray has one empty well. Its eighth unit is under the gauge.
        box(p+V(0,.007f,-.127f),1.23f,.014f,.962f,felt);
        box(p+V(0,.018f,-.126f),1.144f,.009f,.888f,Paint(0x275264,Fabric));
        hub(p+V(-.064f,.023f,-.136f),1,true);
        tray(p+side(1.448f),7,2);
        for(int i=0;i<2;i++)hub(p+V(-.464f+.336f*i,.023f,.176f),0,true);
        V t=p+V(.307f,.033f,-.224f);
        halo(t,side(),along(),.111f,.015f,brass,20);
        halo(t+up(.047f),side(),along(),.065f,.012f,gold,18);
        for(int j=0;j<3;j++){
            V d=disk(tau*j/3);
            beam(t+d*.11f,t+d*.064f+up(.05f),.013f,brass);
        }
        V pivot=p+V(-.433f,.034f,-.387f);
        for(float s:{-1.f,1.f}){
            V end=pivot+V(.074f*s,0,.289f);
            beam(pivot,end,.017f,pewter);
            pin(end,end+V(-s*.048f,.014f,.05f),.009f,brass,6,.004f);
        }
        pin(pivot,pivot+up(.029f),.028f,brass,12);
        V rule=p+V(-.058f,.03f,-.503f);
        box(rule,.602f,.013f,.055f,brass);
        for(int i=-14;i<=14;i++)box(rule+V(.02f*i,.008f,0),.0028f,.002f,i%5?.018f:.041f,tar);
        // An unsent inspection slip, a pencil, and the clamp of the lens.
        box(p+V(-1.27f,.01f,-.115f),.58f,.019f,.721f,sail);
        for(int i=0;i<7;i++)box(p+V(-1.308f,.021f,.061f-i*.048f),i==6?.18f:.386f,.003f,.008f,tar);
        beam(p+V(-1.173f,.036f,-.39f),p+V(-1.039f,.036f,-.126f),.019f,wine);
        V stand=p+V(-.71f,0,.139f);
        pin(stand,stand+up(.034f),.145f,iron,10,.12f);
        pin(stand,stand+up(.77f),.023f,brass);
        V elbow=stand+up(.693f),end=elbow+V(.337f,-.211f,-.081f);
        pin(elbow,end,.024f,brass);
        pin(elbow-up(.041f),elbow+up(.041f),.052f,iron);
        halo(end+side(.131f),side(),along(),.131f,.016f,brass,18);
    }
    void hall(){
        using namespace relay;
        // Receiving racks and shipping crates run along the outer walls.
        for(float s:{-1.f,1.f}){
            for(int j=0;j<4;j++){
                V q(s*13.97f,0,22.52f+4.96f*j);
                for(float dx:{-.74f,.74f})for(float dz:{-1.93f,1.93f})
                    box(q+V(dx,1.648f,dz),.112f,3.296f,.114f,pine);
                for(int k=0;k<3;k++){
                    V plankAt=q+up(.149f+k*1.062f);
                    box(plankAt,1.63f,.116f,4.07f,oak);
                    for(int l=-1;l<=(j+k)%2;l++){
                        V p=plankAt+V(0,.059f,1.208f*l);
                        if(s>0||k==0)chest(p,1.19f,.76f,1.117f,s>0);
                        else for(int u=-2;u<=2;u++){
                            V rod=p+V(.213f*u,.114f,0);
                            pin(rod-along(.572f),rod+along(.571f),.103f,k==1?pewter:brass,7);
                        }
                    }
                }
            }
            for(int row=0;row<4;row++){
                V p(3.11f*s,0,26.42f+4.65f*row);
                bench(p,4.12f,1.563f);
                tray(p+V(-.89f,.932f,.127f),row%2?6:4,s>0?2:0);
                for(int i=0;i<3;i++){
                    V b=p+V(.415f+i*.571f,.932f,.3f);
                    pin(b,b+up(.04f),.219f,iron,9);
                    if(s>0)hub(b+up(.04f),1);
                    else{
                        pin(b+up(.042f),b+up(.194f),.154f,brass,10);
                        pin(b+up(.194f),b+up(.197f),.131f,tar,10);
                    }
                }
                // Each station holds its own small batch. A few clamps
                // and hung tools stay set up between shifts.
                V u=p+V(s<0?1.49f:-1.31f,.932f,.668f);
                if((row%2==0)==(s<0)){
                    for(float t:{-1.f,1.f}){
                        box(u+V(t*.406f,.431f,0),.059f,.95f,.068f,pine);
                        box(u+V(t*.406f,.12f,0),.133f,.24f,.183f,brass);
                    }
                    box(u+up(.837f),.907f,.163f,.154f,pine);
                    pin(u+up(.277f),u+up(1.08f),.043f,pewter);
                    pin(u+up(.214f),u+up(.316f),.117f,brass);
                    pin(u+V(-.34f,1.02f,0),u+V(.34f,1.02f,0),.031f,tar);
                }else{
                    box(u+up(.084f),.813f,.157f,.215f,oak);
                    for(int i=-2;i<=2;i++){
                        V tool=u+V(i*.145f,.116f,0);
                        float tip=.218f+.05f*cosf(3.73f*i+row);
                        pin(tool,tool+up(tip),.037f,i==1?pine:plank,6);
                        pin(tool+up(tip),tool+up(tip+.158f),.021f,pewter,6,.009f);
                    }
                }
                box(p+V(-.102f,.937f,-.531f),.746f,.009f,.319f,(row==1&&s>0)?wine:sail);
                beam(p+V(-.248f,.955f,-.558f),p+V(.16f,.955f,-.423f),.024f,tar);
                stool(p+V(1.01f,.003f,-1.322f));
                stool(p+V(-.636f,.003f,-(row%2?1.17f:.86f)));
            }
            for(int j=0;j<4;j++){
                V p(s*3.08f,3.46f,23.8f+j*4.8f);
                pin(p,p+up(5.71f),.023f,iron);
                pin(p-up(.33f),p,.213f,lampGlass,8,.265f);
                pin(p,p+up(.272f),.497f,teal,10,.086f);
                pin(p-up(.052f),p,.493f,brass,10);
                m.lamps.push_back({a.w(p-up(.25f)),.61f});
            }
        }
        // Inspection notes and gauges on the rear wall, between the windows.
        box({0,5.629f,42.676f},6.89f,1.918f,.16f,pine);
        box({0,4.668f,42.518f},7.03f,.143f,.46f,honey);
        for(int i=-2;i<=2;i++){
            float x=1.32f*i;
            if(!i){
                V p(0,5.642f,42.49f);
                halo(p,side(),up(),.734f,.053f,brass);
                for(int j=0;j<6;j++)beam(p,p+(side(sinf(tau*j/6))+up(cosf(tau*j/6)))*.716f,.035f,sail);
                continue;
            }
            box({x,5.631f,42.571f},.959f,1.438f,.033f,sail);
            for(int j=0;j<6;j++)box({x,6.09f-.17f*j,42.535f},j==0?.42f:.781f,.037f,.018f,plank);
            pin({x,6.273f,42.506f},{x,6.273f,42.56f},.048f,brass);
        }
        // The two near stations: empty, incoming cups and the inspector's sample.
        V e(2.82f,0,21.86f);
        bench(e,4.57f,1.492f);measure(e+up(.932f));
        stool(e+V(-.722f,0,-1.31f));
        V b(-2.99f,0,21.86f);
        bench(b,4.29f,1.49f);tray(b+V(.849f,.932f,0),6,0);
        // An arbor press at the mouth of the receiving bay.
        V u=b+V(-.926f,.932f,.132f);
        box(u+up(.07f),.883f,.14f,.709f,iron);
        for(float s:{-1.f,1.f}){
            pin(u+side(.32f*s),u+side(.32f*s)+up(1.142f),.054f,copper,8);
            pin(u+side(.32f*s)+up(1.13f),u+side(.32f*s)+up(1.231f),.075f,brass,6);
        }
        box(u+up(1.054f),.826f,.193f,.274f,pine);
        pin(u+up(.401f),u+up(1.44f),.071f,pewter);
        pin(u+up(.367f),u+up(.426f),.152f,brass);
        pin(u+V(-.56f,1.408f,0),u+V(.46f,1.408f,0),.032f,tar);
        hub(u+up(.14f),0);
        for(int i=0;i<4;i++)chest({7.431f,0,22.46f+1.38f*i},1.598f,.837f,1.116f,true);
        chest({7.431f,.862f,24.03f},1.61f,.649f,1.124f,true);
        // At rest in the side pocket. Its wheelbase gives the tracks their gauge.
        V deck(13.37f,-.023f,16.65f);
        for(float s:{-1.f,1.f}){
            V hubAt=deck+V(s*halfAxle,.465f,0);
            halo(hubAt,along(),up(),.423f,.078f,iron);
            for(int j=0;j<8;j++)beam(hubAt,hubAt+(along(cosf(j*pi/4))+up(sinf(j*pi/4)))*.41f,.041f,honey);
            pin(hubAt-side(.113f),hubAt+side(.113f),.102f,tar);
            beam(deck+V(.314f*s,.513f,-.937f),deck+V(.314f*s,.531f,1.972f),.087f,oak);
            box(deck+V(.314f*s,.24f,.79f),.082f,.494f,.083f,oak);
        }
        pin(deck+V(-.71f,.464f,0),deck+V(.71f,.464f,0),.055f,iron);
        box(deck+up(.592f),1.013f,.115f,1.786f,plank);
        chest(deck+up(.652f),.942f,.69f,1.395f,true);
    }
    void build(){
        auto before=m.triangleCount();auto seed=m.seed;m.seed=781504;
        court();lighter();shell();hall();way();
        m.seed=seed;
        printf("RELAY east quay, three roof spans and one lighter: %zu triangles\n",m.triangleCount()-before);
    }
};
