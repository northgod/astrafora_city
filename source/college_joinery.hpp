// Included inside each courtyard builder. All points and vectors are in
// the local frame of the host college. Book sizes and instruments travel
// unchanged from the bench at Chronos to the reading desks at Azurite.
    void box(V p,float w,float h,float d,Paint c){m.box(world(p),across*(w/2),up(h/2),axis*(d/2),c);}
    void line(V a,V b,float w,Paint c){m.beam(world(a),world(b),w,w,c);}
    void face(V a,V b,V c,V d,Paint p){m.quad(world(a),world(b),world(c),world(d),p);}
    void cone(V a,float h,float r,float top,Paint c,int n=8){m.rod(world(a),world(a)+up(h),r,c,n,top);}
    void panel(V a,V b,V c,V d,int id){
        using loom::pack;
        float p=pack(0,0),q=pack(1,0),r=pack(1,1),s=pack(0,1);
        m.triangle(world(a),world(b),world(c),loom::encode(id,{p,q,r}));
        m.triangle(world(a),world(c),world(d),loom::encode(id,{p,r,s}));
    }
    // One quadrant at a time from the existing sheet of four broadsides.
    void print(V p,V u,V v,int sheet){
        using loom::pack;
        float x=.017f+.5f*(sheet%2),y=.014f+.5f*(sheet/2);
        float a=pack(x,y),b=pack(x+.464f,y),c=pack(x+.464f,y+.468f),d=pack(x,y+.468f);
        m.triangle(world(p-u+v),world(p+u+v),world(p+u-v),loom::encode(loom::Notice,{a,b,c}));
        m.triangle(world(p-u+v),world(p+u-v),world(p-u-v),loom::encode(loom::Notice,{a,c,d}));
    }
    void ring(V o,V u,V v,float w,Paint c,int n=20){
        auto at=[&](int i){float t=tau*i/n;return o+u*cosf(t)+v*sinf(t);};
        for(int i=0;i<n;i++)line(at(i),at(i+1),w,c);
    }
    // The archivolt closes the spandrels above the opening. The space
    // beneath is clear on both sides, including in the shadow geometry.
    void arch(V o,V u,float r,float rise,float height,float depth,Paint stonework){
        V n=cross(up(),u)*(.5f*depth);
        for(float sign:{-1.f,1.f}){
            auto at=[&](float t){return o+u*(sign*r*(1-t*t))+up(rise*t);};
            for(int i=0;i<8;i++){
                V a=at(i*.125f),b=at((i+1)*.125f);
                face(a+n,a-n,b-n,b+n,stonework);
                for(float s:{-1.f,1.f}){
                    V f=a+n*s,g=b+n*s;
                    face(f,g,flat(g)+up(o.y+height),flat(f)+up(o.y+height),stonework);
                    line(f,g,.204f,trim);
                    line(f+up(.18f),g+up(.18f),.071f,pale);
                }
            }
        }
    }
    void light(V p,float drop,float r){
        cone(p+up(r),drop,.021f,.021f,iron,5);
        cone(p-up(r),2*r,.7f*r,r,lampGlass,6);
        cone(p+up(r),.69f*r,1.24f*r,.18f*r,bronze,6);
        cone(p-up(1.52f*r),.56f*r,.21f*r,.85f*r,brass,6);
        for(int i=0;i<6;i++){
            V d=disk(i*pi/3)*r;
            line(p-up(r)+d*.716f,p+up(r)+d,.017f,bronze);
        }
    }
    // Real openings let the afternoon sun and the neighbouring roofscape in.
    void window(float x,float z,float sill,float spring,float radius,float rise,float top){
        V a(x,level+sill,z),b(x,level+spring,z);
        arch(b,side(),radius,rise,top-spring,.54f,ash);
        // The live renderer transmits these thin panes. Leave the static
        // mesh open until the GLB exporter supports a glass layer.
        if(!m.staticExport){
            Paint glass(0x1f87ad,LeadLight);
            V r=side(radius);
            face(a-r,a+r,b+r,b-r,glass);
            for(int j=0;j<8;j++){
                float t=j/8.f,k=(j+1)/8.f;
                V p=b+up(rise*t),q=b+up(rise*k);
                face(p-r*(1-t*t),p+r*(1-t*t),q+r*(1-k*k),q-r*(1-k*k),glass);
            }
        }
        for(int i=-2;i<=2;i++){
            float dx=i*radius*.5f;
            float h=rise*sqrtf(1-fabsf(dx)/radius);
            line(a+side(dx),b+side(dx)+up(h),abs(i)==2?.19f:.077f,trim);
            if(abs(i)==2)continue;
            if(i)ring(b+side(dx*.92f)+up(.27f*radius),side(.205f*radius),up(.205f*radius),.054f,brass,14);
            for(float s:{-1.f,1.f}){
                V start=b+side(dx)-up(.46f*radius);
                if(fabsf(dx+s*radius*.5f)>radius)continue;
                line(start,start+side(s*radius*.25f)+up(.39f*radius),.061f,pale);
                line(start+side(s*radius*.25f)+up(.39f*radius),start+side(s*radius*.5f),.061f,pale);
            }
        }
        for(float t:{.32f,.67f})box(mix(a,b,t),2*radius,.046f,.13f,bronze);
        box(a,2*radius+.38f,.17f,.87f,pale);
        if(radius>2)ring(b+up(.6f*radius),side(.338f*radius),up(.338f*radius),.084f,trim,24);
    }
    void outdoorBoard(){
        V base=foot(notices.x,notices.z),u=unit(V(.84f,0,.55f)),n=cross(up(),u);
        auto at=[&](float x,float y,float z){return base+u*x+up(y)+n*z;};
        auto slat=[&](V p,float w,float h,float d,Paint c){
            m.box(world(p),vec(u)*(w*.5f),up(h*.5f),vec(n)*(d*.5f),c);
        };
        for(float s:{-1.f,1.f}){
            slat(at(s*.94f,1,0),.128f,2.49f,.154f,timber);
            slat(at(s*.94f,.207f,0),.206f,.51f,.217f,ash);
            slat(at(s*.94f,.477f,0),.225f,.049f,.229f,trim);
            line(at(-1.18f,2.11f,s*.415f),at(1.18f,2.11f,s*.415f),.095f,timber);
            for(float j:{-1.f,1.f})line(at(j*1.121f,2.11f,s*.415f),at(j*1.121f,2.391f,0),.093f,honey);
            face(at(-1.19f,2.164f,s*.416f),at(1.19f,2.164f,s*.416f),at(1.19f,2.438f,0),at(-1.19f,2.438f,0),roof);
        }
        for(int i=0;i<9;i++)slat(at((i-4)*.196f,1.449f,0),.194f,1.184f,.081f,i==7?honey:timber);
        for(float h:{.842f,2.04f})slat(at(0,h,.031f),1.96f,.096f,.147f,honey);
        auto sheet=[&](float x,float y,int i,float size,float tilt){
            auto p=at(x,y,.054f+i*.002f);
            V a=(u+up(tilt))*size,b=(up()-u*tilt)*(size*1.375f);
            print(p,a,b,i);
            for(float s:{-1.f,1.f})m.globe(world(p+b*.902f+a*(s*.81f)+n*.003f),V(.014f),brass,6,3);
        };
        sheet(-.58f,1.55f,1,.21f,.048f);
        sheet(-.036f,1.45f,2,.293f,-.023f);
        sheet(.531f,1.31f,3,.211f,.075f);
        for(V p:{at(-.733f,1.16f,.06f),at(.69f,1.84f,.06f),at(.32f,1.813f,.06f)}){
            slat(p,.184f,.095f,.008f,cream);
            m.globe(world(p+up(.023f)+n*.007f),V(.014f),bronze,6,3);
        }
        slat(at(0,.88f,.13f),1.7f,.051f,.224f,honey);
        line(at(-1.21f,2.44f,0),at(1.21f,2.44f,0),.091f,bronze);
    }
    void flowers(float x,float z,float r){
        uint32_t key=scramble(seed++);
        for(int j=0;j<11;j++){
            float t=j*2.4f;
            V a=disk(t)*(.36f*sqrtf(float(j)));
            float y=(.33f+.055f*cosf(7*t))*r;
            V p=foot(x+a.x*r,z+a.z*r)+up(y+.083f);
            int tile=j==2||j==9?11:j%3?12:14;
            for(int i=0;i<5;i++){
                V u=disk(t+i*1.28f)*r;
                m.spray(world(p),u*.45f,up(y*1.28f)+cross(up(),u)*.223f,tile,
                        tile==12?V(.54f,.89f,1):V(.96f));
            }
            m.bed(5,world(p),V(.928f*r,y*2.52f,.95f*r),t,tile,scramble(key+j));
        }
    }
    void text(V p,float a,int id,float w,float h=.073f){
        V u=disk(a),v=disk(a+pi/2);
        float d=w*1.336f;
        auto layer=[&](float y,float r,float t,Paint c){
            m.box(world(p+up(y)),vec(u)*(.5f*w*r),up(t*.5f),vec(v)*(.5f*d*r),c);
        };
        Paint c=id==loom::Volume?Paint(0x782325,Wood):id==loom::Folio?Paint(0x24564e,Wood):deep;
        if(h>.01f){
            layer(.006f,1,.012f,c);
            layer(h*.5f,.964f,h-.022f,Paint(0xf4d498,Fabric));
            layer(h-.006f,1,.011f,c);
            line(p-u*(w*.48f)-v*(d*.49f)+up(h*.5f),p-u*(w*.48f)+v*(d*.49f)+up(h*.5f),.77f*h,c);
            line(p+up(h*.65f)-v*(.53f*d),p+up(h*.65f)-v*(.456f*d),.016f,blue);
        }
        V o=p+up(h),x=u*(w/2),z=v*(d/2);
        panel(o-x+z,o+x+z,o+x-z,o-x-z,id);
    }
    void sphere(V p){
        cone(p,.032f,.163f,.163f,timber,20);
        cone(p+up(.031f),.034f,.162f,.127f,brass,20);
        cone(p+up(.064f),.071f,.119f,.035f,bronze,12);
        cone(p+up(.127f),.52f,.012f,.011f,brass);
        V o=p+up(.382f);
        m.globe(world(o),V(.082f),Paint(0x3e9a99,Gilt),14,9);
        for(float y:{-.262f,.263f})m.globe(world(o+up(y)),V(.021f,.033f,.021f),gold);
        ring(o,side(.233f),up(.233f),.014f,brass,36);
        ring(o,along(.216f),up(.216f),.012f,brass,32);
        ring(o,V(.202f,-.096f,0),along(.224f),.018f,gold,36);
        ring(o,V(.128f,.156f,0),along(.202f),.009f,brass,28);
        V t=unit(V(.09f,.026f,.022f));
        line(o-t*.299f,o+t*.299f,.009f,gold);
        for(float s:{-1.f,1.f})m.globe(world(o+t*(.276f*s)),V(.024f),gold,8,5);
        for(int i=0;i<12;i++){
            float a=tau*i/12;
            V d=side(cosf(a))+up(sinf(a));
            line(o+d*.223f,o+d*(i%3?.242f:.259f),.009f,gold);
        }
    }
