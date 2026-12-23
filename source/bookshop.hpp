// Block methods. One ground-floor shop replaces the old painted bay.
// Furniture uses its own deterministic sequence. It cannot re-roll the street.
void bookshopFloor(const Front& m){
    const V X=rightOf(m.f),Z=m.f,Y=up();
    const Paint walnut(0x603728,Wood),honey(0xb47740,Wood),rub(0xd89853,Wood),
        spruce(0x245250,Wood),ink(0x302034),shade(0x341f22,Wood),linen(0xffedc2),
        paper(0xeac994),gilt(0xd69a43,Gilt),claret(0x883337,Fabric),leaf(0x749a82,Wall);
    auto p=[&](float x,float y,float z){return m.pt(x,y+bookshop::rise,z);};
    auto slab=[&](float x,float y,float z,float w,float h,float d,Paint finish){
        box(p(x,y,z),X*(w*.5f),Y*(h*.5f),Z*(d*.5f),finish);
    };
    auto during=[&](int part,auto draw){
        if(staticExport){if(bookshop::visible(part,12))draw();return;}
        size_t start=tris.size();draw();
        hands.push_back({start,tris.size(),p(0,0,0),Y,float(part),1,0,bookshop::tag,true});
    };
    // A printed surface and its substrate are independent. The shop and the
    // printer share the actual sky chart, not a second copy of the texture.
    auto plate=[&](V c,V u,V v,int id){
        float l=loom::pack(.006f,.006f),r=loom::pack(.994f,.006f);
        float b=loom::pack(.994f,.994f),q=loom::pack(.006f,.994f);
        triangle(c-u+v,c+u+v,c+u-v,loom::encode(id,{l,r,b}));
        triangle(c-u+v,c+u-v,c-u-v,loom::encode(id,{l,b,q}));
    };
    // The boards run from sill to stockroom. A replaced plank has a short
    // scarf by the threshold. The chair and the main aisle polish the oak.
    slab(0,-.046f,-3.9f,m.width,.05f,7.8f,shade);
    for(int i=-19;i<=19;i++){
        float x=i*.25f;
        Paint tone=Paint(0xab6942,Wood)*(.81f+.044f*((i+19)*17%8));
        if(fabsf(x+3.25f)<.55f)tone=tone*1.22f;
        float joint=i==-14?1.17f:2.2f+.72f*((i+24)%5);
        slab(x,-.013f,-joint*.5f,.247f,.026f,joint-.003f,i==-14?honey:tone);
        slab(x,-.013f,-3.9f-joint*.5f,.247f,.026f,7.797f-joint,tone*.94f);
    }
    const float half=m.width*.5f;
    slab(0,1.46f,-7.76f,m.width,3,.12f,leaf);
    slab(0,2.94f,-3.9f,m.width,.085f,7.81f,Paint(0xf5d39f,Wall));
    for(float s:{-1.f,1.f}){
        slab(s*(half-.13f),1.45f,-3.9f,.26f,3.1f,7.8f,Paint(0xf3d7ad,Wall));
        slab(s*4.68f,.47f,-3.9f,.086f,.94f,7.8f,spruce);
        for(float y:{.096f,.952f})slab(s*4.608f,y,-3.9f,.094f,.105f,7.8f,honey);
        for(float z:{-.31f,-2.55f,-5.14f,-7.55f}){
            slab(4.56f*s,1.43f,z,.184f,2.89f,.198f,walnut);
            beam(p(s*4.53f,2.14f,z),p(s*3.89f,2.78f,z),.14f,.16f,walnut,Z);
            if(s>0){
                slab(0,2.798f,z,m.width,.212f,.214f,walnut);
                slab(0,2.683f,z,m.width,.026f,.139f,honey);
            }
        }
    }
    for(int i=-4;i<=4;i++)slab(i*1.04f,2.866f,-3.9f,.104f,.122f,7.74f,oak);
    // Recessed entrance, with one heavy door folded back along the left
    // wall during the day. No common shop ray or sheet of glass in the way.
    slab(-4.51f,1.33f,-.023f,.89f,2.73f,.256f,spruce);
    slab(-3.26f,2.58f,.037f,2.06f,.413f,.27f,walnut);
    slab(4.43f,1.34f,-.017f,1.06f,2.78f,.239f,spruce);
    for(float x:{-4.125f,-2.395f}){
        slab(x,1.277f,.049f,.147f,2.654f,.364f,walnut);
        slab(x,1.21f,.24f,.056f,2.42f,.029f,honey);
    }
    auto door=[&](bool open){
        V u=open?-Z:X,n=open?X:Z,o=p(-4.067f,0,.016f);
        auto panel=[&](float x,float y,float z,float w,float h,float d,Paint mat){
            box(o+u*x+Y*y+n*z,u*(w*.5f),Y*(h*.5f),n*(d*.5f),mat);
        };
        panel(.807f,1.19f,0,1.616f,2.38f,.102f,spruce);
        for(int i=0;i<8;i++)panel(.102f+.202f*i,1.18f,.055f,.196f,2.35f,.023f,spruce*(.84f+.058f*(i%4)));
        for(float y:{.165f,1.074f,2.166f}){
            panel(.805f,y,.078f,1.607f,.137f,.047f,walnut);
            panel(.431f,y,.109f,.851f,.065f,.019f,iron);
            for(int j=0;j<4;j++)panel(.065f+.227f*j,y,.122f,.027f,.027f,.012f,gilt);
        }
        panel(1.44f,1.07f,.125f,.164f,.28f,.04f,gilt);
        globe(o+u*1.44f+Y*1.08f+n*.19f,V(.064f),gold);
    };
    const float bay=2.025f, mid=.87f;
    slab(mid,.361f,-.01f,6.186f,.882f,.281f,spruce);
    slab(mid,.786f,.026f,6.314f,.11f,.597f,honey);
    slab(mid,.712f,.146f,6.208f,.046f,.128f,gilt);
    slab(mid,2.562f,-.018f,6.24f,.428f,.293f,walnut);
    for(int i=0;i<4;i++){
        float x=mid+(i-1.5f)*bay;
        slab(x,1.305f,.03f,.133f,2.615f,.366f,walnut);
        slab(x,1.34f,.223f,.047f,2.403f,.036f,honey);
        for(float y:{.856f,2.298f})slab(x,y,.005f,.207f,.104f,.418f,gilt);
        for(float s:{-1.f,1.f})if(i>0&&s<0||i<3&&s>0)
            beam(p(x,1.937f,.075f),p(x+s*.456f,2.377f,.075f),.107f,.146f,walnut,Z);
    }
    during(bookshop::Shut,[&]{
        door(false);
        for(int i=-1;i<=1;i++){
            float x=mid+bay*i;
            slab(x,1.60f,-.109f,bay,1.563f,.079f,shade);
            for(int j=0;j<10;j++)slab(x+(j-4.5f)*.19f,1.59f,-.06f,.184f,1.534f,.044f,spruce*(.86f+.049f*(j%4)));
            for(float y:{1.04f,2.025f})slab(x,y,-.016f,1.89f,.093f,.057f,walnut);
            for(float s:{-1.f,1.f})slab(x+s*.085f,1.372f,.004f,.067f,.17f,.044f,gilt);
        }
    });
    // Brass-rimmed shades over the reading table and the sewing bench.
    for(int i=0;i<3;i++){
        V q=bookseller::pendant(i);
        V c=p(q.x,q.y,q.z);
        rod(c+up(.136f),c+up(.617f),.015f,iron);
        rod(c-up(.138f),c+up(.101f),.117f,lampGlass,10,.155f);
        rod(c+up(.08f),c+up(.198f),.234f,spruce,12,.062f);
        rod(c+up(.064f),c+up(.084f),.242f,gilt,12);
        rod(c-up(.158f),c-up(.132f),.124f,gilt,10);
        for(int j=0;j<5;j++){
            V d=disk(j*tau/5);
            rod(c+d*.121f-up(.143f),c+d*.161f+up(.081f),.008f,gilt,4);
        }
    }
    // Books seen edge-on share the same construction as the loose volumes.
    // Use flat inlays on the spines. Only exposed ends need a page block.
    const Paint hide[]={Paint(0x923939),Paint(0x2e6a65),Paint(0xb46432),Paint(0x344468),
        Paint(0x753347),Paint(0xa38d53),Paint(0x3f5948),Paint(0x663830),Paint(0x94462c),Paint(0x364f60)};
    auto line=[&](V c,V u,V v,Paint mat){quad(c-u-v,c+u-v,c+u+v,c-u+v,mat);};
    auto row=[&](V base,V u,V n,float width,int key,bool worn){
        float used=.027f;
        for(int j=0;j<32;j++){
            unsigned k=uint32_t(key*197+j*439+11)*2654435761u;
            float w=.044f+.0044f*((k>>13)%10),h=.206f+.011f*((k>>19)%11),d=h*.729f;
            bool last=used+w+.128f>width;
            if(used+w+.015f>width)break;
            float lean=last&&worn?-.083f:0;
            V c=base+u*(used+w*.5f-lean)+n*(.08f+.004f*((k>>8)%6));
            V a=u*(w*.5f),b=Y*h+u*lean;
            Paint cover=hide[(k>>6)%10]*(worn?.86f:1.08f);
            line(c+b*.5f,a,b*.5f,Paint(cover.albedo,Fabric));
            line(c+b-n*(d*.5f),a,n*(d*.5f),cover);
            for(float s:{-1.f,1.f})line(c+a*s+b*.5f-n*(d*.5f),n*(d*.5f),b*.5f,cover);
            V face=c+n*.0024f;
            for(float y:{.114f,.864f})line(face+b*y,a*.94f,b*.014f,gilt);
            if(j%4==1){
                line(face+b*.641f,a*.743f,b*.091f,worn&&j%4==0?paper:shade);
                for(int i=0;i<2;i++)line(face+n*.0018f+b*(.612f+i*.049f),a*(i?.38f:.562f),b*.008f,gold);
            }
            if(worn&&j%7==2){
                line(face+b*.17f,a*.982f,b*.126f,Paint(0xbca175,Fabric));
                line(c+b-n*(d*.46f)+Y*.019f,a*.602f,Y*.02f,linen);
            }
            if(last)break;
            used+=w+.0018f;
        }
    };
    auto stack=[&](float x,float y,float z,int count,float scale,int key){
        for(int i=0;i<count;i++){
            float a=.107f*((key+3*i)%5-2),cs=cosf(a),sn=sinf(a);
            V u=(X*cs+Z*sn)*(.154f*scale),v=(Z*cs-X*sn)*(.105f*scale);
            V c=p(x+.012f*(i%3),y+(.027f+.054f*i)*scale,z);
            Paint cover=hide[(i*3+key)%10];
            box(c,u*.967f,Y*(.021f*scale),v*.934f,linen*(.855f+.044f*(i%4)));
            for(float s:{-1.f,1.f})box(c+Y*(s*.024f*scale),u,Y*(.003f*scale),v,cover);
            box(c+v*.982f,u,Y*(.026f*scale),v*.039f,cover);
            for(float t:{-.85f,-.74f,.815f})line(c+v*1.042f+u*t,u*.018f,Y*(.023f*scale),gilt);
        }
    };
    // Short, crooked second-hand runs beside the entrance. Tall matching
    // cupboards in the rear hold the school stock. Leave a staff passage.
    auto cabinet=[&](float x,float z,V u,V n,int key,bool used){
        V c=p(x,0,z);
        auto board=[&](float a,float y,float b,float w,float h,float d,Paint mat){
            box(c+u*a+Y*y+n*b,u*(w*.5f),Y*(h*.5f),n*(d*.5f),mat);
        };
        board(0,1.193f,-.139f,1.408f,2.326f,.061f,shade);
        board(0,.173f,0,1.42f,.346f,.394f,walnut);
        for(float s:{-1.f,1.f}){
            board(s*.669f,1.271f,.019f,.081f,2.193f,.384f,walnut);
            board(s*.667f,1.251f,.225f,.029f,2.185f,.043f,honey);
            board(s*.329f,.201f,.213f,.59f,.227f,.051f,used?oak:spruce);
            rod(c+u*(s*.326f)+Y*.22f+n*.233f,c+u*(s*.326f)+Y*.22f+n*.286f,.024f,gilt);
        }
        for(int i=0;i<5;i++){
            float y=.354f+.389f*i;
            board(0,y,.008f,1.314f,.042f,.365f,walnut);
            board(0,y+.013f,.198f,1.303f,.013f,.018f,i==1&&used?rub:honey);
            bool gap=(key+i*2)%5==0;
            row(c-u*.625f+Y*(y+.022f)+n*.079f,u,n,gap?.818f:1.236f,key*5+i,used);
            if(gap)for(int j=0;j<3;j++)
                board(.391f-j*.009f,y+.055f+j*.064f,.067f,.343f,.06f,.222f,hide[(j+key)%10]);
        }
        board(0,2.333f,.015f,1.42f,.125f,.435f,walnut);
        board(0,2.415f,.013f,1.45f,.057f,.457f,honey);
        board(0,2.343f,.245f,.499f,.075f,.026f,gilt);
        board(0,2.343f,.26f,.454f,.043f,.009f,spruce);
        for(int j=0;j<=key%4;j++)board((j-key%4*.5f)*.038f,2.343f,.268f,.012f,.032f,.009f,gold);
    };
    for(int i=0;i<3;i++)cabinet(-4.372f,-2.684f-1.46f*i,-Z,X,2+i,true);
    for(int i=0;i<4;i++)cabinet(-3.546f+1.477f*i,-7.429f,X,Z,7+i,i==0);
    for(int i=0;i<2;i++)cabinet(4.354f,-1.41f-i*1.47f,Z,-X,12+i,false);

    // A two-colour cut of a cat watching the moon over the canal. All marks
    // are ink on the sloping leaves. No solid ornaments on the paper.
    auto picture=[&](V c,V u,V v,V n,float scale){
        auto draw=[&](float sideSign){
            V a=(u+n*(.113f*sideSign))*scale,b=v*scale;
            auto pt=[&](float x,float y,float z){return c+a*(x+.004f*sideSign)+b*y+n*(z*scale);};
            box(pt(.149f*sideSign,0,-.027f),a*.15f,b*.19f,n*(.006f*scale),claret);
            box(pt(.148f*sideSign,0,-.011f),a*.145f,b*.184f,n*(.011f*scale),paper);
            line(pt(.148f*sideSign,0,.0006f),a*.144f,b*.182f,linen);
            auto mark=[&](float x,float y,float w,float h,float z,Paint colour){
                line(pt(x,y,z),a*(w*.5f),b*(h*.5f),colour);
            };
            auto disc=[&](float x,float y,float w,float h,float z,Paint colour){
                auto rim=[&](int i){return pt(x+w*cosf(i*tau/24),y+h*sinf(i*tau/24),z);};
                for(int i=0;i<24;i++)triangle(pt(x,y,z),rim(i),rim(i+1),colour);
            };
            Paint night(0x28425c),sun(0xffbb49),black(0x231d2b),waterInk(0x42737a);
            for(float i:{-.155f,.155f})mark(.148f*sideSign,i,.236f,.0024f,.0013f,claret);
            if(sideSign>0){
                mark(.148f,0,.231f,.276f,.0013f,night);
                disc(.18f,.065f,.056f,.056f,.00165f,waterInk);
                disc(.18f,.065f,.053f,.053f,.002f,sun);
                disc(.18f,.065f,.048f,.048f,.00225f,Paint(0xffd16b));
                for(int j=0;j<15;j++){
                    float x=.05f+.014f*j,y=.029f+.009f*(j*7%11);
                    if(x>.116f&&x<.236f)continue;
                    mark(x,y,.0038f,.0038f,.0022f,linen);
                }
                for(int j=0;j<7;j++){
                    float x=.049f+.033f*j,h=.031f+.006f*(j*7%5);
                    mark(x,-.057f+h*.5f,.033f,h,.0027f,waterInk);
                    triangle(pt(x-.0165f,-.057f+h,.0028f),pt(x+.0165f,-.057f+h,.0028f),
                             pt(x,-.038f+h,.0028f),waterInk);
                    mark(x,-.042f,.005f,.009f,.0031f,sun);
                }
                // The high clock and the broken gold trail share the same
                // cut. The tail of the cat just covers the last ripple.
                mark(.147f,.002f,.017f,.086f,.0032f,night);
                triangle(pt(.134f,.036f,.0033f),pt(.16f,.036f,.0033f),pt(.147f,.097f,.0033f),night);
                disc(.147f,.026f,.0055f,.0055f,.0035f,sun);
                for(float y:{.036f,.011f,-.012f})mark(.147f,y,.021f,.002f,.0036f,linen);
                for(int j=0;j<12;j++){
                    float x=.179f+.005f*(j%3),y=-.063f-j*.0061f;
                    mark(x,y,.071f-.0043f*j,.0024f,.0034f,sun);
                    mark(x+.044f-.0012f*j,y-.0004f,.011f,.0014f,.0035f,waterInk);
                }
                mark(.082f,-.11f,.097f,.056f,.0037f,black);
                disc(.097f,-.054f,.025f,.038f,.004f,black);
                disc(.102f,-.013f,.023f,.022f,.0044f,black);
                for(float s:{-1.f,1.f})
                    triangle(pt(.102f+s*.006f,.002f,.0047f),pt(.102f+s*.02f,.024f,.0047f),pt(.102f+s*.021f,-.011f,.0047f),black);
                for(int i=0;i<19;i++){
                    float x=.105f+.0031f*i,y=-.08f-.012f*sinf(i*.24f);
                    mark(x,y,.0067f,.009f,.005f+.00014f*i,black);
                }
                mark(.099f,-.035f,.029f,.0037f,.0054f,claret);
                disc(.111f,-.038f,.0025f,.0025f,.0059f,sun);
            }else{
                // A rubric, the little printer's leaf and three stanzas.
                disc(-.148f,.112f,.024f,.024f,.0016f,claret);
                for(float s:{-1.f,1.f})triangle(pt(-.148f,.094f,.002f),pt(-.148f,.116f,.002f),pt(-.148f+s*.017f,.12f,.002f),linen);
                for(int j=-5;j<=5;j++){
                    mark(-.148f+.011f*j,.068f,.008f,.008f+.003f*(abs(j)%2),.0016f,ink);
                    mark(-.148f+.011f*j,.068f,.002f,.004f,.0022f,linen);
                }
                for(int j=0;j<12;j++){
                    float y=.039f-.012f*j-.011f*(j/4);
                    // Irregular lengths and ascenders suggest type at
                    // street scale. This is a page design, not a text.
                    int count=j%4==3?17+j%3:30;
                    for(int k=0;k<count;k++){
                        int seed=(k*7+j*5+k*j)%17;
                        if(seed==4||k%8==j%3+2)continue;
                        mark(-.245f+k*.0066f,y,.0035f+.00012f*seed,.003f+.0014f*(seed%4),.0019f,k==0&&j%4==0?claret:ink);
                    }
                }
            }
        };
        draw(-1);draw(1);
        box(c-n*(scale*.017f),u*(.01f*scale),v*(.184f*scale),n*(.014f*scale),claret);
    };
    auto desk=[&](float x,float z,float w,float d,float h){
        for(float i:{-1.f,1.f})for(float j:{-1.f,1.f}){
            float u=x+i*(w*.5f-.139f),v=z+j*(d*.5f-.127f);
            slab(u,h*.46f,v,.105f,.923f*h,.105f,walnut);
            for(float y:{.057f,h-.209f})slab(u,y,v,.134f,.076f,.134f,honey);
        }
        slab(x,h-.129f,z,w-.178f,.126f,d-.147f,walnut);
        slab(x,h-.046f,z,w,.089f,d,honey);
        slab(x,h-.074f,z+d*.5f,.946f*w,.017f,.017f,rub);
    };
    // Display tables and stock are carried inside at closing.
    during(bookshop::Trading,[&]{
        door(true);
        desk(-1.123f,1.014f,1.745f,.993f,.532f);
        slab(-1.123f,.534f,1.014f,1.518f,.011f,.877f,spruce);
        V q=p(-1.16f,.796f,1.008f),v=Y*.731f-Z*.682f,n=Y*.682f+Z*.731f;
        box(q-n*.061f,X*.431f,v*.314f,n*.026f,walnut);
        for(float s:{-1.f,1.f})beam(q+X*(s*.334f)+v*.201f-n*.078f,p(-1.16f+s*.334f,.544f,.671f),.051f,.052f,oak,X);
        picture(q,X,v,n,1.31f);
        stack(-.551f,.542f,1.142f,3,.777f,1);
        stack(-1.714f,.542f,.899f,2,.827f,4);
        desk(1.912f,1.038f,3.828f,1.089f,.693f);
        for(int i=0;i<3;i++){
            float x=.686f+1.21f*i;
            slab(x,.778f,.841f,1.2f,.17f,.51f,walnut);
            slab(x,1.037f,.654f,1.204f,.369f,.058f,spruce);
            if(i!=1)row(p(x-.58f,.865f,.86f),X,Z,1.16f,35+i,i==2);
            else for(int j=-1;j<=1;j++){
                V t=bookshop::at(bookseller::cover(j)),b=Y*bookseller::lift-Z*bookseller::tilt,g=Z*bookseller::lift+Y*bookseller::tilt;
                box(t,X*.142f,b*.206f,g*.026f,hide[j+3]);
                line(t+g*.027f,X*.138f,b*.2f,hide[2*j+3]);
                slab(x+.329f*j,.885f,1.021f,.261f,.039f,.046f,gilt);
            }
            for(int k=0;k<3;k++)stack(x+.388f*(k-1),.694f,1.321f,2+(k+i*2)%3,1.02f,k*3+i);
        }
    });
    // A runner under the display. Flat bands and worn stepped diamonds
    // keep the long sight line distinct from the route to the till.
    V rug=p(-.78f,.006f,-3.08f);
    line(rug,X*1.407f,Z*.957f,Paint(0x723637,Fabric));
    line(rug+Y*.0015f,X*1.343f,Z*.89f,Paint(0xc28651,Fabric));
    line(rug+Y*.003f,X*1.327f,Z*.874f,Paint(0x2c5154,Fabric));
    line(rug+Y*.0045f,X*1.208f,Z*.752f,Paint(0x994738,Fabric));
    for(float s:{-1.f,1.f})for(int i=-7;i<=7;i++){
        V o=rug+X*(.162f*i)+Z*(.813f*s)+Y*.006f;
        quad(o-X*.052f,o+Z*.037f,o+X*.052f,o-Z*.037f,paper);
        if(abs(i)<=4){
            o=rug+X*(1.267f*s)+Z*(.162f*i)+Y*.006f;
            quad(o-X*.037f,o+Z*.052f,o+X*.037f,o-Z*.052f,paper);
        }
    }
    // At the centre, a star book and an older, repaired copy lie together.
    desk(-.78f,-3.08f,2.32f,1.218f,.798f);
    slab(-.78f,.804f,-3.08f,1.076f,.017f,1.238f,claret);
    for(float i:{-1.f,1.f})slab(-.78f+i*.491f,.815f,-3.08f,.013f,.006f,1.236f,gilt);
    for(int i=0;i<3;i++)for(float j:{-1.f,1.f})
        stack(-.78f+.805f*j,.799f,-3.08f+.33f*(i-1),2+(i+(j>0?3:1))%4,1.22f,i+int(j+4));
    slab(-.78f,.839f,-2.919f,.834f,.053f,.533f,walnut);
    for(float s:{-1.f,1.f}){
        slab(-.78f+s*.205f,.875f,-2.919f,.393f,.032f,.508f,linen);
        plate(p(-.78f+s*.205f,.892f,-2.919f),X*.191f,-Z*.247f,s>0?loom::Sketch:loom::Folio);
    }
    slab(-.78f,.889f,-2.723f,.021f,.009f,.491f,claret);
    stack(-.808f,.814f,-3.45f,2,1.27f,7);
    plate(p(-.796f,.952f,-3.45f),-Z*.126f,-X*.185f,loom::Volume);
    // Short stool and a small book left open to the light from the street.
    desk(2.855f,-.819f,2.492f,.827f,.756f);
    for(float x:{2.386f,3.49f}){
        V o=p(x,0,-1.835f);
        for(int j=0;j<3;j++)rod(o+disk(j*tau/3)*.214f,o+up(.443f)+disk(j*tau/3)*.125f,.038f,walnut,7);
        rod(o+up(.42f),o+up(.491f),.241f,honey,14);
        rod(o+up(.489f),o+up(.496f),.211f,rub,14);
    }
    stack(3.619f,.759f,-.742f,4,1.134f,5);
    stack(1.947f,.759f,-.742f,2,.925f,6);
    picture(p(2.624f,.791f,-.962f),-X,Z,Y,.89f);
    // The second copy keeps the reader's place. Its cord crosses the
    // lower margin and hangs below the window desk, clear of both stools.
    V cord=p(2.624f,.793f,-1.038f),lip=p(2.62f,.765f,-1.244f),end=p(2.62f,.604f,-1.251f);
    beam(cord,lip,.016f,.004f,claret,Y);
    beam(lip,end,.016f,.004f,claret,Z);
    globe(end,V(.014f),gilt,8);
    rod(end-up(.065f),end-up(.011f),.022f,claret,8,.009f);
    // Bench faces the customers. Behind it is the space needed to pull
    // a cord, repair backs and turn the wooden screw of the nipping press.
    desk(2.596f,-5.239f,3.773f,1.049f,.894f);
    slab(2.62f,.895f,-5.231f,1.384f,.012f,.856f,spruce);
    slab(2.621f,.935f,-5.266f,1.057f,.068f,.614f,honey);
    for(float s:{-1.f,1.f}){
        rod(p(2.68f+s*.386f,.967f,-5.213f),p(2.68f+s*.386f,1.603f,-5.213f),.026f,walnut,8);
        for(int j=0;j<5;j++)rod(p(2.68f+s*.386f,1.417f+j*.04f,-5.213f),p(2.68f+s*.386f,1.436f+j*.04f,-5.213f),.035f,honey,8);
    }
    slab(2.68f,1.473f,-5.213f,.996f,.068f,.089f,walnut);
    for(int j=-2;j<=2;j++)rod(p(2.68f+.108f*j,.963f,-5.161f),p(2.68f+.108f*j,1.511f,-5.16f),.005f,linen,5);
    during(bookshop::Parcel,[&]{
        for(int i=0;i<2;i++){
            float h=.943f+i*.094f;
            slab(1.527f,h,-5.192f,.573f,.093f,.406f,paper);
            for(float j:{-1.f,1.f})slab(1.527f+j*.168f,h,-5.192f,.012f,.105f,.421f,oak);
        }
        plate(p(1.527f,1.085f,-5.19f),X*.131f,-Z*.18f,loom::Sketch);
    });
    during(bookshop::Sewing,[&]{
        for(int j=0;j<7;j++){
            float h=.979f+j*.014f;
            slab(2.68f,h,-5.365f,.557f,.012f,.392f,j%3?linen:paper);
        }
        plate(p(2.68f,1.071f,-5.365f),X*.269f,-Z*.192f,loom::Sketch);
        rod(p(2.89f,1.033f,-5.148f),p(3.133f,.975f,-4.968f),.003f,linen,5);
        rod(p(3.133f,.975f,-4.968f),p(3.249f,.975f,-4.992f),.004f,iron,5);
        stack(1.25f,.897f,-5.334f,2,1.219f,2);
    });
    // Spools and the square of leather being pared down for a repair.
    for(int j=0;j<3;j++){
        V c=p(1.73f+.14f*j,.896f,-5.487f);
        rod(c,c+Y*.162f,.061f,walnut,10);
        rod(c+Y*.019f,c+Y*.147f,.064f,j?paper:claret,12);
    }
    slab(1.062f,.9f,-4.943f,.522f,.01f,.237f,hide[4]);
    rod(p(.866f,.927f,-4.873f),p(1.112f,.927f,-4.92f),.021f,honey,9,.013f);
    rod(p(1.112f,.927f,-4.92f),p(1.207f,.914f,-4.94f),.01f,iron,6,.002f);
    slab(3.886f,.937f,-5.24f,.899f,.083f,.682f,walnut);
    for(float s:{-1.f,1.f})slab(3.886f+s*.342f,1.254f,-5.214f,.095f,.658f,.149f,walnut);
    slab(3.886f,1.516f,-5.214f,.899f,.131f,.198f,honey);
    stack(3.886f,.979f,-5.232f,2,1.415f,0);
    slab(3.886f,1.174f,-5.24f,.576f,.087f,.497f,honey);
    rod(p(3.886f,1.214f,-5.214f),p(3.886f,1.817f,-5.214f),.058f,oak,9);
    for(int i=0;i<13;i++)rod(p(3.886f,1.234f+i*.04f,-5.214f),p(3.886f,1.25f+i*.04f,-5.214f),.068f,gilt,9);
    rod(p(3.566f,1.764f,-5.214f),p(4.206f,1.764f,-5.214f),.029f,honey,9);
    // A customer can point to the colour of a binding from the counter.
    // Leave a gap next to the press so its handle can turn freely.
    slab(4.563f,1.967f,-5.886f,.092f,.194f,2.16f,walnut);
    rod(p(4.422f,1.96f,-6.94f),p(4.422f,1.96f,-4.836f),.017f,gilt,8);
    for(int j=0;j<7;j++){
        float z=-6.797f+j*.302f,h=.442f+.081f*((j*3)%5);
        rod(p(4.542f,1.951f,z),p(4.41f,1.951f,z),.022f,gilt,7);
        V top=p(4.384f,1.984f,z),bottom=p(4.403f,1.984f-h,z+.016f*(j%3-1));
        V edge=Z*.116f;
        quad(top-edge,top+edge,bottom+edge,bottom-edge,Paint(hide[(j+3)%10].albedo,Fabric));
        line(bottom-X*.004f+Y*.056f,edge,Y*.006f,paper);
        line(bottom-X*.005f+Y*.039f,edge,Y*.003f,gilt);
        rod(top-X*.024f,top+X*.093f,.017f,gilt,7);
    }
    // A framed print, a thin row of pigeonholes and the job bundles.
    slab(2.958f,1.78f,-7.62f,1.258f,1.439f,.124f,walnut);
    slab(2.958f,1.78f,-7.546f,1.153f,1.338f,.038f,gilt);
    plate(p(2.958f,1.78f,-7.524f),X*.542f,Y*.634f,loom::Sketch);
    slab(2.949f,.483f,-7.338f,3.008f,.964f,.542f,spruce);
    slab(2.949f,.965f,-7.33f,3.091f,.065f,.631f,honey);
    for(int i=0;i<6;i++){
        float x=1.703f+i*.496f;
        for(int j=0;j<3;j++){
            float y=.215f+.277f*j;
            slab(x,y,-7.036f,.455f,.245f,.072f,walnut);
            slab(x,y,-6.994f,.196f,.078f,.016f,gilt);
            slab(x,y,-6.982f,.167f,.056f,.014f,linen);
            for(int k=0;k<3;k++)line(p(x+.046f*(k-1),y,-6.973f),X*(.011f+.002f*((i+j+k)%5)),Y*.003f,ink);
        }
        if(i<2||i==5)stack(x,1,-7.337f,2+i%4,1.26f,i+2);
    }
}
