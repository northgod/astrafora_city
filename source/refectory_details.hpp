// Inside Lodge. Small-scale work stays in hall coordinates. The botanical
// study on the notice rail, the windowsill and the summer cuttings share
// a five-lobed blue flower and the same pointed, paired leaves.
    void diningLeaf(V base,V reach,V span,Paint shade,bool close=false){
        float w=len(span);
        V mid=base+reach*.43f+up(.38f*w);
        V tip=base+reach,ridge=mid+up(.27f*w);
        for(float s:{-1.f,1.f}){
            V edge=mid+span*(s<0?-.92f:1.f);
            Paint flank=shade;
            flank.albedo=flank.albedo*(s<0?1.09f:.91f);
            if(close){
                V shoulder=base+reach*.19f+span*(s*.71f)+up(.28f*w);
                V taper=base+reach*.71f+span*(s*.64f)+up(.24f*w);
                m.triangle(world(base),world(shoulder),world(ridge),flank);
                m.triangle(world(ridge),world(shoulder),world(edge),flank);
                m.triangle(world(ridge),world(edge),world(taper),flank);
                m.triangle(world(ridge),world(taper),world(tip),flank);
            }else{
                m.triangle(world(base),world(edge),world(ridge),flank);
                m.triangle(world(ridge),world(edge),world(tip),flank);
            }
        }
    }
    void corolla(V p,V face,float radius,bool blueBell,int phase){
        // Flared throat and a scalloped lip. The filaments stand proud of the
        // petals even when the flower is seen edge on against the light.
        V d=unit(face),u=tangent(d),v=cross(d,u);
        Paint throat(blueBell?0x6b5cb9:0xe49771);
        Paint petal(blueBell?(phase%2?0x738cf5:0x596fea):(phase%2?0xffe2d4:0xfff2db));
        Paint light(blueBell?0xa9baff:0xfffaf1);
        V heart=p+d*(radius*(blueBell?.68f:.18f));
        auto radial=[&](int i){float a=.77f*phase+i*(tau/20);return u*cosf(a)+v*sinf(a);};
        auto tip=[&](int i){
            float curve=i%4==0?.62f:i%4==2?1.f:.89f;
            return heart+radial(i)*(radius*curve)+d*(radius*((blueBell?.49f:.084f)+curve*.26f));
        };
        for(int i=0;i<20;i++){
            V a=heart+radial(i)*(.43f*radius),b=heart+radial(i+1)*(.43f*radius);
            m.triangle(world(p),world(a),world(b),throat);
            m.quad(world(a),world(b),world(tip(i+1)),world(tip(i)),i%4==1?light:petal);
        }
        for(int i:{0,7,14}){
            V end=heart+d*(radius*(blueBell?.63f:.31f))+radial(i)*(.21f*radius);
            V start=heart-d*(radius*.43f);
            m.rod(world(start),world(end),.032f*radius,Paint(0xffde8b),3);
            m.rod(world(end-d*(.05f*radius)),world(end+d*(.113f*radius)),
                  .067f*radius,Paint(0xffbc2d),4,.038f*radius);
        }
    }
    void windowHerb(V p,float scale,bool bloom,int seed){
        const Paint glaze(seed==0?0x347776:seed==1?0xdecd9e:0xaa5232,Marble);
        const Paint slip(seed==1?0x306963:0xffdc9b,Marble);
        // Saucer, bare clay foot, glazed body, slip bands and a recessed
        // surface of soil. No hidden end caps between the courses.
        auto sidewall=[&](float h,float r,float hh,float rr,Paint finish){
            for(int i=0;i<14;i++){
                V a=disk(tau*i/14),b=disk(tau*(i+1)/14);
                m.quad(world(p+(up(h)+a*r)*scale),world(p+(up(hh)+a*rr)*scale),
                       world(p+(up(hh)+b*rr)*scale),world(p+(up(h)+b*r)*scale),finish);
            }
        };
        cone(p,.017f*scale,.115f*scale,.139f*scale,clay,14);
        sidewall(.017f,.139f,.031f,.142f,clay);
        sidewall(.031f,.142f,.03f,.131f,slip);
        sidewall(.03f,.131f,.017f,.122f,glaze);
        sidewall(.017f,.084f,.046f,.098f,clay);
        sidewall(.046f,.098f,.139f,.119f,glaze);
        sidewall(.139f,.119f,.148f,.121f,slip);
        sidewall(.148f,.121f,.171f,.127f,glaze);
        sidewall(.171f,.127f,.182f,.136f,slip);
        sidewall(.182f,.136f,.201f,.136f,glaze);
        sidewall(.201f,.136f,.201f,.122f,slip);
        sidewall(.201f,.122f,.18f,.12f,clay);
        cone(p+up(.178f*scale),.003f*scale,.121f*scale,.121f*scale,Paint(0x45251b),14);
        V soil=p+up(.18f*scale);
        bool young=bloom&&scale<.65f;
        for(int i=0;i<(young?4:7);i++){
            V a=disk(i*2.4f+.72f*seed),b(-a.z,0,a.x);
            V start=soil+a*(scale*.043f),elbow=start+(a*.055f+up(.087f))*scale;
            float height=young?(i==0?.247f:i==1?.204f:.086f):(bloom?.304f:.177f)-.022f*i;
            V top=elbow+(a*(i<4?.069f:.084f)+up(height))*scale;
            m.rod(world(start),world(elbow),.0052f*scale,Paint(0x526c29),4);
            m.rod(world(elbow),world(top),.0045f*scale,Paint(0x638132),4,.0026f*scale);
            for(int k=0;k<(young?3:5);k++){
                V base=k?mix(elbow,top,.184f*k):mix(start,elbow,.57f);
                float length=scale*(1-.078f*k)*(1+.16f*sinf(i*2.37f+k));
                V dir=unit(a*(k%2?.82f:.41f)+b*(k%2?-.64f:.91f));
                V span=V(-dir.z,0,dir.x)*((bloom?.033f:.049f)*length);
                diningLeaf(base,(dir*(bloom?.108f:.092f)+up(-.021f+k*.033f))*length,
                           span+up(.016f*length*sinf(float(k+i))),Paint((i+k)%3==0?0x95b84d:k>2?0x63953a:0x32705a),true);
            }
            if(young&&i==1){
                cone(top,.018f,.006f,.011f,Paint(0x534ba2),6);
                cone(top+up(.018f),.026f,.011f,.002f,Paint(0x7181da),6);
            }else if(bloom&&i<(young?1:5)){
                V face=a*.59f+V(-.88f,young?.97f:.46f+.11f*i,0);
                m.rod(world(top-up(.011f*scale)),world(top+unit(face)*(.018f*scale)),
                      .004f*scale,Paint(0x6c8c39),5,.011f*scale);
                corolla(top,face,(.056f-i*.003f)*scale,true,i);
            }
            else diningLeaf(top-up(.015f*scale),(a*.047f+up(.062f))*scale,b*(.019f*scale),Paint(0x94ab36),true);
        }
        if(bloom&&!young){
            // A small botanical label on a split cane. The binding follows
            // the rake of the cane instead of hanging in front of it.
            V stake=soil+V(-.082f,0,-.041f)*scale;
            V end=stake+V(-.052f,.117f,-.043f)*scale;
            beam(stake,end,.013f*scale,ash);
            box(end.x-.013f*scale,end.y,end.z,.014f*scale,.085f*scale,.062f*scale,linen);
            using loom::pack;
            printPair(m.tris.size()-2,loom::Notice,pack(.522f,.481f),pack(.522f,.019f),pack(.978f,.019f),pack(.978f,.481f));
            m.rod(world(mix(stake,end,.43f)),world(mix(stake,end,.57f)),.011f*scale,wine,7);
        }
    }
    void studentSill(int bay,float c){
        if(bay!=2&&bay!=6)return;
        // Keep the sill, including the clear side for watering, within the
        // existing reveal. Skip both the terrace doors and the fire bay.
        for(int i=0;i<dining::planterCount;i++){
            auto p=dining::planter(i);
            if(bay==p.bay)windowHerb({p.x,dining::ledgeY,c+p.z},p.size,p.flower,p.glaze);
        }
        if(bay!=6)return;
        V ledge(39.62f,dining::ledgeY,c);
        // A petal or two on the ledge, with their bases resting on the stone.
        for(int i=0;i<3;i++)diningLeaf(ledge+V(-.122f,.0008f,.05f+.04f*i),
            V(-.018f,.002f,.024f-.019f*i),along(.007f)+side(.003f),Paint(0x787edb));
    }
    void mantelFlowers(){
        const V shelf(dining::slabX+.15f,hallY+2.955f,dining::fireZ);
        auto root=[&](float s){return shelf+along(1.387f*s);};
        for(float s:{-1.f,1.f}){
            V v=root(s);
            cone(v,.043f,.107f,.103f,bronze,12);
            cone(v+up(.043f),.131f,.103f,.148f,ceramic,12);
            cone(v+up(.174f),.079f,.148f,.132f,teal,12);
            cone(v+up(.253f),.081f,.132f,.071f,ceramic,12);
            cone(v+up(.334f),.045f,.071f,.083f,teal,12);
            cone(v+up(.379f),.004f,.076f,.076f,dark,12);
        }
        // Visibility ranges only include the cut stems. The jugs and the
        // embroidered lion stay in the static BVH throughout the year.
        for(int season=0;season<4;season++){
            if(exporting&&season!=2)continue;
            size_t first=m.tris.size();
            for(float s:{-1.f,1.f})for(int i=0;i<5;i++){
                float a=2.4f*i+s*.59f;
                V base=root(s)+up(.38f)+disk(a)*.04f;
                V tip=base+V(-.076f+.07f*cosf(a),.63f-.084f*i+.032f*s,.224f*sinf(a)+s*.056f);
                V bend=mix(base,tip,.54f)+V(-.037f,.056f,.024f*s);
                beam(base,bend,.013f,walnut);beam(bend,tip,.008f,walnut);
                for(int j=0;j<6;j++){
                    float sign=j%2?1.f:-1.f;
                    V foot=j<2?mix(base,bend,.46f+.27f*j):mix(bend,tip,.24f*(j-2));
                    V reach(-.022f-.041f*sinf(a+j),.102f-.009f*j,sign*(.14f-.009f*j));
                    V half(.043f,.025f,.011f*sign);
                    int hue=season==2?(j%3==0?0x942e1b:j%3==1?0xd3541e:0xe69720):
                        season==3?(j%2?0x205641:0x377346):j%2?0x547932:0x93ab3d;
                    diningLeaf(foot,reach,half,Paint(hue),true);
                    if(season==3)diningLeaf(foot,reach*.7f+up(.045f),half*.65f,Paint(0x22604b));
                }
                if(season<2){
                    corolla(tip,V(-1,.67f,sinf(a)),season?.081f:.068f,season==1,i);
                    if(!season)corolla(bend,V(-1,.14f,cosf(a)),.053f,false,i+1);
                }else{
                    // Rowan and holly. Faceted berries read in silhouette at
                    // dinner distance without a globe mesh per fruit.
                    for(int k=0;k<4;k++){
                        V fruit=tip+disk(k*2.4f)*.023f+up(k*.017f-.054f);
                        Paint red(k%2?0xb81922:0xe7341d);
                        V mid=fruit+up(.021f);
                        for(int j=0;j<5;j++){
                            V a=mid+disk(tau*j/5)*.026f,b=mid+disk(tau*(j+1)/5)*.026f;
                            m.triangle(world(fruit),world(a),world(b),red);
                            m.triangle(world(mid+up(.024f)),world(b),world(a),red);
                        }
                    }
                }
            }
            if(!exporting)m.hands.push_back({first,m.tris.size(),world(shelf),up(),0,1,0,mantelBoughs(season),true});
        }
    }
    void studentNotices(){
        // Only the return-side board gets a working rail. The hearth side is
        // kept free of groups stopping to leave notes or collect a lost key.
        const float x=dining::noticeX,y=dining::noticeY;
        box(x,y,11.646f,1.974f,.648f,.079f,walnut);
        box(x,y,11.602f,1.888f,.554f,.019f,green);
        box(x,y+.193f,11.581f,1.878f,.051f,.026f,ash);
        for(float s:{-1.f,1.f}){
            box(x+s*.955f,y,11.594f,.025f,.611f,.023f,bronze);
            for(float h:{-.243f,.243f})
                m.rod(world({x+s*.901f,y+h,11.598f}),world({x+s*.901f,y+h,11.566f}),.014f,brass,7);
        }
        // A single tack at the top. Turned paper corners lift clear of the
        // baize. Both halves use contiguous UVs from the existing folio.
        auto sheet=[&](float dx,float w,float lean,int id){
            using loom::pack;
            float l=.02f+.5f*(id%2),t=.02f+.5f*(id/2);
            V pin(x+dx,y+.193f,11.563f),down(sinf(lean),-cosf(lean),-.039f);
            V right(cosf(lean),sinf(lean),0);
            auto edge=[&](float v,float dz){
                return pin+down*((v-.07f)*w*1.37f)+along(dz);
            };
            auto band=[&](float a,float b,float dz){
                V p=edge(a,0),q=edge(b,dz),d=right*(w*.5f);
                m.quad(world(p-d),world(p+d),world(q+d),world(q-d),linen);
                printPair(m.tris.size()-2,loom::Notice,pack(l,t+a*.46f),pack(l+.46f,t+a*.46f),
                          pack(l+.46f,t+b*.46f),pack(l,t+b*.46f));
            };
            band(0,.89f,0);band(.89f,1,-.013f);
            m.rod(world(pin+along(.014f)),world(pin-along(.013f)),.009f,bronze,7);
            m.rod(world(pin-along(.012f)),world(pin-along(.019f)),.015f,id==1?wine:brass,8,.012f);
        };
        for(int i=0;i<3;i++){
            auto s=dining::slip(i);
            sheet(s.offset,s.width,s.angle,s.page);
        }
        // Tear-off counterfoils on the sparring invitation. Only three left.
        for(int i=0;i<5;i++){
            using loom::pack;
            float a=x+.19f+i*.044f;
            float h=(i==2||i==3)?.02f+.003f*i:.096f+.003f*i;
            V base(a,y-.128f+.005f*i,11.543f);
            V tip=base+V(.11f*h,-h,-.018f+.003f*i);
            V w(.02f,.0022f,0);
            m.quad(world(base-w),world(base+w),world(tip+w),world(tip-w),ivory);
            // A scrap of the same red ribbon and cursive as the invitation.
            printPair(m.tris.size()-2,loom::Notice,pack(.661f,.92f),pack(.661f,.795f),
                      pack(.661f+3.f*h,.795f),pack(.661f+3.f*h,.92f));
        }
        // A red loop, worn bow, shank and two teeth. No name is invented.
        V peg(x+.672f,y+.193f,11.511f);
        m.rod(world(peg),world(peg+along(.07f)),.014f,bronze,8);
        m.rod(world(peg),world(peg-along(.017f)),.022f,brass,8);
        V ring=peg+V(-.023f,-.205f,.024f);
        auto at=[&](int i){float a=tau*i/12;return ring+V(.033f*cosf(a),.044f*sinf(a),0);};
        for(int i=0;i<12;i++)beam(at(i),at(i+1),.009f,brass);
        for(float s:{-1.f,1.f}){
            V prev=ring+side(.008f*s);
            for(int i=1;i<=8;i++){
                V q=ring+side((.027f-.019f*cosf(i*tau/8))*s)+up(.017f*sinf(i*tau/8));
                beam(prev,q,.005f,brass);prev=q;
            }
        }
        for(int s:{-1,1}){
            V turn=peg+V(.017f*s,.013f,.019f);
            beam(turn,at(3+s),.012f,wine);
            beam(at(3+s),at(3+s)+V(.018f*s,-.062f,-.023f),.013f,wine);
        }
        beam(peg+V(-.017f,.013f,.019f),peg+V(.017f,.013f,.019f),.012f,wine);
        cone(ring-up(.18f),.143f,.009f,.011f,brass);
        cone(ring-up(.083f),.021f,.016f,.014f,bronze);
        for(float h:{.061f,.085f,.13f})cone(ring-up(h),.005f,.013f,.013f,brass);
        for(int i=0;i<2;i++)box(ring.x+.016f,ring.y-.139f-.027f*i,ring.z,.034f+.014f*i,.016f,.015f,brass);
    }
