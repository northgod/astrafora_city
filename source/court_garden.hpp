    // Part of Lodge. Local X/Z are metres on the slope below the house.
    V gardenPoint(float x,float z,float lift=0)const{
        return {x,terrain.floor(world({x,0,z}))+lift,z};
    }
    void meetingStar(){
        // A single inlaid stone rose with a narrow, flush apron of setts.
        // Sample the existing ground rather than flattening the court.
        constexpr int n=64;
        auto point=[&](V v,float lift=.022f){
            V p=arrival::meetingPoint+arrival::roseRadius*v;
            return gardenPoint(p.x,p.z,lift);
        };
        auto uv=[](V v){return loom::pack(.5f+.496f*v.x,.5f-.496f*v.z);};
        auto face=[&](V a,V b,V c){
            m.triangle(world(point(a)),world(point(b)),world(point(c)),
                loom::encode(loom::Windrose,{uv(a),uv(b),uv(c)}));
        };
        for(int i=0;i<n;i++){
            V a=disk(tau*i/n),b=disk(tau*((i+1)%n)/n);
            face({},b*.25f,a*.25f);
            for(int j=1;j<4;j++){
                float r=j*.25f,t=r+.25f;
                face(a*r,b*r,b*t);face(a*r,b*t,a*t);
            }
            auto band=[&](float inner,float outer,float h,float fall,Paint paint){
                m.quad(world(point(a*inner,h)),world(point(b*inner,h)),
                       world(point(b*outer,fall)),world(point(a*outer,fall)),paint);
            };
            band(1,1.011f,.022f,.023f,bronze);
            band(1.011f,1.099f,.023f,.012f,(i%8?trim:pale)*(.88f+.036f*(i%5)));
            band(1.099f,1.109f,.012f,-.028f,stone);
        }
    }

    void lawn(float sign,float start,float end){
        constexpr float west=arrival::lawnEdge,east=arrival::lawnBack;
        int rows=int(ceilf((end-start)/.79f));
        auto at=[&](int i,int j){
            float z=start+(end-start)*float(j)/rows;
            // Clipped corners give the trees and the two transverse paths room.
            float cut=fmaxf(0,.93f-fminf(z-start,end-z));
            float x=west+cut+(east-west-2*cut)*i/14;
            return gardenPoint(sign*x,z,arrival::grassHeight(x,z));
        };
        auto kerb=[&](V a,V b){
            V p=(a+b)*.5f;
            if(fabsf(p.z-arrival::shortcut(fabsf(p.x)))<1.08f)return;
            V u=b-a,v=unit(cross(u,up()));
            float t=.91f+.036f*(int(fabsf(17*p.z+3*p.x))%4);
            m.box(world(p-up(.034f)),(world(u)-datum)*.495f,up(.095f),
                  (world(v)-datum)*.088f,trim*t);
        };
        auto clover=loom::encode(loom::Clover,rgb(0x7d9f49));
        for(int j=0;j<rows;j++)for(int i=0;i<14;i++){
            V a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
            m.quad(world(a),world(d),world(c),world(b),clover);
            auto edge=[&](V p,V q){
                m.quad(world(p),world(q),world(q-up(.17f)),world(p-up(.17f)),Paint(0x625634));
                kerb(p,q);
            };
            if(!i)edge(d,a);
            if(i==13)edge(b,c);
            if(!j)edge(a,b);
            if(j+1==rows)edge(c,d);
        }
    }
    // Five distant patches per tuft; near the camera they exchange places
    // with the same moving, individual flowers as the old high street.
    void gardenSprig(V p,float r,int tile,uint32_t seed){
        V centre=world(p)+up(.56f*r);
        float angle=tau*rnd(seed);
        for(int j=0;j<4;j++){
            V u=disk(angle+pi*.25f*j),v=cross(u,up());
            m.spray(centre+v*(.12f*r),u*r,up(.67f*r)+v*(.22f*r),j==1?14:tile);
        }
        m.spray(centre+up(.14f*r),side(.87f*r)+up(.12f*r),along(.94f*r)+up(.21f*r),tile);
        m.bed(5,centre,V(2.1f,1.39f,2.1f)*r,angle,tile,seed);
    }
    void gardenYew(float x,float z,float h,uint32_t seed){
        V foot=gardenPoint(x,z,.065f);
        cone(foot,h*.74f,.093f,.039f,oak,7);
        // Spindle-shaped clipped yews. The dark core still reads in backlight.
        for(int i=0;i<9;i++){
            float t=i/9.f,a=rnd(seed)*pi;
            float r=.79f*(.84f+.22f*sinf(pi*t)-.69f*t);
            V p=world(foot)+up(.39f+t*(h-.27f));
            for(int j=0;j<7;j++){
                V u=disk(a+j*tau/7),v=cross(u,up());
                V tint=V(.63f,.79f,.71f)*(.85f+.29f*t+.09f*rnd(seed));
                m.spray(p+v*((.16f+.42f*rnd(seed))*r),u*r,up(.123f*h)-v*(r*.33f),j%4,tint);
            }
        }
    }
    void gardenUrn(float x,float z,int tile){
        V a=gardenPoint(x,z);
        cone(a-up(.031f),.102f,.262f,.238f,stone,16);
        cone(a+up(.071f),.131f,.164f,.111f,trim,16);
        cone(a+up(.202f),.234f,.138f,.355f,stone,16);
        cone(a+up(.436f),.041f,.356f,.37f,bronze,16);
        cone(a+up(.477f),.083f,.368f,.388f,trim,16);
        cone(a+up(.56f),.003f,.345f,.345f,Paint(0x493727),16);
        for(int i=0;i<5;i++)
            gardenSprig(a+up(.552f)+disk(tau*i/5)*.183f,.229f+.032f*(i%3),i==1?14:tile,scramble(5871+i));
        gardenSprig(a+up(.557f),.417f,11,scramble(858));
    }
    void groundCover(float s,uint32_t seed){
        // Small crossing blades break up the two scuffed edges. Each blade
        // spends a single triangle; keep the trampled centre clear.
        for(int i=0;i<114;i++){
            float x=7.27f+10.01f*rnd(seed);
            float z=arrival::shortcut(x)+(i%2?-1:1)*(.51f+.66f*rnd(seed));
            for(int k=0;k<7;k++){
                V d=disk(tau*rnd(seed)),v=cross(d,up());
                float r=.04f+.094f*rnd(seed),h=.055f+.087f*rnd(seed);
                V p=gardenPoint(s*x+r*d.x,z+r*d.z,.052f);
                m.triangle(world(p-v*.014f),world(p+v*.014f),world(p+up(h)+d*(.5f*h)),
                    Paint(k%3?0x86a441:0xb0b650,Leaf));
            }
        }
    }
    void arcadeIvy(float s,int bay,uint32_t seed){
        float x=s*arrival::inner,z=arrival::first+arrival::pitch*bay;
        float base=gardenPoint(x,z).y,top=arrival::soffit+.071f;
        // Root in the joint at the foot, thread around the projecting
        // capital, divide at the impost and trail unevenly from the eaves.
        for(int sideIndex:{1,-1}){
            float f=float(sideIndex);
            auto vine=[&](float t){
                float y=base+t*(top-base);
                float w=.328f+.129f*smooth(base+.8f,base+.57f,y)
                    +.103f*smooth(.44f,.12f,fabsf(y-23.02f))+.12f*smooth(top-.43f,top,y);
                return V(x-s*w,y,z+f*(.11f+.106f*sinf(11*t+bay)+.83f*t*t*t*t*t));
            };
            for(int j=0;j<9;j++){
                V a=vine(j/9.f),b=vine((j+1)/9.f);
                beam(a,b,.029f-.0019f*j,Paint(0x4d4827));
                V rise=(world(b)-world(a))*.62f;
                V span=(axis+across*(s*f*.57f))*(.169f+.13f*rnd(seed));
                m.spray(world((a+b)*.5f),span,rise,j%3?6:7,V(.79f,.96f,.73f));
                // Individual folded ivy leaves stand off the face of the
                // column; the smaller tendrils remain transparent cutouts.
                for(int k=0;k<5;k++){
                    float hand=k%2?-1.f:1.f,size=.083f+.075f*rnd(seed);
                    V root=mix(a,b,(k+.33f)/5.f);
                    V d=V(-s*.44f,-.71f,hand*.89f)*size;
                    V l=V(s*.36f,.63f,hand*.62f)*size;
                    V mid=root+d*.61f-side(s*.21f*size);
                    for(float half:{-1.f,1.f}){
                        V q=root+l*half+d*.27f;
                        Paint dye=Paint(k%3?0x467345:0x85a951,Leaf)*(1+.16f*half);
                        m.triangle(world(root),world(q),world(mid),dye);
                        m.triangle(world(mid),world(q),world(root+d*1.54f),dye);
                    }
                }
            }
            float length=.74f+1.38f*rnd(seed);
            for(int j=0;j<7;j++){
                float u=j/7.f;
                V p(x-s*.424f,top-.047f,z+f*(.64f+length*u));
                float drop=(.27f+.77f*rnd(seed))*(1.06f-.58f*u);
                m.spray(world(p)-up(drop*.5f),axis*.31f,up(drop*.59f)+across*(s*.074f),6);
                if(j==0||j==3)
                    m.spray(world(p)-up(.44f+drop*.51f),axis*.21f,up(.66f)+across*(s*.08f),7);
            }
        }
    }
    void courtyardGarden(){
        meetingStar();
        uint32_t seed=17311;
        for(float s:{-1.f,1.f}){
            lawn(s,-19.24f,1.99f);lawn(s,4.97f,9.59f);
            groundCover(s,scramble(seed));
            for(int i:{1,2,4,5,6})if(i!=2||s<0)arcadeIvy(s,i,scramble(++seed));
            for(V site:{V(8.47f,3.45f,-17.08f),V(15.88f,4.28f,-16.76f),
                        V(12.93f,3.97f,-5.77f),V(9.54f,3.75f,7.85f),V(15.91f,4.62f,7.37f)})
                {float h=site.y*(.92f+.15f*rnd(seed));gardenYew(s*site.x,site.z,h,scramble(seed));}
            const V cluster[]={{7.85f,0,-17.86f},{8.31f,0,-15.86f},{7.88f,0,-10.38f},
                             {7.68f,0,-5.42f},{7.88f,0,.57f},{15.9f,0,-16.11f},
                             {15.72f,0,1.03f},{9.17f,0,5.71f},{16.71f,0,5.84f}};
            constexpr int flowers[]={11,10,12,8,11,11,12,10,8};
            for(int j=0;j<9;j++){
                for(int k=0;k<6;k++){
                    float r=.246f+.245f*rnd(seed);
                    V a=cluster[j]+disk(k*2.4f)*(.32f*sqrtf(float(k)));
                    gardenSprig(gardenPoint(s*a.x,a.z,.083f),r,k==2?14:flowers[j],scramble(seed));
                }
            }
            // Stray small flowers survive at the edges of the shortcut.
            for(int j=0;j<18;j++){
                float x=7.35f+9.71f*rnd(seed);
                float z=arrival::shortcut(x)+(j%2?1:-1)*(.78f+.42f*rnd(seed));
                float r=.108f+.094f*rnd(seed);
                gardenSprig(gardenPoint(s*x,z,.072f),r,j%3?14:11,scramble(seed));
            }
        }
    }
