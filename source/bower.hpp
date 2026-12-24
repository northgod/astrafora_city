// A public shelter, reached from the street without crossing the home's threshold.
// +x is south, +z points back to the house. Units are metres from the play floor.
struct Bower : Care {
    Bower(Block& town):Care(town){
        site=care::Home;
        a.o=care::bowerOrigin;a.x=care::axisX(site);a.z=care::axisZ(site);
    }
    const Paint rind{0x843f27,Wood},pineBlue{0x226772,Wood},oldBlue{0x358b91,Wood},
        alder{0xe1ab62,Wood},ivory{0xffdfad,Wood},flame{0xc14937,Wood},
        cobalt{0x365d8b,Wood},wax{0xfac652,Wood},giltEdge{0xe4ad56,Gilt},
        petal{0xe08f88,Fabric},petalGold{0xffb638,Fabric},leafBud{0x547640,Leaf};
    void apron(){
        // Follow the grade on the high side. Give the downhill side real treads.
        box({0,-.496f,0},6.54f,.842f,3.64f,stoneBlue);
        for(int j=0;j<7;j++){
            float x=(j-3)*.924f;
            box({x,-.067f,0},.919f,.134f,3.57f,j==1?slab*1.09f:slab);
        }
        auto foot=[&](V q){return q+up(on(a.w(q)).y-a.o.y+.022f);};
        auto walk=[&](V p,V across,V out){
            V l=p-across,r=p+across;
            float drop=p.y-foot(p+out).y;
            printf("BOWER walk %.3f m, drop %.3f m\n",len(out),drop);
            if(drop>.154f*len(out)){
                int steps=std::max(2,int(ceilf(drop/.149f)));
                V s=out/float(steps);
                for(int j=0;j<steps;++j){
                    float h=drop*j/steps;
                    V q=p+s*float(j)-up(h);
                    V left=q-across,right=q+across;
                    quad(left,right,right+s,left+s,j%2?slab:limestone);
                    quad(left+s,right+s,right+s-up(.56f),left+s-up(.56f),stoneBlue);
                    for(V end:{left,right})quad(end,end+s,end+s-up(.69f),end-up(.69f),stoneBlue);
                    beam(left+s,right+s,.023f,limestone);
                }
                return;
            }
            for(int j=1;j<=10;j++){
                float k=j/10.f;
                V u=p+out*k-across*(1+.09f*k),v=p+out*k+across*(1+.09f*k);
                u=mix(u,foot(u),k);v=mix(v,foot(v),k);
                quad(l,r,v,u,j==4?slab*.93f:slab);
                for(int t=0;t<2;t++){
                    V s=t?l:r,e=t?u:v;
                    quad(s,e,e-up(.86f),s-up(.86f),stoneBlue);
                    beam(s,e,.032f,limestone);
                }
                l=u;r=v;
            }
        };
        walk({-3.234f,-.002f,0},along(.91f),side(-1.635f));
        walk({-2.03f,-.002f,-1.785f},side(.814f),along(-1.13f));
        for(float t:{-1.f,1.f}){
            box({.99f,-.056f,t*1.777f},4.454f,.131f,.12f,limestone);
            // Two short replacement stones along the frequently used edge.
            box({-2.107f,.001f,t*1.624f},.706f,.009f,.142f,scree);
        }
    }
    void porchStair(){
        // Turn along the retaining wall. The run stays just outside the drip line.
        const float rise=care::base[site].y-a.o.y;
        constexpr float lip=care::lip-care::bowerZ,outer=2.328f,span=lip-outer;
        constexpr float first=-1.425f,tread=.277f,last=first+8*tread,end=2.082f;
        constexpr int count=9;
        const float step=rise/count;
        const float z=(outer+lip)*.5f;
        box({-2.17f,-.353f,(1.785f+lip)*.5f},1.49f,.706f,lip-1.785f,slab);
        box({-1.323f,-.35f,2.059f},.204f,.69f,.532f,slab);
        auto postAt=[&](V q,float height){
            pin(q-up(.059f),q+up(height),.039f,malachite,6);
            pin(q+up(height-.129f),q+up(height-.096f),.048f,giltEdge,6);
        };
        for(int j=0;j<count-1;++j){
            float x=first+(j+.5f)*tread,h=(j+1)*step;
            box({x,(h-.528f)*.5f,z},tread-.001f,h+.362f,span,stoneBlue);
            box({x-.006f,h-.042f,z},tread+.012f,.084f,span+.027f,j%2?slab:limestone);
            box({x-tread*.5f,h-.023f,z},.042f,.039f,.656f,slab*.919f);
        }
        box({(last+end)*.5f,(rise-.555f)*.5f,z},end-last,rise+.377f,span,stoneBlue);
        box({(last+end)*.5f,rise-.047f,z},end-last,.094f,span,limestone);
        // Two grips let a short child use the rail without reaching overhead.
        auto joint=[&](int j){return V(first+tread*j,(j+1)*step,outer+.049f);};
        V corner(end-.044f,rise,outer+.049f);
        for(int j=0;j<count;j++)postAt(joint(j),.895f);
        for(int j=1;j<=5;j++)postAt(mix(joint(8),corner,j/5.f),.895f);
        for(int j=1;j<=4;j++)postAt(corner+along(j*.254f),.895f);
        for(float h:{.56f,.893f}){
            pin(joint(0)+up(h),joint(8)+up(h),.042f,honey);
            pin(joint(8)+up(h),corner+up(h),.042f,honey);
            pin(corner+up(h),corner+up(h)+along(1.086f),.042f,honey);
        }
        // Guard the high edge all the way to the original handrail. Only the
        // level landing opens into the porch, leaving the main ramp untouched.
        V head(care::sites[site].edge-care::bowerX,rise,lip+.064f);
        V turn(last-.043f,rise,lip+.064f);
        for(int j=1;j<=24;j++)postAt(mix(head,turn,j/24.f),.896f);
        for(float h:{.556f,.897f})pin(head+up(h),turn+up(h),.047f,honey);
        printf("BOWER porch stair %.3f m in %d rises, %.3f m tread\n",rise,count,tread);
    }
    void post(float x,float z){
        V p(x,0,z);
        box(p+up(.21f),.343f,.45f,.343f,stoneBlue);
        box(p+up(.435f),.389f,.093f,.389f,limestone);
        box(p+up(1.571f),.191f,2.236f,.191f,malachite);
        for(float h:{.512f,.659f,2.075f,2.47f}){
            box(p+up(h),.245f,.092f,.245f,pineBlue);
            box(p+up(h+.06f),.263f,.032f,.263f,giltEdge);
        }
        for(V d:{side(x>0?-1.f:1.f),along(z>0?-1.f:1.f)}){
            V q=p+up(2.109f);
            for(int j=1;j<=7;j++){
                float t=tau*j/28;
                V b=p+d*(.732f*(1-cosf(t)))+up(2.109f+.536f*sinf(t));
                beam(q,b,.091f,honey);q=b;
            }
            beam(p+up(2.235f),p+d*.591f+up(2.646f),.081f,malachite);
        }
        // Children compare their height on the sheltered face of the same post.
        if(x<0&&z<0)for(int j=0;j<9;j++){
            V q=p+V(.095f,.792f+.065f*j,-.02f);
            box(q,.011f,.013f,j%3?.079f:.139f,alder);
            if(j==4||j==7)box(q+along(.078f),.014f,.034f,.044f,j==4?flame:wax);
        }
    }
    void sailMark(V p,float s,bool turned=false){
        auto v=[&](float x,float y){return p+(turned?V(0,s*y,-s*x):V(s*x,s*y,0));};
        beam(v(0,.075f),v(0,.79f),.041f*s,alder);
        tri(v(-.039f,.158f),v(-.534f,.158f),v(-.039f,.721f),ivory);
        tri(v(.04f,.165f),v(.04f,.593f),v(.388f,.165f),flame);
        quad(v(-.54f,.111f),v(.51f,.111f),v(.323f,-.099f),v(-.361f,-.099f),wax);
        beam(v(-.532f,.118f),v(.51f,.118f),s*.039f,alder);
    }
    void canopyFrame(){
        for(float x:{-3.f,3.f})for(float z:{-1.528f,1.528f})post(x,z);
        for(float t:{-1.f,1.f}){
            box({0,2.721f,t*1.528f},6.704f,.203f,.21f,frameWood);
            box({0,2.717f,t*1.661f},6.73f,.092f,.078f,oldBlue);
            box({0,2.811f,t*1.676f},6.773f,.038f,.085f,alder);
            box({3*t,2.738f,0},.202f,.198f,3.801f,frameWood);
            beam({3*t,2.738f,0},{3*t,4.02f,0},.127f,malachite);
            for(float u:{-1.f,1.f}){
                V c(3*t,3.136f,.478f*u);
                halo(c,along(),up(),.294f,.058f,malachite,16);
                halo(c,along(),up(),.217f,.033f,honey,13);
            }
            for(int j=-5;j<=5;j++)
                beam({.642f*j,4.061f,0},{.642f*j,2.624f,2.067f*t},.112f,oak);
            V r(-3.478f,4.124f,0),end(-3.478f,2.664f,2.11f*t),run=side(6.956f);
            quad(r,r+run,end+run,end,plank);
            // Overlapping courses with an alternating end joint, not individual tiles.
            for(int j=0;j<10;j++){
                float u=j/10.f,v=u+.105f;
                V h=mix(r,end,u)+up(.022f),l=mix(r,end,v)+up(.061f);
                Paint c=j%3==1?redRoof*1.13f:redRoof;
                quad(h,l,l+run,h+run,c);
                quad(l,l-up(.051f),l+run-up(.051f),l+run,rind);
                for(float a1:{0.f,6.956f})quad(h+side(a1),l+side(a1),l+side(a1)-up(.055f),h+side(a1)-up(.027f),rind);
            }
            for(float dx:{0.f,6.956f}){
                beam(r+side(dx),end+side(dx),.181f,malachite);
                V e=side(dx+(dx>.1f?.102f:-.102f));
                beam(r+e,end+e,.043f,alder);
            }
            box({0,2.591f,t*2.108f},7.033f,.189f,.139f,malachite);
            box({0,2.583f,t*2.19f},7.056f,.045f,.054f,alder);
            pin({-3.481f,2.579f,2.236f*t},{3.441f,2.579f,2.236f*t},.069f,copper);
        }
        pin({-3.569f,4.16f,0},{3.569f,4.16f,0},.126f,rind,9);
        for(float t:{-1.f,1.f}){
            V fin(3.432f*t,4.16f,0);
            pin(fin,fin+up(.41f),.119f,malachite,6,.023f);
            pin(fin+up(.337f),fin+up(.454f),.092f,giltEdge,7,.011f);
            // Collect at the planting end, away from the foot of the ramp.
            V q(3.208f,0,t*1.591f);
            pin(q+up(.146f),q+up(2.31f),.056f,copper,7);
            pin(q+up(2.31f),{3.208f,2.574f,t*2.24f},.056f,copper,7);
            for(float h:{.27f,1.719f})pin(q+up(h),q+up(h+.068f),.069f,brass);
        }
        // The gable identifies the home. The sailboat belongs to the game.
        V tip(-.22f,3.63f,-2.338f);
        for(float t:{-1.f,1.f}){
            V end=tip+V(1.204f*t,-1.026f,0);
            tri(tip,end,tip-up(1.026f),pineBlue);
            quad(tip,end,end+along(.329f),tip+along(1.091f),redRoof);
            beam(tip-along(.052f),end-along(.052f),.127f,malachite);
            beam(tip-along(.121f),end-along(.121f),.034f,alder);
        }
        box(tip-up(1.023f),2.549f,.113f,.132f,frameWood);
        crest(tip-up(.613f)-along(.036f),.362f);
        // The lower rims are 2.24 m above the floor. Both lamps hang over furniture.
        for(float t:{-1.f,1.f})lampAt({1.202f*t,2.555f,.038f},1.51f,.59f);
    }
    void longSeat(){
        // Pull the whole bench south, clear of the passage beside the north posts.
        constexpr float x0=.439f;
        for(int j=0;j<3;j++)box({x0,.438f,.903f+j*.176f},3.761f,.085f,.168f,j==1?plank:honey);
        for(int j=-1;j<2;j++){
            float x=x0+j*1.673f;
            for(float z:{.899f,1.282f})box({x,.192f,z},.102f,.448f,.105f,oak);
            box({x,.518f,1.299f},.083f,.873f,.084f,malachite);
        }
        for(float y:{.711f,.921f})box({x0,y,1.317f},3.73f,.144f,.076f,malachite);
        box({x0,1.015f,1.317f},3.86f,.071f,.135f,honey);
        // The swapped end and a butterfly key meet on one board.
        box({x0-1.584f,.481f,1.077f},.563f,.012f,.164f,alder);
        for(float t:{-1.f,1.f}){
            V c(x0-1.304f,.489f,1.08f);
            tri(c,c+V(t*.079f,0,-.037f),c+V(t*.079f,0,.037f),frameWood);
        }
        box({x0+1.298f,.536f,1.069f},.641f,.111f,.486f,rose);
        for(int i=-1;i<=1;i++)box({x0+1.298f+.166f*i,.594f,1.069f},.036f,.01f,.486f,milk);
    }
    void stoolAt(V q,Paint c){
        for(int j=0;j<3;j++){
            V d=disk(tau*j/3);
            pin(q+d*.184f-up(.042f),q+d*.131f+up(.296f),.027f,oak,6,.036f);
        }
        pin(q+up(.251f),q+up(.316f),.214f,c,10);
        pin(q+up(.314f),q+up(.329f),.211f,alder,10);
    }
    void playTable(){
        for(float s:{-1.f,1.f}){
            for(float t:{-1.f,1.f}){
                V p(1.079f*s,0,.323f*t);
                box(p+up(.276f),.089f,.589f,.091f,malachite);
                beam(p+up(.305f),p+V(-.261f*s,.553f,0),.063f,honey);
            }
            box({0,.52f,.322f*s},2.141f,.108f,.079f,plank);
            box({0,.641f,.509f*s},2.712f,.103f,.052f,honey);
        }
        for(int i=-2;i<=2;i++)box({0,.627f,.193f*i},2.689f,.104f,.19f,i==1?honey:alder);
        // A fresh strip let into the lip; the hand-polished part is shorter.
        box({-.736f,.639f,-.512f},.665f,.106f,.058f,plank);
        box({-.737f,.695f,-.514f},.408f,.008f,.047f,alder);
        for(float t:{-1.f,1.f})box({1.321f*t,.633f,0},.085f,.114f,.974f,plank);
        stoolAt({-.39f,0,-.953f},pineBlue);
        stoolAt({.65f,0,-1.241f},flame);
    }
    // Cut-offs from the carpenter: slabs, two triangular prisms and real
    // through openings under the arches. A child can move either half.
    void blockHouse(V p,float w,float h,Paint paint,Paint tile){
        float d=w*.54f;
        box(p+up(h*.5f),w,h,d*2,paint);
        for(float s:{-1.f,1.f}){
            V r=p+up(h+w*.479f);
            tri(r+along(s*d),p+V(-w*.5f,h,s*d),p+V(w*.5f,h,s*d),tile);
            V l=p+V(s*w*.5f,h,0);
            quad(r-along(d),r+along(d),l+along(d),l-along(d),tile);
            box(l+up(.002f),.014f,.014f,2*d+.018f,tile);
            for(float u:{-.226f,.226f}){
                V window=p+V(w*u,h*.651f,d*s);
                box(window,w*.18f,h*.23f,.006f,ink);
                box(window-up(h*.133f),w*.246f,.006f,.012f,ivory);
            }
        }
        box(p+V(0,h*.19f,-d),w*.241f,h*.379f,.007f,rind);
        if(h>.128f){
            V vent=p+V(w*.29f,h+w*.323f,.163f*w);
            box(vent,.027f,w*.496f,.027f,ivory);
            box(vent+up(w*.231f),.034f,.012f,.034f,rind);
        }
    }
    void skiff(V p,float s,bool turned=false){
        pin(p+up(.006f*s),p+up(.033f*s),.067f*s,rind,7,.091f*s);
        sailMark(p+up(.05f*s),.167f*s,turned);
    }
    void blocks(){
        const V b(0,.698f,0);
        shiftAt(care::Lessons,[&]{
            // River, two banks and the route of the boat, painted on a single board.
            box(b-up(.013f),2.148f,.024f,.892f,ivory);
            for(int i=-6;i<6;i++){
                auto bank=[&](float k){return b+V(k*.178f,.002f,.046f*sinf(.92f*k)-.06f);};
                V p=bank(float(i)),q=bank(float(i+1));
                quad(p-along(.144f),q-along(.144f),q+along(.144f),p+along(.144f),oldBlue);
                for(float t:{-1.f,1.f})beam(p+along(.142f*t),q+along(.142f*t),.009f,pineBlue);
            }
            for(int i=0;i<6;i++){
                V p=b+V(-.914f+i*.345f,0,.274f+.034f*cosf(i*4.13f));
                if(i==2){
                    box(p+up(.154f),.163f,.307f,.17f,ivory);
                    for(float v:{.046f,.211f,.319f})box(p+up(v),.192f,.022f,.192f,honey);
                    pin(p+up(.33f),p+up(.53f),.158f,cobalt,4,.014f);
                    for(float t:{-1.f,1.f}){
                        V face=p+V(0,.263f,.088f*t);
                        pin(face,face+along(.01f*t),.047f,ink,12);
                        pin(face+along(.011f*t),face+along(.014f*t),.037f,milk,12);
                        V hub=face+along(.016f*t);
                        for(int k=0;k<12;k++){
                            float u=k*tau/12;
                            V tick=side(cosf(u))+up(sinf(u));
                            beam(hub+tick*.03f,hub+tick*.036f,.0032f,alder);
                        }
                        beam(hub,hub+up(.028f),.004f,ink);
                        beam(hub,hub+V(t*.017f,.01f,0),.006f,ink);
                    }
                    pin(p+up(.53f),p+up(.584f),.018f,wax,6,.004f);
                }else blockHouse(p,.147f+.018f*(i%3),.105f+.036f*(i%4),i%2?wax:milk,i%3?flame:pineBlue);
            }
            for(int i=0;i<3;i++)blockHouse(b+V(.554f+.199f*i,0,-.334f),.148f,
                                             .081f+i*.029f,i==1?ivory:flame,i==1?malachite:cobalt);
            for(float x:{-.714f,-.41f,.315f,.626f}){
                V q=b+V(x,0,.243f);
                pin(q,q+up(.08f),.016f,plank);
                pin(q+up(.047f),q+up(.168f),.054f,malachite,7,.007f);
            }
        });
        auto archHalf=[&](V p,float t){
            box(p+up(.055f),.125f,.109f,.057f,flame);
            for(int k=0;k<5;k++){
                float u=k*tau/20,v=(k+1)*tau/20;
                V r=p+V(0,.089f+.137f*sinf(u),t*.179f*(1-cosf(u)));
                V q=p+V(0,.089f+.137f*sinf(v),t*.179f*(1-cosf(v)));
                for(float s:{-1.f,1.f}){
                    V off=side(.064f*s);
                    quad(r+off,q+off,q+off+up(.034f),r+off+up(.034f),flame);
                }
                quad(r-side(.064f),q-side(.064f),q+side(.064f),r+side(.064f),rind);
                quad(r-side(.064f)+up(.034f),q-side(.064f)+up(.034f),q+side(.064f)+up(.034f),r+side(.064f)+up(.034f),wax);
            }
        };
        shiftAt(care::Lessons,[&]{archHalf(b+V(.045f,0,.119f),-1);});
        shiftAt(care::Regular,[&]{
            archHalf(b+V(-.835f,0,-.409f),1);
            skiff(b+V(-.242f,.003f,-.111f),1.09f);
            box(b+V(-.469f,.052f,-.341f),.121f,.102f,.107f,cobalt);
        });
        shiftAt(care::Relief,[&]{
            archHalf(b+V(.045f,0,-.239f),1);
            skiff(b+V(.65f,.003f,-.061f),1.09f);
            box(b+V(-.469f,.052f,-.341f),.121f,.102f,.107f,cobalt);
            box(b+V(-.469f,.143f,-.341f),.1f,.08f,.099f,wax);
        });
    }
    void nook(){
        // The south shelf doubles as a back for the seat. Leave a low retrieval
        // shelf on the end the youngest child can reach.
        V p(2.792f,0,.084f);
        box(p+V(.192f,.737f,0),.077f,1.459f,2.566f,frameWood);
        for(float z:{-1.247f,-.409f,.409f,1.247f})
            box(p+V(0,.737f,z),.454f,1.474f,.076f,pineBlue);
        for(float y:{.136f,.57f,1.016f,1.491f}){
            box(p+up(y),.526f,.064f,2.661f,honey);
            box(p+V(-.271f,y,0),.026f,.074f,2.682f,alder);
        }
        for(int j=0;j<3;j++)for(int k=0;k<3;k++){
            float x=.168f+.436f*j;
            V b=p+V(-.041f,x,(k-1)*.829f);
            if(!j&&k==1){
                shiftAt(care::Evening,[&](){
                    chest(b,.378f,.143f,.6f);
                    skiff(b+V(-.084f,.163f,0),.977f,true);
                });
            }else if((k+j)%2==0){
                Paint cloth[]={rose,mint,milk,strawGold,cobalt};
                for(int i=0;i<4;i++)
                    box(b+up(.031f+.062f*i),.36f+.024f*(i%2),.059f,.58f-.031f*(i%3),cloth[(i+k+j)%5]);
            }else{
                for(int i=0;i<7;i++){
                    float h=.214f+.034f*((i+2*k)%4);
                    V c=b+V(-.027f,h/2,.082f*(i-3));
                    Paint cover[]={berry,malachite,wax,mulberry,skyBlue};
                    box(c,.264f,h,.077f,cover[(i+j+k)%5]);
                    for(float s:{-1.f,1.f})box(c+V(-.136f,h*.288f*s,0),.012f,.014f,.078f,alder);
                }
            }
        }
        // An unfolded shawl with its darn, a cup and a spool face the game.
        V c(1.937f,0,.081f);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
            box(c+V(.292f*s,.347f,t*.33f),.061f,.728f,.061f,frameWood);
        box(c+up(.733f),.754f,.081f,.849f,plank);
        shiftAt(care::Lessons,[&]{
            V q=c+up(.78f);
            box(q-along(.197f),.426f,.016f,.476f,mint);
            box(q+V(0,-.136f,-.423f),.426f,.29f,.014f,mint);
            patch(q+V(-.046f,-.148f,-.436f),rose,.859f);
            V roll=q+V(.153f,0,.121f);
            pin(roll,roll+up(.119f),.034f,alder,9);
            pin(roll+up(.018f),roll+up(.096f),.048f,rose,9);
            V cup=q+V(-.187f,0,.253f);
            pin(cup,cup+up(.014f),.105f,milk,12);
            pin(cup+up(.014f),cup+up(.119f),.046f,ivory,12,.072f);
            pin(cup+up(.119f),cup+up(.121f),.061f,rind,12);
            halo(cup+V(.069f,.063f,0),side(),up(),.037f,.014f,ivory,9);
        });
    }
    void planter(float z){
        V c(3.526f,0,z);
        c.y=on(a.w(c)).y-a.o.y;
        pin(c-up(.087f),c+up(.47f),.264f,rust,10,.395f);
        pin(c+up(.427f),c+up(.526f),.424f,rind,10);
        pin(c+up(.493f),c+up(.533f),.373f,tar,10);
        m.leaves(a.w(c+up(.579f)),{.53f,.214f,.484f},36,5);
        for(int j=0;j<10;j++){
            V b=c+disk(j*2.417f)*(.154f+.084f*(j%3))+up(.611f+.067f*(j%4));
            pin(b-up(.25f),b,.013f,leafBud,4);
            V d=disk(j*2.44f);
            for(int k=0;k<5;k++){
                float a1=tau*k*.2f;
                V dir=up(cosf(a1))+d*sinf(a1);
                V q=b+dir*.041f;
                tri(b,q+dir*.037f+rightOf(d)*.024f,q+dir*.044f-rightOf(d)*.032f,j%2?petal:milk);
            }
            pin(b-up(.015f),b+up(.029f),.026f,petalGold,5);
        }
    }
    void build(){
        auto seed=m.seed;auto start=m.tris.size();m.seed=73601;
        apron();porchStair();canopyFrame();longSeat();playTable();blocks();
        nook();planter(-1.471f);planter(1.471f);
        m.seed=seed;
        printf("BOWER shelter and play court %zu triangles, floor %.3f, local rise %.3f m\n",
               m.tris.size()-start,a.o.y,a.o.y-on(a.o).y);
    }
};
