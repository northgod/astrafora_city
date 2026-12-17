// Inside Lodge. Bay behind the training corridor, lower level only.
    const Paint inkLeather{0x342c39,Fabric},saffron{0xe2a348,Fabric},
        sea{0x246363,Fabric},vellum{0xf5d79e},stout{0x552d24,Wood};
    // Local axes for furniture turned away from the wall.
    void turned(V p,V u,float w,float h,float d,Paint c){
        V a=across*u.x+axis*u.z,b=axis*u.x-across*u.z;
        m.box(world(p),a*(w*.5f),up(h*.5f),b*(d*.5f),c);
    }
    void rodRoom(V a,V b,float r,Paint c,int n=8){
        m.rod(world(a),world(b),r,c,n);
    }
    void loungeDoor(){
        float y=hallY,x=commonX,z=commonZ;
        for(float sign:{-1.f,1.f}){
            float u=x+sign*.921f;
            box(u,y+1.323f,z,.162f,2.65f,.416f,truss);
            box(u,y+.246f,z,.206f,.49f,.464f,ash);
            box(u,y+2.512f,z,.238f,.114f,.469f,ash);
        }
        box(x,y+2.593f,z,2.13f,.216f,.447f,truss);
        box(x,y+2.727f,z,2.22f,.07f,.51f,honey);
        box(x,y+.018f,z,1.67f,.035f,.46f,ash);
        // A pair of open books over the lintel is readable from the green runner.
        for(float s:{-1.f,1.f}){
            beam({x,y+2.881f,z-.239f},{x+s*.24f,y+2.97f,z-.239f},.047f,brass);
            beam({x+s*.24f,y+2.97f,z-.239f},{x+s*.31f,y+2.954f,z-.239f},.048f,brass);
        }
        orb({x,y+3.062f,z-.23f},.046f,brass);
        size_t first=m.tris.size();
        box(x,y+1.244f,z,1.672f,2.462f,.095f,panel);
        for(float s:{-1.f,1.f}){
            float v=z+.067f*s;
            for(float d:{-.68f,0.f,.68f})box(x+d,y+1.243f,v,.116f,2.45f,.049f,walnut);
            for(float h:{.097f,.894f,2.386f})box(x,y+h,v,1.662f,.124f,.055f,walnut);
            for(float d:{-.346f,.346f}){
                box(x+d,y+.494f,v,.479f,.528f,.037f,ash);
                box(x+d,y+1.642f,v,.483f,1.161f,.036f,ash);
                onFront(loom::Door,s);
            }
            for(float h:{.225f,2.228f})box(x-.528f,y+h,v+s*.036f,.586f,.071f,.031f,iron);
            box(x+.675f,y+1.12f,v+s*.051f,.094f,.242f,.018f,bronze);
            orb({x+.675f,y+1.154f,v+s*.118f},.068f,brass);
        }
        m.hands.push_back({first,m.tris.size(),world({pivotX,y,z}),unit(cross(across,axis)),0,1,0,commonDoor});
    }
    void loungeShell(){
        const float y=hallY;
        box(-14.5f,y+4.889f,19.93f,17,.11f,8.14f,walnut);
        // Plaster stops on either side of the moving leaf.
        for(auto w:{V(-23,0,pivotX),V(pivotX+leafSpan,0,-6)})
            box((w.x+w.z)*.5f,y+2.43f,commonZ,w.z-w.x,4.86f,.18f,plaster);
        box(commonX,y+3.69f,commonZ,1.68f,2.44f,.18f,plaster);
        for(float x:{-22.85f,-6.15f})box(x,y+2.44f,20,.3f,4.88f,8,plaster);
        loungeDoor();
        for(int i=0;i<24;i++){
            float z=16.07f+i*.327f;
            box(-14.5f,y+.001f,z,16.55f,.012f,.326f,loom::encode(loom::Boards,(i%4==1?honey:ash).albedo));
        }
        for(float x:{-22.57f,-6.43f}){
            box(x,y+.472f,20,.28f,.94f,7.913f,walnut);
            box(x,y+.982f,20,.35f,.089f,7.918f,ash);
        }
        for(auto range:{V(-22.71f,0,-16.101f),V(-14.101f,0,-6.29f)}){
            float x=(range.x+range.z)/2,w=range.z-range.x;
            box(x,y+.466f,16.06f,w,.932f,.121f,panel);
            box(x,y+.975f,16.1f,w,.092f,.206f,walnut);
        }
        // Three tall windows, framed in pairs of lancets. Leave the last bay to the games alcove.
        box(-14.5f,y+.463f,23.87f,17,.927f,.27f,panel);
        box(-14.5f,y+.983f,23.723f,17,.135f,.496f,honey);
        box(-14.5f,y+4.433f,23.89f,17,.916f,.223f,plaster);
        float end=-22.81f;
        for(float x:{-17.1f,-13.45f,-9.8f}){
            float l=x-1.365f;
            box((l+end)/2,y+2.46f,23.87f,l-end,3.2f,.26f,plaster);
            end=x+1.365f;
            box(x,y+2.479f,23.91f,2.73f,3.061f,.058f,opal());
            for(int j=-2;j<=2;j++){
                float u=x+.66f*j;
                box(u,y+2.494f,23.813f,j%2?.043f:.125f,3.066f,.104f,walnut);
            }
            for(float h:{1.89f,3.17f,3.995f})box(x,y+h,23.802f,2.79f,.067f,.14f,walnut);
            for(float s:{-1.f,1.f}){
                float u=x+s*.66f;
                for(float q:{-1.f,1.f})beam({u+q*.632f,y+3.18f,23.72f},{u,y+3.957f,23.72f},.069f,truss);
                box(x+s*1.392f,y+2.49f,23.724f,.15f,3.099f,.255f,stout);
                // Cinched drapes. Folds have one continuous edge at each tie.
                for(int j=-4;j<4;j++){
                    auto fold=[=](int k,int row){
                        float f=row==1?.079f:row==0?.177f:.211f;
                        return V(x+s*(1.343f+f*k*.25f),y+(row==1?1.984f:row==0?.585f+.034f*cosf(k):4.11f),
                            23.399f+(k%2?.072f:-.063f)*(row==1?.35f:1.f));
                    };
                    for(int k=0;k<2;k++)
                        m.quad(world(fold(j,k)),world(fold(j+1,k)),world(fold(j+1,k+1)),world(fold(j,k+1)),j==-4?piping:damask);
                }
                cone({x+s*1.343f,y+1.954f,23.399f},.066f,.103f,.105f,brass,9);
            }
            rodRoom({x-1.71f,y+4.126f,23.394f},{x+1.71f,y+4.126f,23.394f},.042f,bronze);
        }
        box((end-6.24f)/2,y+2.474f,23.865f,-6.24f-end,3.2f,.27f,plaster);
        for(float x:{-22.41f,-18.92f,-15.29f,-11.61f,-7.97f}){
            box(x,y+4.531f,19.916f,.242f,.411f,7.99f,truss);
            for(float s:{-1.f,1.f}){
                float z=20+s*3.638f;
                if(s<0&&fabsf(x-commonX)<1)continue;
                box(x,y+2.283f,z,.241f,4.57f,.248f,truss);
                beam({x,y+3.18f,z},{x,y+4.515f,z-s*1.249f},.195f,stout);
                box(x,y+3.19f,z,.304f,.119f,.341f,honey);
            }
        }
        for(float z:{16.264f,19.937f,23.545f})box(-14.5f,y+4.762f,z,16.78f,.13f,.192f,ash);
        for(float x:{-20.29f,-15.27f,-9.59f})lamp(x,24.422f,19.94f,.932f,.188f);
        for(float x:{-17.85f,-12.66f,-7.4f})lamp(x,23.063f,16.519f,2.197f,.137f);
        flowers({-13.04f,21.861f,23.596f},true);
        pot(-7.147f,y,23.016f);
    }
    void mug(V base,float a,Paint glaze,bool tea){
        // Lip, inner wall, foot and ear stay legible at seated eye height.
        const int n=16;
        V d=disk(a);
        auto at=[&](int i,float r,float h){return world(base+disk(tau*i/n)*r+up(h));};
        for(int i=0;i<n;i++){
            auto ring=[&](float r,float h,float r2,float h2,Paint c){
                m.quad(at(i,r,h),at(i+1,r,h),at(i+1,r2,h2),at(i,r2,h2),c);
            };
            ring(.037f,0,.054f,.019f,glaze);
            ring(.054f,.019f,.058f,.086f,glaze);
            ring(.058f,.086f,.058f,.092f,brass);
            ring(.058f,.092f,.052f,.092f,ivory);
            ring(.052f,.092f,.049f,.017f,linen);
            float h=tea?.069f:.018f;
            m.triangle(world(base+up(h)),at(i,.052f,h),at(i+1,.052f,h),tea?Paint(0x6f2b11):linen);
        }
        auto ear=[&](float t){return base+d*(.052f+.036f*sinf(t))+up(.049f+.03f*cosf(t));};
        for(int j=0;j<8;j++)rodRoom(ear(j*pi/8),ear((j+1)*pi/8),.008f,glaze,5);
    }
    void journal(V p,float a,Paint cover){
        V u=disk(a),v=disk(a+pi/2);
        turned(p+up(.027f),u,.204f,.042f,.282f,vellum);
        for(float y:{.005f,.053f})turned(p+up(y),u,.224f,.009f,.294f,cover);
        onTop(cover.albedo.x<.23f&&cover.albedo.y<.25f?loom::Logbook:
              cover.albedo.y>.31f?loom::Folio:loom::Volume);
        turned(p+up(.032f)-u*.108f,u,.014f,.055f,.288f,cover);
        for(float b:{-.108f,.108f}){
            turned(p+up(.03f)+v*b-u*.112f,u,.018f,.056f,.009f,brass);
        }
        turned(p+up(.029f)+v*.169f,u,.014f,.004f,.068f,wine);
    }
    void firesideChair(V p,float a,int id){
        V u=disk(a),v=disk(a+pi/2);
        Paint colour=id==2?sea:id==3?inkLeather:damask;
        auto seatPart=[&](float x,float y,float z,float w,float h,float d,Paint c){
            turned(p+u*x+v*z+up(y),u,w,h,d,c);
        };
        for(float z:{-.227f,.227f}){
            for(float x:{-.201f,.201f}){
                seatPart(x,.224f,z,.061f,.448f,.061f,walnut);
                seatPart(x,.063f,z,.069f,.061f,.069f,ash);
            }
            seatPart(0,.18f,z,.457f,.033f,.03f,panel);
            seatPart(.211f,.761f,z,.056f,.749f,.058f,walnut);
            orb(p+u*.211f+v*z+up(1.151f),.044f,brass);
        }
        seatPart(0,.408f,0,.524f,.09f,.568f,stout);
        seatPart(-.013f,.464f,0,.487f,.052f,.508f,colour);
        seatPart(.209f,1.044f,0,.071f,.137f,.49f,panel);
        seatPart(.205f,.672f,0,.057f,.055f,.477f,panel);
        for(int i=-2;i<=2;i++)seatPart(.212f,.828f,i*.078f,.038f,.307f,.042f,walnut);
        if(id!=2)return;
        // A hastily slung training sash. One end almost reaches the floor.
        auto cloth=[&](int j,int k){
            float s=(j-3)*.05f;
            float hx[]={-.045f,.171f,.195f,.26f,.287f,.298f,.298f};
            float hy[]={.523f,.82f,1.154f,1.15f,.93f,.332f,.262f};
            return world(p+u*(hx[k]+.018f*cosf(j*2.4f))+v*(s-.041f*k+.091f)+
                up(hy[k]+.022f*sinf(j*2.1f)+s*(k>=4?.43f:-.19f)));
        };
        for(int j=0;j<6;j++)for(int k=0;k<6;k++)
            m.quad(cloth(j,k),cloth(j+1,k),cloth(j+1,k+1),cloth(j,k+1),k==5||j==0?piping:damask);
    }
    void promiseTable(){
        const V p(tableX,hallY+.024f,tableZ);
        carpet(p.x,hallY+.003f,p.z,4.19f,4.114f,sea);
        for(int i=0;i<4;i++){
            V d=disk(i*pi/2+.31f);
            beam(p+up(.142f),p+d*.413f+up(.036f),.073f,walnut);
            cone(p+d*.386f,.097f,.061f,.049f,stout);
        }
        cone(p+up(.052f),.222f,.174f,.094f,walnut,16);
        cone(p+up(.262f),.351f,.095f,.131f,panel,16);
        for(float h:{.257f,.56f,.603f})cone(p+up(h),.036f,.157f,.156f,honey,16);
        cone(p+up(.612f),.062f,.482f,.554f,stout,36);
        cone(p+up(.672f),.022f,.558f,.571f,brass,40);
        cone(p+up(.693f),.054f,.593f,.591f,panel,48);
        cone(p+up(.747f),.012f,.561f,.561f,honey,48);
        V top=p+up(.759f);
        for(int i=0;i<48;i++){
            auto v=[&](int j,float r){return world(top+up(.0016f)+disk(tau*j/48)*r);};
            m.quad(v(i,.524f),v(i+1,.524f),v(i+1,.534f),v(i,.534f),walnut);
        }
        // Four drinks pushed to the rim; the full centre stays free for hands.
        int j=0;
        for(float a:{.23f,1.69f,3.37f,4.81f}){
            firesideChair(p+disk(a)*(j==2?1.17f:.99f),a,j);
            V spot=top+disk(a+.46f)*(.456f+.012f*(j%3));
            Paint glaze=j==0?wine:j==1?sea:j==2?ceramic:Paint(0x385080,Marble);
            if(j==2||!j)cone(spot,.012f,.078f,.098f,ceramic,20);
            mug(spot+up(j==2||!j?.012f:0),a+1.6f,glaze,j!=3);
            j++;
        }
        journal(top+disk(1.23f)*.391f,-.29f,inkLeather);
        // The half-circle left by a fifth, earlier cup.
        for(int i=0;i<12;i++)if(i!=4){
            auto stain=[&](int k,float r){return world(top+V(-.326f,.0014f,.041f)+disk(k*.252f)*r);};
            m.quad(stain(i,.041f),stain(i+1,.041f),stain(i+1,.045f),stain(i,.045f),panel);
        }
    }
    void fireside(){
        float z=20.05f,y=hallY;
        box(-6.724f,y+2.45f,z,.861f,4.87f,2.544f,Paint(0xa37260,Brick));
        box(-7.224f,y+.107f,z,.947f,.195f,2.958f,trim);
        box(-7.155f,y+.784f,z,.062f,1.22f,1.73f,exporting?Paint(0x201414,Stone):Paint(0xf31a07,Bulb));
        for(float s:{-1.f,1.f}){
            for(int j=0;j<6;j++)
                box(-7.304f,y+.298f+j*.208f,z+s*1.07f,.438f,.198f,.41f,j%2?trim:stone);
            box(-7.348f,y+.253f,z+s*1.07f,.589f,.169f,.52f,trim);
            lamp(-6.701f,23.1f,z+s*1.889f,2.23f,.151f);
        }
        for(int j=-4;j<=4;j++)
            box(-7.328f,y+1.488f-.018f*j*j,z+j*.202f,.394f,.317f,.196f,trim);
        box(-7.182f,y+1.686f,z,.804f,.149f,2.773f,stout);
        box(-7.202f,y+1.797f,z,.889f,.085f,2.962f,honey);
        for(int j=0;j<4;j++){
            float x=-7.224f-j*.095f;
            rodRoom({x,y+.266f,z-.64f+j*.054f},{x,y+.292f,z+.62f+j*.015f},.079f,stout,7);
        }
        if(exporting)for(int j=-5;j<=5;j++)
            cone({-7.268f-.13f*cosf(4*j),y+.338f,z+j*.114f},.263f+.33f*fabsf(sinf(j*4.1f)),.092f,0,lampGlass,7);
        for(int i=-6;i<=6;i++)box(-7.562f,y+.39f,z+i*.132f,.023f,.403f,.024f,iron);
        box(-7.56f,y+.556f,z,.049f,.038f,1.65f,iron);
        for(int j:{-1,1}){
            V p(-7.391f,y+1.843f,z+j*.991f);
            cone(p,.225f,.109f,.141f,brass,10);
            cone(p+up(.22f),.168f,.144f,.061f,ceramic,12);
            cone(p+up(.385f),.068f,.069f,.079f,brass,10);
        }
        using loom::pack;
        auto flag=[=](float x,float h){return world({-7.213f-.031f*cosf(x*19),24.013f+h*.69f,z+x*.69f});};
        for(int i=0;i<12;i++){
            float u=i/6.f-1,v=(i+1)/6.f-1;
            float a=-1.99f+.54f*fabsf(u),b=-1.99f+.54f*fabsf(v);
            m.quad(flag(u,1.64f),flag(v,1.64f),flag(v,b),flag(u,a),wine);
            float left=(1-u)*.5f,right=(1-v)*.5f;
            printPair(m.tris.size()-2,loom::Mantel,pack(left,0),pack(right,0),
                      pack(right,(1.64f-b)/3.63f),pack(left,(1.64f-a)/3.63f));
        }
        rodRoom({-7.214f,25.162f,z-.84f},{-7.214f,25.162f,z+.84f},.038f,brass);
    }
    void boardGame(){
        float x=-20.16f,z=21.25f,y=hallY;
        carpet(x,y+.002f,z,3.851f,4.29f,wine);
        for(float s:{-1.f,1.f}){
            float w=z+s*1.393f;
            box(x,y+.213f,w,2.74f,.374f,.826f,walnut);
            box(x,y+.842f,w+s*.364f,2.73f,.932f,.192f,stout);
            for(int j=-1;j<=1;j++){
                float u=x+j*.817f;
                box(u,y+.482f,w,.787f,.213f,.733f,damask);
                box(u,y+.936f,w+s*.297f,.791f,.708f,.245f,damask);
                for(float f:{-.16f,.16f})orb({u+f,y+.996f,w+s*.168f},.032f,piping);
            }
            for(float u:{-1.298f,1.298f}){
                box(x+u,y+.541f,w,.193f,.774f,.887f,panel);
                box(x+u,y+.919f,w,.228f,.114f,.927f,honey);
            }
            orb({x+s*.965f,y+.726f,w-s*.068f},{.239f,.198f,.212f},s>0?sea:saffron);
        }
        for(float a:{-.847f,.847f})for(float b:{-.39f,.39f})
            box(x+a,y+.299f,z+b,.105f,.533f,.101f,panel);
        box(x,y+.586f,z,1.954f,.113f,1.034f,walnut);
        box(x,y+.65f,z,1.998f,.047f,1.07f,ash);
        V p(x+.073f,y+.677f,z);
        V u=disk(.11f),v=disk(pi*.5f+.11f);
        turned(p+up(.021f),u,.706f,.043f,.706f,stout);
        for(int i=0;i<64;i++){
            int row=i/8,col=i%8;
            V a=p+u*((col-3.5f)*.081f)+v*((row-3.5f)*.081f)+up(.046f);
            turned(a,u,.081f,.007f,.081f,(col+row)%2?sea:vellum);
            if((i*17+13)%11<3){
                Paint c=i%3?inkLeather:ceramic;
                cone(a+up(.004f),.019f,.03f,.026f,c,9);
                cone(a+up(.021f),.044f,.021f,.012f,c);
                orb(a+up(.075f),.02f,c);
            }
        }
        for(int i=0;i<5;i++)cone(p+side(.513f+.035f*(i%2))+along(.292f-.076f*i),.027f,.031f,.03f,ceramic);
        journal(p-side(.771f)+along(.154f),.36f,green);
        mug(p-side(.542f)-along(.226f),.27f,sea,true);
        box(-22.341f,y+1.447f,20,.547f,2.86f,6.336f,stout);
        for(int j=0;j<6;j++){
            float h=y+.289f+j*.444f;
            box(-22.178f,h,20,.576f,.063f,6.287f,ash);
            for(int k=0;k<4;k++){
                float z=17.04f+k*1.516f;
                books(-22.007f,h+.034f,z+.093f*(j%3),5+(k*7+j*3)%10);
                if((j+2*k)%3==0)for(int n=0;n<2+(k+j)%4;n++)
                    journal({-22.057f,h+.033f+.06f*n,z+1.124f},.13f*(n-2),n%2?sea:wine);
                else if((j+k)%3==0)flowers({-22.023f,h+.034f,z+1.087f},false);
            }
        }
        for(int i=0;i<=4;i++)box(-22.151f,y+1.46f,16.85f+i*1.572f,.568f,2.916f,.098f,walnut);
        banner(-20.51f,23.546f,23.579f,1.694f,2.925f,-1);
    }
    void satchel(V base,float a,Paint c){
        V u=disk(a),v=disk(a+pi*.5f);
        turned(base+up(.208f),u,.513f,.408f,.274f,c);
        turned(base+up(.312f)+v*.118f,u,.502f,.198f,.068f,panel);
        for(float s:{-.144f,.144f}){
            V p=base+u*s;
            turned(p+v*.155f+up(.226f),u,.046f,.372f,.018f,stout);
            turned(p+v*.172f+up(.198f),u,.069f,.054f,.016f,brass);
            turned(p+up(.418f),u,.047f,.025f,.305f,stout);
        }
        for(int j=0;j<10;j++){
            auto handle=[&](float b){return base+u*(.123f*cosf(b))+up(.41f+.091f*sinf(b));};
            rodRoom(handle(j*pi/10),handle((j+1)*pi/10),.014f,stout,5);
        }
    }
    void practiceKit(){
        float y=hallY;
        box(-19.12f,y+.21f,16.674f,3.74f,.39f,.612f,walnut);
        box(-19.12f,y+.464f,16.674f,3.873f,.125f,.713f,honey);
        box(-19.12f,y+1.637f,16.203f,3.726f,.202f,.112f,truss);
        for(int i=0;i<8;i++){
            float x=-20.629f+i*.429f;
            cone({x,y+1.623f,16.389f},.115f,.025f,.025f,brass);
            beam({x,y+1.651f,16.199f},{x,y+1.651f,16.395f},.044f,bronze);
            if(i==4||i==5||i==6){
                for(float s:{-.061f,.061f}){
                    V a(x+s,y+1.648f,16.384f),b(x+2*s,y+1.489f,16.449f);
                    beam(a,b,.056f,inkLeather);
                    float len=.31f+.112f*(i-4)+(s>0?.12f:0);
                    box(b.x,b.y-len*.5f,b.z,.113f,len,.054f,i==5?green:wine);
                    box(b.x,b.y-len+.077f,b.z,.119f,.052f,.058f,piping);
                }
            }
        }
        // A roll of reed mat, practice rods of different lengths and a pair of discarded shin guards.
        for(int i=0;i<4;i++){
            V a(-20.73f+i*.236f,y+.534f,16.609f);
            V b=a+V(-.276f+.142f*i,1.366f+.127f*(i%3),-.285f);
            rodRoom(a,b,.026f,panel);
            rodRoom(mix(a,b,.31f),mix(a,b,.61f),.036f,i%2?sea:wine);
            rodRoom(mix(a,b,.937f),b,.047f,brass);
            orb(b+up(.072f),{.055f,.088f,.055f},i%2?teal:ceramic);
        }
        V roll(-19.69f,y+.653f,16.674f);
        rodRoom(roll,roll+side(.807f),.126f,reed,14);
        for(float dx:{.137f,.621f})rodRoom(roll+side(dx),roll+side(dx+.048f),.135f,walnut,14);
        satchel({-18.206f,y+.536f,16.732f},.085f,panel);
        satchel({-13.01f,y+.029f,19.213f},-.695f,sea);
        for(int i=0;i<2;i++){
            V p(-17.821f-i*.299f,y+.019f,17.064f+.071f*i);
            cone(p,.286f,.086f,.127f,inkLeather,10);
            cone(p+up(.265f),.056f,.133f,.131f,panel,10);
            orb(p+V(.031f*i,.069f,.076f),{.093f,.08f,.167f},stout);
        }
        // Chalk route, old pins, loose notices and spare equipment on the other side.
        box(-9.927f,y+2.202f,16.179f,2.97f,2.017f,.129f,truss);
        box(-9.927f,y+2.202f,16.255f,2.813f,1.819f,.038f,chalkboard);
        box(-9.927f,y+1.22f,16.306f,3.025f,.093f,.264f,ash);
        for(int j=0;j<9;j++){
            float a=-11.164f+.124f*j,h=y+1.849f+.129f*((7*j)%6);
            float b=h+.129f*((7*(j+1))%6-(7*j)%6);
            beam({a,h,16.286f},{a+.124f,b,16.286f},.014f,vellum);
            if(j%2==0)orb({a,h,16.308f},.041f,j==4?wine:piping);
        }
        for(int j=0;j<4;j++){
            float x=-10.104f+j*.344f,h=y+2.306f+.208f*sinf(j*4.85f);
            box(x,h,16.284f,.306f,.426f,.009f,j%2?ivory:vellum);
            onFront(loom::Notice,1,j);
            orb({x,h+.179f,16.307f},.025f,wine);
        }
        box(-10.62f,y+.659f,16.593f,3.23f,.139f,.746f,panel);
        for(float u:{-12.f,-9.21f})box(u,y+.333f,16.58f,.116f,.659f,.625f,stout);
        for(int i=0;i<5;i++)journal({-11.39f,y+.731f+.06f*i,16.641f},i*.236f,i%2?sea:wine);
        satchel({-9.751f,y+.731f,16.582f},-.125f,walnut);
    }
    // Things not quite put away. A slate and a glove are kept off the walking line.
    void leftovers(){
        float y=hallY;
        auto note=[&](V p,float a){
            V u=disk(a),v=disk(a+pi*.5f);
            turned(p+up(.001f),u,.21f,.002f,.282f,vellum);
            onTop(loom::Sketch);
            cone(p+u*.057f+v*.097f+up(.003f),.005f,.019f,.018f,wine,9);
        };
        note({-10.872f,y+.732f,16.624f},-.24f);
        note({-10.716f,y+.737f,16.603f},.49f);
        note({-11.81f,y+.012f,17.269f},-.35f);
        note({-20.174f,y+.679f,21.712f},.07f);
        note({-17.992f,y+.014f,16.997f},.21f);
        auto bottle=[&](V p,Paint c,float h){
            cone(p,h*.39f,.063f,.087f,c,9);
            cone(p+up(h*.39f),h*.29f,.087f,.028f,c,9);
            cone(p+up(h*.68f),h*.2f,.029f,.028f,c);
            cone(p+up(h*.854f),.026f,.038f,.04f,brass);
            cone(p+up(h*.873f),.044f,.026f,.029f,walnut);
            cone(p+up(h*.241f),.04f,.082f,.088f,vellum);
        };
        bottle({-10.275f,y+.736f,16.709f},sea,.275f);
        bottle({-10.14f,y+.736f,16.53f},indigo,.217f);
        bottle({-10.069f,y+.736f,16.827f},clay,.182f);
        V pen(-10.835f,y+.754f,16.772f);
        rodRoom(pen,pen+side(.211f)-along(.112f),.009f,inkLeather);
        // One of the bakery's flour stamps is still visible at the game.
        V dish(-19.376f,21.48f,21.467f);
        cone(dish,.026f,.157f,.182f,ceramic,18);
        orb(dish+up(.083f),{.121f,.085f,.101f},Paint(0xc3752e));
        for(int j=0;j<4;j++){
            V v=disk(.68f+j*pi/2)*.029f;
            orb(dish+up(.166f)+v,{.021f,.0038f,.017f},vellum);
        }
        for(int i=0;i<8;i++)
            orb(dish+side(-.226f+.044f*sinf(i*5.f))+along(.011f*i)+up(.002f),.005f+i*.0007f,honey);
        // Folded spectator's cloak on the window seat, boots and small hand repairs.
        box(-9.07f,y+.247f,23.021f,2.372f,.484f,.66f,walnut);
        box(-9.07f,y+.534f,23.021f,2.443f,.127f,.758f,honey);
        for(int j=0;j<3;j++){
            float x=-9.874f+.8f*j;
            box(x,y+.239f,22.679f,.715f,.358f,.036f,panel);
            box(x,y+.268f,22.631f,.13f,.027f,.063f,brass);
        }
        for(int j=0;j<3;j++)
            turned({-8.423f,y+.659f+j*.101f,23.03f},disk(j*.137f),.643f,.105f,.367f,j==1?ivory:damask);
        journal({-8.463f,y+ .922f,23.056f},.325f,green);
        satchel({-9.63f,y+.602f,22.938f},3.365f,inkLeather);
        // A casually rolled scarf drapes over the lip of the chest.
        for(int i=0;i<6;i++){
            float x=-9.21f+.047f*i;
            Paint c=i==0||i==5?piping:damask;
            float d=.02f*cosf(i*2.44f);
            m.quad(world({x,y+.611f,23.355f}),world({x+.047f,y+.611f,23.355f}),
                   world({x+.112f,y+.624f,22.594f}),world({x+.065f,y+.624f,22.594f}),c);
            m.quad(world({x+.065f,y+.624f,22.594f}),world({x+.112f,y+.624f,22.594f}),
                   world({x+.221f,y+.137f+d,22.537f}),world({x+.174f,y+.137f+d,22.537f}),c);
        }
        // Split wood under the stone mantle, away from books and training cloth.
        for(int i=0;i<9;i++){
            V b(-7.244f-.197f*(i%3),y+.101f+.185f*(i/3),18.466f+.042f*sinf(i*1.4f));
            rodRoom(b-along(.382f),b+along(.176f),.091f,i%2?stout:panel);
            rodRoom(b-along(.387f),b-along(.38f),.078f,honey);
        }
        box(-7.473f,y+.032f,18.35f,.735f,.056f,.68f,iron);
        // Lesson diagrams and the names of pairs. A support post separates
        // the route sketch from the notices, leaving the two surfaces intact.
        for(int i=0;i<3;i++){
            float x=-13.478f+.39f*i,h=22.72f+.109f*sinf(i*3.98f);
            box(x,h,16.024f,.361f,.498f,.012f,i==1?vellum:ivory);
            orb({x,h+.197f,16.057f},.028f,brass);
            for(int j=0;j<6;j++)box(x,h+.121f-j*.048f,16.039f,.141f+j*.019f,.009f,.003f,walnut);
        }
        // One nicked stool doubles as a temporary book stand.
        V stool(-21.626f,y+.011f,18.192f);
        for(int j=0;j<3;j++){
            V u=disk(j*tau/3);
            rodRoom(stool+u*.204f,stool+u*.138f+up(.418f),.038f,walnut);
        }
        cone(stool+up(.406f),.076f,.251f,.257f,honey,16);
        journal(stool+up(.484f),.53f,inkLeather);
        journal(stool+up(.544f),-.62f,wine);
    }
    void commonRoom(){
        loungeShell();promiseTable();fireside();boardGame();practiceKit();leftovers();
    }
