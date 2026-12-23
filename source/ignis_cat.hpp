#pragma once
// In city::ignis. A single held pose on the cap of pier 16. Shape curves
// are in metres, relative to the stone, with +z towards the gaze.
struct Observer {
    Mesh &m;
    V f=unit(-rail+down*.37f),x=rightOf(f);
    V base=post;
    V pt(V p)const{return base+x*p.x+up(p.y)+f*p.z;}
    Paint coal{0x13131d,ShortFur},fur{0x202334,ShortFur},soft{0x302f40,ShortFur},edge{0x524858},
        ear{0x674a50},ink{0x020105},brass{0xe29032,Gilt},sun{0xffc647},
        rim{0x915325,Metal};
    void line(V a,V b,float r,Paint paint,float r2=-1){
        m.rod(pt(a),pt(b),r,paint,5,r2);
    }
    void ball(V c,V radius,Paint paint,int n=9){
        auto point=[&](float a,float b){return pt(c+radius*(disk(a)*cosf(b)+up(sinf(b))));};
        int h=n/2+1;
        for(int i=0;i<n;i++)for(int j=0;j<h;j++){
            float a=tau*i/n,b=pi*(float(j)/h-.5f),u=a+tau/n,v=b+pi/h;
            V p=point(a,b),q=point(u,b),r=point(u,v),s=point(a,v);
            if(j>0)m.triangle(p,q,r,paint);
            if(j+1<h)m.triangle(p,r,s,paint);
        }
    }
    // Each section is (x radius, elevation, fore/aft radius, centre z).
    struct Ring{float rx,y,rz,z;};
    void loft(std::initializer_list<Ring> profile,float dx,Paint paint,int n){
        auto point=[&](Ring r,int i){
            float a=tau*i/n;
            return pt({dx+cosf(a)*r.rx,r.y,r.z+sinf(a)*r.rz});
        };
        auto first=profile.begin();
        for(auto r=first+1;r!=profile.end();r++)for(int i=0;i<n;i++)
            m.quad(point(r[-1],i),point(r[-1],i+1),point(*r,i+1),point(*r,i),paint);
    }
    void body(){
        loft({{.001f,.016f,.001f,-.07f},{.066f,.031f,.092f,-.068f},
              {.086f,.09f,.134f,-.065f},{.082f,.147f,.133f,-.057f},
              {.074f,.194f,.115f,-.029f},{.068f,.232f,.088f,.006f},
              {.063f,.264f,.071f,.026f},{.054f,.3f,.055f,.047f},
              {.042f,.343f,.043f,.053f},{.001f,.354f,.001f,.053f}},0,fur,18);
        for(float s:{-1.f,1.f}){
            ball({s*.067f,.084f,-.086f},{.046f,.081f,.091f},fur,12);
            ball({s*.073f,.019f,-.029f},{.032f,.019f,.068f},coal);
            loft({{.019f,.013f,.017f,.063f},{.016f,.042f,.016f,.062f},
                  {.017f,.108f,.021f,.054f},{.023f,.161f,.031f,.036f},
                  {.033f,.212f,.047f,.018f},{.016f,.242f,.022f,.017f}},s*.032f,fur,9);
            ball({s*.032f,.014f,.073f},{.024f,.015f,.034f},fur);
            for(int i=-1;i<=1;i++)ball({s*.032f+i*.012f,.011f,.094f},{.009f,.011f,.014f},soft,7);
        }
        // Two joined cubic segments form the tail lying on the cap.
        V curve[]={{0,.065f,-.134f},{.043f,.002f,-.286f},{.194f,.021f,-.194f},
            {.188f,.02f,-.05f},{.182f,.019f,.094f},{.113f,.014f,.12f},{.132f,.023f,.186f}};
        V a=curve[0];
        for(int j:{0,3})for(int i=1;i<=16;i++){
            float t=i/16.f,u=1-t;
            V b=curve[j]*(u*u*u)+curve[j+1]*(3*u*u*t)+curve[j+2]*(3*t*t*u)+curve[j+3]*(t*t*t);
            float r=.0205f-.011f*(j?smooth(.15f,1,t):0);
            line(a,b,r,fur);a=b;
        }
        ball(a,.0096f,fur);
        for(float y:{.287f,.31f})loft({{.061f,y,.061f,.044f},{.061f,y+.002f,.061f,.044f}},0,brass,24);
        loft({{.0608f,.287f,.0608f,.044f},{.0608f,.31f,.0608f,.044f}},0,coal,24);
        for(int j=-4;j<=4;j++){
            auto c=[&](float a,float y){return V(.062f*sinf(a),y,.044f+.062f*cosf(a));};
            for(float s:{-1.f,1.f})line(c(.299f*j,.305f),c(.299f*j+s*.135f,.295f),.00122f,brass);
        }
        line({0,.298f,.105f},{0,.274f,.119f},.0028f,brass);
        V bell(0,.256f,.12f);
        ball(bell,.019f,brass,14);
        ball(bell,{.0198f,.0018f,.0198f},rim,14);
        ball(bell+along(.0187f),{.0079f,.0049f,.0013f},sun);
        ball(bell+along(.0201f),{.003f,.0038f,.001f},ink);
        line(bell+V(0,-.005f,.0185f),bell+V(0,-.016f,.011f),.00112f,coal);
    }
    void eye(float s){
        // Each eyelid converges to a point. The gold is a convex lens with
        // a cooler edge, and the slit is on its front surface.
        ball({s*.028f,.374f,.114f},{.023f,.019f,.0178f},fur,14);
        auto iris=[&](float u,float v,float extra=0){
            float factor=fmaxf(0,1-u*u);
            return V(s*(.0299f+u*.0169f),.375f+.0064f*u+v*.0106f*powf(factor,.684f),
                     .1309f-.0069f*u+.0049f*factor*(1-v*v)+extra);
        };
        for(int i=0;i<12;i++){
            float a=i/6.f-1,b=(i+1)/6.f-1;
            for(int j=0;j<6;j++){
                float p=j/3.f-1,q=(j+1)/3.f-1;
                m.quad(pt(iris(a,p)),pt(iris(b,p)),pt(iris(b,q)),pt(iris(a,q)),
                    sun*(.96f-.37f*p-.055f*a));
            }
            for(float k:{1.f,-1.f})line(iris(a,k),iris(b,k),k>0?.00184f:.00093f,ink);
        }
        ball({s*.0291f,.376f,.1359f},{.00344f,.0099f,.00171f},ink,12);
        ball({s*.0291f-.0036f,.3802f,.137f},.00186f,Paint(V(3.7f,3.6f,3.44f)),8);
        ball({s*.0291f+.0024f,.379f,.137f},.00093f,Paint(V(1.93f)),6);
    }
    void head(){
        loft({{.001f,.312f,.001f,.089f},{.026f,.32f,.035f,.083f},
              {.051f,.337f,.051f,.076f},{.067f,.36f,.061f,.069f},
              {.07f,.381f,.064f,.065f},{.066f,.398f,.062f,.063f},
              {.055f,.416f,.054f,.062f},{.036f,.427f,.039f,.062f},
              {.016f,.432f,.016f,.062f},{.001f,.433f,.001f,.062f}},0,fur,24);
        for(float s:{-1.f,1.f}){
            auto wedge=[&](V a,V b,V c,Paint p){m.triangle(pt(a),pt(b),pt(c),p);};
            V a(s*.017f,.416f,.095f),b(s*.063f,.389f,.081f),
              tip(s*.073f,.473f,.055f),heel(s*.052f,.386f,.021f),k(s*.074f,.438f,.074f);
            wedge(a,b,k,fur);wedge(a,k,tip,soft);wedge(heel,tip,k,coal);
            wedge(heel,b,k,coal);wedge(heel,a,tip,fur);wedge(heel,b,a,fur);
            V aa(s*.029f,.42f,.094f),bb(s*.061f,.403f,.085f),
              cc(s*.069f,.463f,.064f),dd(s*.068f,.436f,.079f);
            wedge(aa,bb,dd,ear*.58f);wedge(aa,cc,dd,ear);
            line(a,tip,.005f,fur,.001f);line(b,k,.005f,fur,.003f);line(k,tip,.003f,fur,.001f);
            for(int i=0;i<6;i++)
                line(mix(bb,aa,i*.136f),mix(dd,aa,i*.12f)-up(.012f),.0019f,soft,.0001f);
            for(int j=0;j<3;j++)
                line({s*.058f,.377f-j*.011f,.075f},{s*(.073f-j*.003f),.358f-j*.011f,.069f},.008f,fur,.0002f);
            eye(s);
            ball({s*.013f,.343f,.123f},{.019f,.014f,.018f},soft,12);
            for(int j=0;j<4;j++){
                V start(s*.023f,.346f-j*.0024f,.137f),prev=start;
                for(int i=1;i<=5;i++){
                    float t=i*.2f;
                    V w=start+V(s*(.082f-.004f*j)*t,(.021f-.009f*j)*t-.021f*t*t,.034f*t);
                    line(prev,w,.00058f-.000057f*i,edge*1.29f);prev=w;
                }
            }
        }
        ball({0,.356f,.124f},{.015f,.023f,.018f},fur);
        ball({0,.35f,.142f},{.01f,.0059f,.005f},Paint(0x452b36));
        for(float s:{1.f,-1.f})line({s*.009f,.352f,.146f},{0,.343f,.146f},.00183f,coal);
        line({0,.343f,.146f},{0,.337f,.141f},.00095f,ink);
    }
    void build(){
        size_t first=m.tris.size();
        body();head();
        m.hands.push_back({first,m.tris.size(),post,up(),0,1,0,observer});
    }
};
