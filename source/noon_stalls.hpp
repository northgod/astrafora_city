    // Market components are packed in contiguous ranges. The static
    // interchange mesh is a noon set, without any background performers.
    void daily(size_t a,int bay,noon::Part kind,V pivot={},V pole=up(),float angle=0,float phase=0){
        if(m.staticExport||m.tris.size()==a)return;
        float travel=0;
        if(angle>0){
            float radius=0;
            for(size_t i=a;i<m.tris.size();i++){
                auto& t=m.tris[i];
                for(V pt:{t.a,t.a+t.e,t.a+t.f})
                    radius=fmaxf(radius,len(cross(pt-world(pivot),vec(pole))));
            }
            travel=.001f+radius*angle;
        }
        m.hands.push_back({a,m.tris.size(),world(pivot),vec(pole),phase,1,angle,
                           noon::first-8*bay-int(kind),true,travel});
    }
    void stick(V a,V b,float r,float end,Paint c,int n=6){
        m.rod(world(a),world(b),r,c,n,end);
    }
    // A tailored ellipse. Only exposed ends need caps.
    void taper(V a,V b,V f,float w,float d,float W,float D,Paint c,int n=8,bool cap=false){
        V u=rightOf(f);
        auto oval=[&](V p,int i,float x,float z){
            float t=tau*(i%n)/n;
            return p+u*(x*cosf(t))+f*(z*sinf(t));
        };
        V e=a+u*w,g=b+u*W;
        for(int i=1;i<=n;i++){
            V j=oval(a,i,w,d),k=oval(b,i,W,D);
            face(e,g,k,j,c);
            if(cap){tri(b,g,k,c);tri(a,e,j,c);}
            e=j;g=k;
        }
    }
    void seal(V p,V f,float radius){
        disc(p,f,radius,.01f,Paint(0x942f32,Plain),10);
        star(p+f*.003f,rightOf(f),up(),radius*.78f,gilt,bronze);
    }
    void paper(V o,V f,float w,float h,int number){
        V u=rightOf(f);
        auto at=[&](float i,float j){return o+u*(i*w)+up(j*h);};
        auto stripe=[&](float a,float b,float k,float y,Paint c){
            V t=f*.0021f;
            face(at(a,y)+t,at(b,y)+t,at(b,y+k)+t,at(a,y+k)+t,c);
        };
        face(at(-.5f,-.5f),at(.5f,-.5f),at(.5f,.5f),at(-.5f,.5f),number%2?Paint(0xe0c894):Paint(0xf6ead0));
        stripe(-.421f,.419f,.012f,.33f,bronze);
        ball(at(0,.457f),.0147f,gilt,6);
        if(number%3==2){
            for(int i=0;i<6;i++){
                float t=tau*i/6;
                bar(at(0,.054f)+f*.003f,at(.31f*cosf(t),.054f+.204f*sinf(t))+f*.003f,f,.007f,.002f,bronze);
            }
            ring(at(0,.054f)+f*.006f,f,w*.29f,.007f,.002f,verdigris,16);
            star(at(0,.054f)+f*.008f,u,up(),w*.127f,bronze,verdigris);
        }else{
            stripe(-.234f,.234f,.039f,.229f,door);
            for(int i=0;i<8;i++){
                float y=.14f-.048f*i;
                for(int j=0;j<4;j++){
                    float start=-.411f+.207f*j;
                    stripe(start,start+.118f+.023f*((i*7+j*5+number)%4),.009f,y,honey);
                }
            }
        }
        stripe(-.401f,.021f,.01f,-.337f,bronze);
        seal(at(.303f,-.34f)+f*.013f,f,.078f*w);
    }
    void announcements(){
        V o=noon::board,f=-along(),u=side();
        slab(o+up(1.54f),f,4.94f,1.57f,.16f,door);
        for(int j=0;j<16;j++)
            slab(o+up(1.54f)+f*.08f+u*((j-7.5f)*.302f),f,.294f,1.528f,.047f,j%4?honey:door);
        for(float s:{-1.f,1.f}){
            V p=o+u*(s*2.48f);
            pillar(p-up(.82f),1.38f,.242f,.19f,grey);
            slab(p+up(1.42f),f,.177f,2.32f,.264f,door);
            ball(p+up(2.591f),.105f,gilt);
            for(float y:{.63f,2.305f})slab(p+up(y),f,.224f,.081f,.306f,bronze);
            bar(p+up(2.475f)+f*.39f,o+up(2.94f)+f*.39f,f,.114f,.146f,honey);
        }
        for(float y:{.75f,2.319f})slab(o+up(y),f,5.13f,.162f,.41f,door);
        gableRoof(o+up(2.53f),f,5.344f,.83f,.435f);
        star(o+up(2.683f)+f*.429f,u,up(),.177f,bronze,gilt);
        for(int i=0;i<7;i++){
            float w=i==3?.763f:.477f+.064f*(i%2);
            paper(o+u*((i-3)*.664f)+f*.119f+up(1.54f+.079f*sinf(i*5.f)),f,w,w*1.39f,i);
        }
        slab(o+up(.863f)+f*.22f,f,3.46f,.082f,.266f,honey);
    }
    void frame(int id,V o,V f){
        auto &b=noon::rows[id];
        V u=rightOf(f);Paint dye(b.dye,Fabric),border(b.edge,Fabric),flax(0xffecd0,Fabric);
        V peak=o+up(3.16f),front=o+f*1.594f+up(2.392f),back=o-f*1.372f+up(2.47f);
        for(float s:{-1.f,1.f}){
            V d=u*(s*2.13f);
            for(float w:{-1.23f,1.256f}){
                V p=o+d+f*w;
                slab(p+up(1.127f),f,.103f,2.986f,.105f,door);
                slab(p+up(.173f),f,.231f,.415f,.239f,honey);
                for(float y:{.34f,2.205f,2.434f})slab(p+up(y),f,.127f,.066f,.134f,bronze);
                rail(p+up(1.851f),p+up(2.372f)-u*(s*.49f),.085f,honey);
            }
            rail(back+d,peak+d,.11f,honey);
            rail(peak+d,front+d,.107f,honey);
            slab(o+d+up(1.599f),f,.112f,3.27f,.122f,door);
            pillar(peak+d-up(.059f),.33f,.12f,.022f,bronze);
            ball(peak+d+up(.238f),.059f,gilt,6);
            for(float y:{.376f,.751f})rail(o+d-f*1.226f+up(y),o+d+f*1.21f+up(y),.078f,honey);
        }
        for(V beam:{front,peak,back})slab(beam-up(.036f),f,4.83f,.087f,.092f,door);
        for(int i=0;i<14;i++){
            float w=(i-7)*.336f;
            V a=u*w,d=u*(w+.336f);
            Paint cloth=(i+id)%2?dye:flax;
            for(V e:{front,back}){
                V c=mix(peak,e,.56f)-up(.079f);
                face(peak+a,peak+d,c+d,c+a,cloth);
                face(c+a,c+d,e+d,e+a,cloth);
            }
        }
        // Worn boards, open shelves and a counter facing the pedestrian.
        for(float y:{.864f,.362f}){
            slab(o+f*.783f+up(y),f,4.448f,.116f,.854f,door);
            for(int j=0;j<5;j++)
                slab(o+f*(.781f+(j-2)*.17f)+up(y+.073f),f,4.53f,.041f,.166f,j%2?honey:plank);
        }
        for(float x:{-1.98f,0.f,1.98f})for(float z:{.46f,1.075f})
            slab(o+u*x+f*z+up(.34f),f,.117f,1.098f,.128f,door);
        for(int j=0;j<15;j++)
            slab(o+up(.51f)+u*((j-7)*.284f)+f*1.125f,f,.279f,.714f,.054f,j%3?honey:plank);
        for(float x:{-1.79f,1.79f}){
            V p=o+up(.506f)+f*1.177f+u*x;
            slab(p,f,.511f,.778f,.04f,dye);
            for(float k:{-.202f,.202f})slab(p+u*k+f*.021f,f,.024f,.74f,.012f,flax);
            star(p+f*.026f,u,up(),.161f,leaf,gilt);
        }
        for(float y:{.61f,1.263f,1.794f}){
            slab(o-f*1.053f+up(y),f,4.138f,.088f,.373f,honey);
            for(float s:{-1.f,1.f})slab(o+u*(s*1.811f)-f*1.07f+up(y-.14f),f,.128f,.291f,.247f,door);
        }
        for(int j=0;j<7;j++){
            V p=o-f*1.071f+up(1.307f)+u*((j-3)*.507f);
            if(b.goods==noon::Books||b.goods==noon::Maps||b.goods==noon::Cloth){
                for(int k=0;k<3;k++)slab(p+up(.062f+.109f*k),f,.371f,.094f,.312f,k==1?border:dye);
            }else{
                pillar(p,.261f,.121f,.151f,j%2?verdigris:honey);
                pillar(p+up(.256f),.076f,.153f,.067f,j%2?patina:bronze);
                pillar(p+up(.317f),.041f,.069f,.069f,door);
                pillar(p+up(.139f),.089f,.145f,.156f,flax);
            }
        }
        // The emblem is a silhouette cut out of a small gilt brass sheet.
        V sign=front+u*1.587f-up(.501f)+f*.045f;
        for(float x:{-.159f,.159f})rail(sign+u*x,sign+u*x+up(.544f),.017f,iron);
        disc(sign,f,.291f,.076f,dye,18);
        ring(sign+f*.024f,f,.278f,.041f,.036f,gilt,18);
        V q=sign+f*.047f;
        if(b.goods==noon::Flowers||b.goods==noon::Herbs)flower(q,f,.198f,.031f,.025f,leaf);
        else if(b.goods==noon::Orchard||b.goods==noon::Spice){
            disc(q,f,.131f,.014f,leaf,12);bar(q+up(.113f),q+up(.207f)+u*.078f,f,.04f,.016f,gilt);
        }else if(b.goods==noon::Books){
            for(float s:{-1.f,1.f}){
                V a=q+u*(s*.013f)-up(.026f),b=q+u*(s*.17f)+up(.036f);
                face(a-up(.108f),b-up(.111f),b+up(.102f),a+up(.103f),leaf);
                bar(a-up(.143f),b-up(.146f),f,.017f,.014f,gilt);
            }
        }else if(b.goods==noon::Maps){
            ring(q,f,.149f,.019f,.018f,leaf,12);
            star(q+f*.021f,u,up(),.209f,gilt,leaf);
        }else if(b.goods==noon::Honey){
            for(int i=-1;i<=1;i++){
                V a=q+u*(i*.081f);
                disc(a,f,.097f,.031f,leaf,10);
                bar(a+f*.012f+up(.096f),a+f*.012f-up(.017f)+u*.059f,f,.021f,.015f,dye);
            }
            bar(q-u*.168f-up(.127f),q+u*.168f-up(.127f),f,.026f,.012f,gilt);
        }else star(q,u,up(),.213f,gilt,leaf);
    }
    void valance(int id,V o,V f){
        V u=rightOf(f),e=o+f*1.612f+up(2.389f);
        Paint flax(0xffecd0,Fabric),dye(noon::rows[id].dye,Fabric);
        size_t start=m.tris.size();
        for(int i=0;i<14;i++){
            V a=e+u*((i-7)*.336f);
            Paint c=(i+id)%2?dye:flax;
            auto tip=[&](int k){
                float d=k*.25f;
                return a+u*(.336f*d)+f*(.024f*sinf(i*pi+d*pi))-up(.165f+.092f*sinf(pi*d));
            };
            for(int k=0;k<4;k++){
                V l=tip(k),r=tip(k+1);
                face(a+u*(k*.084f),a+u*((k+1)*.084f),r,l,c);
                face(l,r,r-up(.018f),l-up(.018f),Paint(noon::rows[id].edge,Fabric));
            }
        }
        daily(start,id,noon::Hem,e,u,.316f,id*1.816f);
    }

    void spray(V p,V f,unsigned tint,bool herbs,int seed){
        V u=rightOf(f);
        for(int i=0;i<12;i++){
            float a=i*2.4f+seed;
            V d=u*cosf(a)+f*sinf(a),q=p+d*(.071f+.128f*(i/12.f))+up(.354f+.146f*sinf(a*2.7f));
            stick(p,q,.008f,.004f,Paint(0x56642c),4);
            for(int s:{-1,1}){
                V b=mix(p,q,.44f),x=u*(s*.137f)+d*.061f;
                V k=b+x+up(.117f),y=rightOf(unit(x))*.031f;
                face(b,mix(b,k,.46f)+y,k,mix(b,k,.46f)-y,s<0?Paint(0x497337):Paint(0x809941));
            }
            if(herbs){
                stick(q,q+up(.126f),.027f,.006f,i%4?Paint(0x8e7aaa):Paint(0xb0bf76),4);
            }else{
                Paint dye(i%6?tint:0xfff4c6);
                for(int j=0;j<5;j++){
                    float t=a+tau*j/5;
                    V r=u*cosf(t)+f*sinf(t);
                    tri(q,q+r*.073f+up(.058f),q+(r+rightOf(r)*1.18f)*.044f+up(.034f),dye);
                }
                ball(q+up(.021f),.021f,Paint(0xffbd3b),5);
            }
        }
    }
    void stock(int id,V o,V f){
        V u=rightOf(f);
        auto& b=noon::rows[id];
        const unsigned fruit[]={0xb52420,0xb3b93c,0xe77a27,0x582957},
            petals[]={0xf3b736,0xa1203c,0x9c7acb,0xf6868a},
            binding[]={0x932f25,0x285469,0x517442,0x6f3149};
        Paint parchment(0xead7ac),willow(0xc99154,Wood);
        for(int j=0;j<4;j++){
            V p=o+up(.96f)+u*((j-1.5f)*1.013f)+f*.788f;
            Paint dye(binding[(id+j)%4],Fabric);
            slab(p+up(.039f),f,.971f,.077f,.739f,plank);
            for(float s:{-1.f,1.f}){
                slab(p+up(.124f)+u*(s*.475f),f,.036f,.17f,.718f,honey);
                for(float y:{.091f,.174f})slab(p+up(y)+f*(s*.353f),f,.972f,.061f,.024f,willow);
            }
            for(float s:{-.381f,.381f})slab(p+up(.124f)+u*s+f*.37f,f,.052f,.211f,.041f,honey);
            paper(p+up(.129f)+f*.382f,f,.225f,.149f,j);
            p+=up(.083f);
            if(b.goods==noon::Orchard){
                for(int k=0;k<2;k++)for(int x=0;x<5-k;x++)for(int z=0;z<4-k;z++){
                    V q=p+u*((x-2+k*.5f)*.177f)+f*((z-1.5f+k*.5f)*.162f)+up(.085f+.126f*k+.012f*sinf(x*7+z*5.f));
                    ball(q,.081f+.007f*sinf(x*6.7f+z*3.f),Paint(fruit[j])*(1-.056f*((3*x+z)%5)),6);
                    if(k&&(x+z)%2==0)tri(q+up(.064f),q+up(.1f)+u*.05f,q+up(.1f)+f*.082f,Paint(0x5d7738));
                }
            }else if(b.goods==noon::Honey){
                for(int i=0;i<6;i++){
                    V q=p+u*((i/2-1)*.29f)+f*((i%2-.5f)*.326f);
                    if(j==2){
                        pillar(q,.23f,.104f,.128f,Paint(0xb95515));
                        pillar(q+up(.228f),.067f,.142f,.091f,parchment);
                        pillar(q+up(.186f),.033f,.131f,.135f,dye);
                    }else{
                        taper(q,q+up(.095f),f,.11f,.138f,.144f,.153f,Paint(0xb95217));
                        taper(q+up(.095f),q+up(.169f),f,.144f,.153f,.093f,.101f,Paint(0xe79234),8,true);
                        for(int h=-1;h<=1;h++)
                            bar(q+u*(h*.056f-.021f)+up(.174f)-f*.046f,q+u*(h*.056f+.013f)+up(.174f)+f*.04f,u,.018f,.013f,parchment);
                    }
                }
            }else if(b.goods==noon::Flowers||b.goods==noon::Herbs){
                for(float s:{-.218f,.218f}){
                    V q=p+u*s+f*(s*.46f);float h=.264f+.064f*((j+id)%3);
                    pillar(q,h,.123f,.16f,j%2?patina:Paint(0xa6472c));
                    pillar(q+up(h),.042f,.177f,.181f,j%2?bronze:honey);
                    spray(q+up(h),f,petals[j],b.goods==noon::Herbs,j+(s<0?4:1));
                }
            }else if(b.goods==noon::Spice){
                for(float s:{-.218f,.218f})for(float d:{-.145f,.145f}){
                    V q=p+u*s+f*d;
                    pillar(q,.18f,.123f,.149f,parchment);
                    pillar(q+up(.17f),.051f,.164f,.151f,willow);
                    pillar(q+up(.222f),.131f,.149f,.023f,Paint(fruit[(j+int(d<0))%4]));
                }
            }else if(b.goods==noon::Cloth||b.goods==noon::Maps){
                bool bolt=b.goods==noon::Cloth;
                float r=bolt?.146f:.088f;
                int n=bolt?3:5;
                for(int i=0;i<2;i++)for(int k=0;k<n-i;k++){
                    V q=p+u*((2*k-n+1+i)*r)+up(r*(1+i*1.74f));
                    float z=.295f-.021f*((j+k)%3);
                    stick(q-f*.295f,q+f*z,r,r,bolt?Paint(binding[(j+k)%4],Fabric):parchment,8);
                    stick(q,q+f*.043f,r+.006f,r+.006f,bolt?parchment:dye,8);
                    disc(q+f*(z+.006f),f,r*.54f,.017f,honey,7);
                }
            }else for(float s:{-.216f,.216f}){
                for(int k=0;k<3+(j+int(s>0))%3;k++){
                    V q=p+u*(s+.017f*sinf(k*4.f+j))+up(.048f+k*.105f);
                    Paint c(binding[(k+j)%4]);
                    slab(q,f,.363f,.08f,.461f,parchment);
                    slab(q+f*.234f,f,.39f,.096f,.039f,c);
                    for(float t:{-1.f,1.f}){
                        slab(q+up(.044f*t),f,.39f,.014f,.51f,c);
                        slab(q+u*(.13f*t)+f*.256f,f,.014f,.081f,.012f,gilt);
                    }
                }
            }
        }
    }
    // The fruit and bread vendors wheel a smaller load onto the apron.
    // Two resting stays take the load off the handles during the market.
    void pushcart(const noon::Cart& cart){
        V p=foot(cart.p.x,cart.p.z),u=side(),f=along();
        bool apples=cart.bay==1;
        Paint dye(noon::rows[cart.bay].dye,Fabric);
        for(float t:{-1.f,1.f}){
            V wheel=p+u*(t*.511f)+up(.368f);
            ring(wheel+u*(t*.054f),u*t,.329f,.076f,.104f,honey,18);
            ring(wheel+u*(t*.059f),u*t,.37f,.017f,.114f,iron,18);
            disc(wheel+u*(.088f*t),u*t,.087f,.171f,bronze,9);
            for(int i=0;i<10;i++){
                float a=tau*i/10;
                rail(wheel,wheel+(f*cosf(a)+up(sinf(a)))*.315f,.035f,honey);
            }
            V leg=p+u*(t*.34f);
            rail(leg-up(.029f)+f*.519f,leg+up(.619f)+f*.41f,.071f,door);
            rail(leg+up(.401f)-f*.71f,leg+up(.721f)+f*1.332f,.066f,honey);
            for(float z:{-.684f,.684f})
                slab(p+f*z+up(.727f)+u*(.407f*t),f,.062f,.494f,.061f,door);
        }
        stick(p+up(.37f)-u*.55f,p+up(.37f)+u*.55f,.075f,.075f,iron);
        slab(p+up(.597f),f,.874f,.093f,1.416f,door);
        for(float t:{-1.f,1.f})for(int j=0;j<3;j++){
            V c=p+up(.688f+j*.091f);
            slab(c+u*(.403f*t),f,.049f,.078f,1.322f,plank);
            slab(c+f*(.69f*t),f,.798f,.078f,.038f,honey);
        }
        V center=p+up(.85f);
        for(float t:{-1.f,1.f}){
            V q=center+u*(.451f*t);
            slab(q,u,.546f,.436f,.017f,dye);
            star(q+u*(t*.014f),f,up(),.17f,leaf,gilt);
        }
        for(int j=-1;j<=1;j++){
            V c=center+f*(j*.433f);
            taper(c-up(.147f),c+up(.083f),f,.24f,.14f,.354f,.212f,Paint(0xc08848,Wood),8,true);
            for(int i=0;i<9;i++){
                V q=c+u*((i/3-1)*.208f)+f*((i%3-1)*.111f)+up(i==4?.19f:.117f);
                if(apples)ball(q,.088f,Paint(j==1?0xaebb42:i%3?0xa32c22:0xf4982e),6);
                else stick(q-u*.101f,q+u*.092f,.068f,.074f,Paint(i%2?0xe6a03d:0xc27625));
            }
        }
    }
    void marketDay(){
        announcements();
        for(int id=0;id<noon::count;id++){
            auto& b=noon::rows[id];V o=foot(b.p.x,b.p.z);
            size_t start=m.tris.size();
            frame(id,o,b.f);stock(id,o,b.f);
            for(auto& cart:noon::carts)if(cart.bay==id)pushcart(cart);
            daily(start,id,noon::Stand);
            valance(id,o,b.f);
        }
        if(!m.staticExport)for(auto& a:noon::residents)person(a);
    }
