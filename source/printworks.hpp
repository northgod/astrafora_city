// The type room, press and bindery stand on one dry plinth. Local y=0
// follows the planked floor throughout, even where the lane falls away.
struct PrintWorks : LetterCourt {
    PrintWorks(Block& town):LetterCourt(town){}
    static constexpr float bay=7.6f,back=10.4f;
    const Paint lapis{0x163856,Wood}, ochreLime{0xedb970,Wall},
        duckEgg{0x83b5a7,Wall}, pitch{0x29212a}, ruskin{0xb54b2f,Brick},
        vellum{0xffefcf}, cord{0xe6c184,Fabric}, typeGrey{0x53545c,Metal};

    template<class F>void shift(int part,F draw,int tag=imprint::dayTag){
        if(m.staticExport){if(tag==imprint::dayTag&&imprint::visible(part,9))draw();}
        else show(part,draw,tag);
    }
    void worker(V p,V f,int cloth,meridian::noon::Activity act,int part=imprint::Open){
        if(m.staticExport)return;
        V pos=a.w(p),dir=a.x*f.x+a.z*f.z;
        meridian::noon::Resident person{meridian::local(pos),{dot(dir,E),0,dot(dir,N)},1.69f,cloth,act,-1};
        shift(part,[&]{meridian::Close<Block>{m}.person(person,true);},imprint::peopleTag);
        m.hands.back().hub=pos;
    }
    // The pages of the sign turn up like a pair of wings. The maker's
    // mark, a single eight-pointed star, recurs on the first cloth covers.
    void star(V p,float r,Paint c){
        auto ray=[&](int j){
            float t=j*tau/16,rad=r*(j%2?.268f:j%4?.621f:1);
            return p+side(cosf(t)*rad)+up(sinf(t)*rad);
        };
        for(int i=0;i<16;i++)tri(p,ray(i),ray(i+1),c);
    }
    void badge(V p,float r){
        pin(p,p-along(.134f),r,lapis,32);
        p=p-along(.154f);
        ring(p,r*.964f,r*.073f,brass,32);ring(p,r*.86f,r*.019f,gold,32);
        auto q=[&](float x,float y){return p+side(x*r)+up(y*r);};
        star(q(0,.37f),r*.362f,gold);
        for(float s:{-1.f,1.f}){
            V root=q(0,-.047f),bottom=q(0,-.55f);
            V edge=q(.691f*s,.228f);
            quad(root,q(.333f*s,.148f),q(.333f*s,-.338f),bottom,vellum);
            quad(q(.333f*s,.148f),edge,edge-up(.486f*r),q(.333f*s,-.338f),paper*.87f);
            beam(bottom-up(.069f*r),q(.723f*s,-.34f),r*.046f,gold);
            beam(edge-up(.048f*r),q(.407f*s,.36f),r*.034f,gold);
            star(q(s*.416f,.48f),.083f*r,parchment);
        }
    }
    // Deep reveals, real clear openings above the benches, no solid wall
    // behind the panes. Vertical bars are wider at the meeting stiles.
    enum Grille { Outline=1,Transoms=2,Muntins=4,CompleteGrid=7 };
    void daylight(V p,V u,float width,float ht,int n,int parts=CompleteGrid){
        V l=p-u*(width*.5f),r=p+u*(width*.5f);
        if(parts&Outline)clearPane(l,r,r+up(ht),l+up(ht));
        for(int i=0;i<=n;i++){
            if(!(parts&(i==0||i==n||i%3==0?Outline:Muntins)))continue;
            V b=mix(l,r,float(i)/n);
            beam(b,b+up(ht),i%3==0?.104f:.041f,i%3==0?pine:honey);
        }
        for(float y:{0.f,.37f,.738f,1.f})
            if(parts&(y==0||y==1?Outline:Transoms))
                beam(l+up(ht*y),r+up(ht*y),y==0||y==1?.14f:.062f,pine);
    }
    void gable(int k){
        float x=bay*k,e=k?7.62f:9.36f,rise=k?4.32f:5.25f;
        Paint face=k<0?ochreLime:k>0?duckEgg:ruskin,trim=k?fir:lapis;
        Paint roof=k?redRoof:slateBlue;
        box({x,(e+4.36f)*.5f,5.14f},bay,e-4.36f,10.84f,face);
        box({x,4.295f,5.132f},bay,.24f,10.971f,frameWood);
        for(float s:{-1.f,1.f}){
            float d=s<0?-.383f:10.559f;
            V g(x,e,d);
            tri(g-side(3.8f),g+side(3.8f),g+up(rise),face);
            box(g,7.66f,.211f,.423f,wash);
            for(float h:{-1.f,1.f}){
                V top=g+along(s*.246f)+up(rise+.28f);
                V tip=g+side(h*3.871f)+along(s*.246f);
                beam(top,tip,.234f,trim);
                beam(tip-up(.052f),tip+V(0,.211f,-s*.81f),.133f,frameWood);
            }
            V peak(x,e+rise+.211f,5.1f);
            m.beam(a.w(peak),a.w(V(x+s*3.834f,e+.023f,5.1f)),.214f,11.58f,roof,a.z);
            V pipe(x+s*3.71f,e-.025f,-.599f);
            pin(pipe,pipe+along(11.52f),.126f,copper,8);
            box({x+3.645f*s,(e+4.48f)/2,-.467f},.22f,e-4.48f,.296f,trim);
            if(k){
                box({x+s*1.907f,e-1.666f,-.462f},.159f,3.23f,.182f,trim);
                beam({x+s*3.546f,4.67f,-.475f},{x+s*2.f,e-.164f,-.475f},.174f,trim);
            }else{
                for(int i=0;i<3;i++){
                    float y=e+1.072f+i*1.568f;
                    V step(x+s*(3.267f-i*1.092f),y,-.483f);
                    box(step-up(.883f),1.113f,1.999f,.692f,ruskin);
                    box(step+up(.125f),1.229f,.206f,.814f,wash);
                }
            }
        }
        box({x,e+rise+.327f,5.11f},.29f,.159f,11.719f,roof*.75f);
        if(k){
            for(int j=-1;j<=1;j++)sash({x+j*2.105f,6.063f,-.463f},1.255f,1.917f,trim,false);
            sash({x,e+1.327f,-.47f},1.012f,1.574f,trim,true);
            garden({x,4.973f,-.968f},1.93f);
            if(k<0)chimney({x+1.982f,e,7.826f},4.023f,false);
        }else{
            for(int j=-1;j<=1;j++){
                sash({x+j*2.08f,6.947f,-.46f},1.374f,2.842f,trim,false);
                box({x+j*2.08f,8.517f,-.546f},1.614f,.156f,.389f,wash);
            }
            badge({x,11.193f,-.877f},1.829f);
            V fin(x,14.37f,-.229f);
            pin(fin,fin+up(1.76f),.054f,bronze,8);
            star(fin+V(0,1.51f,-.075f),.538f,gold);
        }
    }
    void frame(){
        // Between the inside posts are two uninterrupted cross aisles.
        box({0,-1.024f,4.04f},22.8f,1.888f,12.96f,a.old);
        box({0,-.068f,4.04f},22.81f,.136f,12.96f,plank);
        // Boards worn across the grain by the repeated trip from type to
        // paper, avoiding the ends of the runners and the rear trestles.
        for(float z:{1.622f,imprint::rearAisle})for(int j=-3;j<=3;j++){
            float t=z+.214f*j;
            for(int i=-2;i<=2;i++){
                float x=i*3.82f+.317f*(j%3);
                Paint finish=abs(j)<2?Paint(0xab754c,Wood):Paint(0x926043,Wood);
                box({x,.001f,t},3.811f,.008f,.21f,(j==1&&i==-1)?honey:finish*(.955f+.028f*((i+j+5)%4)));
            }
        }
        for(int k=-1;k<=1;k++){
            float x=k*bay;
            gable(k);
            box({x,.482f,back},bay,.964f,.36f,rust);
            daylight({x,1.008f,back},side(),6.814f,3.076f,12);
            box({x,3.64f,.003f},bay,1.15f,.36f,k==0?ruskin:plaster);
            box({x,3.074f,-.098f},bay,.209f,.59f,oak);
            for(float s:{-1.f,1.f}){
                box({x+s*3.602f,2.066f,back},.413f,4.132f,.37f,brick);
                box({x+s*3.103f,1.497f,.017f},1.391f,2.994f,.433f,k?brick:ruskin);
                V p(x+s*2.4f,0,-.159f);
                box(p+up(1.498f),.182f,3.005f,.33f,pine);
                box(p+up(.283f),.317f,.566f,.451f,wash);
                beam(p+up(2.407f),p+V(-s*.61f,3.041f,0),.127f,oak);
                // A pair of folding doors, stacked against the jambs by day.
                shift(imprint::Open,[&]{
                    V t=p+side(s*.414f)-along(.198f)+up(1.457f);
                    box(t,.709f,2.84f,.211f,k?fir:lapis);
                    for(float y:{-.94f,.94f})box(t+V(0,y,-.132f),.738f,.105f,.088f,iron);
                });
                shift(imprint::Boards,[&]{
                    V t(x+s*1.163f,1.486f,.012f);
                    box(t,2.31f,2.944f,.172f,k?fir:lapis);
                    if(s<0)box({x,1.486f,-.173f},.104f,2.944f,.248f,k?fir:lapis);
                    for(float y:{-1.24f,0.f,1.24f})box(t+V(0,y,-.114f),2.323f,.137f,.073f,oak);
                    for(int j=-1;j<=1;j++)box(t+V(j*.721f,0,-.09f),.084f,2.927f,.114f,pine);
                    ring(t+V(-s*.91f,-.217f,-.19f),.088f,.024f,brass,10);
                });
            }
            // Canopy over the cart and handover benches.
            m.beam(a.w({x,4.682f,-.244f}),a.w({x,3.516f,-2.744f}),.174f,bay,verdigris,a.x);
            box({x,3.473f,-2.675f},bay,.252f,.237f,lapis);
            box({x,3.57f,-2.809f},bay,.055f,.075f,brass);
            lampAt({x,2.771f,-1.994f},1.084f,.816f);
            for(float z:{2.34f,5.278f,8.16f})
                box({x,4.038f,z},bay,.301f,.25f,oak);
            for(float z:{2.34f,8.16f})lampAt({x-1.456f,2.797f,z},1.245f,1.28f);
        }
        for(float x:{-11.18f,-3.8f,3.8f,11.18f}){
            for(float z:{-2.194f,.044f,5.278f,10.218f}){
                float h=z<0?3.556f:4.154f;
                V p(x,0,z);
                box(p+up(h*.5f),.267f,h,.292f,oak);
                box(p+up(.269f),.437f,.538f,.442f,grey);
                box(p+up(h-.234f),.414f,.212f,.42f,brass);
                for(float s:{-1.f,1.f})if(fabsf(x+s)<11.41f)
                    beam(p+up(h-.979f),p+V(s*.919f,h-.11f,0),.153f,oak);
            }
            box({x,3.965f,5.154f},.236f,.359f,10.491f,frameWood);
            if(fabsf(x)<10){
                box({x,5.111f,5.144f},.352f,1.849f,10.74f,brick);
                pin({x,1.3f,-.558f},{x,7.647f,-.558f},.066f,copper,8);
                pin({x,1.3f,-.558f},{x,.646f,-.776f},.066f,copper,8);
                pin({x,.646f,-.776f},{x,-.301f,-.776f},.069f,copper,8);
                for(float y:{.22f,1.55f,3.05f,5.45f,7.34f})
                    pin({x,y,-.558f},{x,y+.064f,-.558f},.093f,bronze,8);
            }
        }
        for(float s:{-1.f,1.f}){
            float x=s*11.27f;
            box({x,.533f,5.17f},.269f,1.066f,10.612f,rust);
            box({x,3.969f,5.17f},.269f,.421f,10.61f,brick);
            for(float z:{2.62f,7.822f})
                daylight({x,1.075f,z},along(),5.144f,2.712f,9);
            for(float z:{.232f,5.245f,10.16f})box({x,2.08f,z},.294f,4.16f,.391f,brick);
            box({s*11.243f,.466f,-1.112f},.191f,.932f,2.211f,pine);
        }
    }
    void landing(){
        // Interpolate across the slope and along it. Both wheel tracks run
        // out onto the original cobbles, not onto a level plane in mid-air.
        using namespace imprint;
        for(int i=0;i<12;i++){
            auto pt=[&](float x,int j){
                float z=toe+(lip-toe)*j/12;
                V q=imprint::approach(x,z);
                return V(x,q.y-a.o.y,z);
            };
            V l=pt(-half,i),r=pt(half,i),p=pt(-half,i+1),q=pt(half,i+1);
            quad(l,p,q,r,scree);
            for(float s:{-1.f,1.f}){
                V h=s<0?l:r,g=s<0?p:q;
                quad(h,g,g-up(.947f),h-up(.947f),grey);
                beam(h+up(.018f),g+up(.018f),.113f,a.old);
                V u=pt(s*.731f,i)+up(.008f),v=pt(s*.731f,i+1)+up(.008f);
                quad(u-side(.069f),v-side(.069f),v+side(.069f),u+side(.069f),mortar);
            }
        }
        for(float s:{-1.f,1.f}){
            for(int i=0;i<6;i++){
                V f(s*(1.958f+i*1.801f),0,-2.26f);
                box(f+up(.459f),.139f,.918f,.145f,ivy);
                box(f+up(.946f),.181f,.084f,.188f,brass);
                if(i){
                    for(float y:{.338f,.87f})box(f+V(-s*.902f,y,0),1.81f,.102f,.122f,pine);
                }
            }
            garden({s*2.857f,.274f,-2.609f},1.735f);
            garden({s*9.174f,.274f,-2.609f},1.735f);
            for(float x:{2.857f,9.174f})for(float k:{-.51f,.51f})
                beam({s*x+k,.244f,-2.772f},{s*x+k,-.117f,-2.291f},.083f,iron);
        }
        shift(Delivery,[&]{
            V c=contact(-4.294f,-4.561f);
            handcart(c,4);
            for(int j=0;j<2;j++)packet(c+V(0,1.306f,j?.581f:-.417f),.88f,.629f,.234f,linenBlue);
        });
        // The receiving table and the outgoing parcels are on opposite sides.
        tableTop({-7.56f,0,-1.19f},3.24f,.79f,.854f);
        tableTop({7.56f,0,-1.19f},3.24f,.79f,.854f);
        shift(Open,[&]{
            for(int j=-1;j<=1;j++)
                packet({-7.56f+j*.938f,.854f,-1.185f},.843f,.596f,.133f+.032f*(j+1),linenBlue);
            inkstand({6.264f,.854f,-1.114f});
            page({6.812f,.86f,-1.235f},.392f,.51f);
        });
        shift(Bind,[&]{
            for(int i=0;i<3;i++){
                V p(7.356f+i*.643f,.854f,-1.19f);
                for(int j=0;j<=i%2;j++)packet(p+up(j*.189f),.54f,.424f,.18f,i==0?wine:felt);
            }
        });
        worker(contact(-3.065f,-4.124f),-side(),33,meridian::noon::Cradle,Delivery);
    }
    void tableTop(V p,float w,float d,float y){
        box(p+up(y-.058f),w,.116f,d,plank);
        box(p+up(y-.144f),w-.14f,.084f,d-.108f,honey);
        for(float s:{-1.f,1.f}){
            V q=p+side((w*.5f-.127f)*s);
            for(float k:{-1.f,1.f})
                box(q+V(0,(y-.12f)/2,k*(d*.5f-.106f)),.124f,y-.12f,.124f,frameWood);
            box(q+up(.204f),.107f,.134f,d-.098f,oak);
        }
        box(p+up(.241f),w-.19f,.093f,.095f,honey);
    }
    void packet(V p,float w,float d,float h,Paint color){
        box(p+up(h*.5f),w,h,d,parchment);
        for(int j=1;j<5;j++)
            box(p+up(h*j*.2f),w+.007f,.007f,d+.009f,j==3?paper:cord);
        for(float s:{-1.f,1.f})box(p+V(w*.341f*s,h*.5f,0),.024f,h+.012f,d+.025f,color);
        box(p+up(h*.5f),w+.017f,h+.015f,.021f,twine);
        box(p+V(-w*.163f,h+.014f,-d*.14f),w*.217f,.009f,d*.33f,paper);
        pin(p+V(-w*.163f,h+.02f,-d*.144f),p+V(-w*.163f,h+.028f,-d*.144f),.029f,sealing,8);
    }
    // The same plate can be recognised in a proof, on the drying line
    // and at the end of the sewing bench. Axes follow the sheet's reader.
    void plate(V p,V u,V v,int slot=loom::Sketch){
        // From the delivery side the viewer's right points along -X.
        float l=loom::pack(.994f,.006f),r=loom::pack(.006f,.006f);
        float b=loom::pack(.006f,.994f),q=loom::pack(.994f,.994f);
        tri(p-u+v,p+u+v,p+u-v,loom::encode(slot,{l,r,b}));
        tri(p-u+v,p+u-v,p-u-v,loom::encode(slot,{l,b,q}));
    }
    void bodyText(V p,V u,V v,int lines){
        // Flat, grouped strokes of type. Vary the spaces and run out the
        // last line of a paragraph. No raised bars or invented body copy.
        auto strike=[&](float x,float y,float w,float h,Paint dye){
            V b=p-u*x+v*y,du=-u*w,dv=v*h;
            quad(b,b+du,b+du+dv,b+dv,dye);
        };
        const Paint sepia(0x54362c),faded(0x896752),red(0x913021);
        strike(-.729f,.755f,1.458f,.012f,red);strike(-.36f,.805f,.72f,.031f,sepia);
        for(int i=0;i<lines;i++){
            float y=.643f-i*1.403f/(lines-1),x=i%6==0?-.59f:-.853f;
            float end=i%6==5?.158f:.82f;
            for(int k=0;x<end-.063f;k++){
                float w=fminf(end-x,.084f+.039f*((7*k+3*i)%5));
                strike(x,y,w,.018f,k==0&&i%6==0?red:(k%3?sepia:faded));
                strike(x+.013f,y+.017f,w*.46f,.011f,faded);
                x+=w+.041f;
            }
        }
        strike(-.122f,-.839f,.244f,.014f,red);
    }
    void compose(){
        tableTop({-7.48f,0,5.238f},5.794f,1.379f,.917f);
        // Two tilted type cases; larger bins for common sorts. A matt
        // inset groups the tiny sorts rather than modelling an alphabet.
        for(float x:{-9.394f,-5.564f}){
            V b(x,.963f,4.94f),v(0,.591f,.802f),n(0,.802f,-.591f);
            m.beam(a.w(b),a.w(b+v),.09f,1.722f,oak,a.x);
            for(float s:{-1.f,1.f})beam(b+v+side(.68f*s),{x+.68f*s,.915f,5.697f},.085f,plank);
            b=b+n*.051f;
            for(int j=0;j<=5;j++){
                V r=b+v*(.2f*j);
                beam(r-side(.854f),r+side(.854f),.046f,honey);
                if(j==5)break;
                int count=j==0?5:j<3?7:10;
                float span=1.69f/count;
                for(int i=0;i<=count;i++){
                    V l=r+side(-.845f+i*span);
                    beam(l,l+v*.2f,.031f,honey);
                    if(i==count||(i+2*j)%13==4)continue;
                    V c=l+v*.047f+side(span*.5f)-n*.008f;
                    m.beam(a.w(c),a.w(c+v*.111f),.032f,span-.047f,typeGrey,a.x);
                    for(int a=0;a<3;a++){
                        V t=c+n*.019f+side((a-1)*span*.177f);
                        beam(t,t+v*(.057f+.023f*((i+j+a)%3)),.009f,pewter);
                    }
                }
            }
            for(int j=0;j<4;j++){
                V d(x,.416f+j*.12f,5.43f);
                box(d,1.667f,.107f,1.08f,j%2?oak:plank);
                for(float s:{-1.f,1.f})box(d+side(s*.543f)-along(.563f),.136f,.04f,.061f,brass);
            }
        }
        V proof(-7.864f,.923f,5.048f);
        box(proof,.701f,.012f,.467f,paper);
        plate(proof+V(.172f,.01f,0),side(.154f),along(.214f));
        bodyText(proof+V(-.176f,.012f,0),side(.155f),along(.218f),16);
        V mark=proof+V(-.195f,.016f,.04f);
        halo(mark,side(1.826f),along(),.024f,.0034f,sealing);
        beam(mark-side(.044f),mark+V(-.143f,0,.068f),.0039f,sealing);
        inkstand({-7.155f,.917f,5.349f});
        V stick(-6.917f,.933f,4.828f);
        box(stick,.646f,.032f,.178f,lead);
        for(float s:{-1.f,1.f})box(stick+along(s*.084f)+up(.029f),.65f,.053f,.015f,brass);
        for(int j=0;j<11;j++)box(stick+V(-.276f+.034f*j,.041f,0),.029f,.055f,.139f,pewter);
        worker({-9.483f,0,3.967f},along(),25,meridian::noon::Read);
    }
    void screw(V p,float r,float h,int turns){
        pin(p,p+up(h),r*.836f,umber,14);
        V last=p+side(r*.891f);
        for(int j=1;j<=turns*10;j++){
            float t=j*tau/10;
            V q=p+V(r*.891f*cosf(t),h*j/(turns*10),r*.891f*sinf(t));
            beam(last,q,r*.246f,honey);last=q;
        }
    }
    void press(){
        V o(0,0,5.278f);
        // Cheeks wedged into the tie beam, iron shoes and stone bed.
        for(float s:{-1.f,1.f}){
            V p=o+side(s*.945f);
            box(p+up(.109f),.433f,.218f,2.415f,frameWood);
            box(p+up(2.043f),.361f,3.719f,.512f,oak);
            for(float h:{.288f,1.21f,2.598f,3.434f}){
                V q=p+up(h);
                box(q,.392f,.102f,.542f,lead);
                for(float d:{-.124f,.124f})pin(q+V(d,0,-.257f),q+V(d,0,-.299f),.033f,brass,6);
            }
            for(float d:{-1.f,1.f})beam(p+up(.931f),p+V(0,.146f,d*1.014f),.138f,oak);
            beam(p+up(3.226f),p+V(s*.918f,3.936f,0),.176f,plank);
            box(o+V(s*.502f,.765f,-.72f),.152f,.207f,3.255f,frameWood);
            box(o+V(s*.502f,.882f,-.72f),.118f,.034f,3.267f,brass);
            box(o+V(s*.506f,.39f,-2.161f),.148f,.78f,.172f,oak);
        }
        box(o+up(.54f),2.214f,.212f,.42f,oak);
        box(o+up(3.039f),2.327f,.598f,.58f,frameWood);
        box(o+up(3.344f),2.454f,.116f,.684f,honey);
        box(o+up(2.723f),2.444f,.116f,.621f,honey);
        badge(o+V(0,3.027f,-.311f),.277f);
        screw(o+up(1.881f),.177f,.836f,7);
        screw(o+up(3.391f),.171f,.391f,3);
        pin(o+up(1.592f),o+up(1.944f),.231f,lead,12);
        for(float y:{1.608f,1.921f,2.597f,3.393f})
            pin(o+up(y),o+up(y+.067f),.247f,brass,14);
        box(o+up(1.462f),1.212f,.236f,.931f,oak);
        box(o+up(1.323f),1.249f,.06f,.968f,lead);
        for(float s:{-1.f,1.f})box(o+V(s*.444f,1.608f,0),.071f,.097f,.953f,bronze);
        // The bar passes in front of the right cheek; its handle clears
        // both the ink block and a printer standing at the bed.
        V hub=o+up(1.759f),handle=hub+V(1.413f,-.171f,-1.033f);
        pin(hub,handle,.067f,lead,10,.046f);
        pin(handle,handle+V(.396f,-.064f,-.263f),.089f,honey,10,.061f);
        pin(handle,handle+V(.067f,-.012f,-.041f),.093f,brass,10);
        V bed=o+V(0,.944f,-1.396f);
        box(bed,1.408f,.099f,1.285f,oak);
        box(bed+up(.115f),1.202f,.132f,.933f,a.cut);
        box(bed+up(.192f),1.038f,.038f,.785f,lead);
        for(float s:{-1.f,1.f}){
            box(bed+V(s*.493f,.245f,0),.036f,.069f,.787f,bronze);
            box(bed+V(0,.245f,s*.372f),.976f,.069f,.039f,bronze);
        }
        for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){
            V forme=bed+V(i*.236f,.219f,j*.174f);
            box(forme,.411f,.046f,.311f,typeGrey);
            for(int k=0;k<8;k++)box(forme+V(0,.031f,.035f*(k-3.5f)),k==7?.225f:.373f,.025f,.026f,pitch);
        }
        // Raised tympan, hinged to the left edge of the carriage.
        V hingeAt=bed+V(-.674f,.113f,0),u(-.35f,.93675f,0);
        V top=hingeAt+u*1.284f;
        for(float s:{-1.f,1.f}){
            beam(hingeAt+along(s*.527f),top+along(s*.527f),.066f,honey);
            pin(hingeAt+along(s*.339f),hingeAt+along(s*.51f),.044f,lead,8);
        }
        for(V p:{hingeAt,top})beam(p-along(.527f),p+along(.527f),.065f,oak);
        quad(hingeAt-along(.519f),top-along(.519f),top+along(.519f),hingeAt+along(.519f),sail);
        for(float s:{-1.f,1.f})pin(hingeAt+u*.199f+along(s*.466f),hingeAt+u*1.21f+along(s*.466f),.009f,twine,4);
        // Windlass and the retracting rope below the carriage.
        V drum=o+V(0,.565f,-2.139f);
        pin(drum-side(.694f),drum+side(.706f),.069f,plank,9);
        for(int i=-2;i<=2;i++)pin(drum+side(.041f*i),drum+side(.041f*i+.033f),.103f,twine);
        V axle=drum+side(.748f);
        halo(axle,up(),along(),.302f,.04f,bronze,20);
        for(int j=0;j<3;j++)beam(axle,axle+V(0,.302f*sinf(j*tau/3),.302f*cosf(j*tau/3)),.036f,honey);
        pin(axle+along(.283f),axle+V(.188f,0,.283f),.043f,oak);
        tableTop({1.624f,0,3.661f},1.267f,.91f,.917f);
        box({1.624f,.941f,3.661f},1.106f,.048f,.776f,a.cut);
        for(float s:{-1.f,1.f}){
            V pad(1.622f+s*.223f,.969f,3.587f+s*.112f);
            pin(pad,pad+up(.072f),.112f,pitch,12,.156f);
            pin(pad+up(.072f),pad+up(.138f),.156f,tar,12,.118f);
            pin(pad+up(.131f),pad+up(.153f),.123f,bronze,12);
            pin(pad+up(.153f),pad+up(.212f),.111f,honey,10,.037f);
            pin(pad+up(.207f),pad+up(.356f),.035f,plank,9,.049f);
            pin(pad+up(.348f),pad+up(.38f),.057f,honey,9);
        }
    }
    void drying(){
        // Narrow shadows and dog-eared corners separate successive leaves.
        for(int j=0;j<2;j++){
            float z=8.249f+j*1.178f;
            auto line=[&](float x){return V(x,3.21f-.184f*(1-x*x/14.44f)-.354f*j,z);};
            V last=line(-3.8f);
            for(int i=-4;i<=4;i++){
                float x=i*.778f+j*.099f;
                V t=line(x),d(.019f*(i%3),-.83f-.019f*(i%2),-.067f-.026f*(i%3));
                pin(last,t,.013f,rope,5);last=t;
                V low=t+d,edge=side(.305f);
                quad(t-edge,t+edge,low+edge,low-edge,vellum);
                V p=mix(t,low,.51f)-along(.008f);
                if((i+2*j)%3)plate(p,side(.268f),d*(-.445f));
                else bodyText(p,side(.281f),d*(-.456f),14);
                for(float s:{-1.f,1.f})box(t+V(s*.214f,-.024f,-.023f),.041f,.113f,.064f,plank);
            }
            pin(last,line(3.8f),.013f,rope,5);
            for(float s:{-1.f,1.f})pin(line(s*3.8f),{s*3.8f,3.991f,z},.025f,iron);
        }
        for(float x:{-7.364f,0.f,7.615f}){
            tableTop({x,0,9.205f},4.87f,1.33f,.862f);
            if(x==0){folding();continue;}
            for(int j=-2;j<=2;j++){
                V p(x+.869f*j,.862f,9.217f+.086f*(j%2));
                float h=.164f+.087f*((j+2)%3);
                packet(p,.695f,.883f,h,x<0?linenBlue:felt);
            }
        }
    }
    void folding(){
        // A folio is 70 by 46 cm before its single fold. The same leaf
        // rotates at the sewing frame, where its long edge faces the cords.
        V p(.093f,.865f,9.113f);
        box(p+up(.01f),1.678f,.02f,1.062f,felt);
        p=p+up(.025f);
        for(int i=0;i<6;i++){
            box(p+up(i*.005f),.708f,.004f,.467f,i%2?parchment:paper);
        }
        p=p+up(.032f);
        // Cover one side of a fresh copy with the rising leaf.
        V fold=p+side(.103f),turn(.198f,.288f,0),top=fold+turn;
        V edge=along(.23f);
        quad(fold-edge,fold+edge,fold-side(.35f)+edge,fold-side(.35f)-edge,vellum);
        plate(fold-side(.174f)+up(.004f),side(.153f),along(.211f));
        quad(fold-edge,top-edge,top+edge,fold+edge,parchment);
        bodyText(fold+turn*.495f+V(-.004f,.004f,0),turn*.44f,along(.216f),16);
        // Bone folder with a smooth thumb end and a narrow working tip.
        V b=p+V(-.63f,-.024f,.108f),d(.14f,0,-.268f);
        pin(b,b+d*.28f,.013f,vellum,10,.02f);
        pin(b+d*.28f,b+d,.02f,vellum,10,.005f);
        pin(b-up(.019f)+d*.172f,b+up(.019f)+d*.172f,.006f,bronze,7);
        V stock=p+V(1.45f,-.057f,.08f);
        box(stock+up(.062f),.741f,.124f,.542f,parchment);
        plate(stock+up(.131f)+side(.178f),side(.157f),along(.214f));
        bodyText(stock+up(.133f)-side(.178f),side(.153f),along(.22f),16);
        for(int j=0;j<2;j++){
            V pile=p+V(-1.37f-j*.483f,-.057f,.075f*j);
            for(int i=0;i<7-j*2;i++){
                V leaf=pile+V((i%2)*.016f,.024f*i,0);
                box(leaf+up(.011f),.35f,.022f,.46f,(i+j)%2?paper:parchment);
                pin(leaf+V(-.17f,.012f,-.228f),leaf+V(-.17f,.012f,.228f),.013f,cord,6);
            }
            V tag=pile+V(-.073f,.024f*(7-j*2)+.003f,-.212f);
            box(tag,.106f,.005f,.163f,j?wine:linenBlue);
            for(int k=0;k<=j;k++)box(tag+V(.013f*j-.026f*k,.003f,-.019f),.009f,.006f,.054f,parchment);
        }
    }
    void volume(V p,Paint cover){
        box(p+up(.046f),.341f,.069f,.454f,parchment);
        for(float y:{.009f,.083f})box(p+up(y),.364f,.018f,.474f,cover);
        box(p+V(-.176f,.046f,0),.035f,.092f,.465f,cover);
        for(float s:{-1.f,1.f}){
            box(p+V(.136f*s,.093f,0),.006f,.004f,.386f,brass);
            box(p+V(0,.093f,.192f*s),.279f,.004f,.006f,brass);
            box(p+V(-.178f,.047f,.163f*s),.043f,.101f,.015f,brass);
        }
        plate(p+up(.095f),side(.13f),along(.185f),loom::Volume);
    }
    void bindery(){
        tableTop({7.573f,0,4.698f},5.643f,1.414f,.908f);
        V p(7.126f,.908f,4.591f);
        box(p+up(.052f),1.609f,.104f,.817f,honey);
        for(float s:{-1.f,1.f}){
            V b=p+side(.644f*s);
            pin(b+up(.102f),b+up(.99f),.037f,oak,9);
            screw(b+up(.712f),.046f,.314f,7);
            for(float y:{.121f,.692f,.838f})pin(b+up(y),b+up(y+.047f),.076f,bronze,8);
        }
        box(p+up(.786f),1.543f,.102f,.122f,frameWood);
        // The sewing cords touch the fold line, not the middle of the page.
        V joint=p+V(0,.104f,-.012f);
        for(int i=0;i<7;i++){
            V b=joint+V(.004f*(i%3),.009f+i*.024f,-.176f);
            box(b,.46f,.018f,.348f,i%2?parchment:vellum);
            pin(b-side(.228f)+along(.174f),b+side(.228f)+along(.174f),.012f,parchment,6);
        }
        V fold=joint+up(.167f);
        V turn(0,.094f,-.337f);
        quad(fold-side(.23f),fold+side(.23f),fold+turn+side(.23f),fold+turn-side(.23f),paper);
        bodyText(fold+turn*.5f+up(.005f),-turn*.439f,side(.206f),16);
        for(int j=-2;j<=2;j++){
            V b=joint+side(j*.089f);
            pin(b,b+up(.746f),.008f,cord,5);
            pin(b+up(.58f),b+up(.639f),.017f,linenBlue,6);
            for(int i=0;i<4;i++){
                V q=b+along(.015f)+up(.013f+.044f*i);
                beam(q-side(.011f),q+V(.01f,.023f,0),.006f,vermilion);
            }
        }
        a.link(fold+side(.192f),p+V(.567f,.109f,-.255f),.043f,.005f,vermilion);
        pin(p+V(.524f,.117f,-.292f),p+V(.623f,.117f,-.233f),.006f,pewter,5);
        for(int i=0;i<3;i++){
            V t=p+V(-.968f,.002f,i*.192f-.19f);
            pin(t,t+up(.204f),.041f,oak);
            pin(t+up(.021f),t+up(.17f),.078f,i==1?wine:i?cord:linenBlue,10);
            for(float y:{.003f,.172f})pin(t+up(y),t+up(y+.019f),.089f,plank,9);
        }
        // Small nipping press for covers, a separate tool from the printing press.
        V c(5.465f,.908f,4.651f);
        box(c+up(.044f),.984f,.088f,.663f,oak);
        for(float s:{-1.f,1.f})pin(c+V(s*.387f,0,0),c+V(s*.387f,.671f,0),.047f,bronze,9);
        box(c+up(.605f),1.046f,.122f,.175f,frameWood);
        box(c+up(.297f),.685f,.062f,.672f,honey);
        volume(c+up(.088f),ivy);volume(c+up(.18f),lapis);
        screw(c+up(.331f),.069f,.54f,9);
        pin(c+V(-.277f,.851f,0),c+V(.277f,.851f,0),.031f,brass,8);
        V book(8.692f,.91f,4.557f);
        for(float s:{-1.f,1.f}){
            V t=book+side(.179f*s);
            box(t+up(.014f),.364f,.028f,.474f,lapis);
            box(t+up(.066f),.347f,.082f,.454f,vellum);
            for(float y:{.049f,.074f,.091f})box(t+up(y),.349f,.004f,.457f,parchment*.78f);
        }
        pin(book+V(0,.062f,-.237f),book+V(0,.062f,.237f),.049f,lapis,9);
        plate(book+V(.181f,.111f,0),side(.152f),along(.211f));
        bodyText(book+V(-.182f,.111f,0),side(.153f),along(.216f),16);
        box(book+V(-.015f,.118f,-.124f),.031f,.005f,.349f,wine);
        for(int i=0;i<2;i++)for(int j=0;j<2+i*2;j++)
            volume({9.304f+.436f*i+.023f*(j%2),.91f+.098f*j,4.547f+.043f*(j%2)},j%2==0?lapis:i?ivy:claret);
        worker({6.354f,0,5.883f},-along(),12,meridian::noon::Read,imprint::Bind);
    }
    void trees(){
        // Separate planting beds leave the dry loading axis and the
        // space in front of the north-light windows free.
        for(V t:{V(6.62f,8.61f,15.63f),V(-4.578f,9.438f,16.7f),
                 V(15.75f,7.18f,6.78f),V(12.222f,6.28f,-6.42f)}){
            V p=contact(t.x,t.z);
            box(p,2.143f,.592f,2.258f,grey);
            box(p+up(.293f),2.28f,.147f,2.395f,wash);
            box(p+up(.363f),1.911f,.108f,2.004f,soot);
            m.treeAt(a.w(p+up(.408f)),t.y);
            m.leaves(a.w(p+up(.5f)),{.912f,.29f,.944f},42,7);
        }
    }
    void build(){
        auto start=m.tris.size();auto seed=m.seed;m.seed=605492;
        a.o=imprint::base();a.x=imprint::X;a.z=imprint::Z;
        frame();landing();compose();press();drying();bindery();
        int id=keepAddress(a.w({0,0,5.2f}),-a.z,bay*3,9.36f,back,-2,-1,-1);
        properties.at(id).care=.843f;properties.at(id).use=.944f;
        m.assignLot(start,id);trees();m.seed=seed;
        printf("PRESS three linked bays, %zu triangles\n",m.tris.size()-start);
    }
};
