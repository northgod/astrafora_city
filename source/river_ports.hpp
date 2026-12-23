// The open water always lies in front of the apron (-z). All three banks
// use the same shipping marks and gauges. The boat and loading gear differ.
struct RiverPort : SailLoft {
    const int k;
    const ports::Frame &b;
    const float w,deck;
    const bool inner,logs;
    const Paint ochre{0xe6a047,Wood},auburn{0x963d31,Wood},chalkWhite{0xffe6b6,Wood},
        redRoof{0xab492e,Shingle},salt{0xede0c4,Fabric},midnight{0x203352,Wood},
        ivy{0x236862,Wood},scarlet{0xb33d25,Fabric},ocean{0x225276,Fabric},
        husk{0x6b422b,Wood},endWood{0xe1aa68,Wood},strap{0x554137,Metal};
    RiverPort(Block& town,int bankId):SailLoft(town),k(bankId),b(ports::banks[k]),
        w(b.water),deck(w+ports::railDeck),inner(k==ports::East),logs(k==ports::Timber){
        a.x=b.x;a.z=b.z;a.o=b.o;
    }
    V grade(float x,float z){return {x,ports::apron(k,z),z};}
    void stage(){
        // Ramped stone throat to the towpath. Freshly dressed wheel lanes
        // keep the worn cart road visible in both directions.
        int half=int(b.half);
        float depth=inner?30.f:21.f;
        for(int i=-half;i<half;i++){
            float x=i+.5f;
            for(int j=0;j<int(depth);j+=3){
                float z=float(j);
                float worn=smooth(.39f,.09f,fabsf(fabsf(x-ports::road(k,z+1.5f))-.82f));
                float tone=.925f+.027f*((i+half+7*j)%5)+.066f*worn;
                quad(grade(x-.5f,z),grade(x-.5f,z+3),grade(x+.5f,z+3),grade(x+.5f,z),slab*tone);
            }
            box({x,w*.56f-.08f,.25f},1.f,-w*1.12f-.16f,.69f,a.old);
            box({x,-.155f,.21f},.997f,.31f,.83f,i==-3||i==-4?a.ash:stone);
            box({x,w-1.51f,.23f},1,5.44f,.718f,a.wet);
            if(i%3==0){
                box({x,w*.49f,-.22f},.286f,-w+.16f,.285f,tar);
                for(float h:{-.22f,w+.33f})box({x,h,-.22f},.303f,.131f,.307f,strap);
            }
        }
        for(float s:{-1.f,1.f}){
            for(int i=0;i<int(depth);i++){
                float y=ports::apron(k,i+.5f);
                box({s*(half-.27f),y-2.29f,i+.5f},.53f,4.56f,1.f,a.old);
            }
        }
        if(!inner){
            for(int i=-15;i<15;i++)for(int j=21;j<40;j++){
                auto step=[&](int x,int z){return V(float(x),ports::ramp(k,float(x),float(z)),float(z));};
                quad(step(i,j),step(i,j+1),step(i+1,j+1),step(i+1,j),slab*(.96f+.013f*((i+2*j)%7)));
            }
            // Ease the old road up to the shed doors, with no ledge at the wheels.
            for(float s:{-1.f,1.f})for(int j=15;j<47;j++){
                float x=j*s;
                box({x+.5f*s,.41f,22.06f},1,1.278f,2.17f,a.old);
            }
        }else for(float j=-27;j<27;j++){
            auto tip=[&](float x){return V(x,on(a.w({x,0,36})).y-b.o.y+.025f,36);};
            quad(grade(j,30),tip(j),tip(j+1),grade(j+1,30),slab);
        }
        // Bottom meshes meet on the last complete row of the adjoining bay.
        auto floor=[&](float x,float z){
            if(!inner)return a.w({x,ports::bed(k,x,z),z});
            // Use exactly the repair yard's frame for the two common edges.
            // Independently reprojecting them opens millimetre cracks at this distance.
            float u=-72-z,v=x-37;
            float h=z<=-18?slip::bed(u,v):ports::bed(k,x,z)+.32f;
            return slip::point({})+relay::upstream*u+up(h)+relay::inland*v;
        };
        for(float j=inner?-29.f:-51.f;j<(inner?31:51);j+=2)
            for(float h=inner?(j< -11?-30.f:-18.f):-46.f;h<0;h+=2)
                m.quad(floor(j,h),floor(j,h+2),floor(j+2,h+2),floor(j+2,h),Paint(0x796954,RiverRock));
        // A continuous low stage. At the timber port the skids take its place.
        int length=inner?25:43;
        for(int i=-length;i<length;i++){
            if(logs&&i>=-31&&i< -9)continue;
            for(int j=0;j<2;j++)box({i+.25f+.5f*j,deck-.087f,-1.52f},.493f,.172f,2.55f,plank*(.88f+.066f*((i+2*length+j)%4)));
            for(float z:{-.49f,-2.53f})box({i+.5f,deck-.29f,z},1,.296f,.221f,oak);
            if(i%4)continue;
            for(float z:{-.63f,-2.68f}){
                V head(float(i),deck+.41f,z);
                pin(head-up(5.98f),head,.183f,tar,7);
                pin(head-up(.173f),head-up(.083f),.208f,iron,7);
                pin(head,head+up(.033f),.164f,plank,7);
            }
            beam({float(i),w-.38f,-.63f},{float(i),deck-.22f,-2.67f},.19f,oak);
        }
        int steps=inner?15:9;
        for(int i=0;i<steps;i++){
            float h=deck*(i+1)/steps;
            box({(i-steps*.5f+.5f)*.34f,h-.092f,-1.06f},.341f,.185f,1.48f,i%4?oak:plank);
        }
        for(float z:{-.44f,-1.65f}){
            V p(-steps*.17f,-.26f,z),q(steps*.17f,deck-.23f,z);
            beam(p,q,.22f,tar);
            if(z< -1){
                for(int i=0;i<=3;i++){V s=mix(p,q,i/3.f);beam(s,s+up(1.22f),.104f,oak);}
                beam(p+up(1.19f),q+up(1.19f),.124f,honey);
            }
        }
        for(float s:{-1.f,1.f})for(int i=0;i<2;i++){
            float x=s*(half-2.7f-i*6.f);
            V p=grade(x,1.23f);
            pin(p,p+up(.62f),.191f,oak,9);pin(p+up(.49f),p+up(.59f),.22f,iron,9);
            if(!i)coil(p-side(.72f*s),.32f,2);
        }
    }
    // Double bands continue round the package so either side can be read from a boat.
    void bale(V p,int dye=0){
        Paint stripe=dye==2?scarlet:dye?felt:ocean;
        box(p+up(.351f),1.52f,.702f,.949f,dye==1?linen:salt);
        for(float s:{-1.f,1.f}){
            box(p+V(.51f*s,.351f,0),.065f,.721f,.972f,rope*.74f);
            box(p+V(.51f*s,.44f,-.498f),.136f,.124f,.06f,rope);
            box(p+V(.109f*s,.35f,0),.123f,.715f,.963f,stripe);
        }
        box(p+up(.347f),1.533f,.048f,.965f,rope*.83f);
        box(p+V(.319f,.499f,-.489f),.171f,.18f,.022f,sail);
        pin(p+V(.334f,.52f,-.493f),p+V(.334f,.52f,-.521f),.045f,madder,7);
    }
    void parcels(V p,int n,int h,int shadeId){
        for(int i=0;i<n;i++)for(int j=0;j<h;j++){
            if(j==h-1&&i==n-1&&h>1)continue;
            bale(p+V(1.613f*i,.722f*j,.032f*((j+i)%2)),(i+j+shadeId)%3);
        }
    }
    void cask(V p,float r=.48f){
        // Salt is kept in covered casks on dunnage, clear of the outgoing woollens.
        V c=p+up(r*1.31f);
        for(float s:{-1.f,1.f}){
            pin(c,c+up(s*1.3f*r),r,honey,10,.824f*r);
            for(float u:{.41f,1.14f})
                pin(c+up(r*(u-.083f)*s),c+up(r*(u+.083f)*s),r*(1.035f-u*.128f),strap,10);
        }
        pin(c+up(1.30f*r),c+up(1.33f*r),.75f*r,endWood,10);
        box(c+up(.026f),r*2.018f,.122f,.142f,salt);
    }
    // The feeder craft leaves room under the bridges. Only the outer
    // riverboat carries a stepped mast and a sail gathered on the yard.
    void hull(float cx,float z,float half,float span,Paint rim,bool river,bool berthed=true){
        V o(cx,berthed?w:0.f,z);
        float h=river?1.53f:.98f, draft=river?1.09f:.55f;
        auto rib=[&](int i,float s,float y){
            float t=i/8.f;
            float blunt=t>0?.43f:.055f;
            float bend=powf(fabsf(t),3.9f);
            return o+V(t*half*(1-.041f*(1-y)*bend),y*h+(.36f+.27f*(t<0))*bend*h,
                s*span*(1-(1-blunt)*bend)*(.91f+.09f*y));
        };
        for(int i=-8;i<8;i++){
            for(float s:{-1.f,1.f}){
                for(int j=-2;j<4;j++){
                    float lo=j<0?j*draft/(2*h):j*.25f,hi=j<0?(j+1)*draft/(2*h):(j+1)*.25f;
                    quad(rib(i,s,lo),rib(i,s,hi),rib(i+1,s,hi),rib(i+1,s,lo),
                         j<0?tar:j==3?rim:j==2?husk:oak);
                }
                beam(rib(i,s,1),rib(i+1,s,1),.118f,chalkWhite);
                beam(rib(i,s,.72f),rib(i+1,s,.72f),.079f,ochre);
                beam(rib(i,s,.13f),rib(i+1,s,.13f),.096f,tar);
                if(abs(i)<6)beam(rib(i,s,.34f)-along(.079f*s),rib(i,s,1)-along(.079f*s),.093f,plank);
            }
            for(float y:{-draft/h,.387f})quad(rib(i,1,y),rib(i,-1,y),rib(i+1,-1,y),rib(i+1,1,y),y<0?tar:plank);
            if(i< -5||i>=5)quad(rib(i,1,.94f),rib(i,-1,.94f),rib(i+1,-1,.94f),rib(i+1,1,.94f),honey);
        }
        for(int i:{-8,8}){
            quad(rib(i,-1,-draft/h),rib(i,-1,1),rib(i,1,1),rib(i,1,-draft/h),rim);
            beam(rib(i,-1,1),rib(i,1,1),.143f,ochre);
            V post=rib(i,0,1);
            beam(rib(i,0,-draft/h),post+up(.49f),river?.23f:.157f,oak);
            pin(post+up(.43f),post+up(.55f),river?.197f:.129f,brass);
            int j=i<0?-5:5;
            V peg=rib(j,1,1)-along(.161f);
            pin(peg-up(.27f),peg+up(.31f),.105f,tar);
            int cleat=int(roundf((cx+half*(i<0?-1.07f:1.07f))/4))*4;
            if(berthed)a.link(peg+up(.164f),{float(cleat),deck+.19f,-2.68f},.15f,.043f,rope);
        }
        if(!river)return;
        V heel=o+V(3.66f,.57f,0),tip=heel+up(17.65f);
        box(heel+up(.36f),1.43f,.777f,1.2f,oak);pin(heel,tip,.258f,honey,10,.114f);
        for(float y:{1.21f,5.11f,10.71f,15.37f,17.02f})pin(heel+up(y),heel+up(y+.134f),.269f-.006f*y,iron,9);
        V yard=heel+V(-.37f,12.42f,0),axis=unit(V(1,.113f,.068f));
        pin(yard-axis*8,yard+axis*8,.132f,oak,8);
        for(float s:{-1.f,1.f}){
            pin(tip-up(1.57f),yard+axis*(s*6.85f),.034f,rope);
            pin(tip-up(.86f),rib(int(s*8),0,1)+up(.29f),.038f,tar);
            for(int j=0;j<3;j++){
                V p=rib(j+2,s,1);
                pin(tip-up(2.27f),p,.035f,rope);
                pin(p,p+up(.38f),.077f,iron);
            }
        }
        for(int i=-7;i<7;i++){
            V p=yard+axis*float(i);
            V c=p+axis*.5f-up(.49f);
            for(float s:{-1.f,1.f})pin(c,p+axis*(.5f+s*.5f)-up(.298f),.388f,abs(i)==5?madder:linen,7,.245f);
            pin(p+up(.152f),p-up(.575f),.045f,rope);
            beam(p+along(.18f),p+V(.02f,-.54f,.188f),.055f,tar);
        }
        // Raked stern cabin, its roof reached from the quarterdeck.
        V c=o+V(10.1f,1.94f,0);
        box(c,4.42f,2.05f,4.09f,ivy);box(c+up(1.03f),4.72f,.24f,4.47f,ochre);
        box(c+up(1.21f),4.61f,.138f,4.38f,tar);
        for(int i=-1;i<=1;i++)for(float s:{-1.f,1.f}){
            V q=c+V(1.26f*i,.244f,s*2.06f);
            box(q,1.14f,.788f,.07f,chalkWhite);
            box(q+along(s*.055f),.973f,.607f,.045f,dusk);
            box(q+along(s*.092f),.051f,.64f,.05f,honey);
        }
        for(float s:{-1.f,1.f})beam(o+V(-8.5f,1.38f,s*2),o+V(7.12f,1.38f,s*2),.17f,plank);
        // The cargo rests on bearers just above the hold floor.
        box(o+V(-.35f,.76f,0),14.99f,.314f,3.83f,oak);
        for(int j=-1;j<=1;j++)parcels(o+V(-6.64f,.93f,1.11f*j),4,2,j+1);
        for(int i=0;i<3;i++)chest(o+V(5.41f,.94f,(i-1)*1.17f),1.66f,1.09f,1.11f,true);
    }
    void lift(float x,float over,float height,bool loaded){
        // Twin cheeks transfer the weight back to the post, a winding
        // drum and a spoked brake wheel are on the inshore side.
        V foot=grade(x,1.42f),peak=foot+up(height),tip(x,height-.98f,over);
        box(foot+up(.322f),2.26f,.69f,2.27f,a.old);
        pin(foot+up(.617f),peak,.43f,oak,9,.295f);
        for(float u:{.76f,2.72f,height*.61f,height-.32f})pin(foot+up(u),foot+up(u+.19f),.48f-.1f*u/height,iron,9);
        pin(peak,peak+up(.49f),.63f,copper,8,.095f);
        for(float s:{-1.f,1.f}){
            V gap=side(.222f*s);
            beam(foot+up(height*.62f)+gap,tip+gap,.353f,ivy);
            beam(foot+up(1.58f)+gap,tip+gap+V(0,-.35f,.95f),.282f,honey);
            beam(foot+up(1.2f)+gap,foot+V(s*.72f,1.02f,2.18f),.167f,oak);
            beam(foot+V(s*.72f,1.02f,2.18f),foot+V(s*.72f,-.028f,2.18f),.213f,tar);
            pin(peak+gap,tip+gap,.057f,tar);
        }
        V hub=foot+V(0,1.82f,1.59f);
        pin(hub-side(1.36f),hub+side(1.37f),.358f,oak,10);
        for(float s:{-1.f,1.f}){
            V c=hub+side(1.096f*s);
            halo(c,along(),up(),1.49f,.127f,auburn,20);
            halo(c,along(),up(),1.58f,.08f,iron,20);
            for(int j=0;j<10;j++){
                float f=tau*j/10;
                beam(c,c+(up(cosf(f))+along(sinf(f)))*1.491f,.111f,plank);
            }
            beam(c-up(1.82f),c+up(.23f),.246f,tar);
            beam(c,c+V(0,-1.78f,1.18f),.173f,oak);
        }
        for(int j=-6;j<=6;j++)pin(hub+side(j*.077f),hub+side(j*.077f+.072f),.41f,rope,8);
        pin(hub+up(.4f),peak+along(.41f),.06f,rope);
        pin(peak+along(.41f),tip+up(.28f),.058f,rope);
        pin(tip-side(.41f),tip+side(.41f),.314f,bronze,9);
        V hook(x,loaded?3.22f:2.67f,over);
        for(float s:{-1.f,1.f})pin(tip+along(s*.167f),hook+along(s*.167f),.042f,rope);
        pin(hook-side(.149f),hook+side(.149f),.251f,oak,9);
        halo(hook-up(.31f),side(),up(),.151f,.057f,iron,10);
        if(loaded){
            V bottom=hook-up(2.52f);
            for(int i=0;i<3;i++)box(bottom+V(.54f*(i-1),-.093f,0),.53f,.17f,1.309f,oak);
            bale(bottom,0);
            for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
                pin(bottom+V(.81f*s,0,.66f*t),hook-up(.319f),.045f,rope);
        }
    }
    void storehouse(float x,float wide,float tall,float rise,int face){
        // Working lower door, hoist door above, quieter side bays. The two
        // end stores keep the 26 x 23 m footprint of the river survey.
        float half=wide*.5f,z=inner?11.33f:21.5f,d=inner?14.f:23.f,y=ports::apron(k,z);
        V p(x,y,z);
        auto wood=face==0?auburn:face==1?ivy:face==2?blue:amber;
        const Paint washes[]={Paint(0xb95036,Wall),Paint(0x71a697,Wall),Paint(0x4c7591,Wall),Paint(0xe5a858,Wall)};
        const Paint wash=washes[face],frame=face==0?oak:midnight;
        float high=tall+rise;
        size_t first=m.tris.size();
        V eave=p+up(tall),centre=eave+along(d*.5f);
        roof(centre,half+.39f,d+1.17f,rise,(face==0||face==3)?slate:redRoof);
        for(float s:{-1.f,1.f}){
            V e=centre+side(s*half);
            box(e-up(tall*.5f+.38f),.344f,tall+.76f,d,inner?brick:russet);
            box(e-up(tall-.42f),.44f,1.02f,d,stone);
            for(int i=0;i<6;i++){
                V bar=e+along(d*(i*.192f-.48f));
                beam(bar+up(.12f),bar-up(tall),.236f,oak);
                if(i<5){
                    V paneSide=bar+V(.18f*s,-2.29f,d*.096f);
                    box(paneSide,.098f,2.23f,1.78f,tar);
                    box(paneSide+side(.083f*s),.058f,1.99f,1.54f,shade);
                    for(int j=-1;j<=1;j++)box(paneSide+V(s*.14f,j*.48f,0),.08f,.063f,1.63f,plank);
                    box(paneSide+side(.14f*s),.08f,2,.088f,oak);
                }
            }
            V g=eave+along(s>0?d:0);
            tri(g-side(half),g+side(half),g+up(rise),wash);
            if(s>0)box(g-up(tall*.5f+.38f),wide,tall+.76f,.334f,russet);
        }
        box(p+V(0,-.53f,d*.5f),wide,.996f,d,stone);
        box(p+V(0,2.53f,6),wide,5.12f,.192f,tar);
        // Goods protected under the lintel, visible from the water.
        for(int j=0;j<2;j++)parcels(p+V(-1.47f+.3f*j,-.022f,2.1f+1.32f*j),3,j+2,face);
        float opening=inner?2.03f:3.72f;
        box(eave-up((tall-4.27f)*.5f),wide,tall-4.27f,.328f,wash);
        for(float s:{-1.f,1.f}){
            V pier=p+side(s*(half+opening)*.5f);
            box(pier+up(2.124f),half-opening,4.31f,.387f,face==0?brick:wash);
            box(pier+up(.413f),half-opening,.887f,.504f,a.old);
            box(pier+up(.914f),half-opening,.173f,.542f,trim);
            for(float dx:{opening,half-.12f}){
                V post=p+V(dx*s,0,-.178f);
                beam(post-up(.118f),post+up(tall+.092f),.289f,frame);
                box(post+V(0,.817f,-.171f),.319f,1.56f,.122f,dx==opening&&s<0?honey:oak);
                for(float h:{.32f,1.375f})box(post+V(0,h,-.24f),.348f,.123f,.057f,iron);
            }
            // Shutters slid aside. Two iron straps and the newer rubbing block.
            V door=p+V(s*(opening+1.038f),2.084f,-.39f);
            box(door,1.79f,4.12f,.172f,wood);
            for(int j=-2;j<=2;j++)box(door+V(.35f*j,0,-.098f),.035f,4.07f,.055f,wood*.72f);
            for(float t:{-1.f,1.f})box(door+V(0,t*1.54f,-.124f),1.822f,.178f,.074f,frame);
            beam(door+V(.8f*s,1.49f,-.16f),door+V(-.8f*s,-1.49f,-.16f),.149f,frame);
            windowAt(eave+V(.64f*half*s,-1.79f,-.193f),inner?1.79f:2.41f,2.33f,chalkWhite);
            if(!inner){
                windowAt(p+V(s*9.1f,2.68f,-.242f),2.7f,2.51f,oak);
                windowAt(eave+V(s*4.05f,-1.79f,-.202f),2.09f,2.33f,chalkWhite);
                beam(p+V(s*11,0,-.222f),eave+V(s*11,0,-.222f),.234f,oak);
            }
            V lightAt=p+V(s*(opening+.05f),3.58f,-1.01f);
            beam(lightAt+up(.45f),lightAt+V(0,.45f,.77f),.082f,iron);light(lightAt);
            V edge=eave+V(s*(half+.32f),0,-.692f);
            beam(edge,eave+V(0,rise,-.692f),.168f,chalkWhite);
            for(int j=1;j<=4;j++){
                float t=j/5.f;
                V toe=eave+V(half*t*s,0,-.09f);
                beam(toe,toe+up((1-t)*rise),.14f,frame);
            }
        }
        for(float h:{4.31f,tall-.092f}){
            box(p+V(0,h,-.203f),wide+.21f,.278f,.39f,frame);
            box(p+V(0,h+.129f,-.394f),wide+.29f,.08f,.105f,honey);
        }
        V highDoor=eave+V(0,-1.56f,-.27f);
        box(highDoor,2.744f,3.12f,.286f,oak);box(highDoor-along(.17f),2.46f,2.91f,.09f,wood);
        for(float s:{-1.f,1.f}){
            V door=highDoor+V(.59f*s,0,-.256f);
            box(door+side(.55f*s),.125f,2.91f,.115f,frame);
            beam(door+V(-.52f*s,-1.22f,0),door+V(.5f*s,1.22f,0),.16f,frame);
        }
        box(highDoor+V(0,-1.58f,-.097f),3.09f,.22f,.88f,stone);
        V hook=eave+V(0,.34f,-2.44f);
        beam(hook,hook+along(2.58f),.26f,oak);
        beam(hook+along(.21f),eave+V(0,2.07f,0),.119f,iron);
        pin(hook,hook-up(1.29f),.038f,rope);
        pin(hook+V(-.19f,-1.31f,0),hook+V(.19f,-1.31f,0),.181f,oak);
        halo(hook-up(1.55f),side(),up(),.15f,.048f,iron,10);
        V rosette=eave+V(0,rise*.45f,-.154f);
        float r=inner?.743f:1.12f;
        pin(rosette+along(.09f),rosette-along(.055f),r,frame,12);
        ring(rosette-along(.089f),r,.092f,ochre,12);
        for(float f:{-.17f,.17f})box(rosette+V(0,r*f,-.13f),r*1.53f,r*.163f,.101f,salt);
        if(!inner)m.assignLot(first,m.riverLots[k-1][x>0]);
    }
    void boom(V p,float length,float r,Paint bark,bool selected=false){
        // Debarked end-grain, chalk on selected trees only.
        pin(p-side(.5f*length),p+side(.5f*length),r,bark,8,.946f*r);
        for(float s:{-1.f,1.f}){
            V end=p+side(.5f*length*s);
            pin(end,end+side(.031f*s),.842f*r,endWood,8);
            pin(end+side(.028f*s),end+side(.037f*s),.541f*r,honey,8);
            if(selected)beam(end+V(.045f*s,-r*.344f,-r*.52f),end+V(.045f*s,r*.344f,r*.52f),.052f,salt);
        }
    }
    void skid(float x){
        V foot(x,w+.022f,-10.32f),top=grade(x,.02f);
        auto point=[&](float t){return mix(foot,top,t);};
        for(float s:{-1.f,1.f}){
            for(float t:{2.4f,5.5f}){
                V d=side(s*t);
                beam(foot+d,top+d,.296f,tar);
                beam(foot+d+up(.133f),top+d+up(.133f),.153f,plank);
                for(float u:{.07f,.39f,.661f}){
                    V post=point(u)+d;
                    pin(post-up(5.24f),post-up(.137f),.173f,oak);
                }
            }
        }
        for(float s:{-1.f,1.f})for(float f:{2.4f,5.5f})
            beam(top+side(f*s),grade(x+f*s,4.91f),.297f,tar);
        for(int j=0;j<4;j++){
            float u=.24f*j+.157f;
            boom(point(u)+up(.61f),13.9f-j*.33f,.327f,j&1?oak:husk,j==3);
            for(float s:{-1.f,1.f}){
                V chock=point(u-.039f)+side(s*5.5f);
                beam(chock+up(.12f),chock+up(.693f),.167f,oak);
                beam(chock-along(.45f),chock+up(.52f),.139f,honey);
            }
        }
        V winch=grade(x,5.77f)+up(.875f);
        pin(winch-side(5.57f),winch+side(5.57f),.282f,tar,9);
        for(float s:{-1.f,1.f}){
            V axle=winch+side(3.79f*s);
            box(axle-side(.678f*s)-up(.52f),.39f,1.44f,.794f,oak);
            pin(axle-side(.521f),axle+side(.52f),.391f,rope,10);
            pin(axle+up(.381f),point(.88f)+V(s*3.79f,.908f,0),.047f,rope);
            pin(axle-up(.31f),point(.88f)+V(s*3.79f,.21f,0),.048f,rope);
            V wheel=winch+side(5.37f*s);
            halo(wheel,along(),up(),.784f,.124f,oak,16);
            for(int j=0;j<6;j++){float t=j*tau/6;beam(wheel,wheel+V(0,.864f*sinf(t),.864f*cosf(t)),.096f,honey);}
        }
        for(int row=0;row<2;row++){
            float z=-13.96f-row*6.63f;
            for(int i=-4;i<=4;i++)
                boom({x+.132f*(i%3),w+.081f,z+.686f*i},14.4f+.276f*(i%4),.346f,(row+i)%2?husk:oak);
            for(float s:{-1.f,1.f}){
                V cross(x+s*5.6f,w+.427f,z);
                pin(cross-along(3.18f),cross+along(3.18f),.115f,plank);
                for(int i=-4;i<=4;i+=2)beam(cross+V(-.11f,-.34f,.686f*i),cross+V(.11f,.119f,.686f*i),.065f,rope);
                a.link(cross+along(3.06f),{x+s*8.f,w+.604f,row?-17.f:-10.1f},.431f,.053f,rope);
                pin({x+s*8.f,w-4.74f,row?-17.f:-10.1f},{x+s*8.f,w+.91f,row?-17.f:-10.1f},.236f,tar);
            }
        }
    }
    void timberHall(float x){
        // A roofed sorting floor faces the river. Cross-timbers are stacked
        // above the damp stone on the lee side, with an open centre bay.
        size_t first=m.tris.size();
        V o=grade(x,21.5f);
        float high=x<0?7.6f:9.32f;
        float rise=x<0?6.7f:7.41f;
        V crest=o+up(high);
        roof(crest+along(11.5f),13.5f,24.5f,rise,x<0?redRoof:slate);
        box(o+V(0,-.61f,11.5f),26,1.22f,23,a.old);
        box(o+V(0,high*.5f,22.81f),26,high,.28f,russet);
        for(float s:{-1.f,1.f}){
            V wall=o+side(12.85f*s);
            box(wall+V(0,high*.51f,11.5f),.216f,high,23,x<0?auburn:ivy);
            for(int j=0;j<=6;j++){
                V post=wall+along(j*3.786f);
                beam(post,post+up(high),.399f,oak);
                box(post+up(.45f),.66f,.9f,.66f,stone);
                box(post+up(high-.75f),.57f,1.274f,.574f,honey);
                if(j<6){
                    box(post+V(0,high-1.79f,1.89f),.321f,2.18f,3.29f,shade);
                    for(int i=-1;i<=1;i++)box(post+V(0,high-1.79f+i*.524f,1.89f),.394f,.089f,3.32f,oak);
                }
            }
            V g=crest+along(s>0?22.9f:0);
            tri(g-side(13),g+side(13),g+up(rise),x<0?auburn:ivy);
            for(int i=-9;i<=9;i++){
                V toe=g+V(1.31f*i,0,-.089f);
                beam(toe,toe+up(rise*(1-.1f*abs(i))),.143f,oak);
            }
            for(float t:{-1.f,1.f}){
                beam(g+V(t*13,0,-.8f),g+V(0,rise,-.8f),.218f,chalkWhite);
                beam(g+V(t*5.17f,.05f,-.129f),g+V(t*1.4f,rise*.72f,-.129f),.231f,honey);
            }
            V top=crest+side(s*4.91f);
            beam(top,top-up(high),.436f,oak);
            for(float t:{-1.f,1.f})beam(top-up(2.77f),top+side(t*2.92f),.291f,plank);
            box(top-up(high-.76f),.738f,1.52f,.718f,a.old);
            V lamp=top+V(0,-3.06f,-.83f);
            beam(lamp+up(.44f),lamp+V(0,.44f,.89f),.14f,iron);light(lamp);
        }
        V seal=crest+V(0,2.49f,-.37f);
        pin(seal+along(.19f),seal-along(.098f),1.64f,midnight,12);
        ring(seal-along(.11f),1.68f,.102f,ochre,12);
        for(V q:{V(0,.62f,0),V(-.642f,-.38f,0),V(.642f,-.38f,0)})
            pin(seal+q-along(.13f),seal+q-along(.156f),.503f,endWood,9);
        for(int j=0;j<5;j++){
            V cap=crest+along(j*5.7f);
            beam(cap-side(13),cap+side(13),.55f,oak);
            for(float s:{-1.f,1.f})beam(cap+side(9.8f*s),cap+up(rise-.47f),.375f,plank);
        }
        for(int i=0;i<2;i++)for(int j=0;j<9;j++){
            V stack=o+V(i?8.71f:-8.71f,.28f+.506f*j,9);
            for(float s:{-1.f,1.f})box(stack+along(s*4.5f),6.38f,.195f,.43f,oak);
            for(float s:{-1.f,1.f})box(stack+up(.248f)+side(s*1.53f),2.93f,.286f,15.53f,s>0&&j%3==0?plank:honey);
        }
        m.assignLot(first,m.riverLots[k-1][x>0]);
    }
    void stock(){
        for(int j=0;j<4;j++)for(int i=0;i<5-j;i++)
            boom({-24.f+.077f*i+.138f*j,1.046f+.692f*j,15.42f+(i+.5f*j)*.832f},15.24f,.399f,
                 (i+j)%2?husk:oak,i==4-j);
        for(float s:{-1.f,1.f}){
            V rack=grade(29.f+4*s,13.4f);
            box(rack+up(.213f),.59f,.43f,6.27f,oak);
            for(float t:{-1.f,1.f})box(rack+V(0,1.54f,2.8f*t),.316f,3.17f,.335f,oak);
        }
        for(int i=0;i<5;i++)for(int j=0;j<4;j++)
            boom({29.f+.19f*(j%2),1.54f+.611f*j,11.69f+i*.681f},10.3f+.186f*i,.302f,husk,!j);
        // The barge on the other side of the opening has nearly emptied.
        hull(19,-5.15f,8.75f,1.957f,ivy,false);
        for(int i=0;i<4;i++)boom({19,w+.734f,-6.03f+.61f*i},8.73f,.298f,oak,i==3);
        lift(19,-5.16f,7.58f,false);
        skid(-20);
    }
    void load(){
        if(inner){
            for(int i=0;i<4;i++){
                float x=i<2?-20.f+11*i:9.f+11*(i-2);
                const float h[]={8.84f,11.31f,9.86f,8.63f};
                storehouse(x,10.06f,h[i],i%2?4.28f:5.48f,i);
            }
            hull(-12,-5.19f,7.64f,1.78f,auburn,false);
            hull(12,-5.22f,7.64f,1.78f,ivy,false);
            box({-12,w+.51f,-5.19f},9.3f,.197f,2.82f,oak);
            for(float s:{-1.f,1.f})parcels({-15.84f,w+.622f,-5.19f+s*.612f},3,2,s>0?1:0);
            for(int i=0;i<3;i++)for(float s:{-1.f,1.f})
                chest({11.14f+i*1.39f,w+.394f,-5.22f+s*.606f},1.23f,.815f,.998f,true);
            // Two-tone roll-back cover. A bare compartment waits for the last bale.
            for(int i=0;i<4;i++)for(float s:{-1.f,1.f}){
                V ridge(7.37f+i*.86f,w+2.29f,-5.22f),e=ridge+V(0,-1.26f,s*1.639f);
                quad(ridge,e,e+side(.86f),ridge+side(.86f),i%2?sail:felt);
                beam(ridge,e,.061f,tar);
                if(s>0)beam(e,e-along(3.278f),.087f,oak);
            }
            lift(-9,-5.19f,8.74f,true);
            lift(14,-5.22f,7.48f,false);
        }else{
            for(float s:{-1.f,1.f})storehouse(27*s,26,s>0?10.84f:9.37f,s>0?8.457f:7.84f,s>0?0:3);
            hull(-12,-7.23f,16.22f,3.449f,midnight,true);
            hull(23,-5.23f,8.38f,1.84f,auburn,false);
            lift(-12,-7.21f,8.67f,true);
            lift(23,-5.23f,7.93f,false);
            for(float s:{-1.f,1.f})parcels({19.73f,w+.416f,-5.23f+.59f*s},4,1,0);
            for(int j=0;j<2;j++)parcels(grade(-33,15.6f+1.39f*j),6,3,j);
            for(int j=0;j<2;j++){
                V p=grade(31,15.71f+1.38f*j);
                for(float t:{-1.f,1.f})box(p+V(2.85f,.112f,t*.34f),7.431f,.228f,.16f,oak);
                for(int i=0;i<6;i++)cask(p+V(1.142f*i,.23f,0));
            }
        }
        parcels(grade(-21.39f,2.25f),4,2,0);
        for(int j=0;j<3;j++)chest(grade(6.86f+1.48f*j,2.3f),1.286f,.84f,1.18f,true);
    }
    // One cart can stand under cover while another passes. A visible
    // iron tyre, wooden rim and slightly lighter replacement spoke.
    void cart(float x,float z){
        V p=grade(x,z);
        float lenBed=logs?6.9f:inner?2.68f:3.62f;
        auto at=[&](float u,float h,float v){return p+V(u,h+(inner?0:.05f*v),v);};
        for(float v:{-.311f*lenBed,.311f*lenBed}){
            V axle=at(0,.644f,v);
            pin(axle-side(1.49f),axle+side(1.49f),.111f,oak,7);
            for(float s:{-1.f,1.f}){
                V c=axle+side(s*1.244f);
                pin(c-side(.192f),c+side(.192f),.186f,ochre,9);
                for(int i=0;i<12;i++){
                    float t=i*tau/12;
                    beam(c,c+V(0,.578f*sinf(t),.578f*cosf(t)),.063f,i==9?honey:oak);
                }
                halo(c,up(),along(),.563f,.109f,plank,16);
                halo(c,up(),along(),.634f,.053f,iron,16);
                box(at(s*1.234f,.094f,v+.441f),.256f,.192f,.261f,oak);
            }
        }
        for(float s:{-1.f,1.f}){
            beam(at(s*.83f,.779f,-.5f*lenBed),at(s*.83f,.779f,.5f*lenBed),.204f,tar);
            for(float t:{-1.f,1.f})
                beam(at(s*1.006f,.873f,t*.341f*lenBed),at(s*1.006f,2.23f,t*.341f*lenBed),.125f,oak);
            beam(at(s*.77f,.84f,.31f*lenBed),at(s*.63f,.91f,lenBed*.5f+1.45f),.129f,plank);
        }
        for(int i=0;i<9;i++){
            float u=(i-4)*.217f;beam(at(u,.962f,-.5f*lenBed),at(u,.962f,.5f*lenBed),.206f,i==2?honey:plank);
        }
        if(logs){
            for(int j=0;j<2;j++)for(int i=0;i<3-j;i++){
                float u=(i+.5f*j-1)*.612f,y=1.382f+.529f*j;
                V end=at(u,y,-3.51f+.143f*i);
                pin(end,at(u,y,3.4f),.299f,(i+j)%2?oak:husk,8);
                pin(end,end-along(.03f),.232f,endWood,8);
                if(i==1)beam(end+V(-.11f,-.148f,-.037f),end+V(.11f,.148f,-.037f),.044f,salt);
            }
        }else{
            for(float s:{-1.f,1.f})for(float h:{1.21f,1.51f})
                beam(at(.993f*s,h,-.49f*lenBed),at(.993f*s,h,.49f*lenBed),.178f,ivy);
            bale(at(0,1.072f,-.52f));
            bale(at(0,1.132f,.54f),2);
        }
        for(float t:{-1.f,1.f}){
            float v=t*.26f*lenBed,h=logs?2.207f:1.837f;
            for(float s:{-1.f,1.f})pin(at(s*.99f,.93f,v),at(s*.59f,h,v),.035f,rope);
            pin(at(-.59f,h,v),at(.59f,h,v),.035f,rope);
        }
    }
    void weighHouse(){
        // Roofed balance: weighing beam free of the roof and the end posts.
        V p=grade(13,14.87f);
        box(p+up(.021f),8.2f,.46f,5.22f,a.old);
        for(float s:{-1.f,1.f})for(float d:{-1.f,1.f}){
            V cap=p+V(s*3.64f,4.51f,2.16f*d);
            beam(cap,cap-up(4.36f),.269f,ivy);
            beam(cap-up(1.28f),cap-side(s*1.13f),.177f,honey);
            box(cap-up(3.85f),.42f,.816f,.42f,stone);
        }
        roof(p+up(4.68f),4.4f,5.85f,1.88f,slate);
        for(float d:{-1.f,1.f})beam(p+V(-3.94f,4.43f,2.16f*d),p+V(3.94f,4.43f,2.16f*d),.291f,oak);
        V peak=p+up(4.44f);
        beam(peak-along(2.21f),peak+along(2.21f),.3f,oak);
        pin(peak,peak-up(1.25f),.076f,iron);
        V pivot=peak-up(1.26f);
        pin(pivot-along(.18f),pivot+along(.18f),.273f,brass,10);
        beam(pivot-side(2.18f),pivot+side(2.18f),.157f,ivy);
        for(float s:{-1.f,1.f}){
            V foot=pivot+side(s*1.774f)-up(2.48f);
            for(float u:{-1.f,1.f})for(float v:{-1.f,1.f})
                pin(foot+V(.931f*u,0,.739f*v),foot+up(2.48f),.024f,iron,5);
            box(foot,1.89f,.145f,1.52f,honey);
            if(s<0)bale(foot+up(.079f));
            else for(int i=0;i<3;i++){
                V a0=foot+V(.418f*(i-1),.076f,0);
                pin(a0,a0+up(.329f),.187f,strap,7,.13f);
                halo(a0+up(.399f),side(),up(),.097f,.045f,brass,9);
            }
            light(p+V(3.18f*s,3.96f,-2.16f));
        }
    }
    void approach(){
        // Flattened crowns in the two wheel lines, with cleaner replacement
        // stones only at the turn. No groove crosses the stair treads.
        for(float s:{-1.f,1.f}){
            for(int i=0;i<32;i++){
                float x=(i/16.f-1)*b.half,z=7.96f+s*.829f;
                auto stoneAt=[&](float u,float v){return grade(u,v)+up(.008f);};
                float n=x+b.half/16.f,d=.088f+.018f*(i%3);
                quad(stoneAt(x,z-d),stoneAt(x,z+d),stoneAt(n,z+d),stoneAt(n,z-d),slab*(i==13?1.11f:.872f+.022f*(i%4)));
            }
            V p=grade((b.half-3.91f)*s,4.69f);
            box(p+up(.386f),.721f,.8f,.72f,a.old);
            pin(p+up(.74f),p+up(4.56f),.165f,ivy,8,.11f);
            for(float h:{1.05f,3.62f,4.38f})pin(p+up(h),p+up(h+.114f),.195f,brass);
            beam(p+up(3.56f),p+V(0,4.39f,-.94f),.093f,iron);
            beam(p+up(4.44f),p+V(0,4.44f,-1.51f),.123f,iron);
            light(p+V(0,3.959f,-1.23f));
        }
        if(logs)cart(4.93f,15.77f);
        else if(inner)cart(3.71f,3.24f);
        else{cart(-7.71f,14.77f);weighHouse();}
    }
    void build(){
        auto start=m.triangleCount();
        stage();approach();
        if(logs){timberHall(-27);timberHall(27);stock();}else load();
        printf("PORT %d quay %zu triangles\n",k,m.triangleCount()-start);
    }
};
