// Inside Lodge. Seats and trestles are permanent. Dishes travel as six
// visibility ranges, one per table, so changing the hour never remeshes the hall.
    void tableLight(V p,float height){
        cone(p,.024f,.085f,.071f,bronze,10);
        cone(p+up(.024f),height,.048f,.019f,brass);
        cone(p+up(height),.037f,.035f,.074f,bronze,10);
        cone(p+up(height+.037f),.154f,.031f,.029f,ivory);
        cone(p+up(height+.19f),.082f,.021f,.002f,lampGlass,6);
    }
    void jug(V p){
        cone(p,.043f,.073f,.102f,bronze,12);
        cone(p+up(.043f),.131f,.102f,.105f,teal,12);
        cone(p+up(.174f),.078f,.105f,.064f,teal,12);
        cone(p+up(.252f),.063f,.064f,.081f,ceramic,12);
        cone(p+up(.315f),.011f,.085f,.085f,brass,12);
        cone(p+up(.326f),.002f,.069f,.069f,Paint(0x351720),12);
        V a=p+V(0,.252f,.061f),b=p+V(0,.261f,.165f),c=p+V(0,.15f,.169f);
        beam(a,b,.028f,bronze);beam(b,c,.028f,bronze);beam(c,p+V(0,.096f,.096f),.026f,bronze);
    }
    void beaker(V p,float s,int n,bool empty=false){
        auto glaze=n%4==0?teal:n%4==1?clay:ceramic;
        if(empty){
            // At the wash-up hatch the inside is visible down to a last sip.
            for(int j=0;j<10;j++){
                auto rim=[&](float h,float radius, float next,float width,Paint finish){
                    V a=disk(j*tau/10),b=disk((j+1)*tau/10);
                    m.quad(world(p+a*radius+up(h)),world(p+b*radius+up(h)),
                           world(p+b*width+up(next)),world(p+a*width+up(next)),finish);
                };
                rim(0,.042f,.106f,.052f,glaze);rim(.106f,.052f,.112f,.053f,brass);
                rim(.112f,.053f,.112f,.045f,brass);rim(.112f,.045f,.008f,.035f,glaze);
            }
            cone(p+up(.008f),.003f,.036f,.036f,Paint(0x552c1c),10);
        }else{
            cone(p,.106f,.042f,.052f,glaze,9);
            cone(p+up(.106f),.006f,.053f,.053f,brass,9);
            cone(p+up(.112f),.001f,.045f,.045f,Paint(n%2?0x502b22:0x8b4734),9);
        }
        V a=p+V(s*.082f,.09f,0),b=p+V(s*.082f,.041f,0);
        beam(p+V(s*.048f,.09f,0),a,.012f,glaze);beam(a,b,.012f,glaze);
        beam(b,p+V(s*.041f,.029f,0),.012f,glaze);
    }
    void greens(V c){
        for(int i=0;i<10;i++){
            V a=disk(2.4f*i),b=disk(2.4f*i+pi*.5f),p=c+a*(.094f-.006f*i)+up(.003f*i);
            for(float s:{1.f,-1.f}){
                m.quad(world(p-a*.047f),world(p+b*(s*.032f)+up(.019f)),world(p+a*.02f+up(.032f)),
                    world(p+up(.008f)),Paint(i%3?0x689038:0xb5be48));
            }
            if(i%2==1)box(p.x,p.y+.025f,p.z,.031f,.03f,.027f,ceramic);
            if(i%3==0)cone(p+up(.017f),.025f,.016f,.013f,Paint(0xce3e22),7);
        }
    }
    void roast(V c){
        // Oval cuts with a seared edge. A single fan per side instead of
        // pairs of intersecting spheres repeated at every place.
        for(int k=-2;k<=2;k++){
            V p=c+V(.031f*k,.028f,.005f*k);
            auto cut=[&](float u,float a,float r){
                return p+V(u+.012f*sinf(a),.027f*r*sinf(a),.067f*r*cosf(a));
            };
            for(int i=0;i<8;i++){
                float a=tau*i/8,b=tau*(i+1)/8;
                m.quad(world(cut(-.014f,a,1)),world(cut(.014f,a,1)),world(cut(.014f,b,1)),
                       world(cut(-.014f,b,1)),Paint(i%2?0x8c3921:0x782e18));
                for(float s:{-.014f,.014f})m.triangle(world(p+V(s,0,0)),world(cut(s,a,1)),
                    world(cut(s,b,1)),Paint(0xd97955));
            }
        }
        for(int i=-1;i<=1;i++)
            cone(c+V(.041f*i,0,.078f),.026f,.021f,.018f,Paint(0xe5a549),7);
        beam(c+V(-.042f,.055f,-.018f),c+V(.064f,.055f,.016f),.009f,green);
        for(int j=-1;j<=1;j++)beam(c+V(j*.025f,.057f,j*.007f),c+V(j*.025f+.015f,.062f,j*.007f-.021f),.01f,green);
    }
    void cakeSlice(V p){
        p=p+V(.074f,0,-.007f);
        float y=0;
        auto wedge=[&](float h,Paint tint){
            V a=p+up(y),b=a+V(-.143f,0,.069f),c=a+V(-.142f,0,-.054f);
            V d=up(h);
            m.quad(world(a),world(b),world(b+d),world(a+d),tint);
            m.quad(world(b),world(c),world(c+d),world(b+d),tint);
            m.quad(world(c),world(a),world(a+d),world(c+d),tint);
            m.triangle(world(a+d),world(b+d),world(c+d),tint);y+=h;
        };
        for(int i=0;i<2;i++){
            wedge(.042f,Paint(0xf9ba55));wedge(.008f,Paint(i?0xdc791e:0x9b2125));wedge(.017f,ivory);
        }
        wedge(.006f,Paint(0xdc791e));
        cone(p+V(-.108f,y,-.013f),.033f,.023f,.003f,ivory,7);
        orb(p+V(-.092f,y+.016f,.018f),{.021f,.021f,.021f},Paint(0x9b2125));
    }
    void queenCake(V c){
        // A cut eighth reveals the crumb, two strata of honey and the cream.
        cone(c,.048f,.078f,.045f,bronze,12);
        cone(c+up(.048f),.027f,.086f,.181f,ceramic,24);
        cone(c+up(.075f),.007f,.182f,.182f,brass,24);
        c=c+up(.082f);
        float y=0;
        auto layer=[&](float h,float r,Paint tint){
            V o=c+up(y),t=o+up(h);
            for(int j=0;j<28;j++){
                V a=disk(2.717f+j*tau/32)*r,b=disk(2.717f+(j+1)*tau/32)*r;
                m.quad(world(o+a),world(t+a),world(t+b),world(o+b),tint);
                if(j==0)m.quad(world(o),world(t),world(t+a),world(o+a),tint);
                if(j==27)m.quad(world(o+b),world(t+b),world(t),world(o),tint);
                m.triangle(world(t),world(t+b),world(t+a),tint);
            }
            y+=h;
        };
        Paint honey(0xdc791e),sponge(0xf9ba55),jam(0x9b2125);
        for(int i=0;i<2;i++){layer(.042f,.154f,sponge);layer(.008f,.155f,i?honey:jam);layer(.017f,.158f,ivory);}
        layer(.006f,.151f,honey);
        for(int j=0;j<18;j++){
            V a=disk(2.855f+j*.304f),p=c+up(y)+a*.123f;
            cone(p,.029f,.023f,.003f,ivory,7);
            if(j%2==0){
                orb(p-a*.032f+up(.019f),{.022f,.022f,.021f},jam);
                cone(p+a*.036f-up(.023f),.023f,.003f,.008f,honey,6);
            }
        }
        for(int k=-1;k<=1;k++)
            cone(c+V(.029f*k,y,.012f*(k==0)),.023f,.018f,.018f,Paint(0xffca44),6);
    }
    // The same shallow oak tray is set crosswise at the counter and lengthwise
    // at a seat. Nested trays share a solid core with only the edges showing.
    float mealTray(V p,bool acrossCounter,int count=1){
        auto board=[&](float x,float h,float z,float w,float t,float d,Paint finish){
            if(acrossCounter)box(p.x+z,p.y+h,p.z-x,d,t,w,finish);
            else box(p.x+x,p.y+h,p.z+z,w,t,d,finish);
        };
        float top=.017f+.026f*(count-1);
        board(0,top*.5f,0,.351f,top,.578f,ash);
        for(float s:{-1.f,1.f}){
            board(.17f*s,top+.008f,0,.012f,.025f,.579f,walnut);
            board(0,top+.011f,.282f*s,.331f,.029f,.015f,walnut);
            for(int j=1;j<count;j++)
                board(.176f*s,top+.011f-.026f*j,0,.006f,.006f,.565f,walnut);
            for(float u:{-.109f,.109f})board(u,top+.028f,.279f*s,.018f,.037f,.02f,bronze);
            board(0,top+.051f,.279f*s,.241f,.021f,.025f,ash);
        }
        return p.y+top;
    }
    void dishMark(float x,float y){
        // Three nested rims in a brass inlay. The plate faces the students.
        box(x,y,-21.662f,1.126f,.359f,.032f,teal);
        for(float sign:{-1.f,1.f}){
            box(x,y+sign*.158f,-21.641f,1.089f,.012f,.009f,brass);
            box(x+sign*.54f,y,-21.641f,.012f,.31f,.009f,brass);
            for(float v:{-.1f,.1f})m.rod(world({x+sign*.48f,y+v,-21.65f}),
                world({x+sign*.48f,y+v,-21.625f}),.014f,brass,7);
        }
        for(int i=0;i<3;i++){
            float h=y+.031f-.069f*i;
            box(x,h,-21.636f,.298f,.029f,.018f,brass);
            for(float sign:{-1.f,1.f})beam({x+sign*.145f,h,-21.636f},
                {x+sign*.224f,h+.054f,-21.636f},.029f,brass);
        }
        box(x,y+.09f,-21.636f,.45f,.021f,.018f,brass);
    }
    void layTable(float x,float z,int n){
        const float tableY=hallY+.855f,runner=hallY+.88f;
        bool nearWindow=n==5;
        for(float s:{1.f,-1.f})for(int j=0;j<16;j++){
            int k=(n*19+7*j+(s<0?11:0))%37;
            float a=seatZ(z,j);
            // Late arrivals at the window, and two clear ends for the next sitting.
            if(!welcome&&((n==0&&j<11)||(n==1&&j>5)||(n==4&&j>10)||
                ((k%5)<2&&!(nearWindow&&j>=12))))continue;
            bool carried=!welcome&&(k%3!=1||j>=13);
            float u=x+s*(.362f+.004f*(k%7)),v=a+.013f*(k%5-2);
            float top=carried?mealTray({x+s*.366f,tableY,v},false):tableY;
            int food=welcome?5:(k%4==0?5:k%2);
            if(nearWindow&&j==15)food=5;
            crock(u,top,v,food);
            if(food==5){
                V p(u,top+.036f,v);
                if(welcome&&j==15&&s<0)cakeSlice(p);
                else if(!welcome||j==15)rollAt(p,k,.51f);
                else if((j+(s<0))%4==2)greens(p);
                else if((j+(s<0))%4==3)roast(p);
                else if(k%2)rollAt(p,k,.475f);
            }
            if(k%3!=0||j>12)beaker({x+s*(carried?.303f:.277f),top,v+s*(carried?.209f:.245f)},s,k);
            // Place the spoon beside the plate, with its handle toward the diner.
            float b=v-s*.193f;
            if(k%3!=1)box(u,top+.004f,b,.219f,.008f,.093f,k%2?linen:wine);
            beam({u+s*.113f,top+.015f,b},{u-s*.054f,top+.015f,b+.01f},.011f,bronze);
            cone({u-s*.073f,top+.01f,b+.01f},.012f,.012f,.022f,brass,7);
        }
        for(int j=-1;j<=1;j++){
            float a=z+3.24f*j;
            if(!welcome&&((n==0&&j<1)||(n==1&&j> -1)||(n==4&&j>0)))continue;
            jug({x,runner,a-.467f});
            if(welcome&&j==1){queenCake({x,runner,a+.979f});continue;}
            // A shared bread platter sits between the bowls, not on the bare wood.
            cone({x,runner,a+.526f},.036f,.107f,.157f,ceramic,12);
            cone({x,runner+.036f,a+.526f},.007f,.158f,.158f,brass,12);
            for(int i=0;i<3;i++)
                rollAt(V(x,runner+.043f,a+.526f)+disk(2.0944f*i+.23f)*.078f,i+n,.415f);
            if(welcome||j==1){
                for(int i=0;i<3;i++){
                    V p(x+.041f*(i%2),runner+.043f,a+.883f+i*.084f);
                    orb(p,{.044f,.044f,.042f},Paint(i==1?0xc1ab39:0xb52b1a));
                    cone(p+up(.036f),.021f,.004f,.003f,walnut,5);
                }
            }
        }
    }
    void table(float x,float z){
        const float y=hallY;
        int n=(x<28?0:x<33?2:4)+(z>0);
        for(int j=-2;j<=2;j++)box(x+j*.223f,y+.795f,z,.221f,.119f,tableLength,j%2?panel:ash);
        for(int j=-2;j<=2;j++){
            box(x,y+.387f,z+2.38f*j,.153f,.774f,.177f,walnut);
            box(x,y+.135f,z+2.38f*j,.931f,.151f,.203f,panel);
            box(x,y+.667f,z+2.38f*j,1.006f,.136f,.173f,walnut);
        }
        box(x,y+.269f,z,.091f,.124f,9.82f,panel);
        box(x,y+.868f,z,.349f,.024f,10.478f,wine);
        for(float s:{-1.f,1.f}){
            box(x+s*.55f,y+.754f,z,.024f,.061f,tableLength,walnut);
            box(x,y+.543f,z+s*5.234f,.347f,.691f,.027f,wine);
            onFront(loom::Standard,s);
            box(x,y+.194f,z+s*5.234f,.354f,.033f,.036f,piping);
            for(float u:{.145f,.161f})box(x+s*u,y+.881f,z,.006f,.003f,10.424f,piping);
            for(int j=0;j<16;j++){
                float c=seatZ(z,j);
                int k=seatKey(n,j,s);
                float sideX=x+s*seatOffset(k);
                seat(sideX,y,c,s);
                if((n==5&&j==13&&s<0)||(n==1&&j==12&&s>0)||(n==3&&j==14&&s>0))
                    satchel({sideX-s*.031f,y+.511f,c},s*pi*.5f,walnut);
                float back=sideX+s*.206f;
                box(back,y+1.059f,c,.078f,.046f,.471f,walnut);
                box(back,y+.699f,c,.044f,.343f,.089f,panel);
                for(float a:{-.18f,.18f})cone({back,y+1.077f,c+a},.043f,.035f,.017f,bronze,5);
                if(k%4==0){
                    // Folded dorm scarf left over a chair.
                    box(back+s*.047f,y+.866f,c,.025f,.448f,.164f,wine);
                    box(back,y+1.095f,c,.14f,.029f,.165f,wine);
                    for(float h:{.672f,.703f})box(back+s*.05f,y+h,c,.028f,.012f,.164f,piping);
                }
            }
        }
        for(int j=-1;j<=1;j++)tableLight({x,y+.88f,z+3.24f*j},.183f);
        if(!welcome&&n==1){
            journal({x+.366f,y+.855f,z+3.807f},.135f,green);
            journal({x+.382f,y+.914f,z+3.804f},-.095f,wine);
        }
        size_t begin=m.tris.size();
        layTable(x,z,n);
        if(!exporting)m.hands.push_back({begin,m.tris.size(),world({x,y,z}),up(),0,1,0,diningService,true});
    }
    void roseWindow(float c,bool terrace){
        float y=hallY;
        // Diamond lead and the roundel are painted in the glass shader. The
        // mullions, lancets and reveal throw shadows and have exposed edges.
        auto glass=Paint(0xffdda3,LeadLight);
        if(terrace){
            box(40.037f,y+5.478f,c,.039f,4.944f,3.452f,glass);
            box(39.84f,y+3.081f,c,.44f,.211f,3.52f,walnut);
            for(float s:{-1.f,1.f}){
                box(39.89f,y+1.564f,c+s*1.249f,.293f,3.094f,.145f,walnut);
                box(40.02f,y+1.581f,c+s*1.511f,.091f,3.121f,.459f,glass);
                beam({39.82f,y+2.57f,c+s*1.212f},{39.82f,y+3.054f,c+s*.65f},.106f,ash);
            }
        }else{
            box(40.037f,y+4.47f,c,.039f,6.96f,3.452f,glass);
            box(39.79f,y+1.053f,c,.702f,.159f,3.64f,trim);
        }
        for(float s:{-1.f,1.f}){
            box(39.685f,y+3.693f,c+s*1.646f,.254f,5.31f,.201f,ash);
            box(39.69f,y+5.975f,c+s*1.646f,.332f,.208f,.333f,trim);
            beam({39.681f,y+6.01f,c+s*1.629f},{39.681f,y+7.901f,c},.166f,walnut);
            // Close the spandrels instead of leaving glowing square corners.
            m.triangle(world({39.76f,y+6.01f,c+s*1.842f}),world({39.76f,y+7.93f,c+s*1.842f}),
                       world({39.76f,y+7.93f,c}),plaster);
        }
        for(int k=-1;k<=1;k++)for(float s:{-1.f,1.f}){
            float z=c+k*1.095f;
            beam({39.858f,y+5.39f,z+s*.53f},{39.858f,y+6.092f,z},.079f,walnut);
            box(39.853f,y+(terrace?4.371f:3.426f),z+s*.533f,.162f,terrace?2.796f:4.686f,.062f,walnut);
        }
        for(int j=0;j<16;j++){
            auto edge=[&](int i){float a=tau*i/16;return V(39.803f,y+6.83f+.495f*sinf(a),c+.495f*cosf(a));};
            beam(edge(j),edge(j+1),.079f,ash);
            if(j%2==0)beam(edge(j),{39.802f,y+6.83f,c},.038f,bronze);
        }
    }
    void pendant(float v){
        V hub(dining::centre,dining::wheelY,v);
        cone(hub+up(1.64f),2.831f,.031f,.031f,iron,6);
        cone(hub+up(1.52f),.255f,.162f,.078f,bronze,8);
        for(int i=0;i<16;i++){
            V a=disk(i*pi/8),b=disk((i+1)*pi/8),p=hub+a*dining::wheelR,q=hub+b*dining::wheelR;
            beam(p,q,.081f,iron);beam(p-up(.16f),q-up(.16f),.049f,bronze);
            beam(p,p-up(.19f),.049f,iron);
            if(i%4==0)beam(p,hub+up(1.66f),.04f,iron);
            V l=p+a*dining::cupReach+up(.161f);
            beam(p,l,.047f,bronze);
            cone(l,.067f,.041f,.11f,brass,8);
            cone(l+up(.067f),.193f,.042f,.042f,ivory,7);
            cone(l+up(.26f),.147f,.041f,.002f,lampGlass,7);
            if(i%2==0)cone(p-up(.311f),.14f,.005f,.063f,brass,6);
        }
    }
    void garland(V a,V b,float drop,int n,bool petals){
        auto sag=[&](float t){return mix(a,b,t)-up(4*drop*t*(1-t));};
        const Paint dyes[]={wine,piping,Paint(0xd54634,Fabric),green,Paint(0x445178,Fabric),linen};
        for(int i=0;i<n;i++){
            V p=sag(float(i)/n),q=sag(float(i+1)/n),c=(p+q)*.5f;
            beam(p,q,.017f,bronze);
            V axis=unit(q-p),front=unit(cross(axis,up()));
            Paint tint=dyes[(i*5+i/3+n)%(petals?6:3)];
            if(petals){
                float r=len(q-p)*.59f;
                V o=c-up(.086f);
                for(int j=0;j<7;j++){
                    auto at=[&](int k){float v=tau*k/7;return o+axis*(cosf(v)*r)+up(sinf(v)*r)+front*(k%2?.021f:0.f);};
                    m.triangle(world(o),world(at(j)),world(at(j+1)),tint);
                }
            }else{
                V tail=c-up(.393f+.067f*sinf(i*2.31f))+front*(.133f*sinf(2.19f*i));
                m.triangle(world(mix(p,q,.045f)),world(mix(p,q,.955f)),world(tail),tint);
            }
        }
    }
    void welcomeSign(){
        // Local +X is screen left from the entrance. One sagging length of
        // cotton, hand-lettered on the hall side, just above the serving hatches.
        auto cloth=[](float u,float v){
            return V(31-u,hallY+4.186f+v+.038f*u*u,-20.197f+.047f*cosf(u*4.11f));
        };
        for(int i=0;i<48;i++){
            float a=(i-24)*.157f,b=a+.157f;
            m.quad(world(cloth(a,-.729f)),world(cloth(b,-.729f)),world(cloth(b,.729f)),world(cloth(a,.729f)),ivory);
            for(float v:{-.694f,.694f})beam(cloth(a,v),cloth(b,v),.032f,bronze);
        }
        // The lettering is ink in the material. Only the ties and rail are solid.
        for(float s:{-1.f,1.f}){
            V eye=cloth(s*3.7f,.67f);
            beam(eye,{31-s*3.84f,hallY+5.538f,-20.59f},.031f,bronze);
            orb(eye,{.073f,.073f,.039f},brass);
        }
    }
    void framedCanvas(V mount,int panelIndex,float w,float scale,FrameTrim trimStyle){
        const bool river=panelIndex<0;
        const V right=river?V(1,0,0):V(0,0,1),normal=cross(up(),right);
        const bool landscape=panelIndex==1||panelIndex==4;
        const float h=river?w*.5f:w*1.53f;
        auto point=[&](float x,float y,float depth){
            return world(mount+right*x+up(y)+normal*(depth*scale));
        };
        // Trace one mitred profile round the opening. Adjacent bands share
        // their vertices, so there are no coplanar strips at the corners.
        auto edge=[&](int i,float border,float depth){
            return point((i<2?-1:1)*(.5f*w+border*scale),
                         (i==0||i==3?-1:1)*(.5f*h+border*scale),depth);
        };
        const int sheet=river?loom::Homeward:loom::HallCycle;
        auto uv=[&](float u,float v){
            if(river)return loom::pack(u,v);
            // Leave 14 source pixels inside every cut for filtering.
            return loom::pack((panelIndex%3+.034f+.932f*u)/3,
                              (panelIndex/3+.023f+.954f*v)/2);
        };
        constexpr float canvas=.057f;
        m.quad(edge(0,0,canvas),edge(1,0,canvas),edge(2,0,canvas),edge(3,0,canvas),ivory);
        printPair(m.tris.size()-2,sheet,uv(0,1),uv(0,0),uv(1,0),uv(1,1));
        const Paint leaf(0xf1c471,Gilt),bole(0x9d622e,Gilt),dark(0x42231e,Wood);
        const Paint timber=landscape?Paint(0x794126,Wood):walnut;
        float last=0,front=canvas;
        auto mould=[&](float border,float depth,Paint paint){
            for(int i=0;i<4;i++){
                int j=(i+1)%4;
                m.quad(edge(i,last,front),edge(i,border,depth),
                       edge(j,border,depth),edge(j,last,front),paint);
            }
            last=border;front=depth;
        };
        mould(.012f,.085f,bole);mould(.031f,.096f,leaf);mould(.044f,.083f,bole);
        // A single gold slip inside the small wooden frames. Keep the
        // second bead for the larger portraits and the painting over the door.
        if(trimStyle==FrameTrim::Wood){
            mould(.068f,.081f,dark);mould(.179f,.117f,timber);
        }else{
            mould(.061f,.082f,dark);mould(.113f,.123f,timber);mould(.13f,.143f,dark);
            mould(.152f,.146f,leaf);mould(.167f,.128f,bole);mould(.194f,.127f,timber);
        }
        mould(.214f,.103f,dark);mould(.214f,-.003f,walnut);
        if(trimStyle!=FrameTrim::Stars)return;
        // Four small gilded stars set into the outer bead. The points are
        // raised facets so only the side facing a lamp catches the light.
        for(float sx:{-1.f,1.f})for(float sy:{-1.f,1.f}){
            float x=sx*(w*.5f+.14f*scale),y=sy*(h*.5f+.14f*scale);
            auto tip=[&](int i){
                float a=i*pi/8,r=scale*(i%2?.031f:i%4?.056f:.088f);
                return point(x+cosf(a)*r,y+sinf(a)*r,.141f);
            };
            for(int i=0;i<16;i++)m.triangle(point(x,y,.17f),tip(i+1),tip(i),i%2?leaf:bole);
        }
    }
    void diningPortal(){
        // A low return of the oak panelling fits under the two pinboards.
        // Leave the working width of the doorway and the hearth apron free.
        const float y=hallY;
        for(float s:{-1.f,1.f}){
            float x=31+s*5.21f;
            box(x,y+.974f,11.81f,7.22f,1.948f,.115f,panel);
            for(float h:{.17f,1.817f})box(x,y+h,11.73f,7.22f,.148f,.106f,walnut);
            box(x,y+1.972f,11.737f,7.22f,.117f,.199f,ash);
            for(int i=0;i<=7;i++)box(x+(i-3.5f)*1.01f,y+.997f,11.729f,.091f,1.523f,.072f,walnut);
            float jamb=31+1.496f*s;
            box(jamb,y+1.66f,11.662f,.128f,3.32f,.082f,panel);
            box(jamb,y+3.206f,11.69f,.383f,.138f,.267f,ash);
            float bracket=31+s*dining::doorLampOffset;
            box(bracket,y+3.196f,11.779f,.182f,.938f,.151f,walnut);
            box(bracket,y+3.534f,11.492f,.129f,.107f,.64f,bronze);
            beam({bracket,y+3.198f,11.735f},{bracket,y+3.523f,11.38f},.066f,bronze);
            lamp(bracket,y+2.964f,11.26f,.445f,.147f);
        }
        box(31,y+3.588f,11.694f,3.974f,.134f,.33f,walnut);
        box(31,y+3.66f,11.641f,4.014f,.032f,.293f,brass);
        framedCanvas({31,y+6.41f,11.819f},-1,6.38f,1.28f,FrameTrim::Stars);
    }
    void gallery(){
        float y=hallY;
        // On the pier between II and III, service notices are visible from
        // both queues. Nothing projects into the staff arch or the return.
        box(33.767f,y+1.57f,-21.762f,1.839f,1.467f,.14f,walnut);
        box(33.767f,y+1.57f,-21.679f,1.687f,1.321f,.042f,chalkboard);
        box(33.767f,y+.846f,-21.627f,1.939f,.096f,.263f,ash);
        for(int j=0;j<4;j++){
            float x=33.195f+j*.372f,h=y+1.687f+.142f*sinf(j*4.61f);
            box(x,h,-21.648f,.321f,.477f,.009f,linen);
            onFront(loom::Notice,1,j);
            orb({x,h+.204f,-21.633f},.021f,j%2?brass:wine);
        }
        for(int j=0;j<3;j++){
            float x=33.22f+.543f*j;
            for(int i=0;i<=j;i++)
                box(x+.042f*(i-.5f*j),y+1.117f,-21.651f,.02f,.135f,.006f,ivory);
            box(x+.132f,y+1.118f,-21.651f,.144f,.017f,.006f,linen);
        }
        for(float x:passX){
            for(float h:{.097f,.776f})box(x,y+h,-21.621f,x<27?2.124f:2.837f,.054f,.061f,ash);
            for(float s:{-1.f,1.f}){
                float v=x+s*(x<27?.766f:1.028f);
                box(v,y+.419f,-21.631f,.043f,.637f,.047f,ash);
            }
        }
        for(float x:{22.68f,28.22f,33.732f,39.34f}){
            box(x,y+6.643f,-21.694f,.268f,7.523f,.356f,walnut);
            for(float s:{-1.f,1.f})beam({x,y+7.46f,-21.59f},{x+s*2.5f,y+10.184f,-21.59f},.261f,ash);
        }
        for(float u:passX){
            banner(u,y+7.053f,-21.411f,2.821f,4.432f,1);
            lamp(u,y+2.428f,-20.72f,.55f,.157f);
            for(float s:{-1.f,1.f})lamp(u+s*1.783f,y+5.238f,-21.233f,1.47f,.152f);
        }
        box(31,y+3.128f,-21.234f,17.61f,.374f,1.51f,walnut);
        for(float h:{3.038f,3.332f,4.356f}){
            box(31,y+h,-20.52f,17.64f,.101f,.211f,panel);
            box(31,y+h+.051f,-20.443f,17.64f,.027f,.127f,bronze);
        }
        for(int i=-34;i<=34;i++){
            bool post=i%4==0;
            float x=31+i*.256f;
            box(x,y+3.864f,-20.538f,post?.131f:.064f,1.005f,.119f,walnut);
            if(post){
                cone({x,y+4.445f,-20.538f},.153f,.092f,.035f,bronze);
                beam({x,y+2.82f,-21.595f},{x,y+3.046f,-20.68f},.092f,panel);
            }
        }
        for(float x:{22.79f,27.62f,34.22f,39.27f})pot(x,y+3.341f,-20.999f);
        if(welcome){
            welcomeSign();
            for(float s:{-1.f,1.f})garland({31+3.73f*s,y+5.421f,-20.36f},{31+8.45f*s,y+5.44f,-20.53f},1.619f,23,true);
        }
    }
    void diningChimney(){
        // A masonry pier on the same foundation as the hall. Its shoulders
        // narrow above the eaves into two brick flues with weathering courses.
        const float c=dining::fireZ,x=dining::slabX+1.539f;
        const Paint soot(0x281e1c),burnt(0x894637,Brick);
        box(x,18.85f,c,1.487f,25.7f,3.218f,stone);
        box(x,13.28f,c,1.69f,14.55f,3.54f,stone);
        box(x,20.57f,c,1.82f,.43f,3.69f,trim);
        for(float s:{-1.f,1.f}){
            box(x+.683f,26.19f,c+1.46f*s,.27f,10.86f,.307f,trim);
            box(40.f,hallY+5.59f,c+1.826f*s,.52f,11.22f,.607f,stone);
        }
        box(40.049f,hallY+6.97f,c,.445f,8.53f,3.146f,stone);
        for(float h:{23.66f,29.12f,31.6f})box(x,h,c,1.696f,.206f,3.48f,trim);
        for(int i=0;i<4;i++)
            box(x,31.77f+i*.197f,c,1.47f-.087f*i,.204f,3.19f-.251f*i,stone);
        box(x,32.492f,c,1.355f,.253f,2.61f,trim);
        for(float s:{-1.f,1.f}){
            float v=c+.614f*s;
            box(x,34.31f,v,.862f,3.45f,.923f,burnt);
            for(float h:{32.79f,35.51f,35.79f})box(x,h,v,.973f,.125f,1.03f,clay);
            box(x,36.049f,v,1.099f,.205f,1.111f,trim);
            cone({x,36.13f,v},.68f,.4f,.31f,burnt,10);
            cone({x,36.76f,v},.154f,.34f,.377f,clay,10);
            cone({x,36.913f,v},.007f,.285f,.285f,soot,10);
        }
    }
    void diningHearth(){
        diningChimney();
        const float y=hallY,c=dining::fireZ,x=dining::slabX;
        box(x+.7f,y+1.327f,c,.282f,2.635f,2.481f,dark);
        box(x+.623f,y+2.788f,c,1.233f,.247f,3.424f,walnut);
        box(x+.535f,y+2.914f,c,1.167f,.082f,3.527f,ash);
        box(x+.465f,y+.099f,c,.93f,.194f,2*dining::slabHalf,stone);
        for(float s:{-1.f,1.f}){
            for(int i=0;i<5;i++)box(x+.545f,y+.174f+i*.351f,c+s*1.286f,.721f,.343f,.478f,trim);
            box(x+.539f,y+1.702f,c+s*1.294f,.86f,.173f,.581f,stone);
            lamp(x+.086f,y+2.14f,c+s*1.417f,.42f,.133f);
        }
        mantelFlowers();
        for(int j=0;j<13;j++){
            auto arch=[&](int k){float a=k*pi/13;return V(x+.497f,y+1.739f+.773f*sinf(a),c+1.271f*cosf(a));};
            V a=arch(j),b=arch(j+1),t=unit(b-a);
            m.box(world((a+b)*.5f),across*(j==6?.443f:.359f),
                  axis*(a.z-b.z)*.491f+up((a.y-b.y)*.491f),(axis*t.y-up(t.z))*.209f,j%2?stone:trim);
        }
        for(int i=0;i<8;i++)for(int j=-2;j<=2;j++){
            float z=c+j*.472f+.099f*(i%2);
            box(x+.545f,y+.359f+i*.216f,z,.068f,.207f,.46f,Paint(0x4e2a25,Brick));
        }
        box(dining::flameX,y+.917f,c,.012f,1.303f,2.044f,Paint(0xd80502,Bulb));
        for(int j=0;j<8;j++){
            float z=c-.84f+j*.237f;
            m.rod(world({x+.201f,y+.296f,z}),world({x+.509f,y+.351f,z+.203f}),.085f,walnut,7);
            box(dining::grateX+.004f,y+.394f,z,.056f,.566f,.032f,iron);
        }
        for(float h:{.279f,.59f})box(dining::grateX,y+h,c,.052f,.066f,2.144f,iron);
        for(int k=0;k<3;k++){
            float z=c-.443f+.391f*k;
            m.rod(world({x+.244f,y+.416f,z-.372f}),world({x+.383f,y+.49f+.053f*k,z+.331f}),.088f,Paint(0x391d15,Wood),9);
        }
        // Mantel silk faces the aisles. Real rail, two brass supports and a fringed hem.
        using loom::pack;
        box(x+.374f,y+5.343f,c,.082f,4.108f,2.38f,wine);
        printPair(m.tris.size()-2,loom::Mantel,pack(0,1),pack(0,0),pack(1,0),pack(1,1));
        for(float h:{3.28f,7.43f})box(x+.334f,y+h,c,.137f,.107f,2.596f,brass);
        for(float s:{-1.f,1.f})box(x+.383f,y+7.43f,c+s*1.252f,.223f,.152f,.074f,bronze);
    }
