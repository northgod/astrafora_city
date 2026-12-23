#pragma once
namespace city::visitors {
// Cross sections in fractions of fork length. The three designs use one
// joint convention but have different fins, skulls, spines and skin.
inline void shape(Mesh& m,int id){
    auto f=animals[id];
    bool huge=f.kind==Wels,tiny=f.kind==Stickle;
    V D=pools[f.site].d,L=rightOf(D);
    const float g[3][9]={
        {.017f,.061f,.073f,.065f,.048f,.033f,.021f,.011f,0},
        {.011f,.035f,.051f,.054f,.043f,.034f,.022f,.013f,0},
        {.078f,.104f,.098f,.078f,.056f,.035f,.024f,.013f,0}};
    const float v[3][9]={
        {.026f,.093f,.131f,.127f,.109f,.059f,.034f,.026f,0},
        {.017f,.069f,.096f,.111f,.084f,.064f,.047f,.034f,0},
        {.031f,.056f,.071f,.088f,.075f,.065f,.051f,.038f,0}};
    const float *w=g[f.kind],*h=v[f.kind];
    auto pt=[&](float u,float y,float z=0.f){return f.home+(D*u+up(y)+L*z)*f.size;};
    auto pigment=[](unsigned c){return Paint(c,RiverFlank);};
    auto belly=pigment(huge?0xc3b795:tiny?0xe0c5a0:0xe6e6ce);
    auto fin=pigment(huge?0x64614c:tiny?0x86987b:0x798f93);
    auto edge=pigment(huge?0x908469:tiny?0xd6c68f:0xbacdd3);
    auto line=pigment(huge?0x282929:0x3e535c);
    int hide=huge?WelsHide:tiny?StickleHide:BleakHide;
    int N=huge?22:8;
    for(int j=0;j<muscles;j++){
        size_t first=m.tris.size();
        auto ring=[&](int u,float a){return pt(joint[u],h[u]*cosf(a),w[u]*sinf(a));};
        if(j<7){
            for(int k=0;k<N;k++){
                float a=tau*k/N,b=tau*(k+1)/N;
                auto uv=[](int i,float theta){return loom::pack(joint[i],1-fabsf(1-theta/pi));};
                float l=uv(j,a),r=uv(j,b),s=uv(j+1,b),t=uv(j+1,a);
                m.triangle(ring(j,a),ring(j,b),ring(j+1,b),Paint(V(l,r,s),hide));
                m.triangle(ring(j,a),ring(j+1,b),ring(j+1,a),Paint(V(l,s,t),hide));
                if(!j)m.triangle(pt(huge?-.017f:0,0),ring(0,b),ring(0,a),Paint(V(loom::pack(0,.5f),r,l),hide));
                if(j==6)m.triangle(pt(joint[7],0),ring(7,a),ring(7,b),fin);
            }
        }
        for(int sign:{-1,1}){
            float s=float(sign);
            if(j==0){
                float y=huge?.017f:.027f;
                float iris=huge?.010f:tiny?.038f:.023f;
                V eye=pt(.094f,y,s*w[1]*.97f);
                V n=L*s;
                auto pupil=[&](float radius,V centre,Paint col){
                    int segments=huge?12:8;
                    for(int k=0;k<segments;k++){
                        auto p=[&](float a){return centre+(up(sinf(a))+D*cosf(a))*(iris*radius*f.size);};
                        m.triangle(centre,p(tau*k/segments),p(tau*(k+1)/segments),col);
                    }
                };
                float lift=f.size*iris*.12f;
                pupil(1.28f,eye,line);pupil(1.03f,eye+n*lift,pigment(tiny?0x69bfd7:0xd8b566));
                pupil(.69f,eye+n*(2*lift),pigment(0x111c1d));
                pupil(.178f,eye+(up()-D)*(2.6f*lift)+n*(3*lift),pigment(0xfff4cc));
                if(huge){
                    // Flat muzzle, two long maxillary and four chin barbels.
                    V lip=pt(-.004f,-.003f,s*.077f);
                    m.rod(pt(-.018f,-.003f),lip,.0046f*f.size,line,5);
                    m.rod(lip,pt(.058f,-.013f,s*.096f),.0034f*f.size,line,5);
                    for(int strand=0;strand<3;strand++){
                        V root=pt(.031f,strand?-.042f:-.006f,s*(strand?.018f*strand:.09f));
                        for(int k=1;k<=6;k++){
                            float t=k/6.f;
                            V p=strand?pt(.031f+.105f*t,-.042f-.058f*t,s*(.018f*strand+.042f*t)):
                                pt(.031f+.289f*t*t,-.006f+.018f*sinf(t*pi)-.042f*t,s*(.09f+.123f*t));
                            m.rod(root,p,f.size*(.0035f-.0026f*(t-1.f/6)),strand?belly:edge,4,
                                  f.size*(.0035f-.0026f*t));root=p;
                        }
                    }
                }
            }
            if(j==2){
                V a=pt(.194f,-.021f,s*w[j]),b=pt(.31f,-.089f,s*(huge?.145f:.078f));
                V c=pt(.376f,-.044f,s*(huge?.133f:.073f));
                m.triangle(a,b,c,fin);
                m.triangle(a,c,pt(.27f,-.005f,s*w[j]*.91f),edge);
            }
            if(tiny&&j>=1&&j<=5){
                V a=pt(joint[j]+.007f,.01f,s*(w[j]+.001f));
                V b=pt(joint[j]+.032f,.031f,s*w[j]);
                V c=pt(joint[j]+.035f,-.024f,s*w[j]);
                m.triangle(a,b,c,line);
            }
            if(j==7){
                V a=pt(.839f,s*h[7]),q=pt(.831f,0);
                V b=pt(huge?.946f:1.f,s*(huge?.069f:.125f));
                V c=pt(huge?.989f:.967f,s*(huge?.044f:.068f)),d=pt(huge?1.f:.92f,0);
                m.triangle(a,b,c,edge);m.triangle(a,c,q,fin);m.triangle(q,c,d,fin*.81f);
            }
        }
        if(tiny&&(j==2||j==3)){
            for(int k=0;k<(j==2?2:1);k++){
                float u=joint[j]+.025f+.079f*k;
                m.triangle(pt(u,h[j]*.83f),pt(u+.026f,h[j]*.89f),
                           pt(u+.022f,h[j]+.079f-.014f*k),edge);
            }
        }
        if(j==(huge?2:4)){
            float a=joint[j];
            m.triangle(pt(a,h[j]*.8f),pt(a+.07f,h[j]+(huge?.035f:.075f)),pt(joint[j+1],h[j+1]*.8f),fin);
        }
        if((huge&&j>=3&&j<=6)||(!huge&&j==5)){
            m.quad(pt(joint[j],-.74f*h[j]),pt(joint[j+1],-.72f*h[j+1]),
                   pt(joint[j+1],-h[j+1]-.032f),pt(joint[j],-h[j]-.032f),fin);
        }
        m.hands.push_back({first,m.tris.size(),f.home,up(),float(id),float(j),0,tag,false,
                           huge?7.2f:tiny?.25f:2.23f});
    }
}
inline void stock(Mesh& m){
    pools.clear();animals.clear();
    if(!riverbed::enabled||cut::bare)return;
    size_t first=m.tris.size();
    V load{};
    for(auto& month:riverbed::history)load=hi(load,month.fill);
    auto pool=[&](V candidate,V d,int gauge){
        // Project the proposed hiding place onto the real channel. The
        // fish needs space to turn even at maximum historical deposition.
        for(int step=0;step<=64;step++){
            float offset=step%2?float((step+1)/2):-float(step/2);
            V p=candidate+rightOf(d)*offset;
            float y;
            if(island.surface(p,y)<256)continue;
            p.y=y;
            float depth=2.48f,clearance=20;
            bool usable=true;
            for(int x=-3;x<=4&&usable;x++)for(int z=-3;z<=2;z++){
                V q=p+d*float(x)+rightOf(d)*float(z);
                float surface;
                if(island.surface(q,surface)<256||fabsf(y-surface)>.041f){usable=false;break;}
                if(gauge>=0){
                    riverbed::Lead lead;
                    if(!riverbed::survey(riverbed::local(q),lead)){usable=false;break;}
                    clearance=fminf(clearance,y-lead.level(load));
                    if(!x&&!z)depth=y-lead.datum;
                }
            }
            if(!usable||clearance<1.57f)continue;
            float rest=fminf(std::clamp(depth-.94f,1.1f,2.22f),clearance-.36f);
            printf("WELS refuge %zu offset %.1f water %.3f depth %.3f rest %.3f\n",pools.size(),offset,y,depth,rest);
            pools.push_back({p,d,gauge,depth,rest});
            return;
        }
        throw std::runtime_error("No turn at hunting pool");
    };
    pool(intake::at(262.3f,0,49.82f),intake::D,backwater::Basin);
    pool(intake::at(80.6f,0,-6.35f),intake::D,backwater::Bend);
    pool(intake::at(219.6f,0,-5.4f),intake::D,backwater::Fan);
    pool(intake::at(308,0,17.f),intake::D,backwater::Basin);
    for(float s:{346.f,783.f,1412.f})pool(cut::at(s,0,7.83f),cut::heading(s),-1);
    auto& r=routes[10];
    for(float s:{2015.f,2830.f,3750.f}){
        if(cut::zero+s+8>=r.length)continue;
        V p=r.point(cut::zero+s),d=unit(flat(r.point(cut::zero+s+2)-r.point(cut::zero+s-2)));
        float y;
        if(island.surface(p,y)>=256)
            pool(p+rightOf(d)*5.71f,d,-1);
    }
    for(int i=0;i<int(pools.size());i++){
        Pool& b=pools[i];
        // Inside the western reach a lodged bough shelters the tail.
        // The channel and the scow's path above it stay open.
        if(!bare&&b.gauge>=0){
            auto wood=Paint(0x51473a,Wood);
            auto limb=[&](float u,float v,float z){return b.at(u,v-b.rest,z);};
            V toe=b.at(3.62f,-b.depth-.52f,.85f);
            V fork=limb(2.73f,.185f,.53f),elbow=limb(1.93f,.47f,.37f);
            m.rod(toe,fork,.238f,wood,10,.19f);
            m.rod(fork,elbow,.192f,wood*.84f,9,.115f);
            V split=limb(1.38f,.535f,.41f);
            m.rod(elbow,split,.114f,wood,9,.086f);
            m.rod(split,limb(.21f,.793f,.26f),.084f,wood*.86f,8,.026f);
            uint32_t grain=88329+i;
            for(int j=0;j<9;j++){
                V a=j<3?fork:j<6?elbow:split;
                float dz=(j%3==0?-.5f:.31f)*(.7f+.68f*rnd(grain));
                float dy=.115f+.255f*rnd(grain);
                float dx=-.21f-.63f*rnd(grain);
                V end=a+b.d*dx+up(dy)+rightOf(b.d)*dz;
                m.rod(a,end,.062f,wood,7,.036f);
                for(int k=0;k<2;k++){
                    V t=end+b.d*(.61f*dx)+up(k?-.168f:.1f)+rightOf(b.d)*(dz*(k?1.21f:-.48f));
                    m.rod(end,t,.033f,wood*.79f,6,.014f);
                    m.rod(t,t+b.d*(dx*.59f)+up(k?.03f:.16f),.014f,wood,5,.003f);
                }
            }
        }
        animals.push_back({Wels,i,0,i==0?1.76f:1.31f+.092f*(i%6),b.at(.97f,-b.rest,0)});
        for(int k=0;k<11;k++)animals.push_back({Bleak,i,k,.129f+.012f*((5*k+i)%4),
            b.at(.179f*(k/3-1),-.18f,.129f*(k%3-1))});
    }
    for(int i=0;i<3;i++)for(int k=0;k<5;k++){
        float x=(i==0?9.04f:i==1?225.32f:269.23f)+.167f*k;
        float z=(i==0?12.64f:i==1?-9.06f:47.52f)+.096f*sinf(k*2.48f);
        V p=intake::at(x,backwater::level(x,z)-(i?.43f:.188f)-.042f*(k%3),z);
        animals.push_back({Stickle,i,k,.064f+.0035f*(k%5),p});
    }
    if(!bare)for(int i=0;i<int(animals.size());i++)shape(m,i);
    printf("WELS %zu refuges, %zu animals, %zu moving and cover faces\n",pools.size(),animals.size(),m.tris.size()-first);
}
}
