// Inside Block. s runs downstream from the settling pool. On either bank
// local +x follows the river, +z leads inland. Geometry is in metres.
struct CutQuays {
    Block& m;
    WestWorks a;
    explicit CutQuays(Block& town):m(town),a{town}{}
    const Paint chalk{0xd7c4a2,Stone},grey{0x797973,Stone},ink{0x362932,Wood},
        newOak{0xbd8452,Wood},pitch{0x433531,Wood},green{0x356459,Wood},blue{0x35547a,Wood},
        brick{0x904733,Stone},ochre{0xcd9652,Wall},blueTile{0x354865,Shingle},redTile{0x9d3f28,Shingle};
    void set(float s,float sign){
        a.o=flat(cut::axis(s));a.x=cut::heading(s);a.z=rightOf(a.x)*sign;
    }
    float groundAt(float x,float z){return on(a.w({x,0,z})).y;}
    void lamp(V p,float h=3.23f,bool lit=false){m.lantern(a.w(p),h,lit);}
    void plane(V A,V B,V C,V F,Paint c){m.quad(a.w(A),a.w(B),a.w(C),a.w(F),c);}
    // One continuous towpath; follow each bank independently over the ramps.
    // There is a passage across both bridges but no fence across either road.
    void margins(float sign){
        auto lip=[&](float s,float z){
            V p=cut::at(s,0,sign*z);
            float h=on(cut::at(s,0,sign*fmaxf(z,14.42f))).y;
            return p+up(h+.056f);
        };
        auto nearRoad=[](float s){return fabsf(s-115)<10||fabsf(s-765.4f)<22;};
        auto deckHere=[&](float s){
            return (sign>0&&((s>135&&s<176)||(s>1085&&s<1131)))||
                   (sign<0&&((s>369&&s<424)||(s>711&&s<743)));
        };
        const Paint dust(0xbdaa8b,Street),clay(0xb59775,Street);
        const float start=90,end=1605;
        float step=3.0f;
        V prev{};bool link=false;
        for(int i=0;i<505;i++){
            float u=start+step*i,v=fminf(u+step,end),s=(u+v)*.5f;
            auto strip=[&](float w,float d,Paint c){
                V p=lip(u,w),q=lip(v,w),r=lip(v,d),t=lip(u,d);
                m.quad(p,q,r,t,c);
            };
            strip(14.10f,17.12f,dust*(.925f+.046f*sinf(i*2.53f)));
            strip(17.12f,19.63f,clay);
            V p=lip(u,13.89f),q=lip(v,13.89f);
            if(!nearRoad(s))m.beam(p,q,.53f,.28f,(i%17==7?chalk:trim),up());
            // Dark older blocks survive below the new coping. Capped seams
            // break in places where boatmen have replaced the rubbing timber.
            V l=flat(p)+up(cut::axis(u).y),r=flat(q)+up(cut::axis(v).y);
            float patch=.39f+.12f*sinf(.92f*i);
            m.quad(l-up(.23f),r-up(.23f),r+up(patch),l+up(patch),a.wet*(.82f+.12f*sinf(i*1.87f)));
            if(i%4!=2)m.quad(p-up(.45f),q-up(.45f),q,p,(i%7?grey:chalk));
            if(nearRoad(s)||deckHere(s)||cut::worksFront(s,sign,10)){link=false;continue;}
            if(i%3==0){
                V t=lip(u,14.53f);
                m.rod(t-up(.13f),t+up(.94f),.084f,iron,5);
                if(link)m.beam(prev+up(.83f),t+up(.83f),.079f,.088f,oak);
                prev=t;link=true;
                if(i%9==0){
                    V f=cut::at(u,.15f,sign*13.62f);
                    m.rod(f-up(.54f),f+up(1.55f),.155f,oak,7,.132f);
                    m.rod(f+up(1.28f),f+up(1.41f),.164f,iron,7);
                }
            }
            if(i%16==(sign>0?2:10)){
                V foot=lip(u+1.42f,14.83f),light=foot+up(3.07f);
                m.rod(foot,light,.076f,iron,5,.046f);
                m.rod(foot,foot+up(.46f),.17f,iron,6,.104f);
                m.rod(light-up(.26f),light+up(.22f),.154f,lampGlass,5,.24f);
                m.rod(light+up(.21f),light+up(.53f),.316f,ink,5,.041f);
            }
        }
        // Break the skyline in groves, leaving views to the landmarks.
        for(int i=0;i<89;i++){
            float s=97+16.8f*i+(sign<0?7.f:0)+2.65f*sinf(1.93f*i);
            if(nearRoad(s)||deckHere(s)||fabsf(s-115)<23||fabsf(s-765)<52||
              (i%9>5&&s<1330)||(s>330&&s<429&&sign<0))continue;
            // Replant the dyers' three trees behind the loft, preserving
            // their individual seeds and the sequence of all later groves.
            float setback=cut::worksFront(s,sign,20)?40.f:19.43f;
            V p=on(cut::at(s,0,sign*(setback+.39f*cosf(.89f*i))));
            if(i%7==2&&s<1460)m.treeAt(p,9.54f+1.6f*sinf(2.8f*i));
            else m.copse(p,8.96f+2.73f*cosf(i*1.73f)+1.39f*sinf(i*.19f));
        }
    }
    // Retain the surveyed decks and foundations. Vaults and alternating
    // stone voussoirs span the existing openings. The middle bay stays clear.
    void vault(int id){
        auto& b=island.spans[id];
        V lo=world(b[0],b[1]),hi=world(b[2],b[3]);
        a.o=(lo+hi)*.5f;a.z=unit(hi-lo);a.x=-rightOf(a.z);
        float len3=len(hi-lo)/3.f,w=b[4]/2,y=b[5];
        bool market=id==4;
        for(int i=-1;i<=1;i++){
            float mid=i*len3,span=len3*.5f-1.37f;
            // At the skew bridge the boat's outside corner is closest to
            // the haunch as it leaves the vault, not under the crown.
            float rise=i==0?(market?1.38f:1.89f):2.21f;
            auto arch=[=](float u,float pad,float face){
                return V(face,y-1.035f-rise+(rise+pad)*sinf(pi*u),mid-(span+pad)*cosf(pi*u));
            };
            for(int j=0;j<17;j++){
                float u=j/17.f,v=(j+1)/17.f;
                V p=arch(u,0,-w),q=arch(v,0,-w),r=arch(v,0,w),t=arch(u,0,w);
                plane(p,q,r,t,j%5?grey:a.old);
                for(float g:{-1.f,1.f}){
                    float f=g*(w+.026f);
                    p=arch(u,0,f);q=arch(v,0,f);
                    plane(p,q,{f,y-.18f,q.z},{f,y-.18f,p.z},market?brick:a.old);
                    float protrude=g*(j==8?.26f:.15f);
                    float pad=j==8?.86f:.568f;
                    V p0=arch(u+.0012f,-.018f,f+protrude),p1=arch(v-.0012f,-.018f,f+protrude);
                    V p2=arch(v-.0012f,pad,f+protrude),p3=arch(u+.0012f,pad,f+protrude);
                    Paint c=j==8?pale:j%3?chalk:trim*.77f;
                    plane(p0,p1,p2,p3,c);plane(p0,p1,q,p,c*.79f);
                }
            }
        }
        for(float sign:{-1.f,1.f}){
            for(float s:{-1.f,1.f}){
                V p={(w+.12f)*s,0,sign*len3*.5f};
                a.box(p+up(1.69f),market?.76f:1.08f,4.12f,2.95f,grey);
                for(float h:{.59f,2.08f,3.38f,4.32f})
                    a.box(p+up(h),market?.82f:1.26f,.195f,market?3.04f:3.16f,trim);
                for(float c:{-1.f,1.f}){
                    V t=p+V((market?.36f:.43f)*s,0,1.45f*c),tip=p+side(s*1.41f);
                    plane(t-up(.2f),tip-up(.2f),tip+up(1.39f),t+up(2.03f),a.wet);
                    m.triangle(a.w(t+up(2.03f)),a.w(tip+up(1.39f)),a.w(p+up(2.09f)),chalk);
                }
                if((s*sign<0)||market)lamp(p+V(-.38f*s,6.01f,0),2.46f,true);
                else a.pin(p+V(-.37f*s,6,0),p+V(-.37f*s,7.7f,0),.62f,slate,6,.052f);
                // Diamond set in each cutwater. Weathered copper with one fresh edge.
                V c=p+V((market?.44f:.66f)*s,3.78f,0);
                plane(c+up(.48f),c+along(.4f),c-up(.48f),c-along(.4f),a.patina);
                a.pin(c,c+side(s*.094f),.115f,a.brass,8);
            }
            a.box({sign*(w+.073f),y-.13f,0},.32f,.24f,len3*3,trim);
            // Recessed patterned parapet on both elevations.
            for(int j=-8;j<=8;j++){
                float z=j*(len3/6);
                if(abs(j)==3)continue;
                a.box({sign*(w+.061f),y+.45f,z},.096f,.51f,1.38f,market?brick:grey);
                for(float dz:{-.72f,.72f})a.box({sign*(w+.11f),y+.45f,z+dz},.12f,.82f,.16f,trim);
            }
        }
    }
    // Short lots leave the space in front of the existing town for a
    // sheltered workshop, a towpath and a lane behind each group.
    void frontage(float s,float sideOfRiver,float z,float w,int storeys,int variety,bool detail){
        set(s,sideOfRiver);
        float y=groundAt(0,z),h=storeys*3.05f+.61f;
        const unsigned lime[]={0xe8ce94,0xa95b46,0xd3c194,0x8ca7a1,0xcc9855,0xd5b19a,0x9f7058,0xe9d6b7};
        Paint plaster(lime[variety%8],detail?Wall:Town),tile=(variety%3==1?blueTile:redTile)*(.75f+.06f*(variety%5));
        Paint timber=variety%3?pitch:green;
        float half=w/2,d=6.46f+.41f*(variety%4),rise=w*(.51f+(variety%4)*.042f);
        V p(0,y,z),top=p+up(h);
        a.box(p+V(0,h/2-.62f,d/2),w,h+1.24f,d,plaster);
        a.box(p+V(0,-.07f,d/2),w+.12f,1.19f,d+.22f,grey);
        for(float v:{0.f,d}){
            V c=top+along(v);
            m.triangle(a.w(c-side(half)),a.w(c+side(half)),a.w(c+up(rise)),plaster);
        }
        for(float u:{-1.f,1.f}){
            V e=top+side(u*(half+.21f))-up(.21f),r=top+up(rise);
            m.beam(a.w(e+along(d*.5f)),a.w(r+along(d*.5f)),.18f,d+1.06f,tile,a.z);
            a.bar(e-along(.48f),e+along(d+.48f),.19f,ink);
            a.bar(e-along(.52f),r-along(.52f),.236f,timber);
            a.bar(p+side(u*(half-.136f)),top+side(u*(half-.136f)),.244f,timber);
            V b=top+V(u*(half+.13f),-.2f,1.44f);
            a.box(b, .14f,.23f,d*.46f,ink);
        }
        a.box(top+V(0,rise+.07f,d*.5f),.21f,.21f,d+1.14f,tile*.85f);
        a.box(top+V(half*.51f,rise*.422f,d*.69f),.83f,rise*.98f+.24f,.89f,Paint(0x87453c,Brick));
        a.box(top+V(half*.51f,rise*.92f+.12f,d*.69f),.95f,.23f,1.02f,grey);
        a.box(top-along(.054f),w+.31f,.246f,.247f,timber);
        if(!detail)return;
        // Painted shutters and deep jambs. A loading beam in place of an
        // upper mullion marks the houses still taking stores from boats.
        auto window=[&](float x,float dy,float width,float height,bool shutter){
            V c=p+V(x,dy,-.145f);
            a.box(c,width+.23f,height+.24f,.16f,timber);
            a.box(c-along(.099f),width,height,.062f,Paint(0x51727b,Glass));
            a.box(c-along(.147f),.092f,height,.075f,chalk);
            a.box(c+V(0,.153f,-.151f),width,.085f,.078f,chalk);
            a.box(c-up(height*.5f+.151f),width+.51f,.156f,.42f,chalk);
            if(shutter)for(float q:{-1.f,1.f}){
                V panel=c+V(q*(width*.71f+.128f),0,-.036f);
                a.box(panel,width*.39f,height,.112f,variety%2?green:blue);
                for(float h:{-.38f,.38f})a.box(panel+V(0,h*height,-.067f),width*.39f,.066f,.06f,iron);
            }
        };
        for(int i=0;i<storeys;i++){
            float u=i*3.05f;
            if(i>0){
                a.box(p+V(0,u+.145f,-.08f),w,.231f,.194f,timber);
                window(0,u+1.64f,1.14f,1.72f,false);
            }
            for(float q:{-1.f,1.f}){
                window(w*.315f*q,u+1.73f,w*.141f,1.61f,i==1||i==0);
                a.box(p+V(w*.16f*q,u+1.57f,-.055f),.138f,3.08f,.155f,timber);
                if(i>0)a.bar(p+V(w*.16f*q,u+.24f,-.12f),p+V(w*.22f*q,u+.86f,-.12f),.122f,timber);
            }
        }
        a.door(p,-1);window(0,h+rise*.31f,1.23f,1.43f,false);
        for(float q:{-1.f,1.f})a.bar(top+V(q*half*.29f,0,-.112f),top+V(q*half*.29f,rise*.69f,-.112f),.16f,timber);
        if(variety%2){
            V crane=top+V(0,rise*.69f,0);
            a.box(crane-along(1.05f),.24f,.26f,2.7f,timber);
            a.bar(crane-up(.86f),crane-along(1.67f),.17f,timber);
            a.pin(crane-along(2.16f),crane-along(2.16f)-up(1.27f),.038f,a.rope,5);
        }
        for(int i=0;i<2;i++)a.box(p+V(0,.12f-.145f*i,-.41f-.39f*i),2.46f,.296f,.46f,i?grey:chalk);
    }
    void neighbours(){
        const struct Row{float start,bank;int count;bool detailed;float pitch;} groups[]={
            #include "cut_rows.hpp"
        };
        int n=1;
        for(auto& group:groups)for(int j=0;j<group.count;j++,n++){
            float s=group.start+group.pitch*j;
            int styles=int(scramble(n*431u)%24);
            float z=group.detailed?21.86f:22.35f;
            float w=7.79f+.47f*(styles%4);
            if(group.bank<0&&s>709&&s<740)z=22.8f;
            frontage(s,group.bank,z+.26f*(styles%3),w,2+(styles%3==0)+(styles%8==3),styles,group.detailed);
        }
    }
    // Long stair parallel to the retaining wall. First tread is flush
    // with the towpath, the last one reaches a plank above the high wash.
    void landing(float s,float sign,float base,float end,float z){
        set(s,sign);
        float y=groundAt(base,14.52f)+.14f,deck=.99f;
        int n=16;
        for(int i=0;i<n;i++){
            float u=base+i*.391f,h=y-(i+1)*(y-deck)/n;
            a.box({u,h*.5f-.14f,13.03f},.399f,h+.28f,2.06f,i==9?chalk:a.old);
            a.box({u-.028f,h-.046f,13.03f},.39f,.091f,2.11f,i==9?trim:grey*1.32f);
        }
        V first(base-.12f,y+.82f,12.16f),last=V(base+n*.391f,deck+.82f,12.16f);
        a.pin(first,last,.06f,oak);
        for(int j=0;j<=4;j++){
            V p=mix(first,last,j*.25f);a.pin(p-up(1.18f),p,.048f,iron);
        }
        float start=base+n*.391f-.19f;
        int planks=int(ceilf((end-start)/.315f));
        for(int i=0;i<planks;i++){
            float dx=(end-start)/planks;
            a.box({start+(i+.5f)*dx,deck-.106f,(14+z)/2},dx-.009f,.21f,14.18f-z,
                i==11||i==12?newOak:plank*(.72f+.17f*cosf(.92f*i)));
        }
        for(float c:{z+.16f,13.72f})a.box({(start+end)*.5f,.7f,c},end-start,.28f,.255f,pitch);
        for(float u=start+.25f;u<end;u+=3.56f){
            a.pin({u,-.41f,z+.22f},{u,.82f,z+.22f},.152f,a.wet,7);
            a.bollard({u,deck,z+.22f},.76f);
            a.bar({u,.14f,z+.19f},{u,.78f,z+1.35f},.143f,oak);
        }
        a.link({start+.25f,1.6f,z+.22f},{start+3.81f,1.6f,z+.22f},.35f,.036f,a.rope);
        for(float u:{start+1.28f,end-1.19f})a.crate({u,deck,13.04f},1.06f);
        lamp({end-.82f,deck,11.91f},2.81f,true);
    }
    // Two colours on the staff are readable from the other side of the
    // fairway. The two replaced boards and the wet sole show the routine.
    void gauge(){
        landing(153,1,-12.8f,8.77f,10.29f);
        V p={6.73f,0,10.414f};
        a.box(p+up(2.6f),.445f,6.3f,.31f,oak);
        for(int i=0;i<20;i++){
            V mark=p+V(0,.123f+i*.22f,-.168f);
            a.box(mark,.365f,.218f,.06f,(i/5)%2?redTile:chalk);
            a.box(mark+V(-.06f,.01f,-.039f),i%5?.14f:.24f,.055f,.035f,ink);
        }
        a.box(p+up(5.73f),.61f,.19f,.52f,a.patina);
        for(float v:{.66f,2.54f,5.42f})a.box(p+up(v),.482f,.125f,.45f,iron);
        for(int j=0;j<3;j++)m.barrel(a.w({-2.8f+j*.92f,.99f,13.1f}));
        a.link(p+up(5.42f),{12,4.96f,14.4f},.44f,.035f,a.rope);
        a.pin({12,3.27f,14.4f},{12,5.13f,14.4f},.12f,pitch);
    }
    // The first hull is in use, the second is still being framed. Shared
    // offsets for keel, sawn frames and planks keep all timbers seated.
    void hull(V p,bool open){
        auto rail=[&](float u,float sideSign,float v){
            float flare=fabsf(u*u*u);
            return p+V(u*(4.7f+.35f*v),.85f*v+.54f*flare+.14f*flare*v,
                        sideSign*(.19f+1.11f*sqrtf(fmaxf(0.f,v)))*(1-.89f*flare));
        };
        Paint hullColour=open?newOak:green;
        for(int j=-10;j<10;j++){
            float l=j*.1f,r=(j+1)*.1f;
            a.bar(rail(l,0,0),rail(r,0,0),.203f,open?oak:pitch);
            for(float sign:{-1.f,1.f}){
                for(int i=0;i<5;i++){
                    float v=.2f*i;
                    V A=rail(l,sign,v),B=rail(r,sign,v),C=rail(r,sign,v+.2f),D=rail(l,sign,v+.2f);
                    if(!open||i<2){
                        plane(A,B,C,D,i==4?hullColour:open?newOak:oak);
                        a.bar(C,D,i==4?.097f:.044f,i==4?chalk:open?a.wood:pitch);
                    }
                    if(j%2==0)a.bar(A,D,.093f,open?newOak:ink);
                }
                if(open)a.bar(rail(l,sign,1),rail(r,sign,1),.101f,plank);
            }
            if(!open){
                // Real floor above the surveyed waterline. No transparent
                // holes between the keel and the first pair of strakes.
                plane(rail(l,-1,.299f),rail(r,-1,.299f),rail(r,1,.299f),rail(l,1,.299f),
                    j%5?plank:oak);
                if(j%4==0)a.bar(rail(l,-1,.64f),rail(l,1,.64f),.192f,newOak);
            }
        }
        for(float u:{-1.f,1.f}){
            a.bar(rail(u,0,0),rail(u,0,1.21f),.18f,pitch);
            if(!open)plane(rail(u,-1,0),rail(u,1,0),rail(u,1,1),rail(u,-1,1),oak);
        }
    }
    void yard(){
        landing(391,-1,-20,22.1f,10.58f);
        hull({-6.64f,.011f,9.04f},false);
        for(float d:{-1.f,1.f})a.link({-6.64f+4.81f*d,1.29f,9.04f},
            {-6.64f+5.36f*d,1.33f,10.78f},.24f,.042f,a.rope);
        // A roofed repair berth set partly over the landing. The promenade
        // goes along the top of the old quay behind it.
        V frame(7,1.49f,11.96f);
        for(int i=-3;i<=3;i++){
            V p=frame+side(i*1.31f);
            a.box(p-up(.382f),.18f,.196f,2.55f,pitch);
            for(float d:{-1.f,1.f})a.bar(p+V(0,-.31f,d*.23f),p+V(0,.28f,d*.98f),.142f,plank);
        }
        hull(frame,true);
        for(int j=-1;j<=1;j++)for(float d:{-1.f,1.f}){
            V p=frame+V(6.45f*j,3.17f,d*2.4f);
            a.bar(p-up(4.95f),p+up(.11f),.295f,oak);
            a.box(p-up(3.67f),.4f,.236f,.41f,a.wet);
            a.box(p-up(.33f),.326f,.141f,.326f,iron);
            for(float i:{-1.f,1.f})if(fabsf(j+i)<2)
                a.bar(p-up(1.24f),p+side(i*1.46f),.163f,plank);
            a.bar(p-up(1.23f),p-along(1.16f*d),.187f,pitch);
            a.bar(p,p-along(2.42f*d),.204f,plank);
        }
        a.roof(frame+up(3.32f),14.35f,6.2f,2.37f,redTile);
        for(float x:{3.2f,10.5f}){
            a.pin({x,6.19f,12},{x,3.11f,12},.036f,a.rope,5);
            a.wheel({x,3.14f,12},.34f,10,oak);
            for(float v:{-1.f,1.f})a.pin({x,2.95f,12},{x,2.21f,12+v*1.02f},.028f,a.rope,5);
        }
        for(int j=0;j<8;j++){
            a.box({17.65f+j*.061f,1.054f+.099f*j,12.35f},5.56f-(j%3)*.54f,.086f,1.08f,j==5?newOak:plank);
        }
        for(float x:{15.9f,19.3f})a.box({x,1.41f,12.35f},.08f,.86f,1.15f,ink);
        lamp({.51f,1,10.93f},2.67f,true);
        a.lodge({4.1f,3.2f,25.6f},15.2f,8.1f,6.36f,blueTile);
        a.door({3.58f,3.34f,21.47f},-1);
        for(float x:{-.96f,8.15f}){
            a.box({x,5.34f,21.5f},3.14f,2.46f,.24f,green);
            for(int j=-2;j<=2;j++)a.box({x+.56f*j,5.34f,21.355f},.46f,2.19f,.142f,Paint(0x52767a,Glass));
            a.box({x,5.37f,21.23f},3.15f,.146f,.17f,oak);
        }
        for(int j=0;j<5;j++)a.box({-9.5f+.15f*j,3.55f+j*.46f,22.7f},7.6f,.39f,1.44f,j%2?plank:newOak);
        // Short derrick for returning a repaired boat to the water.
        V mast(-3.06f,.96f,11.6f);
        a.pin(mast-up(1.43f),mast+up(7.28f),.241f,oak,9,.181f);
        V end=mast+V(-2.95f,6.39f,-3.6f);
        a.bar(mast+up(5.01f),end,.32f,newOak);
        a.bar(mast+up(2.03f),mix(mast+up(5.01f),end,.66f),.206f,oak);
        a.link(mast+up(7.05f),end,.086f,.059f,a.rope);
        a.pin(end,end-up(2.62f),.031f,iron,6);
        a.wheel(end-up(2.66f),.268f,10,iron);
        a.wheel(mast+V(.26f,1.24f,0),.68f,12,oak);
        for(float v:{.12f,.55f,2.11f,5.01f,6.83f,7.16f})
            a.pin(mast+up(v),mast+up(v+.106f),.259f,iron,9);
    }
    void linen(){
        landing(1110,1,-17.32f,12.18f,10);
        for(int k=0;k<=4;k++){
            float x=-10.f+k*5;
            a.pin({x,.88f,10.56f},{x,4.87f,10.56f},.097f,plank,7,.083f);
            a.box({x,4.68f,10.5f},.138f,.116f,1.29f,oak);
            if(!k)continue;
            float z=k%2?10.24f:10.82f;
            a.link({x-5,4.72f,z},{x,4.72f,z},.28f,.02f,a.rope);
            for(int j=0;j<3;j++){
                int id=k*3+j;
                V top=a.w({x-4.79f+1.53f*j,4.71f,z});
                V tint=rgb(id==4?0xb87053:id%5==0?0x607f9e:id==8?0xe1b974:0xf3ecd3);
                m.clothGrid(Standard,7,6,-a.z,White,tint,m.breeze(top),[&](float u,float v){
                    float t=(.21f+1.53f*j+1.31f*u)/5;
                    V p=top+a.x*(1.31f*u)-up(1.12f*t*(1-t)+v*(1.72f+.19f*(id%4)))+
                        a.z*(.054f*sinf(u*4*pi+.45f*v)+.13f*v*v);
                    return Sample{p,u,v==0?0.f:.32f};
                });
            }
        }
        for(int i=0;i<4;i++)m.barrel(a.w({-6.41f+1.31f*i,.99f,12.46f}));
    }
    // Small stair turrets and a winding room guard the approach to the two
    // bridges. Stay off the historic through road, including its skew angle.
    void tower(float s,float sign,float height,bool paleTower){
        set(s,sign);
        float z=19.66f,y=groundAt(0,z);
        V p(0,y,z),rim=p+up(height);
        a.box(p+up(height*.5f-.41f),5.34f,height+.82f,5.34f,paleTower?chalk:Paint(0x995845,Brick));
        for(float dy:{.21f,3.02f,height-3.82f,height-.18f})
            a.box(p+up(dy),5.66f,.25f,5.66f,trim);
        for(float d:{-1.f,1.f})for(float t:{-1.f,1.f}){
            V q=p+V(d*2.52f,0,t*2.52f);
            a.box(q+up(height/2),.56f,height,.56f,a.old);
            a.pin(q+up(height),q+up(height+2.63f),.35f,blueTile,6,.033f);
            for(float h:{height-2.09f,4.62f}){
                V c=p+V(t*1.03f,h,d*2.694f);
                a.box(c,.65f,2.04f,.126f,ink);
                a.box(c+along(d*.062f),.48f,1.89f,.056f,Paint(0x63869b,Glass));
                a.box(c+V(0,-1.039f,d*.139f),.86f,.145f,.33f,trim);
                a.box(p+V(2.694f*d,h,t*1.03f),.141f,1.99f,.67f,ink);
            }
        }
        a.pin(rim,rim+up(1.62f),3.6f,grey,8,2.72f);
        a.pin(rim+up(1.61f),rim+up(2.06f),2.85f,a.patina,8,3.15f);
        a.pin(rim+up(2.05f),rim+up(9.61f),3.19f,blueTile,8,.116f);
        a.pin(rim+up(9.24f),rim+up(11.46f),.086f,gold,6,.035f);
        m.globe(a.w(rim+up(9.74f)),V(.28f),a.brass,8,4);
        V pole=rim+V(0,-.49f,-5);
        a.pin(rim+V(0,-.49f,-2.44f),pole,.073f,iron);
        m.standard(a.w(pole+along(1.12f)),a.z,-a.x,1.87f,3.2f,.48f,paleTower?m.azure:m.crimson,false);
        lamp({-2.88f,.11f+y,16.54f},3.29f,true);
    }
    // Walk back to the pond along the actual, asymmetric water polygon.
    // The old unloading dock occupies river left upstream of the first path.
    void outlet(float sign){
        V path[3]{};
        for(int i=0;i<=45;i++){
            float s=2.f*i;
            float lo=0,hi=69;
            for(int j=0;j<13;j++){
                float middle=(lo+hi)*.5f;
                if(island.waterAt(cut::at(s,0,sign*middle)))lo=middle;else hi=middle;
            }
            V q[3];int k=0;
            for(float d:{.16f,2.75f,5.63f})
                q[k++]=on(cut::at(s,0,sign*(hi+d)))+up(.063f);
            if(i){
                for(int j=0;j<2;j++)m.quad(path[j],q[j],q[j+1],path[j+1],Paint(j?0xae9876:0xc2b094,Street));
                m.beam(path[0],q[0],.52f,.29f,trim,up());
                if(i%3==0&&i>3){
                    V t=q[0]+up(.04f);
                    m.rod(t-up(.41f),t+up(.86f),.1f,oak,6);
                }
            }
            if(i%9==7)m.lantern(q[0]+rightOf(cut::heading(s))*(.72f*sign),2.95f,false);
            if(i%4==1&&i>2){
                V p=cut::at(s,0,sign*(hi+7.85f+2.91f*cosf(.85f*i)));
                m.copse(p,8.06f+3.52f*sinf(1.31f*i));
            }
            if(i%3==1&&s>24&&s<83)m.vines(q[0]-rightOf(cut::heading(s))*(sign*.48f),1.84f,4);
            for(int j=0;j<3;j++)path[j]=q[j];
        }
    }
    void fringe(){
        for(float sign:{-1.f,1.f}){
            outlet(sign);
            for(int j=0;j<49;j++){
                float s=101+30.64f*j+(sign<0?12:1);
                if(fabsf(s-115)<14||fabsf(s-765)<24)continue;
                bool keep=sign>0?((s>136&&s<172)||(s>1085&&s<1130)):(s>360&&s<414);
                if(keep)continue;
                V p=cut::at(s,on(cut::at(s,0,14.66f*sign)).y+.11f,13.63f*sign);
                for(int i=-1;i<=1;i++)
                    m.vines(p+cut::heading(s)*(i*.48f),1.34f+.92f*cosf(1.61f*i+j),4);
            }
        }
        for(int j=0;j<10;j++){
            float s=124+j*4.96f;
            V p=cut::at(s,0,37+j*.379f);
            m.copse(p,9.f+2.9f*sinf(j*.82f));
        }
        for(float s:{53.f,69.f,83.f,135.f,190.f,271.f,439.f,675.f,823.f,1008.f,1449.f,1576.f})
            for(int j=0;j<4;j++){
                V p=cut::at(s+j*4.1f,0,-(s<90?56.f:34.f)-sinf(j*1.87f)*1.47f);
                // Deliberately leave private rear walls and gates clear.
                bool open=true;
                for(auto& t:island.plots)if(sq(world(t[0],t[1])-p)<.34f*(t[4]*t[4]+t[5]*t[5])+14){open=false;break;}
                if(open&&!island.waterAt(p))m.copse(p,8.84f+2.92f*cosf(s+j));
            }
        // Small domestic traces, away from the cargo aprons.
        for(auto& q:std::initializer_list<V>{{143,1,21},{176,1,21},{428,-1,21},{808,1,21},{1099,1,21},{1120,1,21}}){
            V p=on(cut::at(q.x,0,q.y*q.z));m.pot(p,1.19f);
        }
    }
    void build(){
        auto seed=m.seed;auto start=m.triangleCount();m.seed=271461;
        margins(1);margins(-1);
        neighbours();
        vault(11);vault(4);
        tower(130,1,9.16f,true);
        tower(737,-1,12.61f,false);
        tower(791,1,10.19f,true);
        gauge();yard();linen();
        landing(728,-1,-14.81f,9.31f,11.39f);
        for(int j=0;j<8;j++){
            V p={-.26f+1.41f*(j%4),.99f,12.12f+1.27f*(j/4)};
            a.crate(p,1.11f);if(j>4)a.crate(p+up(.946f),1.09f);
        }
        fringe();
        m.seed=seed;
        printf("CUT Old course %.1f m, %zu added triangles\n",1605.7,m.triangleCount()-start);
    }
};
