// Built in west-survey metres. +X along the headrace, +Z towards the pond.
struct MillYard {
    Block& m;
    WestWorks a;
    explicit MillYard(Block& town):m(town),a{town}{a.o=mills::at(0,0,0);}
    const Paint soot{0x352732,Wood},red{0x944837,Wood},blue{0x285c79,Wood},white{0xf2e5c1,Wall},
        claret{0x9c4135,Brick},corn{0xd4ad6a,Wall},sage{0x6c9786,Wood},oiled{0x614133,Wood},
        sack{0xd3af7a,Fabric},stain{0x52604a,Stone},lightOak{0xc38a50,Wood},
        pool{0x899c93,Plain},dust{0xe7dcc8,Stone},pave{0xb79b7d,Street};
    void block(V p,float w,float h,float d,Paint mat){a.box(p,w,h,d,mat);}
    void line(V p,V q,float r,Paint mat){a.bar(p,q,r,mat);}
    void pin(V p,V q,float r,Paint mat,int n=8,float end=-1){a.pin(p,q,r,mat,n,end);}
    void light(V p,float h=2.54f){m.lantern(a.w(p),h,true);}
    void plane(V p,V q,V r,V s,Paint mat){m.quad(a.w(p),a.w(q),a.w(r),a.w(s),mat);}
    void moving(size_t first,V pivot,int id,int idx=0,float travel=0){
        if(!m.staticExport)m.hands.push_back({first,m.tris.size(),a.w(pivot),id==mills::stoneRig?up():a.z,
                                             float(idx),1,0,id,false,travel});
    }
    void arch(V center,float width,float rise,Paint mat){
        auto lip=[&](int i,float r){
            float u=pi*i/18;
            return center+V(0,(rise+r)*sinf(u),(.5f*width+r)*cosf(u));
        };
        for(int j=0;j<18;j++){
            m.triangle(a.w(center),a.w(lip(j,0)),a.w(lip(j+1,0)),soot);
            V p=lip(j,0)+side(.12f),q=lip(j+1,0)+side(.12f);
            m.beam(a.w(p),a.w(q),.45f,.42f,j==8||j==9?dust:mat,a.x);
        }
    }
    void headrace(){
        // Grille at the upstream bank. The old covered conduit passes under
        // the curtain. The inspection decks are surface markers of its course.
        block({-316,2.14f,28.51f},7.62f,4.69f,1.84f,a.old);
        block({-316,4.257f,26.83f},6.32f,.56f,2.31f,a.old);
        for(int j=0;j<3;j++)block({-316,4.451f-j*.118f,25.41f-.41f*j},4.88f,.182f,.443f,a.ash);
        block({-316,4.485f,28.44f},7.94f,.249f,2.16f,trim);
        block({-316,1.08f,29.48f},5.46f,2.23f,.12f,soot);
        for(int i=-9;i<=9;i++)line({-316+.28f*i,.49f,30.04f},{-316+.28f*i,2.25f,29.58f},.083f,iron);
        for(float s:{-1.f,1.f}){
            block({-316+2.83f*s,1.76f,29.54f},.51f,3.99f,.735f,a.wet);
            block({-316+2.84f*s,3.73f,29.54f},.63f,.203f,.91f,trim);
            pin({-316+2.62f*s,4.54f,28.63f},{-316+2.62f*s,5.52f,28.63f},.094f,iron);
        }
        line({-318.67f,5.51f,28.63f},{-313.32f,5.51f,28.63f},.108f,oak);
        for(V p:{V(-257,0,2),V(-193,0,-10),V(-119,0,-11),V(-50,0,1)}){
            p.y=on(a.w(p)).y;
            block(p,3.73f,.77f,2.76f,a.old);
            block(p+up(.39f),3.93f,.15f,2.9f,a.ash);
            block(p+up(.486f),1.92f,.06f,1.72f,soot);
            for(int i=-4;i<=4;i++)block(p+V(i*.21f,.55f,0),.115f,.078f,1.73f,iron);
        }
        // Green lower stones, battered string course and less weathered caps.
        auto wall=[&](V p,V q,float h){
            float d=len(q-p);int n=int(ceilf(d/2.45f));
            for(int j=0;j<n;j++){
                V u=mix(p,q,float(j)/n),v=mix(p,q,float(j+1)/n);
                auto band=[&](float low,float high,float depth,Paint mat){
                    m.beam(a.w(u+up((low+high)/2)),a.w(v+up((low+high)/2)),depth,high-low,mat,up());
                };
                float wet=.89f+.118f*cosf(j*1.75f);
                band(-.72f,wet,.28f,j%3?stain:a.wet);band(wet,h,.26f,j%4?a.old:a.cut);
                band(1.13f,1.24f,.33f,j%4?a.ash:stone);band(h,h+.17f,.55f,j%6?trim:dust);
            }
        };
        wall({-22,0,-4},{41,0,-4},4.11f);wall({-22,0,4},{33,0,4},4.035f);
        wall({33,0,4},{33,0,22.02f},3.788f);wall({41,0,-4},{41,0,23.79f},3.78f);
        block({-22,2,0},.61f,5,8.2f,a.old);
        block({-21.635f,.84f,0},.142f,2.76f,5.01f,soot);
        arch({-21.56f,2.21f,0},5.15f,1.41f,a.ash);
        block({-22,4.42f,0},1.22f,.28f,9.18f,pale);
        for(float k:{-1.f,1.f}){
            block({-21.51f,1.09f,k*2.59f},.73f,2.42f,.44f,a.old);
            // Guide cheeks gather the flow into one working throat.
            block({-.64f,1.06f,k*2.915f},12.4f,3.47f,2.09f,a.wet);
            block({-.64f,2.83f,k*2.915f},12.52f,.21f,2.19f,a.old);
            for(float end:{-1.f,1.f}){
                float x=-.64f+6.18f*end;
                m.box(a.w({x,1.12f,k*2.915f}),a.x*.593f+a.z*.515f,up(1.74f),a.x*.593f-a.z*.515f,a.wet);
            }
            // Upstream regulating slide. This sits outside the rotor sweep.
            block({-5.47f,3.13f,k*1.97f},.45f,6.91f,.42f,oak);
            block({-5.47f,6.63f,k*1.97f},.58f,.18f,.54f,a.patina);
            line({-5.47f,3.86f,k*1.97f},{-6.85f,2.93f,k*2.67f},.17f,oak);
        }
        block({-5.47f,6.28f,0},.52f,.37f,4.42f,oak);
        float bottom=-.56f+1.63f*mills::opening;
        for(int i=0;i<8;i++)block({-5.47f,bottom+.135f+i*.27f,0},.24f,.264f,3.69f,i>2?a.wood:oiled);
        pin({-5.47f,bottom+1.78f,0},{-5.47f,6.83f,0},.081f,iron);
        a.wheel({-5.23f,5.54f,0},.62f,16,a.patina);
        for(int j=0;j<2;j++){
            float x=j?37.f:-8.6f,z=j?15.52f:0.f;
            for(int i=-13;i<=13;i++){
                V p=j?V(x+i*.346f,4,z):V(x,4.19f,i*.346f);
                block(p,j?.34f:2.17f,.193f,j?2.17f:.34f,i%7?plank:lightOak);
            }
            for(float s:{-1.f,1.f}){
                auto alongDeck=[&](float off,float h){return V(x,j?4.f:4.19f,z)+up(h)+(j?V(off,0,s*.964f):V(s*.964f,0,off));};
                line(alongDeck(-4.45f,-.2f),alongDeck(4.45f,-.2f),.28f,oak);
                for(int i=-2;i<=2;i++)line(alongDeck(i*2.1f,-.25f),alongDeck(i*2.1f,1.07f),.137f,oak);
                for(float h:{.52f,1.033f})line(alongDeck(-4.33f,h),alongDeck(4.33f,h),.11f,oiled);
            }
        }
    }
    void rotor(){
        V c(0,mills::hubY,0);
        for(float s:{-1.f,1.f}){
            float z=2.72f*s;
            block({0,3.35f,z},1.34f,.91f,1.12f,a.ash);
            block({0,3.89f,z},1.08f,.31f,.86f,soot);
            block({0,4.29f,z},1.16f,.16f,.91f,lightOak);
            for(float t:{-.44f,.44f})pin({t,3.59f,z},{t,4.45f,z},.055f,iron,6);
        }
        size_t start=m.tris.size();
        auto spoke=[&](float i){return V(cosf(tau*i/24),sinf(tau*i/24),0);};
        pin(c-along(5.79f),c+along(8.79f),.24f,oak,12);
        for(float s:{-1.f,1.f}){
            V h=c+along(s*1.13f);
            pin(h-along(.29f),h+along(.29f),.522f,oiled,12);
            pin(h+along(s*.222f),h+along(s*.295f),.544f,iron,12);
            pin(h+along(s*.295f),h+along(s*.324f),.342f,a.brass,10);
            pin(h+along(s*.49f),h+along(s*.694f),.331f,iron,12);
            for(int i=0;i<24;i++){
                V u=spoke(float(i)),v=spoke(float(i+1));
                m.beam(a.w(h+u*3.52f),a.w(h+v*3.52f),.384f,.227f,i==5||i==6?lightOak:oiled,a.z);
                m.beam(a.w(h+u*3.713f),a.w(h+v*3.713f),.058f,.278f,iron,a.z);
                if(i%2==0){
                    line(h+u*.36f,h+u*3.55f,.195f,i==6?lightOak:a.wood);
                    line(h+u*2.51f,h+v*3.45f,.115f,oak);
                    V k=h+u*3.52f;pin(k+along(.088f*s),k+along(.189f*s),.075f,a.brass,6);
                }
            }
        }
        for(int j=0;j<24;j++){
            V u=spoke(float(j)),v=V(-u.y,u.x,0);
            m.box(a.w(c+u*3.648f),a.x*(u.x*.312f)+up(u.y*.312f),a.x*(v.x*.051f)+up(v.y*.051f),
                  a.z*1.31f,j==5||j==6?lightOak:j%4?plank:oiled);
            line(c+u*3.92f+along(1.327f),c+u*3.92f-along(1.327f),.064f,soot);
        }
        // Four cams per turn on each of three staggered tracks.
        for(int i=0;i<3;i++){
            V p=c+along(5.28f+i*.98f);
            for(int k=0;k<4;k++){
                float t=pi*.5f*(k+.075f+i/3.f);
                line(p,p+V(.496f*cosf(t),.496f*sinf(t),0),.151f,lightOak);
            }
        }
        moving(start,c,mills::drive);
    }
    // The paper gallery opens towards the river through timber louvres.
    void shop(V base,float w,float d,int floors,int trade){
        float sign=base.z<0?1.f:-1.f,top=3.3f*floors;
        Paint tile=trade==0?a.rust:trade==1?slate:Paint(0x476361,Shingle);
        Paint trimWood=trade==0?red:trade==1?sage:blue;
        Paint wall=trade==0?corn:trade==1?white:Paint(0xd48e65,Wall);
        block(base-up(.38f),w+.21f,.78f,d+.31f,a.old);
        block(base+up(top/2),w,top,d,wall);
        for(float e:{-1.f,1.f}){
            V p=base+along(e*d/2);
            m.triangle(a.w(p+side(w/2)+up(top)),a.w(p-side(w/2)+up(top)),a.w(p+up(top+w*.56f)),wall);
            line(p+up(top)+side(w/2),p+up(top+w*.56f),.226f,oak);
            line(p+up(top)-side(w/2),p+up(top+w*.56f),.226f,oak);
            for(int j=-3;j<=3;j++){
                V q=p+up(top)+side(w*j/8.f);
                block(q+up((4-abs(j))*w*.07f),.156f,(4-abs(j))*w*.139f,.152f,oak);
            }
            for(int k=0;k<=floors;k++){
                block(p+up(k*3.3f),w+.24f,.213f,.29f,soot);
                block(base+V(e*w/2,k*3.3f,0),.247f,.212f,d+.19f,oak);
            }
            for(int j=-2;j<=2;j++){
                block(p+V(w*j*.25f,top*.5f,0),.187f,top,.243f,oak);
                block(base+V(e*w*.5f,top*.5f,d*j*.25f),.194f,top,.182f,oiled);
            }
            for(int k=0;k<floors;k++)for(int j=0;j<4;j++){
                V c=p+V(w*(j-1.5f)*.25f,1.69f+3.3f*k,e*.091f);
                bool brace=(j==0||j==3)&&k%2==1;
                if(brace)line(c-V(.107f*w*(j==0?1:-1),1.48f,0),c+V(.107f*w*(j==0?1:-1),1.48f,0),.17f,oiled);
                else if(trade==1&&k==floors-1){
                    block(c,w*.201f,2.17f,.079f,soot);
                    for(int t=-3;t<=3;t++)block(c+V(0,t*.291f,.066f*e),w*.21f,.126f,.173f,trimWood);
                }else{
                    block(c,1.46f,1.79f,.084f,soot);
                    block(c+along(.071f*e),1.24f,1.54f,.075f,Paint(0x446370,Glass));
                    block(c+along(.111f*e),.064f,1.54f,.068f,trimWood);
                    block(c+V(0,.23f,e*.127f),1.24f,.084f,.073f,trimWood);
                    block(c+V(0,-.923f,e*.14f),1.57f,.111f,.46f,trim);
                    if(j==1||j==2)block(c+V(j==1?-.95f:.95f,0,e*.078f),.34f,1.66f,.107f,trimWood);
                }
                V t=base+V(w*.5f+.052f,1.74f+3.3f*k,d*(j-1.5f)*.25f);
                if(e>0&&!(k==0&&j==2)&&!(base.z<0&&k==0&&j==3))a.pane(t,1.078f,1.61f);
                if(e<0)block(t-side(w+.078f),.085f,1.71f,1.32f,trimWood);
            }
        }
        V g=base+up(top);
        for(float s:{-1.f,1.f}){
            V p=g+V(s*(w/2+.52f),-.44f,0),high=g+up(w*.56f+.21f);
            m.beam(a.w(p),a.w(high),.18f,d+1.06f,tile,a.z);
            line(p+along(d/2+.57f),p-along(d/2+.57f),.176f,oiled);
            for(float e:{-1.f,1.f}){
                V b=along(e*(d*.5f+.54f));
                line(p+b,high+b,.193f,trimWood);
                V pipe=base+side(s*(w*.5f+.27f))+along(e*(d/2-.372f));
                if(base.z<0&&s>0&&e>0){
                    pin(pipe+up(5.55f),pipe+up(top-.29f),.081f,a.patina);
                    pin(pipe+up(5.55f),pipe+V(.47f,5.41f,0),.093f,a.patina);
                    continue;
                }
                pin(pipe+up(.17f),pipe+up(top-.29f),.081f,a.patina);
                for(float y:{.46f,3.f,top-.59f})pin(pipe+up(y),pipe+up(y+.086f),.114f,iron);
            }
        }
        pin(g+up(w*.56f+.275f)-along(d/2+.74f),g+up(w*.56f+.275f)+along(d/2+.74f),.135f,a.patina);
        V hatch=g+V(0,w*.184f,sign*(d/2+.22f));
        block(hatch,1.78f,2.32f,.22f,soot);
        for(float e:{-1.f,1.f})block(hatch+side(.432f*e)+along(.116f*sign),.775f,2.18f,.13f,trimWood);
        line(hatch+up(1.37f),hatch+up(1.37f)+along(1.74f*sign),.19f,oak);
        a.link(hatch+up(1.37f)+along(1.62f*sign),hatch+up(-1.13f)+along(.97f*sign),.54f,.03f,a.rope);
        V entry=base+V(w*.5f+.107f,0,d*.124f);
        block(entry+up(1.336f),.197f,2.72f,1.77f,soot);
        for(int i=-3;i<=3;i++)block(entry+V(.138f,1.26f,i*.223f),.12f,2.52f,.213f,i==-3?oiled:trimWood);
        for(float y:{.38f,2.16f})block(entry+V(.224f,y,0),.057f,.095f,1.57f,iron);
        block(entry+V(.43f,.038f,0),.983f,.128f,2.02f,dust);
        pin(entry+V(.212f,1.29f,-.57f),entry+V(.321f,1.29f,-.57f),.084f,a.brass);
        block(base+V(0,.168f,sign*d*.5f),w,.236f,.35f,a.cut);
    }
    void bag(V p,float r,int i){
        Paint wheat=i%4?sack:Paint(0xbbb08e,Fabric);
        m.globe(a.w(p+up(r*1.23f)),{r,1.34f*r,.873f*r},wheat,9,6);
        pin(p+up(2.18f*r),p+up(2.55f*r),r*.694f,wheat,8,r*.251f);
        pin(p+up(2.53f*r),p+up(2.86f*r),r*.231f,wheat,8,r*.554f);
        pin(p+up(2.46f*r),p+up(2.571f*r),r*.39f,i%3?red:blue);
        block(p+V(r*.99f,r*1.26f,0),.014f,r*.629f,.061f,red);
    }
    void mealRoom(){
        // Full-height partitions under the lean-to. Grain is unloaded through
        // the landward bay. The waterside windows are fixed, with no sacks
        // or flour box accessible from the quay.
        // The return sits forward of the old gable by 70 cm.
        block({5.89f,6.77f,-5.51f},.21f,4.97f,.86f,corn);
        block({5.91f,6.77f,-5.14f},.273f,5.08f,.28f,oiled);
        block({10.74f,8.22f,-7.1f},.246f,.442f,4.19f,oak);
        for(float z:{-5.12f,-9.08f}){
            block({8.39f,4.92f,z},4.94f,1.12f,.154f,a.wood);
            for(int i=0;i<4;i++){
                float x=6.52f+i*1.19f,h=8.11f+(10.74f-x)*.224f;
                block({x,6.255f,z},1.18f,1.56f,.085f,z>-7?Paint(0x456574,Glass):corn);
                block({x,(6.96f+h)/2,z},1.204f,h-6.96f,.164f,corn);
                block({x-.59f,(4.4f+h)/2,z},.116f,h-4.28f,.214f,oak);
                block({x,6.19f,z},1.19f,.057f,.118f,lightOak);
            }
            for(float y:{4.57f,5.49f,7.01f})block({8.39f,y,z},4.94f,.128f,.235f,oiled);
            line({5.89f,9.29f,z},{10.74f,8.18f,z},.36f,oak);
        }
        for(float z:{-9.08f,-8.51f,-7.11f,-6.17f})block({10.74f,6.25f,z},.201f,3.9f,.125f,oak);
        block({10.74f,6.24f,-8.8f},.13f,3.81f,.54f,corn);
        block({10.74f,7.52f,-7.79f},.139f,1.23f,1.58f,corn);
        block({10.74f,4.92f,-6.11f},.155f,1.15f,1.94f,a.wood);
        block({10.74f,6.23f,-6.11f},.081f,1.57f,1.94f,Paint(0x567889,Glass));
        block({10.74f,7.54f,-6.11f},.138f,1.185f,1.94f,corn);
        for(float y:{4.54f,5.45f,6.24f,7.01f})block({10.74f,y,-6.11f},.184f,.096f,1.92f,oak);
        // Tongued boards lap a continuous inner leaf along the grain-room
        // door. The narrow rebates are visible from the loading side.
        block({10.681f,5.65f,-7.81f},.061f,2.63f,1.371f,oiled);
        for(int j=-3;j<=3;j++)block({10.76f,5.65f,-7.81f+j*.189f},.128f,2.54f,.182f,j==-3?oiled:red);
        for(float h:{4.75f,6.51f})block({10.84f,h,-7.81f},.056f,.112f,1.3f,iron);
        pin({10.84f,5.5f,-7.38f},{10.98f,5.5f,-7.38f},.068f,a.brass);
        block({10.96f,4.33f,-7.81f},.42f,.106f,1.49f,trim);
        block({10.74f,7.01f,-7.11f},.253f,.144f,4.06f,oiled);
        // Suspended grain-head sign on the outside of the shaft room.
        line({10.79f,7.37f,-8.51f},{12.01f,7.37f,-8.51f},.109f,oak);
        for(float x:{11.23f,11.82f})pin({x,7.37f,-8.51f},{x,7,-8.51f},.025f,iron);
        block({11.53f,6.67f,-8.51f},.91f,.76f,.092f,oiled);
        for(float e:{-1.f,1.f}){
            V stem(11.53f,6.36f,-8.51f+.057f*e);
            line(stem,stem+up(.592f),.032f,a.sand);
            for(int i=0;i<3;i++)for(float d:{-.137f,.137f}){
                V root=stem+up(.154f+.124f*i);
                pin(root,root+V(d,.133f,0),.044f,a.sand,5,.013f);
            }
        }
    }
    void flour(){
        shop({-.39f,4.22f,-11.6f},12.48f,11.57f,3,0);
        block({-.16f,3.79f,-5.33f},2.12f,.81f,1.81f,a.old);
        // The return gearing is under the boards. Cover the loading deck:
        // neither the hopper nor the waiting sacks should be open to rain.
        for(float z:{-5.17f,-10.55f,-16.12f}){
            block({10.74f,6.29f,z},.235f,4.08f,.26f,oiled);
            line({10.74f,7.16f,z},{9.54f,8.31f,z},.194f,plank);
            line({10.74f,8.18f,z},{5.81f,9.33f,z},.204f,oak);
        }
        line({10.74f,8.18f,-16.39f},{10.74f,8.18f,-4.92f},.23f,oiled);
        m.beam(a.w({5.61f,9.55f,-10.63f}),a.w({11.35f,8.26f,-10.63f}),.209f,12.61f,slate,a.z);
        pin({11.36f,8.21f,-16.98f},{11.36f,8.21f,-4.26f},.107f,a.patina);
        for(int i=0;i<9;i++)block({8.38f,4.668f+i*.38f,-16.14f},4.78f,.373f,.157f,i==1?plank:oiled);
        pin({0,3.97f,-4.97f},{0,3.97f,-6.25f},.421f,iron,10);
        block({8.381f,4.157f,-10.62f},4.95f,.223f,11.68f,a.old);
        for(int i=-10;i<=10;i++)block({8.4f,4.319f,-10.62f+.553f*i},4.93f,.125f,.534f,i%5?plank:lightOak);
        for(int i=0;i<7;i++)bag({6.66f+i%3*.829f,4.37f,-11.8f-i/3*.79f},.389f,i);
        mealRoom();
        for(float x:{6.35f,10.37f}){
            line({x,4.25f,-13.85f},{x,7.99f,-13.85f},.214f,oak);
            line({x,6.73f,-13.85f},{x+(x<8?1.23f:-1.23f),7.95f,-13.85f},.19f,a.wood);
        }
        block({9.06f,7.96f,-13.85f},6.47f,.262f,.238f,oak);
        a.wheel({11.83f,7.72f,-13.69f},.371f,12,a.patina);
        pin({11.5f,7.78f,-13.6f},{11.5f,6.48f,-13.6f},.028f,a.rope);
        bag({11.5f,5.5f,-13.6f},.39f,1);
        // Lower stone is bedded in the floor. The gearing is implicit;
        // the runner makes twelve turns per waterwheel revolution.
        V p(8.23f,4.41f,-7.035f);
        pin(p,p+up(.51f),1.06f,Paint(0x857967,Plain),32);
        pin(p+up(.093f),p+up(.164f),1.073f,iron,32);
        size_t begin=m.tris.size();
        pin(p+up(.518f),p+up(.822f),1.054f,Paint(0xc4b8a1,Plain),32);
        pin(p+up(.72f),p+up(.754f),1.061f,oiled,32);
        for(int i=0;i<8;i++){
            V u=disk(i*pi/4),v=disk(i*pi/4+.14f);
            line(p+u*.208f+up(.823f),p+v*.91f+up(.823f),.018f,a.old);
        }
        for(int i=0;i<12;i++){
            V b=p+disk(i*pi/6)*1.044f;pin(b+up(.563f),b+up(.737f),.023f,i==0?red:oiled,5);
        }
        pin(p+up(.82f),p+up(1.37f),.112f,iron,10);
        block(p+V(.108f,.966f,0),.057f,.063f,.077f,a.brass);
        moving(begin,p,mills::stoneRig,0,2.24f);
        // Stationary wooden tun over both stones with a central feed eye.
        for(int i=0;i<20;i++){
            V u=disk(tau*i/20),v=disk(tau*(i+1)/20);
            V s=p+u*1.124f,t=p+v*1.124f;
            m.beam(a.w(s+up(.435f)),a.w(t+up(.435f)),.063f,.893f,i==2?lightOak:plank,up());
            for(float y:{.14f,.743f})m.beam(a.w(s+up(y)),a.w(t+up(y)),.093f,.058f,iron,up());
            plane(s+up(.886f),t+up(.886f),p+v*.163f+up(.886f),p+u*.163f+up(.886f),i%4?a.wood:lightOak);
        }
        for(float s:{-1.f,1.f}){
            line(p+side(s*1.2f)-up(.043f),p+V(s*1.2f,1.6f,0),.138f,oiled);
            block(p+V(s*1.2f,1.51f,0),.146f,.147f,1.64f,oak);
            block(p+V(0,1.56f,s*.572f),2.55f,.137f,.169f,a.wood);
            pin(p+V(s*1.2f,1.568f,0),p+V(s*1.2f,1.656f,0),.09f,a.brass);
        }
        pin(p+up(1.04f),p+up(2.05f),.223f,plank,4,1.11f);
        pin(p+up(2.056f),p+up(2.078f),1.02f,Paint(0xe2b45b,Plain),4);
        block(p+V(0,.169f,1.46f),1.47f,.39f,.55f,oak);
        block(p+V(0,.393f,1.46f),1.51f,.069f,.587f,lightOak);
        block(p+V(.53f,.454f,1.48f),.18f,.059f,.074f,iron);
        m.beam(a.w(p+V(.04f,.628f,1.084f)),a.w(p+V(.04f,.383f,1.42f)),.32f,.268f,plank,a.x);
        for(int i=0;i<22;i++)pin(p+V(.22f+.012f*i,.427f,1.38f+.042f*sinf(i*3.7f)),
            p+V(.22f+.012f*i,.431f,1.38f+.042f*sinf(i*3.7f)),.022f,white,5);
        light({10.78f,4.29f,-4.71f});
    }
    void sheets(V p,int n,float width,float h,bool cloth){
        float step=width+.162f;
        for(int k:{0,n})pin(p+side(k*step)-up(p.y),p+side(k*step)+up(.16f),.068f,oak);
        a.link(p,p+side(step*n),.22f,.016f,a.rope);
        for(int j=0;j<n;j++){
            const unsigned ink[]={0x184b7d,0x396e88,0x884054,0xb13f31,0xe3974b,0xf0d6a2,0x537e71};
            V hue=rgb(cloth?ink[j%7]:j%3?0xffefce:0xe9dec7);
            V top=a.w(p+side(j*step+.08f));
            m.clothGrid(Standard,cloth?9:4,cloth?9:4,a.z,White,hue,m.breeze(top),[&](float u,float v){
                float t=(j*step+.08f+width*u)/(n*step);
                V q=top+a.x*(u*width)-up(v*h+.88f*t*(1-t))+
                    a.z*((cloth?.071f:.018f)*sinf(4*pi*u+v)+v*v*(cloth?.184f:.032f));
                return Sample{q,u,v==0?0.f:cloth?.54f:.089f};
            });
            for(float u:{.19f,.86f}){
                float t=(j*step+.08f+width*u)/(n*step);
                block(p+V(j*step+.08f+width*u,-.88f*t*(1-t),.026f),.039f,.139f,.065f,lightOak);
            }
        }
    }
    void groats(){
        // The other end of the mill shaft pounds barley. No rags or wet
        // pulp cross the food yard. Deep, dry pockets catch the kernels.
        block({.18f,4.02f,7.15f},6.84f,.27f,5.86f,oak);
        // The exposed far end of the axle has a second bearing.
        block({0,4.264f,8.38f},.96f,.253f,.456f,oak);
        for(float d:{-.358f,.358f})pin({d,4.14f,8.38f},{d,4.51f,8.38f},.057f,iron);
        for(int i=0;i<3;i++){
            float z=5.28f+i*.98f;
            V base(1.06f,4.22f,z);
            block(base,1.36f,.345f,.968f,a.old);
            block(base+up(.178f),1.068f,.021f,.766f,a.sand);
            for(int j=0;j<24;j++){
                V seed=base+V(cosf(j*1.91f)*.393f,.194f,sinf(j*1.91f)*.308f);
                block(seed,.058f,.028f,.034f,j%3?lightOak:dust);
            }
            for(float sign:{-1.f,1.f}){
                block(base+V(.598f*sign,.24f,0),.16f,.317f,.936f,plank);
                block(base+V(0,.22f,.448f*sign),1.154f,.264f,.075f,oak);
            }
            V pivot(-.85f,4.739f,z);
            size_t first=m.tris.size();
            block(pivot+side(.83f),2.404f,.209f,.189f,i==2?lightOak:a.wood);
            block(pivot+side(1.91f),.396f,.681f,.429f,oak);
            block(pivot+V(1.91f,.216f,0),.422f,.105f,.449f,iron);
            block(pivot+V(.85f,-.172f,0),.344f,.207f,.21f,iron);
            moving(first,pivot,mills::stamp,i,.45f);
        }
        pin({-.85f,4.739f,4.64f},{-.85f,4.739f,7.94f},.097f,iron);
        for(float z:{4.74f,7.81f})block({-.85f,4.43f,z},.261f,1.12f,.213f,oiled);
        for(float x:{-2.68f,2.84f})for(float z:{4.68f,9.18f}){
            block({x,5.78f,z},.229f,3.49f,.235f,oak);
            line({x,6.49f,z},{x+(x<0?1.08f:-1.08f),7.31f,z},.159f,plank);
        }
        a.roof({.08f,7.48f,7.01f},6.64f,5.69f,1.42f,slate);
        for(float x:{-2.68f,2.84f})block({x,7.38f,7.02f},.263f,.197f,5.27f,oak);
        for(float z:{4.68f,9.18f})block({.08f,7.32f,z},6.25f,.22f,.246f,oak);
        for(int i=0;i<7;i++){
            block({.08f,4.36f+.266f*i,4.54f},5.64f,.261f,.138f,i==2?lightOak:plank);
            block({-2.69f,4.36f+.266f*i,6.98f},.154f,.259f,4.6f,oiled);
        }
        for(int i=0;i<4;i++)bag({-2.07f+.788f*(i%2),4.161f,8.59f-.728f*(i/2)},.347f,i);
        // Restocked sacks wait on a raised floor well back from the spray.
        shop({-13.36f,4.16f,12.13f},10.14f,8.23f,2,0);
        for(int i=0;i<5;i++)bag({-7.52f+i%3*.78f,4.16f,10.77f-i/3*.73f},.36f,i);
        block({-5.15f,4.65f,6.46f},1.64f,1.03f,.95f,oiled);
        block({-5.15f,5.21f,6.46f},1.73f,.117f,1.03f,lightOak);
        light({-6.93f,4.13f,5.17f});
    }
    void loading(){
        // Leave the long haul from the hoist open. A two-wheel sack cart
        // waits to the side with its shafts pointing towards the inland road.
        V c(20.36f,4.895f,-9.03f);
        pin(c-side(1.27f),c+side(1.27f),.098f,iron);
        for(float s:{-1.f,1.f}){
            a.wheel(c+side(s*1.045f),.583f,12,oiled);
            line(c+V(s*.59f,.18f,1.23f),c+V(s*.59f,.063f,-3.53f),.128f,oak);
            line(c+V(s*.59f,.152f,-1.25f),c+V(s*.59f,-.61f,-1.25f),.122f,a.wood);
            for(float z:{-1.31f,0.f,1.23f})block(c+V(.803f*s,.64f,z),.086f,.913f,.122f,oak);
            for(int j=0;j<3;j++)block(c+V(.842f*s,.449f+.219f*j,-.02f),.079f,.179f,2.72f,j==1?a.wood:plank);
        }
        for(int i=-4;i<=4;i++)block(c+V(i*.18f,.251f,-.02f),.174f,.126f,2.76f,plank);
        for(int i=0;i<5;i++)bag(c+V(i%2*.742f-.371f,.311f,.87f-.864f*(i/2)),.36f,i);
        for(float s:{-1.f,1.f})for(int i=0;i<7;i++)
            block({c.x+1.045f*s+.018f*i,4.286f,-10.2f-1.28f*i},.089f,.012f,1.138f,pave*.76f);
        for(int i=0;i<2;i++)a.crate({27.1f+i*1.32f,4.286f,-6.77f},1.08f);
    }
    void handPump(V p,bool clean){
        // Filter box for the vat, or a long rinsing bench for the dyer.
        // Draw by hand against the height of the quay. Both the lever and
        // the surface are shown at rest, independent of the grain wheel.
        Paint casing=clean?sage:blue;
        block(p+up(.33f),2.36f,.66f,1.28f,a.old);
        block(p+up(.673f),2.21f,.044f,1.14f,clean?pool:Paint(0x527b7b,Plain));
        for(float k:{-1.f,1.f}){
            block(p+V(0,.68f,k*.616f),2.48f,.293f,.123f,oak);
            block(p+V(k*1.16f,.68f,0),.147f,.297f,1.31f,plank);
            block(p+V(k*1.16f,.102f,0),.212f,.205f,1.43f,a.ash);
        }
        if(clean){
            block(p+V(.29f,.71f,0),.084f,.196f,1.17f,lightOak);
            for(int i=0;i<5;i++)block(p+V(.433f+.158f*i,.842f,0),.149f,.069f,1.26f,a.wood);
        }else for(int j=0;j<3;j++)pin(p+V(.29f+j*.31f,.88f,-.68f),p+V(.29f+j*.31f,.88f,.68f),.074f,lightOak);
        V pump=p-side(1.55f);
        block(pump+up(.084f),.612f,.18f,.681f,trim);
        pin(pump+up(.16f),pump+up(1.87f),.178f,casing,10);
        for(float y:{.228f,1.18f,1.72f,1.86f})pin(pump+up(y),pump+up(y+.05f),.216f,a.brass,10);
        pin(pump+up(1.9f),pump+up(2.14f),.046f,iron);
        pin(pump+up(2.14f),pump+V(-.39f,1.91f,0),.045f,iron);
        pin(pump+V(-.39f,1.91f,0),pump+V(-.92f,.96f,0),.054f,oak);
        line(pump+V(-.34f,1.91f,0),pump+V(0,1.65f,0),.071f,a.patina);
        pin(pump+up(1.37f),pump+V(.736f,1.37f,0),.082f,a.patina);
        pin(pump+V(.736f,1.42f,0),pump+V(.736f,1.18f,0),.085f,a.patina);
        pin(pump+V(.736f,1.18f,0),pump+V(.736f,1.14f,0),.105f,a.brass);
    }
    void quay(const cut::WorkBank& b,bool clean){
        // The small maintenance landing belongs to the existing public quay.
        // No pipes across the towpath. Inlet and pump mark the two endpoints
        // of an underground pipe, with the strainer below the waterline.
        CutQuays landing(m);
        landing.landing(b.s,1,-8.68f,6.71f,10.62f);
        a.o=b.point({});a.x=cut::heading(b.s);a.z=rightOf(a.x);
        float deck=.99f-b.floor,water=cut::axis(b.s).y-b.floor;
        V tap(1.61f,water,10.28f);
        pin(tap-up(.34f),tap+up(deck-water+.65f),.142f,a.patina);
        pin(tap-up(.32f),tap+up(.174f),.289f,a.wet,10);
        for(int i=0;i<12;i++){
            V q=tap+disk(i*tau/12)*.293f;
            pin(q-up(.332f),q+up(.17f),.021f,iron,5);
        }
        // Keep the span below the planks. The shut-off stem is on the
        // outboard edge and can be serviced through the inspection grate.
        V lift(1.61f,deck-.62f,10.28f);
        pin(lift,lift+along(3.88f),.131f,a.patina,12);
        for(float t:{.28f,1.54f,3.43f})pin(lift+along(t),lift+along(t+.107f),.189f,a.brass,10);
        V stem(1.61f,deck+.566f,10.28f);
        pin(stem+up(.013f),stem+up(.123f),.19f,iron);
        pin(stem,stem+along(.56f),.071f,a.brass);
        a.wheel(stem+along(.55f),.242f,12,red);
        block({1.62f,deck+.008f,11.61f},1.26f,.014f,1.65f,oiled);
        for(int j=-4;j<=4;j++)block({1.62f+.133f*j,deck+.021f,11.61f},.059f,.015f,1.53f,iron);
        // Keep the working edge behind a rail, leaving the stair open.
        for(int i=0;i<6;i++){
            V foot(-6.38f+2.82f*i,0,14.28f);
            foot.y=on(a.w(foot)).y-b.floor;
            pin(foot,foot+up(1.04f),.08f,iron,6);
            if(i<5)line(foot+up(.954f),foot+up(.954f)+side(2.83f),.094f,oak);
        }
        float depth=clean?21.27f:20.06f,back=clean?33.49f:34.68f;
        block({0,-.677f,(depth+back)/2},33.8f,1.354f,back-depth,pave);
        for(int i=0;i<(clean?5:2);i++){
            float h=-.18f*i;
            block({0,h-.301f,depth-.183f-i*.373f},33.81f,.598f,.382f,i%2?trim:a.ash);
        }
        // Split the kerb at the two approaches. The stair at the water is
        // for inspection, not for rinsing fibres or draining spent liquor.
        for(float x:{-15.f,15.f}){
            block({x,.194f,depth+.39f},3.42f,.39f,.646f,a.old);
            block({x,.41f,depth+.39f},3.56f,.104f,.697f,trim);
        }
        handPump(clean?V(6.18f,0,23.37f):V(-10.64f,0,22.72f),clean);
    }
    void pulpRoof(){
        // A roof over the wet bench with no post in the board carrier's
        // path. The high cross ties leave the screw and lever clear.
        for(float x:{-.94f,10.88f}){
            float sideSign=x<0?1.f:-1.f;
            for(float z:{22.43f,31.92f}){
                V p(x,0,z);
                block(p+up(.21f),.458f,.42f,.48f,a.cut);
                block(p+up(2.1f),.231f,4.17f,.234f,sage);
                line(p+up(3.11f),p+V(sideSign*1.22f,4.15f,0),.174f,oak);
                line(p+up(2.99f),p+V(0,4.09f,z>27?-1.06f:1.06f),.174f,oak);
            }
            // Left rear corner bears on the loft wall.
            block({x,4.16f,27.17f},.31f,.283f,10.63f,oak);
            m.beam(a.w({x-sideSign*.434f,4.157f,27.17f}),a.w({4.97f,5.95f,27.17f}),.18f,10.61f,slate,a.z);
            for(float z:{22.43f,27.17f,31.92f}){
                line({x,4.23f,z},{4.97f,5.947f,z},.215f,a.wood);
                line({x,4.12f,z},{4.97f,4.12f,z},.188f,oak);
                line({4.97f,4.15f,z},{x+sideSign*2.01f,4.815f,z},.141f,oak);
            }
        }
        pin({4.97f,5.97f,21.7f},{4.97f,5.97f,32.65f},.138f,a.patina);
        for(float z:{22.43f,27.17f,31.92f})line({4.97f,4.02f,z},{4.97f,5.94f,z},.184f,oiled);
        // Lath screen between the splash of hand beating and clean sheets.
        for(float z:{25.69f,28.81f})block({5.41f,1.01f,z},.128f,2.02f,.141f,oak);
        for(int i=0;i<11;i++)block({5.41f,.117f+.171f*i,27.25f},.076f,.151f,3.21f,i==6?lightOak:plank);
        for(int j=0;j<6;j++)block({10.89f,.153f+j*.254f,27.18f},.119f,.238f,9.66f,plank);
        for(int j=0;j<5;j++)block({5.67f,.169f+j*.267f,31.93f},10.44f,.252f,.191f,oiled);
        for(int j=0;j<3;j++)a.crate({9.76f-1.21f*j,0,30.89f},.962f);
        for(int j=0;j<2;j++)m.barrel(a.w({10.04f,0,28.85f+.98f*j}));
    }
    void paper(){
        shop({-5.67f,0,28.92f},11.86f,8.32f,2,1);
        pulpRoof();
        V basin(1.85f,0,24.34f);
        pin(basin,basin+up(.927f),.864f,a.wood,16,1.13f);
        for(int j=0;j<3;j++)pin(basin+up(.14f+.34f*j),basin+up(.22f+.34f*j),.936f+j*.097f,iron,16);
        pin(basin+up(.93f),basin+up(.966f),1.032f,Paint(0xe0d4b8,Plain),18);
        block(basin+up(.991f),.97f,.025f,.66f,dust);
        for(float e:{-1.f,1.f}){
            block(basin+V(e*.5f,1.02f,0),.052f,.095f,.73f,oak);
            block(basin+V(0,1.02f,e*.343f),1.f,.079f,.049f,oak);
        }
        V lineFoot(-11.73f,0,22.17f);
        for(float y:{1.99f,3.46f})sheets(lineFoot+up(y),10,.672f,1.1f,false);
        for(int j=0;j<3;j++)block(lineFoot+V(j*4.17f,1.84f,.05f),.118f,3.68f,.124f,oak);
        // Shelter the sheets from rain. Air can still cross the arcade.
        for(float x:{-12.11f,-7.58f,-2.93f}){
            block({x,1.94f,21.46f},.18f,3.88f,.18f,sage);
            line({x,2.99f,21.46f},{x,4.05f,22.58f},.154f,oak);
        }
        block({-7.53f,3.81f,21.46f},9.76f,.19f,.2f,oak);
        m.beam(a.w({-7.53f,3.81f,20.97f}),a.w({-7.53f,4.64f,24.81f}),.161f,9.86f,slate,a.x);
        // A screw press on the dry side. Alternate damp sheets and felts,
        // with the stack on a removable board wide enough for two hands.
        V press(2.52f,0,27.6f);
        for(float e:{-1.f,1.f}){
            block(press+V(0,1.29f,.931f*e),.327f,2.58f,.249f,oak);
            block(press+V(0,.103f,.931f*e),1.64f,.205f,.29f,oiled);
            line(press+V(.631f,.16f,.931f*e),press+V(.07f,.78f,.931f*e),.145f,plank);
        }
        block(press+up(.82f),1.18f,.191f,2.07f,oiled);
        block(press+up(.953f),1.21f,.083f,1.68f,lightOak);
        block(press+up(2.48f),.453f,.329f,2.25f,a.wood);
        for(int j=0;j<12;j++)block(press+V(.018f*sinf(7.f*j),1.015f+.026f*j,0),.914f,.027f,
                1.337f,j%2?Paint(0x775753,Fabric):Paint(0xf3e7cd,Plain));
        block(press+up(1.42f),1.086f,.208f,1.516f,oak);
        pin(press+up(1.49f),press+up(3.12f),.128f,iron,10);
        for(int i=0;i<15;i++)pin(press+up(1.58f+.098f*i),press+up(1.624f+.098f*i),.167f,a.brass,10);
        pin(press+V(.52f,1.87f,-.61f),press+V(-.52f,1.87f,.61f),.061f,lightOak,8);
        // Undyed linen is sorted away from the press. A hand pounder rests
        // across the wet trough. There is no drive shaft here.
        V hamper(9.17f,.015f,25.22f);
        pin(hamper,hamper+up(.761f),.358f,a.wood,12,.501f);
        for(int i=0;i<6;i++)pin(hamper+up(.121f*i+.061f),hamper+up(.121f*i+.105f),.396f+.024f*i,sack,12);
        for(int j=0;j<9;j++){
            V pos=hamper+disk(j*2.37f)*(.248f+.062f*cosf(1.83f*j))+up(.789f+.06f*cosf(5.f*j));
            m.globe(a.w(pos),V(.191f,.135f,.184f),Paint(j%4?0xddd2ae:0x8b9a95,Fabric),7,4);
        }
        V tub(8.27f,0,27.1f);
        block(tub+up(.365f),2.67f,.73f,1.38f,plank);
        block(tub+up(.737f),2.37f,.035f,1.21f,pool);
        for(float s:{-1.f,1.f}){
            block(tub+V(0,.772f,.645f*s),2.68f,.193f,.113f,oiled);
            block(tub+V(1.27f*s,.772f,0),.143f,.193f,1.33f,a.wood);
        }
        pin(tub+V(.48f,1,-.908f),tub+V(-.284f,.947f,.783f),.057f,lightOak);
        pin(tub+V(-.53f,.981f,.414f),tub+V(.057f,.981f,.681f),.178f,oak,10);
        light({-1.78f,.01f,21.27f});
        m.pot(a.w({-12.8f,.01f,24.88f}),1.08f);
        m.pot(a.w({.85f,.01f,32.21f}),.96f);
    }
    void dye(){
        shop({0,0,29.91f},14.54f,8.9f,2,2);
        block({6.1f,6.86f,28.21f},1.18f,14.22f,1.24f,claret);
        for(float h:{8.56f,13.38f,13.97f})block({6.1f,h,28.21f},1.47f,.257f,1.57f,a.ash);
        // Liquors stay in a kerbed working bay. A covered drain runs along
        // the landward wall to closed recovery tanks, never to the tailrace.
        for(float x:{-7.44f,7.54f})block({x,.106f,22.83f},.22f,.212f,5.34f,a.cut);
        block({.07f,.108f,20.22f},15.31f,.216f,.22f,a.ash);
        block({.89f,.032f,24.95f},17.63f,.062f,.373f,soot);
        for(int j=0;j<74;j++)block({-7.73f+j*.236f,.079f,24.95f},.131f,.042f,.402f,iron);
        for(int j=0;j<3;j++){
            V p=cut::firstPan+side(3.64f*j);
            pin(p,p+up(.71f),1.22f,claret,14,1.09f);
            block(p+V(0,.226f,-1.14f),.707f,.395f,.164f,soot);
            pin(p+up(.64f),p+up(1.29f),.937f,Paint(0xb56939,Metal),18,1.12f);
            pin(p+up(1.27f),p+up(1.37f),1.16f,a.brass,20);
            pin(p+up(1.375f),p+up(1.385f),1.046f,Paint(j==0?0x25415b:j==1?0x83342b:0xba692a,Plain),24);
            // Freeboard above the dye. The hot rim has a rolled lip and two
            // iron handles, so the dyer can lift out the liner by the loops.
            for(int i=0;i<24;i++){
                V u=disk(i*tau/24),v=disk((i+1)*tau/24);
                plane(p+up(1.365f)+u*1.12f,p+up(1.365f)+v*1.12f,
                      p+up(1.558f)+v*1.144f,p+up(1.558f)+u*1.144f,Paint(0x955132,Metal));
                pin(p+up(1.566f)+u*1.143f,p+up(1.566f)+v*1.143f,.043f,a.brass,6);
            }
            for(float s:{-1.f,1.f}){
                V u=p+V(s*1.143f,1.495f,0);
                for(float k:{-.219f,.219f})line(u+along(k),u+V(.194f*s,.115f,k),.064f,iron);
                line(u+V(.194f*s,.115f,-.219f),u+V(.194f*s,.115f,.219f),.068f,iron);
            }
            pin(p+V(-.51f,1.396f,0),p+V(.91f,2.57f,.41f),.045f,lightOak);
            pin(p+V(-1.45f,0,.87f),p+V(-1.45f,3.64f,.87f),.095f,oak);
            block(p+V(.37f,3.48f,.87f),3.67f,.147f,.149f,a.wood);
        }
        pin({4.67f,.01f,23.71f},{4.67f,3.63f,23.71f},.095f,oak);
        // Carry the cloth past the rinsing bench to a breezy drying yard.
        // Nothing hangs over a hot pan or across the public towpath.
        sheets({8.44f,3.55f,22.53f},7,.951f,1.54f,true);
        sheets({9.02f,2.96f,21.01f},5,1.226f,2.41f,true);
        for(float x:{9.02f,11.46f}){
            V c(x,.002f,24.93f);
            pin(c,c+up(1.87f),1.02f,oiled,14);
            for(float h:{.19f,1.47f,1.85f})pin(c+up(h),c+up(h+.092f),1.064f,iron,14);
            pin(c+up(1.936f),c+up(1.98f),.91f,plank,14);
            pin(c+up(1.98f),c+up(2.09f),.24f,a.patina);
        }
        block({10.32f,.165f,24.93f},1.17f,.203f,.225f,a.patina);
        // Fuel is stored on the opposite end of the yard from finished cloth.
        for(int i=0;i<5;i++)for(int j=0;j<10-i;j++){
            V p(-12.31f+j*.339f+i*.165f,.178f+i*.296f,26.71f);
            V tip=p-along(.07f*cosf(j*4.73f+i*.89f));
            pin(tip,p+along(1.21f),.166f,oiled,9);pin(tip-along(.019f),tip,.135f,lightOak,8);
        }
        for(float x:{-12.67f,-8.94f}){
            block({x,1.15f,26.39f},.153f,2.34f,.173f,oak);
            block({x,1.4f,28.14f},.153f,2.81f,.173f,oak);
        }
        m.beam(a.w({-10.8f,2.26f,26.18f}),a.w({-10.8f,2.88f,28.4f}),.152f,4.35f,slate,a.x);
        light({7.93f,.014f,20.55f});
        m.pot(a.w({-13.61f,.01f,26.03f}),1.04f);
        m.pot(a.w({15.8f,.01f,25.36f}),1.11f);
    }
    void build(){
        auto original=m.seed;auto begin=m.triangleCount();m.seed=901628;
        headrace();
        // Two yards, raised just over the irregular old bank, opening onto
        // the towpath. No extra slabs over the return to the pond.
        block({9.45f,3.97f,-11.78f},63.21f,.622f,15.56f,pave);
        block({5.49f,3.86f,10.64f},54.97f,.595f,13.2f,pave);
        for(int j=0;j<4;j++){
            block({5.5f,4.04f-.141f*j,17.44f+.388f*j},54.93f,.217f,.41f,stone);
            block({41.23f+.362f*j,4.021f-.142f*j,15.53f},.39f,.24f,3.03f,trim);
        }
        for(int j=0;j<3;j++)block({-22.19f-.422f*j,4.18f-.154f*j,-7.23f},.444f,.21f,16.7f,stone);
        block({42.46f,3.835f,7.2f},3.03f,.42f,19.49f,pave);
        for(int j=0;j<5;j++)block({42.28f,3.968f-.088f*j,16.82f+.422f*j},3.56f,.23f,.437f,trim);
        for(float x:{-17.f,-5.f,7.f,19.f,27.f}){
            block({x,4.57f,16.62f},.28f,.96f,.28f,oiled);
            block({x,4.94f,16.62f},.319f,.11f,.319f,iron);
        }
        for(float z:{-4.26f,4.28f}){
            float h=z>0?4.18f:4.29f;
            for(int j=0;j<27;j++){
                float x=-21.f+j*1.99f;
                if(fabsf(x)<6||fabsf(x+8.75f)<1.39f||(z<0&&x>4&&x<12))continue;
                pin({x,h,z},{x,h+.941f,z},.074f,iron,6);
                if(j>0&&fabsf(x-1)>6.88f&&fabsf(x-1+8.75f)>2.38f&&!(z<0&&x>4&&x<14))
                    line({x,h+.88f,z},{x-1.99f,h+.88f,z},.092f,oak);
            }
        }
        rotor();flour();groats();loading();
        for(V p:{V(6.5f,4.155f,14.28f),V(15.43f,4.155f,13.99f),V(27.67f,4.155f,14.46f),V(-20.5f,4.155f,15.3f)})
            m.treeAt(a.w(p),8.24f+.94f*sinf(p.x));
        for(V p:{V(-9.85f,4.29f,-5.74f),V(5.81f,4.15f,10.34f)})m.pot(a.w(p),1.06f);
        for(float x:{-16.f,-12.f,12.f,18.f,24.f,29.f})m.vines(a.w({x,4.08f,3.74f}),1.86f,4);
        for(V p:{V(15.87f,4.17f,4.6f),V(30.78f,4.16f,10.29f),V(-10.56f,4.29f,-4.47f)})light(p,3.02f);
        quay(cut::paperBank,true);paper();
        quay(cut::dyeBank,false);dye();
        m.seed=original;
        printf("MILL 1 wheel, 3 stamps, 1 runner, %.3f m3/s, %.3f kW shared, %.3f rpm, %zu triangles\n",
            mills::discharge(mills::opening),mills::kw(mills::opening),mills::speed(mills::opening)*60,m.triangleCount()-begin);
    }
};
