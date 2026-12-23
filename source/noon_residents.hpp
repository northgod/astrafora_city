    // Original background cast. Metres on a 1.68 m frame, scaled at
    // the feet. Keep the entire figure and its props in one visibility range.
    // A second site can supply surveyed feet and its own opening hours.
    void person(const noon::Resident& a,bool placed=false){
        V o=placed?a.p:foot(a.p.x,a.p.z),f=a.f,u=rightOf(f);
        float s=a.height/1.68f;
        int k=a.dress;
        bool apron=a.act==noon::Serve,skirt=k%5==0||k%5==3||k%5==1,
             hat=k%7==0||k%7==2,reading=a.act==noon::Read;
        const unsigned wool[]={0x274458,0x963f30,0x514668,0x486048,0x7e6040,0x205c66,0x995638,0x383d57,0x782e44};
        const unsigned trim[]={0xcca452,0x4b828b,0xffe5af,0xca7c43,0x852c2d,0xc2a473,0x528084};
        const unsigned hairDye[]={0x542f26,0xa46538,0x362a2a,0xc1833f,0x503737,0x873e20,0xc5b29a};
        const unsigned skinDye[]={0xffc191,0xd69771,0xab6c50,0xf6b992,0xe7a481};
        Paint coat(wool[k%9],Fabric),hem(trim[(k*5)%7],Fabric),skin(skinDye[k%5]),
            hair(hairDye[(k*3)%7]),lace(0xffefcc,Fabric),boots(0x412521),belt(0x69402c);
        auto at=[&](float x,float y,float z=0.f){return o+(u*x+up(y)+f*z)*s;};
        auto profile=[&](float y,float h,float w,float d,float W,float D,Paint c){
            taper(at(0,y),at(0,h),f,w*s,d*s,W*s,D*s,c,10);
        };
        const size_t start=m.tris.size();
        for(float t:{-1.f,1.f}){
            V shoe=at(.118f*t,.072f,.054f+t*.058f),ankle=shoe-f*(.053f*s);
            V knee=at(.098f*t,.484f,.019f+t*.032f);
            taper(shoe-up(.067f*s),shoe+up(.048f*s),f,.074f*s,.147f*s,.066f*s,.12f*s,boots,8,true);
            stick(ankle,knee,.058f*s,.082f*s,boots);
            stick(mix(ankle,knee,.64f),mix(ankle,knee,.78f),.086f*s,.092f*s,belt);
            if(!skirt)stick(mix(ankle,knee,.81f),at(t*.087f,.907f),.08f*s,.104f*s,coat*.65f,7);
        }
        float y=skirt?.167f:.712f,w=skirt?.351f:.216f,d=skirt?.287f:.168f;
        profile(y,.939f,w,d,.147f,.118f,coat);
        profile(y+.024f,y+.053f,w+.002f,d+.003f,w-.005f,d-.003f,hem);
        profile(.913f,1.221f,.141f,.116f,.191f,.138f,coat);
        profile(1.221f,1.354f,.191f,.138f,.182f,.104f,coat);
        profile(1.354f,1.391f,.182f,.104f,.069f,.071f,coat);
        profile(.894f,.977f,.166f,.136f,.163f,.132f,belt);
        slab(at(0,.932f,.135f),f,.076f*s,.051f*s,.022f*s,gilt);
        stick(at(0,1.35f),at(0,1.509f),.064f*s,.062f*s,skin,8);
        if(apron){
            face(at(-.191f,.444f,.249f),at(.191f,.444f,.249f),at(.116f,.954f,.152f),at(-.116f,.954f,.152f),lace);
            face(at(-.116f,.954f,.152f),at(.116f,.954f,.152f),at(.118f,1.26f,.143f),at(-.118f,1.26f,.143f),lace);
            for(float t:{-1.f,1.f})bar(at(.09f*t,1.367f,.07f),at(.094f*t,1.235f,.144f),f,.037f*s,.019f*s,lace);
        }else{
            // Leather strap and a folded flap at the hip.
            V bag=at(-.181f,.807f,-.054f);
            slab(bag,f,.165f*s,.212f*s,.259f*s,belt);
            slab(bag+up(.048f*s)-u*(.078f*s),f,.035f*s,.117f*s,.272f*s,boots);
            ball(bag-u*(.102f*s),.019f*s,gilt,6);
            for(float t:{-1.f,1.f}){
                V mid=at(.012f,1.217f,.145f*t);
                bar(at(.129f,1.355f,.084f*t),mid,f,.046f*s,.016f*s,belt);
                bar(mid,at(-.171f,.94f,.121f*t),f,.046f*s,.016f*s,belt);
            }
        }
        // Half-capes and scarves distinguish the customers in silhouette.
        if(!apron&&k%3!=1){
            profile(1.141f,1.332f,.292f,.195f,.228f,.159f,hem);
            profile(1.332f,1.408f,.228f,.159f,.102f,.097f,hem);
            profile(1.142f,1.173f,.3f,.202f,.29f,.195f,coat);
            ball(at(0,1.274f,.165f),.031f*s,gilt,6);
        }else{
            profile(1.316f,1.395f,.164f,.136f,.097f,.079f,hem);
            tri(at(-.077f,1.341f,.129f),at(.081f,1.342f,.133f),at(-.049f,1.174f,.153f),hem);
        }
        const size_t headStart=m.tris.size();
        // An oval skull with a narrower jaw, swept fringe and side locks.
        auto section=[&](float h,float z,float H,float Z,float w,float d,float W,float D,Paint c){
            taper(at(0,h,z),at(0,H,Z),f,w*s,d*s,W*s,D*s,c,12);
        };
        section(1.427f,.063f,1.472f,.031f,.027f,.026f,.081f,.078f,skin);
        section(1.472f,.031f,1.581f,.007f,.081f,.078f,.103f,.113f,skin);
        section(1.581f,.007f,1.661f,0,.103f,.113f,.042f,.046f,skin);
        section(1.564f,-.013f,1.637f,-.01f,.118f,.139f,.103f,.118f,hair);
        section(1.637f,-.01f,1.678f,-.01f,.103f,.118f,.053f,.061f,hair);
        taper(at(0,1.675f,-.01f),at(0,1.686f,-.013f),f,.055f*s,.064f*s,.023f*s,.026f*s,hair,10,true);
        float length=skirt&&k%2?1.345f:1.456f;
        taper(at(0,length,-.087f),at(0,1.594f,-.064f),f,.085f*s,.049f*s,.11f*s,.096f*s,hair,10,true);
        for(float t:{-1.f,1.f}){
            stick(at(.096f*t,1.592f,.031f),at(.084f*t,1.473f,.041f),.036f*s,.011f*s,hair);
            ball(at(.09f*t,1.504f,.005f),.023f*s,skin,6);
            V cheek=unit(f+u*(t*.385f));
            V eye=at(.039f*t,reading?1.507f:1.517f,.106f);
            disc(eye,cheek,.014f*s,.007f*s,boots,7);
            ball(eye+cheek*(.003f*s)+up(.005f*s),.0041f*s,lace,5);
            bar(at(.023f*t,1.544f,.115f),at(.059f*t,1.548f,.096f),cheek,.008f*s,.006f*s,hair);
        }
        tri(at(-.009f,1.496f,.111f),at(0,1.501f,.129f),at(.009f,1.498f,.111f),skin*.74f);
        for(float t:{-1.f,1.f})
            bar(at(.017f*t,1.475f,.108f),at(0,1.47f,.111f),f,.005f*s,.005f*s,Paint(0x973c34));
        for(int i=-2;i<3;i++){
            V p=at(.036f*i,1.599f,.113f-.005f*i*i);
            tri(p-u*(.039f*s),p+u*(.034f*s),p+u*(.024f*s)-up((i==1?.064f:.046f)*s),hair);
        }
        if(hat){
            profile(1.594f,1.617f,.216f,.237f,.153f,.168f,coat);
            profile(1.609f,1.726f,.144f,.152f,.108f,.113f,coat);
            profile(1.614f,1.653f,.148f,.159f,.14f,.141f,hem);
            pillar(at(0,1.721f),.013f*s,.115f*s,.09f*s,coat);
        }else if(skirt){
            ball(at(0,1.534f,-.157f),.083f*s,hair,8);
            for(float t:{-1.f,1.f})
                tri(at(0,1.488f,-.192f),at(.067f*t,1.433f,-.183f),at(.08f*t,1.485f,-.201f),hem);
        }else if(k%2){
            taper(at(.036f,1.659f,-.03f),at(0,1.58f),f,.103f*s,.107f*s,.133f*s,.144f*s,hem,10,true);
            profile(1.571f,1.604f,.133f,.146f,.136f,.148f,coat);
        }
        // Bake the gaze toward the clock or the page into the mesh once.
        if(reading||a.act==noon::Point||a.act==noon::Trace||k==33){
            float tilt=a.act==noon::Trace?-.391f:reading?-.247f:k==33?.279f:.416f;
            V axis=vec(u),pivot=world(at(0,1.453f));
            for(size_t idx=headStart;idx<m.tris.size();++idx){
                auto& t=m.tris[idx];
                t.a=pivot+turn(t.a-pivot,axis,tilt);
                t.e=turn(t.e,axis,tilt);t.f=turn(t.f,axis,tilt);
            }
        }
        for(float t:{-1.f,1.f}){
            V shoulder=at(t*.184f,1.287f),elbow=at(t*.241f,1.008f,.047f);
            V hand=at(t*.269f,.754f,.084f);
            bool offer=t>0;
            if(apron)hand=offer?at(.132f,1.167f,.51f):at(-.151f,1.037f,.354f);
            if(reading||a.act==noon::Cradle)hand=at(t*.157f,reading?1.164f:1.044f,.338f);
            if(a.act==noon::Basket&&offer)hand=at(.309f,.939f,.316f);
            if(a.act==noon::Chat&&offer)hand=at(.214f,1.274f,.244f);
            if(a.act==noon::Bouquet&&offer)hand=at(.13f,1.059f,.287f);
            if(a.act==noon::Point&&offer)hand=at(.217f,1.746f,.377f);
            if(a.act==noon::Notice&&!offer&&k%2)hand=at(-.069f,1.391f,.14f);
            if(apron&&offer)elbow=at(.223f,1.084f,.246f);
            if(hand.y-elbow.y>.29f*s)elbow=at(t*.201f,1.102f,.186f);
            if(a.act==noon::Point&&offer)elbow=mix(shoulder,hand,.517f)-up(.033f);
            if(a.act==noon::Trace&&offer){
                elbow=at(.246f,1.095f,.226f);
                hand=at(.118f,1.062f,.512f);
            }
            stick(shoulder,elbow,.099f*s,.074f*s,coat,8);
            ball(shoulder,.096f*s,coat,7);
            stick(elbow,hand,.078f*s,.04f*s,apron?lace:coat,7);
            stick(mix(elbow,hand,.767f),mix(elbow,hand,.927f),.056f*s,.058f*s,hem);
            V tip=hand+unit(hand-elbow)*(.044f*s);
            ball(tip,.052f*s,skin,7);ball(tip-u*(.039f*t*s)+up(.016f*s),.023f*s,skin,6);
            if(offer&&a.act==noon::Bouquet){
                stick(tip-up(.139f),tip+up(.173f),.025f,.143f,lace,8);
                stick(tip+up(.04f),tip+up(.068f),.102f,.109f,hem,8);
                spray(tip,f,k%2?0xe77565:0xf9bc30,false,k);
            }
            if(offer&&a.act==noon::Point)
                stick(tip,tip+up(.093f*s)+f*(.046f*s),.021f*s,.009f*s,skin);
            if(offer&&a.act==noon::Trace)
                stick(tip,tip-up(.064f*s)+f*(.077f*s),.021f*s,.009f*s,skin);
            if(offer&&reading){
                V q=at(0,1.166f,.387f),a0=q-up(.139f*s)-f*(.096f*s),b0=q+up(.155f*s)+f*(.057f*s);
                for(float j:{-1.f,1.f}){
                    V off=u*(j*.202f*s)-f*(.034f*s);
                    face(a0,a0+off,b0+off,b0,lace);
                    bar(b0,b0+off,f,.012f*s,.013f*s,hem);
                }
            }
            if(offer&&a.act==noon::Cradle){
                for(int i=0;i<3;i++)slab(at(0,1.008f+i*.063f,.269f),f,.304f*s,.061f*s,.223f*s,i==1?lace:hem);
            }
            if(offer&&a.act==noon::Basket){
                V q=tip-up(.336f*s);
                taper(q,q+up(.184f*s),f,.127f*s,.116f*s,.186f*s,.142f*s,Paint(0xb67032,Wood),8,true);
                for(float j:{-1.f,1.f}){
                    stick(q+up(.171f*s)+u*(.169f*s*j),tip,.014f*s,.012f*s,honey);
                    ball(q+up(.207f*s)+f*(.055f*s*j),.062f*s,j<0?Paint(0x952222):Paint(0xaabc44),6);
                }
            }
        }
        if(!placed)daily(start,a.bay,noon::Figure);
    }
