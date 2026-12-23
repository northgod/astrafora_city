    // Included in azurite::Court. The axis of the drawing points away from its reader.
    void chair(V p,V out){
        V u=cross(up(),out);
        auto member=[&](float y,float z,float w,float h,float d,Paint c){
            m.box(world(p+out*z+up(y)),vec(u)*(w/2),up(h/2),vec(out)*(d/2),c);
        };
        member(.43f,0,.49f,.074f,.49f,timber);
        member(.48f,0,.434f,.05f,.427f,deep);
        for(float s:{-1.f,1.f}){
            V a=p+u*(s*.195f);
            line(a-out*.21f,a-out*.185f+up(.43f),.055f,timber);
            line(a+out*.211f,a+out*.267f+up(1.025f),.054f,timber);
            line(a-out*.19f+up(.19f),a+out*.23f+up(.19f),.032f,honey);
        }
        member(.936f,.263f,.478f,.149f,.059f,honey);
        member(.597f,.239f,.43f,.057f,.053f,timber);
        for(int i=-1;i<=1;i++)line(p+u*(.101f*i)+out*.24f+up(.59f),p+u*(.101f*i)+out*.26f+up(.886f),.031f,timber);
    }
    void table(){
        V centre(0,level,deskZ),o=centre+up(.804f);
        box(centre+up(.016f),5.42f,.028f,5.57f,blue);
        panel(centre+V(-2.71f,.031f,2.785f),centre+V(2.71f,.031f,2.785f),
              centre+V(2.71f,.031f,-2.785f),centre+V(-2.71f,.031f,-2.785f),loom::TealRug);
        for(auto s:seats)chair(chairAt(s)+up(.03f),disk(s.angle));
        cone(centre+up(.03f),.13f,.7f,.58f,timber,12);
        cone(centre+up(.15f),.36f,.37f,.26f,honey,12);
        cone(centre+up(.49f),.21f,.28f,1.15f,timber,12);
        cone(o-up(.136f),.076f,1.42f,1.49f,timber,36);
        cone(o-up(.069f),.069f,1.5f,1.5f,honey,40);
        // Dull gilt inlay at the polished edge.
        ring(o+up(.001f),side(1.43f),along(1.43f),.009f,brass,64);
        ring(o+up(.003f),side(.52f),along(.52f),.012f,bronze,32);
        sphere(o+side(.103f)+along(.036f));
        text(o+V(-.24f,0,-.94f),-.24f,loom::Sketch,.436f,.003f);
        text(o+V(.566f,0,-.861f),.32f,loom::Volume,.368f,.084f);
        text(o+V(-1.026f,0,-.21f),-1.35f,loom::Folio,.322f,.068f);
        text(o+V(-1.031f,.068f,-.19f),-.91f,loom::Logbook,.301f,.049f);
        text(o+V(.652f,0,.85f),2.44f,loom::Folio,.337f);
        print(o+V(-.46f,.004f,1.02f),disk(-2.53f)*.146f,disk(-2.53f+pi/2)*.195f,2);
        // A divider, a dark inkpot, and a pen set down between measurements.
        V k=o+V(.11f,.014f,-.65f);
        for(float s:{-1.f,1.f})line(k,k+V(.09f*s,0,-.235f),.014f,brass);
        cone(k-up(.011f),.022f,.022f,.021f,bronze);
        V ink=o+V(-.67f,0,-.55f);
        cone(ink,.065f,.068f,.055f,deep);cone(ink+up(.065f),.029f,.037f,.037f,brass);
        cone(ink+up(.094f),.001f,.03f,.03f,dark);
        line(ink+up(.093f),ink+V(-.092f,.384f,.059f),.009f,bronze);
        for(int i=0;i<15;i++){
            float t=i/14.f;
            V quill=ink+V(-.092f,.291f,.059f)*(.27f+t*.73f)+up(.093f);
            float width=.046f*sinf(pi*powf(t,.86f));
            for(float sign:{-1.f,1.f}){
                V end=quill+V(sign*width,.035f*(1-t),.015f*sign*t);
                line(quill,end,.012f,cream*(.89f+.1f*sign));
            }
        }
        // Brass wheel, hung by three chains from the central tie.
        V wheel=centre+up(3.86f);
        ring(wheel,side(1.41f),along(1.41f),.066f,bronze,32);
        for(int i=0;i<6;i++){
            V a=wheel+disk(tau*i/6)*1.41f;
            light(a-up(.46f),.47f,.154f);
            if(!(i%2))line(a,centre+up(6.72f),.022f,bronze);
        }
        line(centre+up(6.71f),centre+up(8.48f),.056f,bronze);
        light(wheel-up(.74f),3.56f,.233f);
        for(int i=0;i<3;i++)line(wheel+disk(tau*i/3)*1.41f,wheel,.036f,bronze);
    }
    // Shelves stand against an opaque back. A spine needs only a front,
    // a top and the visible gaps. Keep the spine ribs on the lower rows.
    void shelves(V p,V u,int tiers){
        V n=cross(up(),u);
        auto boardAt=[&](float x,float y,float z,float w,float h,float d,Paint c){
            m.box(world(p+u*x+up(y)+n*z),vec(u)*(w/2),up(h/2),vec(n)*(d/2),c);
        };
        float h=tiers*.4f+.32f;
        boardAt(0,h/2,.038f,2.18f,h,.09f,dark);
        for(float s:{-1.f,1.f}){
            boardAt(s*1.04f,h/2,.237f,.123f,h,.49f,timber);
            boardAt(s*1.04f,h/2,.497f,.058f,h,.043f,honey);
        }
        boardAt(0,.124f,.256f,2.22f,.243f,.54f,timber);
        boardAt(0,h,.26f,2.27f,.162f,.55f,honey);
        constexpr unsigned dyes[]={0x632e2a,0x3a5464,0x973d31,0x805137,0xa06939,0x41534b,0x5f4451,0x325067,0x604033};
        for(int i=0;i<tiers;i++){
            float y=.24f+.4f*i;
            boardAt(0,y,.216f,2.07f,.045f,.439f,honey);
            int family=int(8*random());
            float base=.24f+.105f*random();
            for(float x=-.96f;x<.897f;){
                float width=fminf(.06f+random()*.088f,.964f-x);
                float height=fminf(.353f,base+random()*.063f);
                V a=p+u*x+up(y+.021f)+n*(.382f+.047f*random()),b=a+u*(width-.004f);
                Paint dye=Paint(dyes[random()>.36f?family:int(9*random())],Fabric)*(.76f+.37f*random());
                face(a,b,b+up(height),a+up(height),dye);
                face(a+up(height),b+up(height),b+up(height)-n*.24f,a+up(height)-n*.24f,cream*.71f);
                face(a,a+up(height),a+up(height)-n*.26f,a-n*.26f,dye*.71f);
                if(random()>.34f){
                    V d=n*.002f+up(height*.73f);
                    face(a+d,b+d,b+d+up(.012f),a+d+up(.012f),brass);
                }
                x+=width;
            }
        }
    }
    void reading(){
        for(float s:{-1.f,1.f}){
            for(float z:{14.79f,17.02f,22.94f,25.17f})
                shelves({6.858f*s,level,z},along(-s),9);
            shelves({4.249f*s,level,26.722f},side(),9);
            // Access to the upper stacks from a gallery ladder. Keep its
            // feet away from the open door and the two passing lanes.
            for(int j=-2;j<=2;j++)shelves({6.854f*s,level+4.24f,19.92f+2.23f*j},along(-s),6);
            box({6.01f*s,level+4.155f,19.62f},1.77f,.18f,14.33f,timber);
            for(float z:{13.f,14.79f,16.6f,18.31f,20.06f,21.78f,22.74f,24.52f,26.31f}){
                box({s*5.22f,level+4.75f,z},.082f,1.07f,.094f,honey);
                cone({s*5.22f,level+5.293f,z},.093f,.072f,.039f,brass);
            }
            for(float h:{4.48f,5.22f}){
                box({s*5.22f,level+h,17.39f},.094f,.081f,8.85f,honey);
                box({s*5.22f,level+h,24.55f},.094f,.081f,3.71f,honey);
            }
            V ladder(4.48f*s,level,22.24f),tip(5.205f*s,level+4.29f,22.24f);
            for(float j:{-.307f,.307f})line(ladder+along(j),tip+along(j)+up(.92f),.082f,honey);
            for(int j=1;j<=14;j++){
                V a=mix(ladder,tip+up(.92f),j*.0553f);
                box(a,.132f,.052f,.59f,honey);
            }
            for(float z:{13.1f,16.3f,19.97f,23.63f,26.25f}){
                line({s*6.81f,level+3.47f,z},{s*5.57f,level+4.08f,z},.143f,honey);
                light({s*5.56f,level+3.19f,z},.949f,.132f);
            }
            for(float z:{14.21f,24.02f}){
                V base(4.25f*s,level,z),top=base+up(.784f);
                box(top-up(.049f),2.48f,.098f,.942f,honey);
                for(float x:{-1.05f,1.05f})for(float d:{-.342f,.342f})
                    box(base+V(x,.368f,d),.095f,.736f,.095f,timber);
                float dir=z<20?1.f:-1.f;
                for(float x:{-.68f,.68f})chair(base+V(x,0,.765f*dir),along(dir));
                text(top+side(.6f*s),dir>0?pi-.21f:.23f,s<0?loom::Folio:loom::Volume,.29f);
                if(s>0&&z>20){
                    // A cutting from the court, set next to the same botanical
                    // plate posted outside. Leave the other seat free.
                    print(top+V(-.5f,.004f,-.02f),disk(.13f)*.174f,disk(.13f+pi/2)*.235f,1);
                    V jar=top+V(-.91f,0,.25f);
                    cone(jar,.16f,.081f,.097f,teal,12);
                    cone(jar+up(.16f),.058f,.097f,.047f,teal,12);
                    cone(jar+up(.217f),.053f,.052f,.053f,brass,12);
                    for(int i=0;i<3;i++)bellflower(jar,i);
                }
                V post=top+along(-.19f*dir);
                cone(post,.035f,.114f,.1f,bronze);cone(post,.396f,.023f,.019f,brass);
                cone(post+up(.349f),.1f,.14f,.098f,lampGlass,10);
                cone(post+up(.433f),.166f,.206f,.062f,Paint(0x326565,Metal),10);
            }
        }
        for(float z:{18.9f,21.11f})shelves({6.858f,level,z},-along(),9);
        table();
    }
    void bellflower(V jar,int i){
        V d=disk(i*2.41f),base=jar+up(.254f),joint=base+d*.034f+up(.132f+.016f*i);
        V bloom=jar+d*.113f+up(.477f+.048f*i);
        V n=unit(d*.53f+up(.84f)-along(.29f)),u=unit(cross(n,along())),v=cross(u,n);
        Paint green(0x475a2c,Leaf);
        line(base,joint,.006f,green);line(joint,bloom,.005f,green);
        for(int j=0;j<3;j++){
            V dir=disk(i*2.41f+j*2.13f),a=mix(base,joint,.32f+.31f*j);
            V b=a+dir*.123f+up(.067f),c=mix(a,b,.53f)+up(.022f);
            for(float k:{-1.f,1.f})
                m.triangle(world(a),world(c+cross(up(),dir)*(.024f*k)),world(b),green*(1.18f+.24f*k));
        }
        for(int j=0;j<5;j++){
            auto petal=[&](float t,float w,float r){
                float a=tau*(j+w)/5+.27f*i;
                return bloom+n*t+(u*cosf(a)+v*sinf(a))*r;
            };
            V tip=petal(.084f,0,.071f),middle=petal(.042f,0,.031f);
            for(float k:{-1.f,1.f}){
                V r=petal(.045f,.5f*k,.028f),lip=petal(.064f,.49f*k,.048f);
                m.triangle(world(bloom),world(middle),world(r),Paint(0x5164ae,Leaf));
                face(middle,r,lip,tip,Paint(k>0?0x848fea:0x7082db,Leaf));
            }
            V pistil=petal(.059f,0,.012f);
            line(bloom,pistil,.002f,cream);
            m.globe(world(pistil),V(.004f,.007f,.004f),gold,5,3);
        }
    }
