    // Included inside chronos::Works. All the axles, strings and pitch
    // circles are mesh parts. Only the designs on paper use a flat image.
    void spool(V p,float r,Paint c){
        cone(p,.036f,.188f*r,.188f*r,honey,12);
        cone(p+up(.036f),.289f*r,.139f*r,.139f*r,c,14);
        for(int i=1;i<6;i++)cone(p+up(.036f+.046f*r*i),.012f,.144f*r,.144f*r,c,14);
        cone(p+up(.036f+.289f*r),.036f,.188f*r,.188f*r,honey,12);
        cone(p+up(.072f+.289f*r),.013f,.058f*r,.058f*r,iron,10);
    }
    void wheel(V o,float r,int teeth,Paint c,bool standing){
        V v=standing?up():along(),n=standing?along():up();
        ring(o,side(r),v*r,.107f*r,c,2*teeth);
        for(int i=0;i<teeth;i++){
            float t=tau*i/teeth;
            V d=side(cosf(t))+v*sinf(t);
            line(o+d*(r*.988f),o+d*(1.14f*r),.111f*r,c);
            if(i%4==0)line(o,o+d*r,.081f*r,c);
        }
        m.rod(world(o-n*(r*.113f)),world(o+n*(r*.113f)),.21f*r,c,12);
    }
    void lathe(V p){
        box(p+up(.071f),1.51f,.14f,.46f,timber);
        for(float s:{-1.f,1.f}){
            V b=p+side(.517f*s);
            box(b+up(.331f),.158f,.39f,.267f,deep);
            box(b+up(.511f),.207f,.048f,.316f,brass);
            line(p+V(-.684f,.163f,s*.174f),p+V(.684f,.163f,s*.174f),.036f,bronze);
        }
        auto turn=[&](float a,float b,float r,float v,Paint mat){
            m.rod(world(p+V(a,.431f,0)),world(p+V(b,.431f,0)),r,mat,16,v);
        };
        turn(-.86f,.692f,.036f,.036f,iron);
        turn(-.431f,-.247f,.119f,.113f,brass);
        turn(-.247f,-.123f,.113f,.059f,honey);
        turn(-.123f,.15f,.059f,.04f,honey);
        turn(.15f,.231f,.04f,.115f,honey);
        turn(.231f,.303f,.115f,.115f,brass);
        turn(.303f,.431f,.115f,.051f,bronze);
        V o=p+V(-.781f,.431f,0);
        ring(o,up(.32f),along(.32f),.038f,bronze,28);
        for(int i=0;i<6;i++)line(o,o+V(0,.32f*cosf(i*pi/3),.32f*sinf(i*pi/3)),.024f,gold);
        line(o-up(.27f),o-up(.27f)-side(.209f),.044f,timber);
    }
    void trestle(V base,float w,float h,float d){
        // Floorboards are projected in XZ. Keep that projection on the
        // work surface only, then turn the oak grain along each edge.
        V top=base+up(h),u=side(w*.5f),v=along(d*.5f),drop=up(.156f);
        face(top-u-v,top+u-v,top+u+v,top-u+v,board);
        face(top-u-v-drop,top+u-v-drop,top+u+v-drop,top-u+v-drop,timber);
        for(float s:{-1.f,1.f}){
            V a=top+v*s,b=top+u*s;
            face(a-u,a+u,a+u-drop,a-u-drop,honey);
            face(b-v,b+v,b+v-drop,b-v-drop,timber);
            line(a-u-up(.132f),a+u-up(.132f),.018f,timber);
            for(float t:{-1.f,1.f}){
                V cap=a+u*t;
                box(cap-up(.074f),.051f,.137f,.052f,bronze);
                m.globe(world(cap+along(.029f*s)-up(.073f)),V(.014f),brass,6,3);
            }
        }
        box(base+up(h-.229f),w-.19f,.196f,d-.172f,timber);
        for(float s:{-1.f,1.f}){
            V a=base+side(s*(w/2-.216f));
            for(float j:{-1.f,1.f}){
                V b=a+along(j*(d/2-.116f));
                box(b+up(h*.41f),.128f,.816f*h,.128f,honey);
                box(b+up(.079f),.145f,.112f,.145f,bronze);
            }
            box(a+up(.18f),.103f,.113f,d-.091f,timber);
            for(int j=-1;j<=1;j++){
                V drawer=base+V(j*w*.289f,h-.223f,s*(d/2-.079f));
                box(drawer,w*.274f,.153f,.045f,honey);
                box(drawer+along(s*.029f),.136f,.067f,.019f,bronze);
                m.globe(world(drawer+along(s*.061f)),V(.039f),brass);
            }
        }
        box(base+up(.213f),w-.301f,.13f,.149f,honey);
    }
    void table(float s){
        V base(3.31f*s,level,16.11f),p=base+up(.914f);
        trestle(base,3.53f,.914f,1.324f);
        // Scuffed patch of hide under the parts, gauge marks on its front edge.
        box(p+V(0,.008f,.04f),2.87f,.014f,1.034f,loom::encode(loom::Hide,rgb(0x5f4934)));
        p+=up(.016f);
        for(int i=0;i<=40;i++)box(p+V((i-20)*.05f,-.014f,-.556f),.005f,.005f,i%5?.037f:.082f,iron);
        if(s>0){
            text(p+V(-.492f,0,.014f),-.126f,loom::Sketch,.642f,.002f);
            sphere(p+V(.272f,0,.1f));
            V a=p+V(1.052f,.142f,.065f);
            for(int i=-1;i<=1;i++){
                V b=a+V(i*.093f,0,-.236f);
                box(b-up(.057f),.044f,.184f,.58f,timber);
                ring(a+side(i*.093f)+up(.096f),up(.224f),along(.224f),.016f,i?brass:gold,32);
            }
            text(p+V(-1.196f,0,.19f),.17f,loom::Folio,.297f);
            text(p+V(-1.193f,.074f,.14f),-.14f,loom::Logbook,.267f);
            wheel(p+V(.579f,.017f,-.305f),.13f,20,brass,false);
            for(float k:{-.073f,.073f}){
                line(p+V(-.052f,.016f,-.078f),p+V(-.047f+k,.016f,-.446f),.012f,gold);
                line(p+V(-.052f,.014f,-.078f),p+V(-.052f,.016f,-.022f),.026f,bronze);
            }
        }else{
            lathe(p+V(.43f,0,.1f));
            spool(p+V(-.824f,0,.186f),1.03f,brass);
            spool(p+V(-1.21f,0,.138f),.76f,deep);
            for(int j=0;j<3;j++){
                V a=p+V(-.213f+.182f*j,.03f,-.193f);
                line(a,a+V(.011f,0,-.137f),.022f,iron);
                line(a+V(.011f,0,-.137f),a+V(0,0,-.305f),.047f,honey);
            }
            wheel(p+V(-.708f,.024f,-.263f),.18f,24,brass,false);
            for(int i=0;i<18;i++){
                float t=i*2.41f;
                V a=p+V(.66f+.262f*cosf(t),.01f,-.346f+.078f*sinf(t*1.65f));
                V b=a+disk(t)*.046f+up(.014f);
                line(a,b,.009f,honey);
                line(b,b+disk(t+.84f)*.034f-up(.01f),.011f,honey);
            }
        }
        V a(4.17f*s,level,22.332f);
        trestle(a,2.72f,.917f,.952f);
        if(s<0){
            for(int i=-2;i<=2;i++)spool(a+V(i*.462f,.92f,.12f),.62f+.37f*random(),i%2?brass:deep);
        }else{
            for(float r:{.29f,.44f,.61f})ring(a+up(1.56f),side(r),up(r),.028f,brass,36);
            for(float t:{-.66f,.66f})line(a+V(t,.92f,0),a+V(0,1.56f,0),.058f,timber);
        }
    }
    void orrery(V p){
        box(p+up(.191f),1.41f,.482f,1.41f,ash);
        box(p+up(.475f),1.54f,.128f,1.54f,trim);
        for(int i=0;i<4;i++){
            V d=disk((i+.5f)*pi/2);
            line(p+up(.551f)+d*.54f,p+up(1.11f)+d*.17f,.097f,bronze);
            m.globe(world(p+up(.586f)+d*.551f),V(.102f),brass,8,4);
        }
        cone(p+up(.541f),.11f,.484f,.452f,bronze,16);
        cone(p+up(.65f),.49f,.366f,.182f,deep,16);
        cone(p+up(1.135f),.11f,.348f,.348f,brass,20);
        wheel(p+V(0,.914f,-.327f),.195f,20,gold,true);
        V c=p+up(2.381f);
        line(c-up(1.19f),c+up(1.26f),.054f,bronze);
        m.globe(world(c),V(.316f),Paint(0x32999d,Gilt),24,14);
        for(float r:{.926f,1.041f})ring(c,side(r),up(r),.036f,r<1?gold:bronze,60);
        ring(c,along(.842f),up(.842f),.038f,brass,52);
        ring(c,V(.622f,.41f,0),along(.745f),.029f,gold,48);
        ring(c,V(.727f,-.347f,0),along(.81f),.061f,brass,52);
        for(int i=0;i<48;i++){
            float t=tau*i/48;
            V d=side(cosf(t))+up(sinf(t));
            line(c+d*.921f,c+d*(i%3?.985f:1.052f),i%3?.017f:.038f,brass);
        }
        V axisRod=unit(V(1,-.203f,.133f));
        line(c-axisRod*1.37f,c+axisRod*1.37f,.052f,bronze);
        for(float s:{-1.f,1.f}){
            V a=c+axisRod*(1.249f*s);
            m.globe(world(a),V(.123f),gold,14,7);
            m.globe(world(c+up(s*1.133f)),V(.124f,.188f,.124f),brass);
            V planet=c+V(.511f*s,.34f*s,-.43f);
            m.globe(world(planet),V(.127f),s>0?gold:deep,14,7);
            ring(planet,side(.183f),along(.156f)+up(.094f),.014f,brass,24);
        }
        cone(c+up(1.27f),.423f,.071f,.002f,gold);
    }
    void cello(V p){
        // Rounded bouts with a pinched waist and a fingerboard continuing
        // over the bridge. No sound event until someone actually plays it.
        V u=unit(V(1,.136f,0)),v=unit(V(-.136f,1,.083f)),n=unit(cross(v,u));
        auto at=[&](float x,float y,float z){return p+u*x+v*y+n*z;};
        line(p,at(0,.27f,0),.014f,iron);
        Paint varnish(0xaf5127,Wood);
        constexpr float radii[]={.012f,.13f,.19f,.218f,.21f,.178f,.117f,.113f,.176f,.182f,.147f,.091f,.021f};
        for(int i=0;i<12;i++)for(float s:{-1.f,1.f}){
            float y=.204f+.066f*i;
            V a=at(s*radii[i],y,.065f),b=at(s*radii[i+1],y+.066f,.065f);
            face(a,b,at(0,y+.066f,.091f),at(0,y,.091f),varnish);
            face(a,b,b-n*.137f,a-n*.137f,timber);
            face(a-n*.137f,b-n*.137f,at(0,y+.066f,-.072f),at(0,y,-.072f),honey);
            line(a,b,.013f,bronze);
        }
        line(at(0,.693f,.102f),at(0,1.49f,.044f),.065f,iron);
        line(at(0,.238f,.097f),at(0,.428f,.109f),.071f,iron);
        line(at(-.068f,.542f,.13f),at(.068f,.542f,.13f),.028f,honey);
        for(float s:{-1.f,1.f}){
            for(float d:{.008f,.019f}){
                line(at(s*d,.422f,.132f),at(s*d,.54f,.152f),.003f,pale);
                line(at(s*d,.54f,.152f),at(s*d,1.43f,.083f),.003f,pale);
            }
            line(at(s*.094f,.463f,.083f),at(s*.077f,.606f,.083f),.013f,dark);
        }
        for(int i=0;i<4;i++)line(at(0,1.373f+i*.032f,.046f),at(i%2?.081f:-.081f,1.373f+i*.032f,.046f),.023f,timber);
        m.globe(world(at(0,1.529f,.035f)),V(.048f,.066f,.059f),varnish);
        line(at(.19f,.008f,.27f),at(.206f,1.31f,-.034f),.018f,honey);
        for(float s:{-1.f,1.f})line(at(0,.266f,-.084f),at(s*.173f,.013f,-.185f),.042f,bronze);
    }
    void exhibition(){
        outdoorBoard();
        auto raised=[](float x,float z){V a=foot(x,z);return a+up(.076f);};
        orrery(raised(3.92f,-8.64f));
        V base=raised(5.83f,-10.49f);
        trestle(base,2.17f,.792f,.812f);
        sphere(base+V(.431f,.794f,.041f));
        text(base+V(-.48f,.793f,0),-.19f,loom::Sketch,.487f,.002f);
        text(base+V(.863f,.793f,.07f),.17f,loom::Folio,.24f);
        V ea=raised(6.85f,-9.28f),o=ea+up(1.22f),u=unit(V(.84f,0,-.55f)),n=cross(up(),u),v=up()-n*.149f;
        for(float s:{-1.f,1.f})line(ea+u*(s*.404f)+n*.258f,o+v*.89f,.063f,honey);
        line(ea-n*.69f,o+v*.73f,.079f,timber);
        line(o-v*.437f-u*.471f,o-v*.437f+u*.471f,.079f,honey);
        V a=o+n*.091f;
        panel(a-u*.337f+v*.47f,a+u*.337f+v*.47f,a+u*.337f-v*.47f,a-u*.337f-v*.47f,loom::Sketch);
        V b=raised(-5.43f,-11.49f);
        trestle(b,1.84f,.584f,.667f);
        for(int j=0;j<3;j++)text(b+V(-.537f,.586f+j*.074f,0),.181f*j-.114f,j?loom::Folio:loom::Logbook,.289f);
        text(b+V(.21f,.587f,.021f),-.11f,loom::Volume,.354f);
        cello(raised(-4.081f,-11.42f));
        for(float s:{-1.f,1.f}){
            flowers(9.25f*s,-10.92f,1.14f);
            flowers(9.68f*s,-9.1f,1.25f);
        }
    }
