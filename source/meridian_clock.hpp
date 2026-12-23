    // Included inside meridian::Close. Dial numerals are small raised
    // bronze strokes. Only the two spans registered below can rotate.
    void numeral(V p,V f,int hour){
        static const char* letters[]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
        float a=hour*tau/12;
        V x=rightOf(f),u=x*cosf(a)-up(sinf(a)),v=x*sinf(a)+up(cosf(a));
        const char* word=letters[hour];
        float w=0;
        for(auto c=word;*c;c++)w+=*c=='I'?.548f:1.176f;
        V at=p+v*9.56f-u*(w*.5f);
        for(auto c=word;*c;c++){
            float advance=*c=='I'?.548f:1.176f;
            V b=at+u*(advance*.5f)-v*1.038f,t=b+v*2.076f;
            auto mark=[&](V q,V e,float thickness){bar(q,e,f,thickness,.135f,ink);};
            if(*c=='I'){
                mark(b,t,.223f);
                mark(t-u*.203f,t+u*.203f,.118f);
                mark(b-u*.203f,b+u*.203f,.118f);
            }else{
                mark(t-u*.457f,*c=='V'?b:b+u*.457f,.223f);
                mark(t+u*.457f,*c=='V'?b:b-u*.457f,.14f);
            }
            at+=u*advance;
        }
    }
    void hand(V hub,V f,bool minute){
        const float period=minute?1.f:12.f;
        // Ten past ten in the static export and when no calendar is active.
        const float a=tau*(minute?1.f/6:10.1666667f/12);
        V x=rightOf(f),r=x*sinf(a)+up(cosf(a)),u=x*cosf(a)-up(sinf(a));
        V o=hub+f*(minute?.784f:.391f);
        float length=minute?8.65f:6.13f,w=minute?.193f:.329f;
        size_t begin=m.tris.size();
        auto leafPoint=[&](float y,float b,float height,Paint c,float z){
            V mid=o+r*y+f*z,top=mid+r*height,base=mid-r*height;
            face(base,mid+u*b,top,mid-u*b,c);
        };
        bar(o-r*1.96f,o+r*(length-.84f),f,2*w+.15f,.198f,ink);
        Paint stripe=enamel(36,0xffca58);
        bar(o-r*1.87f+f*.107f,o+r*(length-.92f)+f*.107f,f,w*.94f,.037f,stripe);
        leafPoint(length-1.21f,2.68f*w,1.21f,ink,.137f);
        leafPoint(length-1.21f,1.81f*w,.932f,stripe,.16f);
        leafPoint(length-1.21f,.927f*w,.502f,ink,.189f);
        ring(o-r*2.21f,f,minute?.398f:.517f,.168f,.122f,ink,16);
        disc(o-r*2.21f+f*.039f,f,minute?.278f:.407f,.103f,gilt,16);
        m.hands.push_back({begin,m.tris.size(),world(o),vec(f),a,period,0});
    }
    void dial(V f){
        V x=rightOf(f),o=f*14.93f+up(dialHeight);
        disc(o-f*.42f,f,12.77f,1.12f,recess,96);
        disc(o-f*.21f,f,12.54f,.4f,bronze,96);
        disc(o,f,11.88f,.337f,enamel(33,0xffe6ad),96);
        for(float r:{12.33f,11.72f,10.94f,8.22f,7.99f,5.26f})
            ring(o+f*.106f,f,r,r>11?.263f:.103f,r>12?.407f:.142f,r>11?gilt:ink,96);
        disc(o+f*.071f,f,5.19f,.14f,enamel(35,0x194b6f),72);
        star(o+f*.092f,x,up(),4.91f,bronze,enamel(37,0xe7a544));
        ring(o+f*.133f,f,3.56f,.066f,.086f,gilt,64);
        for(int i=0;i<60;i++){
            float t=tau*i/60;
            V d=x*sinf(t)+up(cosf(t));
            bar(o+d*(i%5?11.34f:11.036f)+f*.097f,o+d*11.56f+f*.097f,f,i%5?.083f:.197f,.11f,ink);
            if(i%5==0){
                numeral(o+f*.098f,f,i/5);
                V p=o+f*.151f+d*7.57f;
                disc(p,f,.193f,.17f,bronze,10);
                V a=o+f*.127f+(x*sinf(t+pi/12)+up(cosf(t+pi/12)))*6.69f;
                star(a,x,up(),.307f,gilt,bronze);
                ball(o+d*12.35f+f*.19f,.194f,leaf);
            }
        }
        hand(o,f,false);hand(o,f,true);
        disc(o+f*1.04f,f,.828f,.982f,bronze,24);
        disc(o+f*1.13f,f,.642f,.141f,leaf,24);
        ball(o+f*1.14f,.404f,patina,12);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
            V a=o+x*(10.67f*s)+up(10.65f*t)-f*1.12f;
            ring(a,f,1.85f,.263f,.42f,white,24);
            flower(a+f*.062f,f,1.52f,.172f,.461f,gilt);
        }
    }
    void pinnacle(V o,float r,float h){
        pillar(o,.31f*h,r*.814f,r*.808f,white);
        pillar(o+up(h*.268f),h*.047f,r*.86f,r,gilt);
        pillar(o+up(h*.312f),h*.619f,r*1.02f,.043f,roof);
        for(V d:faces){
            V p=o+d*(r*.751f);
            slab(p+up(.15f*h),d,.451f*r,.207f*h,.14f*r,lapis);
            rail(o+d*(r*.962f)+up(.32f*h),o+up(h*.926f),.097f*r,ridge);
        }
        pillar(o+up(.922f*h),.117f*h,.107f*r,.013f,gilt,6);
        ball(o+up(.933f*h),r*.148f,leaf);
    }
    void shaft(){
        box(up(69.6f),27,109.2f,27,white);
        for(float y:{16.f,18.f,32.1f,34.1f,85.2f,88.3f,91.12f,118.93f,122.61f,124.73f}){
            float w=(y==16||y==88.3f||y==124.73f)?32.47f:29.26f;
            box(up(y),w,1.17f,w,ash);
            box(up(y+.69f),w+.64f,.33f,w+.64f,white);
            box(up(y-.63f),w-.22f,.211f,w-.22f,ledge);
        }
        for(V f:faces){
            V x=rightOf(f);
            V o=f*13.52f;
            for(int i=-1;i<=1;i++){
                V p=o+x*(7.54f*i);
                // The vertical shafts are one long lancet, crossed by two
                // transoms, not a stack of unrelated domestic windows.
                float y=i?39.62f:36.63f;
                window(p+up(y),f,3.066f,82.6f-y,false,true);
                for(float h:{51.f,67.f}){
                    slab(p+up(h)+f*.42f,f,6.442f,.475f,.864f,white);
                    slab(p+up(h-.41f)+f*.427f,f,6.32f,.22f,.71f,patina);
                }
                window(p+up(19.81f),f,2.732f,10.94f,i!=0,false);
                if(i)for(float h:{37.42f,86.88f})
                    star(p+up(h)+f*.04f,x,up(),1.19f,bronze,gilt);
            }
            for(float dx:{-11.53f,-3.77f,3.77f,11.53f}){
                V a=o+x*dx+f*.499f;
                slab(a+up(51.42f),f,.747f,66.2f,1.22f,ash);
                slab(a+up(57.79f)+f*.67f,f,.312f,45.1f,.603f,white);
                for(float y:{31.36f,48.f,65.f,79.96f})slab(a+up(y),f,1.02f,.44f,1.94f,milk);
            }
            for(int i=-6;i<=6;i++){
                V p=o+x*(1.98f*i)+f*.82f;
                slab(p+up(120.97f),f,1.59f,1.57f,.58f,lapis);
                flower(p+up(120.99f)+f*.38f,f,.696f,.14f,.126f,milk);
            }
            V corner=(f+x)*13.67f;
            box(corner+up(70.81f),3.67f,113.6f,3.67f,ash);
            for(float y:{17.66f,32.f,52.f,72.f,87.54f,91.27f,119.13f,125.26f})
                box(corner+up(y),4.65f,.87f,4.65f,white);
            for(V k:{f,x}){
                pillar(corner+k*1.82f+up(18),106,.593f,.47f,white);
                pillar(corner+k*1.86f+up(32),53,.314f,.204f,gilt);
            }
            pinnacle(corner+up(125.48f),2.47f,25.3f);
            dial(f);
        }
    }
    void bell(){
        // Curved sound bow, clapper and yoke are visible against the sky
        // from the inspection gallery and through all four belfry openings.
        constexpr float r[]={3.17f,3.22f,2.76f,2.43f,2.21f,2.09f,1.81f,1.21f,.46f};
        constexpr float y[]={0,.23f,.74f,1.53f,2.42f,3.72f,4.37f,4.74f,4.93f};
        V a=up(bellHeight-2.4f);
        for(int i=0;i<8;i++){
            for(int j=0;j<32;j++){
                auto at=[&](int i,int j){return a+up(y[i])+disk(tau*j/32)*r[i];};
                face(at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),i==0?gilt:bronze);
                if(!i)face(at(i,j),at(i,j+1),at(i,j+1)*.924f+up(a.y*.076f),at(i,j)*.924f+up(a.y*.076f),leaf);
            }
        }
        for(float h:{.77f,3.19f,3.45f})pillar(a+up(h),.119f,h<1?2.83f:2.214f,h<1?2.74f:2.197f,gilt,32);
        V pivot=a+up(4.83f);
        size_t first=m.tris.size();
        pillar(pivot-up(5.27f),5.27f,.174f,.174f,iron);
        ball(pivot-up(5.27f),.492f,iron,12);
        if(!m.staticExport)m.hands.push_back({first,m.tris.size(),world(pivot),N,0,1,0,clapper});
        box(a+up(5.4f),21.44f,1.07f,1.46f,door);
        for(float s:{-1.f,1.f}){
            box(a+side(.646f*s)+up(4.99f),.294f,2.12f,1.71f,iron);
            V b=a+side(9.12f*s)+up(5.4f);
            box(b,1.32f,1.44f,2.09f,bronze);
            box(b+up(3.3f),.98f,7.f,1.738f,door);
            for(float z:{-1.f,1.f}){
                V q=b+along(z*9.41f);
                rail(q-up(4.3f),b,.66f,door);
                rail(q+up(4.69f),b,.66f,door);
                ball(b+along(z*1.062f),.213f,gilt);
            }
            for(float t:{2.19f,5.38f})box(b+up(t),1.082f,.44f,1.841f,bronze);
        }
    }
    void crown(){
        box(up(125.55f),30.86f,.82f,30.86f,white);
        bell();
        for(V f:faces){
            V u=rightOf(f),o=f*10.71f+up(125.91f);
            V c=o+u*10.71f;
            box(c+up(9.08f),3.87f,18.76f,3.87f,white);
            for(float s:{-1.f,1.f}){
                V a=o+u*(s*7.79f);
                slab(a+up(5.14f),f,2.19f,10.36f,2.12f,ash);
                pillar(a+f*1.25f,10.4f,.637f,.47f,milk);
                slab(a+up(10.28f),f,2.92f,.62f,3.93f,white);
                rail(a+f*.73f+up(11.38f),a+f*4.084f+up(2.182f),.398f,bronze);
                slab(a+f*4.084f+up(1.162f),f,.742f,2.361f,.702f,milk);
            }
            point(o+f*1.25f+up(10.35f),f,6.72f,7.09f,.631f,.25f,white,8.36f,2);
            for(int i=-5;i<=5;i++)slab(o+f*4.08f+u*(2.21f*i)+up(1.083f),f,.42f,2.26f,.361f,white);
            slab(o+f*4.08f+up(2.21f),f,25.74f,.312f,.43f,gilt);
        }
        box(up(145.03f),25.42f,1.14f,25.42f,ash);
        pillar(up(145.4f),1.37f,15.84f,16.73f,white,8);
        pillar(up(146.74f),.59f,16.83f,16.78f,gilt,8);
        // A swept lower skirt, an octagonal needle, slate hips picked out
        // in weathered copper and a brass star at the original summit.
        constexpr float h[]={147.29f,154.06f,167.84f,188.23f,209.2f};
        constexpr float r[]={16.73f,11.4f,8.009f,4.631f,.32f};
        for(int i=0;i<4;i++)for(int j=0;j<8;j++){
            auto at=[&](int k,int t){return up(h[k])+disk(t*pi/4+pi/8)*r[k];};
            face(at(i,j),at(i,j+1),at(i+1,j+1),at(i+1,j),roof);
            rail(at(i,j),at(i+1,j),.196f,ridge);
            if(i)rail(at(i,j),at(i,j+1),.144f,i==2?gilt:ridge);
        }
        for(V f:faces){
            V p=f*10.92f+up(151);
            slab(p+up(3.62f),f,4.29f,7.27f,3.31f,white);
            window(p+up(1.41f)+f*1.695f,f,1.452f,5.06f,false,false);
            pinnacle(p+up(7.24f),2.77f,10.782f);
        }
        pillar(up(208.7f),top-208.7f,.34f,.036f,gilt);
        ball(up(210.32f),1.22f,leaf,12);
        for(V f:{side(),along()})star(up(214.42f),f,up(),3.58f,gilt,leaf);
    }
