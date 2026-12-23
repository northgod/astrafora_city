#pragma once
// Looking up from the instrument makers' street, the waterfront is on
// the right. The delivery door opens onto that side of the common shop.
namespace chronos {
inline const V axis=unit(flat(S::chronos-S::workshop)),across=rightOf(-axis),datum=flat(S::chronos);
inline V vec(V p){return across*p.x+up(p.y)+axis*p.z;}
inline V world(V p){return datum+vec(p);}
inline V local(V p){V d=p-datum;return {dot(d,across),p.y,dot(d,axis)};}
constexpr float level=10.44f,entry=10,back=24,passage=9.6f,delivery=20;
inline const V notices(-4.81f,0,-9.68f);
constexpr float stepStart=4,run=.407f;
constexpr int risers=9;
inline float grade(float x,float z){return terrain.floor(world({x,0,z}));}
inline float floorY(V p){
    float g=grade(p.x,p.z);
    // Pass through the mid-point of each tread, without a 16 cm camera jump.
    float t=p.x>=7.44f?sat((p.z+4)/11.66f):sat(((p.z-stepStart)/run+.5f)/risers);
    return g+(level-g)*t;
}
inline V foot(float x,float z){return {x,floorY({x,0,z}),z};}
inline float edge(float s,float t){
    return (s<0?3.31f:2.94f)+.57f*sinf(t*8+s*.9f)+2.43f*powf(fabsf(2*t-1),10);
}
inline float walkingY(V p){
    float t=(p.z+21)/24;
    float grass=t>0&&t<1&&(p.x<7.44f||p.z< -4)?.071f*smooth(-.17f,.17f,fabsf(p.x)-edge(copysignf(1.f,p.x),t))
                  *smooth(0,.02f,t)*smooth(1,.98f,t):0;
    return floorY(p)+grass;
}
inline bool inside(V p){
    float x=p.x,z=p.z,a=fabsf(x);
    if(x>8.04f&&x<11.1f&&z> -6.5f&&z<entry)return true;
    if(x>6.95f&&z> -4.52f&&z<8&&x<=8.04f)return false;
    if(z<stepStart){
        if(z< -52)return false;
        if(z< -22.1f)return a<3.1f;
        if(a>9.6f)return false;
        if(x< -2.13f&&x> -6.82f&&z> -12.63f&&z< -8.57f)return false;
        if(sq(p-V(3.92f,0,-8.64f))<1.73f)return false;
        if(x>3.74f&&x<7.87f&&z> -11.38f&&z< -8.38f)return false;
        if(a>3.74f&&z> -4.74f)return false; // flowers round the stair and tree wells
        if(a>4.07f&&z< -14.44f)return false;
        if(a>7.32f&&z> -13.04f&&z< -7.16f)return false;
        return a<3.28f||z<2.94f;
    }
    if(z<entry-.6f){
        if(z>8.88f&&a>1.57f&&a<4.18f)return false;
        return z>8.06f?x> -3.28f&&x<11.16f:a<3.28f;
    }
    if(z>=back-.72f)return false;
    if(x>7.44f)return fabsf(x-passage)<1.56f||(x<passage&&fabsf(z-delivery)<1.24f);
    if(z<entry+.96f)return a<1.57f;
    if(z<12.13f&&a>1.51f&&a<2.52f)return false;
    if(x>5.83f&&fabsf(z-delivery)<1.24f)return true;
    if(a>5.83f||z>22.44f)return false;
    if(fabsf(a-3.31f)<2.19f&&fabsf(z-16.11f)<1.18f)return false;
    if(a>2.36f&&z>21.35f)return false;
    return true;
}
inline V glide(V eye,V delta){
    V p=local(eye),d(dot(delta,across),0,dot(delta,axis));
    int count=std::max(1,int(ceilf(len(d)/.065f)));
    d=d/float(count);
    for(int i=0;i<count;i++){
        if(inside(p+d))p+=d;
        else{
            if(inside(p+side(d.x)))p.x+=d.x;
            if(inside(p+along(d.z)))p.z+=d.z;
        }
    }
    return world(flat(p)+up(walkingY(p)+1.6f));
}
template<class Block> struct Works {
    Block& m;
    const Paint ash=loom::encode(loom::Limestone,rgb(0xedd9b4)),plaster=loom::encode(loom::Lime,rgb(0xffefca)),
        timber=loom::encode(loom::Walnut,rgb(0x623b27)),honey=loom::encode(loom::Oak,rgb(0xb47b4a)),
        board=loom::encode(loom::Boards,rgb(0xae814e)),roof=loom::encode(loom::TileRoof,rgb(0x5c8751)),
        deep{0x164735,Wood},brass{0xca8b39,Gilt},bronze{0x74452f,Metal},blue{0x2e7450,Fabric};
    uint32_t seed=127456;
    float random(){return rnd(seed);}
    #include "college_joinery.hpp"
    #include "chronos_instruments.hpp"
    void peak(V base,float h,float r){
        cone(base,.18f,r*1.08f,r*1.07f,timber);
        cone(base+up(.17f),.26f*h,1.09f*r,.71f*r,roof);
        cone(base+up(h*.26f+.16f),.74f*h,r*.72f,.047f,roof);
        cone(base+up(h),1.04f,.081f,.018f,brass);
        m.globe(world(base+up(h+.48f)),V(.151f),gold,8,5);
        for(int i=0;i<8;i++){
            // The octagonal masonry is aligned to the city mesh.
            V d{dot(disk(tau*i/8),across)*r,0,dot(disk(tau*i/8),axis)*r};
            line(base+up(.22f)+d*1.091f,base+up(.26f*h+.17f)+d*.737f,.072f,deep);
            line(base+up(.26f*h+.17f)+d*.737f,base+up(h+.17f),.063f,deep);
        }
    }
    // A timber gable with a deep verge and a real return into the roof.
    void gable(V o,V u,float r,float h,float d,bool dormer=true){
        V out=cross(up(),u),rear=-out*d;
        m.triangle(world(o-u*r),world(o+u*r),world(o+up(h)),plaster);
        m.triangle(world(o-u*r+rear),world(o+u*r+rear),world(o+rear+up(h)),ash);
        line(o-u*r,o+u*r,.24f,timber);
        line(o,o+up(h),.17f,honey);
        for(float s:{-1.f,1.f}){
            V a=o+u*((r+.27f)*s)-up(.18f)+out*.34f,b=o+up(h+.19f)+out*.34f;
            face(a,b,b+rear-out*.54f,a+rear-out*.54f,roof);
            line(a,b,.236f,timber);
            line(a+up(.112f)+out*.137f,b+up(.112f)+out*.137f,.052f,gold);
            line(o+u*(r*.54f*s),o+u*(r*.54f*s)+up(h*.47f),.14f,timber);
            if(dormer)line(o,o+u*(r*.55f*s)+up(h*.43f),.137f,timber);
        }
        cone(o+up(h)+out*.29f,.92f,.1f,.017f,gold);
        if(dormer)m.lancet(world(o+up(.072f)+out*.17f),vec(out),r*.61f,h*.59f);
    }
    void roofline(V o,V u,float length,float width,float rise){
        V out=cross(up(),u),x=u*(length*.5f+.42f),ridge=o+up(rise);
        for(float s:{-1.f,1.f}){
            V a=o+out*((width*.5f+.63f)*s);
            // The projecting gable interrupts both the slates and the gutter.
            float opening=s>0&&length>40?3.11f:0;
            if(opening>0){
                V b=mix(a,ridge,.108f),r=u*opening;
                face(b-x,b+x,ridge+x,ridge-x,roof);
                face(a-x,a-r,b-r,b-x,roof);
                face(a+r,a+x,b+x,b+r,roof);
            }else face(a-x,a+x,ridge+x,ridge-x,roof);
            for(float k:{-1.f,1.f}){
                V from=a+u*(opening*k),to=a+x*k;
                line(from,to,.28f,timber);
                line(from+up(.153f),to+up(.153f),.072f,brass);
            }
            m.triangle(world(o+x*s-out*(width*.5f)),world(o+x*s+out*(width*.5f)),world(ridge+x*s),plaster);
            for(float t:{-1.f,1.f})line(o+x*s+out*(width*.5f*t),ridge+x*s,.26f,timber);
        }
        line(ridge-x,ridge+x,.22f,deep);
        for(float t=-length/2;t<length/2;t+=2.1f)cone(ridge+u*t,.43f,.087f,.022f,brass,5);
    }
    void balcony(V p,V u,float w){
        V d=cross(up(),u);
        auto beam=[&](V p,float span,float h,float depth,Paint c){
            m.box(world(p),vec(u)*(.5f*span),up(h*.5f),vec(d)*(.5f*depth),c);
        };
        beam(p+d*.51f,w,.2f,.98f,timber);
        beam(p+up(.81f)+d*.938f,w,.098f,.11f,honey);
        for(int i=-4;i<=4;i++){
            V b=p+d*.938f+u*(w*.115f*i);
            line(b,b+up(.81f),.071f,bronze);
            if(i%3==0)line(b,p+u*(w*.115f*i)-up(.67f),.14f,timber);
        }
        beam(p+up(.687f)+d*1.04f,.83f*w,.32f,.33f,deep);
        for(int i=-2;i<=2;i++){
            V a=p+up(.982f)+d*1.06f+u*(w*.161f*i);
            m.leaves(world(a),V(.43f,.33f,.424f),30,3);
            if(i==1||i==-2)m.vines(world(a),1.08f,2);
        }
    }
    // Glaziers' and engravers' lodgings above the shaded walks.
    void wing(float s){
        V u=along(-s),out=side(-s);
        V o(15.42f*s,level,-5.3f);
        box(o-out*6.09f+up(2.19f),5.24f,12.28f,30.62f,ash);
        box(o-out*1.79f+up(7.07f),3.74f,5.31f,30.62f,plaster);
        roofline(o-out*4.33f+up(9.69f),u,30.63f,8.91f,5.43f);
        for(int i=-3;i<=3;i++){
            V a=o+u*(5.1f*i);
            box(a+up(.04f),.67f,6.78f,.75f,ash);
            for(float y:{.04f,2.67f,4.46f,9.63f})box(a+up(y),1,.28f,1.012f,trim);
            line(a+up(4.49f)+out*.154f,a+up(9.68f)+out*.154f,.21f,timber);
            if(i%3==0)m.pennant(world(a+out*.73f+up(8.94f)),vec(out),1.34f,3.23f,blue,2);
            if(i==3)continue;
            V c=a+u*2.55f;
            arch(c+up(2.73f),u,2.21f,1.52f,1.79f,.61f,ash);
            m.lancet(world(c-out*3.33f+up(.38f)),vec(out),2.11f,3.38f);
            m.lancet(world(c+up(5.45f)+out*.08f),vec(out),2.32f,3.47f);
            m.lancet(world(c-out*8.74f+up(5.45f)),-vec(out),1.97f,3.34f);
            if(i%2==0){
                balcony(c+up(5.32f),u,3.19f);
                gable(c+up(9.7f),u,1.53f,2.62f,3.11f);
            }
            for(float sign:{-1.f,1.f})
                line(c+u*(2.52f*sign)+out*.12f+up(7.94f),c+u*(1.07f*sign)+out*.12f+up(9.61f),.16f,timber);
            m.vines(world(a+up(9.45f)+out*.51f),2.83f,4);
        }
        for(float y:{4.63f,9.41f})line(o-u*15.31f+up(y)+out*.12f,o+u*15.31f+up(y)+out*.12f,.33f,timber);
        for(float z:{-20.68f,10.06f})for(float y:{.13f,5.47f})
            m.lancet(world({19.61f*s,level+y,z}),axis*(z<0?-1.f:1.f),2.52f,3.54f);
    }
    void moonWindow(){
        V o(0,level,entry);
        // A leaded lancet, not a rectangular picture on the facade. The
        // two centres of the arch follow the same curve as the masonry.
        V sill=o+V(0,5.14f,-.57f),spring=sill+up(4.09f);
        Paint jewel(0x209678,LeadLight);
        if(m.staticExport)jewel=Paint(0x398475,Glass);
        auto band=[&](V a,V b,float r,float w){
            face(a-side(r),a+side(r),b+side(w),b-side(w),jewel);
            for(float s:{-1.f,1.f}){
                V lo=a+side(r*s),hi=b+side(w*s);
                line(lo,hi,.17f,bronze);
                line(lo+side(.167f*s),hi+side(.167f*s),.18f,trim);
                line(lo-along(.091f),hi-along(.091f),.055f,gold);
                line(lo+side(.41f*s),hi+side(.41f*s),.126f,timber);
            }
        };
        band(sill,spring,2.18f,2.18f);
        for(int i=0;i<14;i++){
            float t=i/14.f,k=(i+1)/14.f;
            band(spring+up(3.24f*t),spring+up(3.24f*k),2.18f*(1-t*t),2.18f*(1-k*k));
        }
        V c=sill+up(3.33f)-along(.052f);
        for(float r:{1.68f,1.775f})ring(c,side(r),up(r),.056f,r<1.7f?bronze:gold,56);
        for(int i=0;i<24;i++){
            float t=tau*i/24;
            V u=side(cosf(t))+up(sinf(t));
            line(c+u*1.687f,c+u*(i%3?1.792f:1.981f),i%3?.034f:.059f,gold);
            if(i%3==0)m.globe(world(c+u*1.962f),V(.074f),brass,7,4);
        }
        // The black enamel silhouette and gilded crescent are physical inlays,
        // so the cat is visible in the static mesh as well as in the viewer.
        V cat=c-along(.133f);
        Paint black(0x0c0a19,Plain);
        auto shape=[&](float x,float y,float w,float h,float z,Paint paint){
            V p=cat+V(x,y,z);
            for(int i=0;i<28;i++){
                auto at=[&](int j){return world(p+V(w*cosf(tau*j/28),h*sinf(tau*j/28),0));};
                m.triangle(world(p),at(i),at(i+1),paint);
            }
        };
        auto curve=[&](int i,float r,float y){
            float x=(i-16)*.083f;
            return cat+V(x,y-sqrtf(fmaxf(0,r*r-x*x)),.018f);
        };
        for(int i=0;i<32;i++)face(curve(i,1.355f,.025f),curve(i+1,1.355f,.025f),
                                     curve(i+1,1.515f,.488f),curve(i,1.515f,.488f),gold);
        shape(0,-.54f,.39f,.656f,0,black);
        shape(.24f,-.766f,.343f,.393f,-.012f,black);
        shape(0,.275f,.431f,.407f,-.022f,black);
        for(float s:{-1.f,1.f}){
            auto at=[&](float x,float y){return world(cat+V(x*s,y,-.031f));};
            m.triangle(at(.048f,.58f),at(.46f,.99f),at(.368f,.268f),black);
            shape(.165f*s,.265f,.051f,.064f,-.048f,lampGlass);
        }
        V last=cat+V(.44f,-.955f,-.013f);
        for(int i=1;i<=23;i++){
            float t=i/23.f;
            V a=cat+V(.44f+.481f*sinf(t*2.54f)-.121f*sinf(6.27f*t),-.955f+1.31f*t-.137f*sinf(t*6.28f),-.013f);
            line(last,a,.132f-.055f*t,black);
            last=a;
        }
        for(float s:{-1.f,1.f}){
            // Set the plinth back to leave a continuous landing to the ramp.
            V b=o+V(3.09f*s,0,-.11f);
            box(b+up(5.57f),.94f,11.18f,1.18f,ash);
            for(float y:{.24f,3.06f,4.87f,10.71f,11.11f})box(b+up(y),1.16f,.21f,1.34f,trim);
            peak(b+up(11.16f),3.84f,.93f);
            m.vines(world(b+up(10.77f)-along(.7f)),2.86f,5);
            m.pennant(world(b+up(8.14f)-along(1.04f)),-axis,1.47f,3.57f,blue,2);
            light(b+up(2.85f)-along(1.09f),.67f,.288f);
            line(b+up(3.76f),b+V(0,3.76f,-1.14f),.074f,iron);
        }
        // Small compass rose at the crown, picked out in the same brass as
        // the demonstration model. Its eight spokes are fixed, not clock hands.
        V rose=o+V(0,14.44f,-.73f);
        m.rod(world(rose+along(.23f)),world(rose),1.08f,deep,32);
        ring(rose,side(1.06f),up(1.06f),.091f,brass,32);
        ring(rose,side(.84f),up(.84f),.041f,gold,32);
        for(int i=0;i<8;i++){
            float t=i*pi*.25f;
            V u(cosf(t),sinf(t),0),v(-u.y,u.x,0);
            V a=rose-along(.053f),b=a+u*(i%2?.581f:.902f);
            m.triangle(world(a+v*.167f),world(a-v*.167f),world(b),gold);
            m.globe(world(a+u*.961f),V(.066f),gold);
        }
        for(float s:{-1.f,1.f}){
            V p=rose+side(s*1.19f);
            line(p+up(.09f),p+V(s*1.51f,-1.24f,0),.16f,timber);
            line(p-up(.73f),p+V(.63f*s,-1.39f,0),.104f,honey);
            m.vines(world(o+V(3.41f*s,4.32f,-.76f)),4.1f,6);
        }
        for(float y:{4.53f,4.95f,5.1f})box(o+up(y)-along(.61f),5.71f,.142f,.51f,y>5?trim:brass);
        box(o+V(0,4.74f,-.66f),5.46f,.423f,.33f,deep);
        for(int i=-3;i<=3;i++)m.globe(world(o+V(.54f*i,4.74f,-.859f)),V(.077f,.126f,.046f),gold,6,4);
    }
    void facade(){
        V o(0,level,entry);
        // The common threshold and cart passage remain open from the yard.
        arch(o+up(2.55f),side(),2.06f,1.84f,2.19f,.73f,ash);
        for(float s:{-1.f,1.f}){
            box(o+V(s*4.58f,2.36f,0),5.04f,4.72f,.78f,ash);
            V jamb=o+V(s*2.143f,0,-.47f);
            cone(jamb,2.57f,.178f,.144f,pale);
            for(float y:{.03f,2.32f})cone(jamb+up(y),.23f,.274f,.239f,trim);
            V leaf=o+V(s*2.024f,1.25f,1.32f);
            box(leaf,.16f,2.52f,2.02f,timber);
            for(int i=-3;i<=3;i++)box(leaf+V(-s*.091f,0,.264f*i),.044f,2.18f,.235f,honey);
            for(float y:{-.83f,.83f})box(leaf+V(-s*.132f,y,0),.07f,.114f,1.798f,bronze);
            m.globe(world(leaf+V(-s*.215f,-.26f,.78f)),V(.087f),brass);
            float w=s>0?12.31f:16.9f;
            box(o+V(s*(24-w*.5f),.214f,7.03f),w,9.22f,14.06f,ash);
        }
        arch(o+V(passage,2.73f,0),side(),2.09f,1.53f,2.07f,.72f,ash);
        box(o+V(0,7.94f,7.04f),48,6.32f,14.08f,plaster);
        box(o+V(0,8.946f,-.18f),7.12f,8.428f,.578f,ash);
        gable(o+V(0,13.16f,-.47f),side(),3.57f,4.39f,9.87f,false);
        roofline(o+up(11.11f)+along(7),side(),48,14.21f,5.92f);
        moonWindow();
        for(float s:{-1.f,1.f}){
            for(float y:{4.83f,10.71f})box(o+V(13.83f*s,y,-.129f),20.44f,.277f,.471f,timber);
            for(int i=0;i<5;i++){
                float x=s*(5.29f+4.096f*i);
                V a=o+side(x);
                if(i!=1||s<0)m.lancet(world(a-along(.447f)+up(.74f)),-axis,2.032f,3.23f);
                m.lancet(world(a+up(5.76f)-along(.126f)),-axis,2.22f,3.71f);
                m.lancet(world(a+up(5.76f)+along(14.16f)),axis,1.86f,3.18f);
                V post=a+side(1.88f*s)-along(.189f);
                box(post+up(7.96f),.211f,6.21f,.264f,timber);
                for(float k:{-1.f,1.f})line(post+up(9.3f),post+up(10.78f)+side(1.37f*k),.186f,timber);
                if(i%2==0){
                    balcony(a+up(5.62f),side(),2.86f);
                    gable(a+up(11.1f)+along(1.22f),side(),1.53f,2.86f,3.97f);
                }else{
                    V b=a+V(0,11.09f,3.91f);
                    box(b+up(2.92f),1.05f,6.04f,1.35f,ash);
                    box(b+up(5.71f),1.33f,.23f,1.57f,trim);
                }
                if(i==1||i==3)m.pennant(world(post+V(0,10.07f,-.48f)),-axis,1.56f,4.18f,blue,2);
                m.vines(world(a+V(1.53f*s,10.54f,-.48f)),3.86f,5);
                m.vines(world(a+V(-1.46f*s,4.65f,-.58f)),2.95f,4);
            }
        }
        V watch(16.26f,level,15.06f);
        cone(watch,16.81f,2.39f,2.39f,ash,10);
        for(float y:{13.14f,16.47f})cone(watch+up(y),.39f,2.53f,2.73f,trim,10);
        cone(watch+up(16.82f),3.52f,2.76f,2.76f,plaster,10);
        for(int i=0;i<10;i++){
            V d=disk(tau*(i+.5f)/10);
            m.lancet(world(watch+up(17.26f))+d*2.66f,d,1.02f,2.42f);
        }
        peak(watch+up(20.31f),6.72f,3.07f);
        for(float s:{-1.f,1.f})wing(s);
    }
    void paving(){
        // Nine shallow risers and an independent 4.2 m wide cart ramp.
        for(int i=0;i<risers;i++){
            float z=stepStart+run*i;
            float h=level-(risers-i-1)*.16f;
            box({0,h-1,z+run*.5f},7.46f,2,run,ash);
            box({0,h-.042f,z},7.47f,.08f,.088f,trim);
        }
        for(float s:{-1.f,1.f}){
            V a(3.65f*s,9,4);
            for(int i=0;i<risers;i++)
                box(a+V(0,-.298f+i*.16f,run*(i+.5f)),.385f,1.64f,run,ash);
            line(a+up(.571f),a+V(0,1.94f,3.67f),.43f,trim);
            box(a+up(.125f),.52f,1.5f,.54f,trim);
            m.globe(world(a+up(1.038f)),V(.223f),pale);
            for(int i=0;i<4;i++)flowers(s*(5.04f+i*.509f),3.42f+.41f*sinf(2.18f*i),.716f);
            for(float z:{4.64f,6.36f}){
                V p(4.62f*s,grade(4.62f*s,z),z);
                cone(p,.732f,.312f,.462f,deep,10);
                cone(p+up(.634f),.134f,.487f,.474f,brass,10);
                m.leaves(world(p+up(.987f)),V(.54f,.45f,.54f),99,3);
            }
        }
        for(int i=0;i<20;i++){
            float z=i*.583f-4;
            V a=foot(7.49f,z),b=foot(11.71f,z),c=foot(11.71f,z+.583f),d=foot(7.49f,z+.583f);
            face(a,b,c,d,ash);
            face(a,d,d-up(4),a-up(4),stone);
            face(b,c,c-up(4),b-up(4),stone);
            for(auto pair:{std::pair{a,d},std::pair{b,c}}){
                line(pair.first,pair.second,.18f,trim);
                line(pair.first+up(.84f),pair.second+up(.84f),.103f,honey);
                if(i%4==0)line(pair.first,pair.first+up(.86f),.095f,bronze);
            }
        }
        box({2.09f,level-2,8.83f},19.32f,4,2.34f,ash);
        box({passage,level-2,17},4.18f,4,14,ash);
        // The ramp ends on a raised landing, not a second road. Keep the
        // view over the roofs but protect the drop behind the loading area.
        V rail(passage,level,back-.19f);
        box(rail+up(.318f),4.19f,.636f,.36f,ash);
        box(rail+up(.68f),4.22f,.105f,.431f,trim);
        box(rail+up(1.181f),4.22f,.109f,.14f,honey);
        for(int i=-9;i<=9;i++){
            V post=rail+side(.223f*i);
            line(post+up(.722f),post+up(1.166f),.042f,bronze);
        }
        for(float z:{12.1f,16.98f,21.87f}){
            arch({passage,level+2.81f,z},side(),2.09f,1.51f,1.98f,.32f,ash);
            for(float s:{-1.f,1.f})box({passage+2.057f*s,level+1.41f,z},.34f,2.82f,.44f,trim);
        }
    }
    void grass(float s){
        auto at=[&](int i,int j){
            float t=j/36.f,z=24*t-21,inner=edge(s,t);
            float r=s<0?14.57f:7.31f;
            float x=s*(inner+(r-inner)*i/14.f);
            return V(x,grade(x,z)+.071f,z);
        };
        for(int i=0;i<14;i++)for(int j=0;j<36;j++){
            V a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
            face(a,b,c,d,loom::encode(loom::Clover,rgb(0x89ab49)));
            auto border=[&](V lo,V hi){
                face(lo,hi,hi-up(.31f),lo-up(.31f),stone);
                line(lo,hi,.117f,trim);
            };
            if(!i)border(a,d);
            if(i==13)border(b,c);
            if(!j)border(a,b);
            if(j==35)border(d,c);
        }
        for(float z:{-18.21f,-1.1f}){
            float x=(z< -5?7.06f:s>0?5.57f:6.65f)*s;
            m.treeAt(world(foot(x,z)),z< -5?10.51f:s>0?5.82f:7.57f);
            for(int i=0;i<4;i++)flowers(s*5.46f,z+(i-1.5f)*1.17f,.801f);
        }
        for(int i=0;i<7;i++){
            float z=-18+i*3.25f;
            float x=s*13.24f;
            flowers(x,z,1.31f);
            if(i%3==1)m.lantern(world(foot(x,z)),3.46f);
        }
    }
    void workshop(){
        box({0,level-1.94f,17},15.03f,3.88f,14,board);
        box({7.1f,level+2.4f,14.19f},.82f,4.8f,8.38f,ash);
        box({7.1f,level+2.4f,22.81f},.82f,4.8f,2.38f,ash);
        arch({7.1f,level+2.42f,delivery},along(),1.62f,1.31f,2.36f,.82f,ash);
        for(int i=-1;i<=1;i++){
            float x=4.67f*i;
            box({x,level+.45f,back},4.67f,.90f,.55f,ash);
            window(x,back,.9f,3.01f,1.81f,1.51f,4.81f);
            V a(x,level+3.21f,16.12f);
            light(a,1.34f,.291f);
        }
        for(float s:{-1.f,1.f}){
            for(int i=-1;i<=1;i++)box({4.67f*i+s*2.076f,level+2.83f,back},.53f,3.86f,.54f,ash);
            table(s);
            for(int i=0;i<6;i++){
                float z=11.04f+i*2.447f;
                V a(6.68f*s,level,z);
                if(s<0||fabsf(z-delivery)>1.69f){
                    box(a+up(2.24f),.231f,4.48f,.274f,timber);
                    line(a+up(2.68f),a+up(4.56f)-side(1.68f*s),.221f,honey);
                }
                if(s<0)box(a+up(4.61f)-side(6.68f*s),13.48f,.347f,.311f,timber);
            }
            box({s*3.91f,level+4.71f,17},.18f,.243f,13.98f,honey);
        }
        box({0,level+4.876f,17},13.69f,.22f,13.98f,board);
        // A tool rail in reach of the right bench, out of the cart lane.
        for(float y:{1.15f,2.91f})box({6.64f,level+y,14.25f},.12f,.12f,6.38f,timber);
        for(int i=-2;i<=2;i++){
            V a(6.52f,level+2.46f,14.25f+i*1.14f);
            line(a+up(.41f),a+up(.21f),.038f,bronze);
            float r=i==0?.414f:i%2?.223f:.328f;
            V p=a-up(r-.21f);
            ring(p,up(r),along(r),.034f,i%2?bronze:brass,28);
            for(int j=0;j<6;j++)line(p,p+V(0,cosf(j*pi/3),sinf(j*pi/3))*r,.022f,honey);
            m.globe(world(p),V(.094f),gold,7,4);
        }
        for(int i=0;i<3;i++){
            V a(-6.49f,level,12.64f+4.24f*i);
            box(a+up(.56f),.62f,1.11f,3.94f,deep);
            for(int j=0;j<4;j++){
                V b=a+up(1.15f+.712f*j);
                box(b,.64f,.083f,3.96f,honey);
                for(int k=-3;k<=3;k++){
                    V c=b+along(.516f*k)+up(.046f);
                    if((k+i+j)%3){
                        float h=.176f+.33f*random();
                        box(c+up(h*.5f),.45f,h,.455f,j%2?honey:timber);
                        box(c+V(.231f,h*.55f,0),.022f,.079f,.171f,brass);
                    }else spool(c,.7f+random(),j%2?deep:brass);
                }
            }
        }
    }
    void build(){
        size_t first=m.tris.size();
        auto resume=m.seed;m.seed=172609;
        facade();paving();workshop();
        for(float s:{-1.f,1.f})grass(s);
        exhibition();
        m.seed=resume;
        printf("CHRONOS moon court %zu triangles\n",m.tris.size()-first);
    }
};
}
