#pragma once
// Original motifs for Astrafora. Dimensions here are workshop drawing units.
// All components are reduced to the same centred box after the sweep.
enum PatternKey { Arcade, Lancet, Mullion, Fanlight, Grille, Compass, Moulding, PatternCount };
struct Workshop {
    Form &m;
    float w,h;
    const Paint ivory=Paint(0xe8d8b4,Marble), shade=Paint(0x968375,Marble),
        gilt=Paint(0xe5ad52,Gilt), brass=Paint(0xb57c37,Gilt),
        bronze=Paint(0x3c4044,Metal), blue=Paint(0x22455b,Metal),wood=Paint(0x513022,Wood);
    Workshop(int k,const char* label,float width,float height):m(forms[k]),w(width),h(height){m.name=label;}
    static V xy(float x,float y){return {x,y,0};}
    static V polar(float a){return {cosf(a),sinf(a),0};}
    static V ortho(V d){return V(-d.y,d.x,0);}
    void block(float x,float y,float b,float a,float z,float depth,Paint paint){
        m.cuboid({x,y,z},{b,a,depth},paint);
    }
    // A mitred chamfer runs continuously round every curved moulding.
    void strip(const std::vector<V> &p,float width,float z,float depth,Paint paint,bool loop=false){
        int n=int(p.size());
        const float xs[8]={-.33f,.33f,.5f,.5f,.33f,-.33f,-.5f,-.5f};
        const float zs[8]={.5f,.5f,.32f,-.32f,-.5f,-.5f,-.32f,.32f};
        auto section=[&](int j,V (&points)[8]){
            V a=p[j]-p[(j+n-1)%n],b=p[(j+1)%n]-p[j];
            if(!loop&&j==0)a=b;
            if(!loop&&j==n-1)b=a;
            V normal=unit(ortho(unit(a)+unit(b)));
            float span=width/fmaxf(.74f,dot(normal,ortho(unit(a))));
            for(int i=0;i<8;i++)points[i]=p[j]+normal*(span*xs[i])+along(z+depth*zs[i]);
        };
        V a[8],b[8];section(0,a);
        if(!loop)for(int j=2;j<8;j++)m.triangle(a[0],a[j-1],a[j],paint);
        for(int k=1;k<n+int(loop);k++){
            section(k%n,b);
            for(int j=0;j<8;j++){
                int u=(j+1)%8;
                m.quad(a[j],b[j],b[u],a[u],paint*((j%2)?1.045f:1.f));
            }
            for(int j=0;j<8;j++)a[j]=b[j];
        }
        if(!loop)for(int j=2;j<8;j++)m.triangle(a[0],a[j],a[j-1],paint);
    }
    void rod2(float x,float y,float X,float Y,float b,float z,float d,Paint a){
        strip({xy(x,y),xy(X,Y)},b,z,d,a);
    }
    void bend(V a,V b,V c,float width,float z,float d,Paint paint){
        std::vector<V> line;
        for(int j=0;j<=12;j++){float t=j/12.f;line.push_back(mix(mix(a,b,t),mix(b,c,t),t));}
        strip(line,width,z,d,paint);
    }
    void ring(float x,float y,float r,float line,float z,float d,Paint paint,int lobes=0,float gain=0,int n=48){
        std::vector<V> p;
        for(int i=0;i<n;i++){
            float a=i*tau/n;
            p.push_back(xy(x,y)+polar(a)*(r*(1+gain*cosf(a*lobes))));
        }
        strip(p,line,z,d,paint,true);
    }
    void pin(float x,float y,float radius,float z,float d,Paint color){
        m.rod(V(x,y,z-d*.5f),V(x,y,z+d*.5f),radius,color,16,radius*.94f);
    }
    void star(float x,float y,float r,float z,float d,Paint color){
        for(int i=0;i<16;i++){
            auto tip=[&](int j){return xy(x,y)+polar(j*pi/8)*(r*(j%2?.24f:(j%4?.68f:1.f)));};
            V a=tip(i),b=tip(i+1);
            m.triangle(V(x,y,z+d),a+along(z),b+along(z),color*(i%2?.86f:1.08f));
            m.triangle(V(x,y,z-d),a+along(z),b+along(z),color*(i%2?1.08f:.86f));
        }
    }
    void arch(float x,float base,float r,float neck,float peak,float line,float z,float depth,Paint paint){
        for(int s:{-1,1}){
            float u=x+s*r;
            rod2(u,base,u,neck+.1f,line,z,depth,paint);
            bend(xy(u,neck),xy(u,neck+.62f*(peak-neck)),xy(x,peak),line,z,depth,paint);
        }
    }
    void finish(){
        for(auto &t:m.tris){
            V scale(1/w,1/h,1);
            t.a=t.a*scale;t.e=t.e*scale;t.f=t.f*scale;
        }
        m.bake();
    }
    void gallery(){
        for(int s:{-1,1}){
            float x=50.f*s;
            block(77.f*s,0,5.6f,68,0,.87f,ivory);
            block(77.f*s,-27,6,5,0,.94f,trim);
            block(77.f*s,26,6,4,0,.92f,trim);
            arch(x,-33,21,0,29,5,0,.63f,ivory);
            for(int j:{-1,1})bend(xy(x+j*19,-6),xy(x+j*6,-6),xy(x,15),2.9f,0,.39f,ivory);
            for(int j:{-1,1})bend(xy(x+j*21,-29),xy(x+j*5,-28),xy(x,-10),2.6f,0,.32f,bronze);
            rod2(x,-12,x,13,2.6f,0,.39f,bronze);
            pin(x,0,2.9f,0,.53f,gilt);
            for(int j:{-1,1}){
                ring(33.f*s,23.f*j,7,2.95f,0,.5f,ivory,0,0,20);
                block(0,j*32.f,158,3.2f,0,.72f,trim);
            }
        }
        ring(0,0,28.4f,4.6f,0,.72f,ivory);
        ring(0,0,24.9f,1.97f,0,.39f,brass);
        ring(0,0,19.4f,3.8f,0,.54f,ivory,4,.235f,64);
        ring(0,0,11.9f,2.5f,0,.42f,bronze,0,0,32);
        star(0,0,16,0,.38f,gilt);pin(0,0,2.76f,0,.83f,blue);
        finish();
    }
    void pointed(){
        // 240 x 360. Pair of narrow lancets below a rose.
        arch(0,-176,110,27,169,12,-.032f,.78f,ivory);
        arch(0,-176,101,27,157,4,-.019f,.56f,trim);
        block(0,-173,239,11,0,.9f,ivory);
        block(0,-96,9,159,.035f,.71f,ivory);
        // Cobalt and turquoise enamel set behind the north rose.
        V centre=xy(0,77)-along(.18f);
        for(int i=0;i<48;++i){
            V a=polar(i*pi/24.f),b=polar((i+1)*pi/24.f);
            m.triangle(centre,centre+a*30,centre+b*30,Paint((i+3)/6%2?0x31769a:0x309aab,Metal));
            m.quad(centre+a*30,centre+a*48,centre+b*48,centre+b*30,Paint(i/3%2?0x274580:0x2e5e8c,Metal));
        }
        ring(0,77,49,6.4f,.03f,.62f,ivory);
        ring(0,77,43,3.2f,.06f,.39f,gilt);
        ring(0,77,32,5,.012f,.55f,ivory,8,.296f,96);
        for(int k=0;k<8;k++){
            V p=polar((k+.5f)*pi/4);
            rod2(p.x*7,77+p.y*7,p.x*22.6f,77+p.y*22.6f,3.8f,0,.5f,ivory);
        }
        ring(0,77,11,4,0,.64f,gilt);star(0,77,10,0,.34f,brass);
        for(int s:{-1,1}){
            float x=s*50.f;
            arch(x,-172,46,-40,47,7,0,.63f,ivory);
            ring(x,-3,22.5f,4.8f,.036f,.57f,ivory);
            ring(x,-3,15.6f,3.7f,.03f,.52f,ivory,4,.32f);
            for(int j:{1,-1}){
                float u=x+j*22;
                arch(u,-174,21,-66,-26,4.8f,0,.51f,ivory);
                for(int k:{-1,1})bend(xy(u+k*19,-71),xy(u+k*5,-71),xy(u,-46),3,.02f,.435f,trim);
                for(float y:{-90.f,-131.f}){
                    rod2(u-20.f,y,u,y+21.f,2,-.15f,.21f,bronze);
                    rod2(u+20.f,y,u,y+21.f,2,-.15f,.21f,bronze);
                    rod2(u-20.f,y,u,y-21.f,2,-.15f,.21f,bronze);
                    rod2(u+20.f,y,u,y-21.f,2,-.15f,.21f,bronze);
                }
            }
            block(x,-112,96,5,0,.73f,trim);
            block(x,-117,96,2.5f,.13f,.47f,gilt);
        }
        finish();
    }
    void timber(bool fine){
        block(0,0,6,168,0,.91f,wood);
        block(0,19.5f,120,6,0,.87f,wood);
        if(fine){
            for(int k:{-1,1}){
                block(30.f*k,0,3.1f,168,-.06f,.67f,oak);
                block(0,51.f*k,120,3.6f,-.03f,.7f,oak);
                for(int s:{-1,1}){
                    float x=30.f*k;
                    rod2(x,51,x+s*28,81,2.4f,-.08f,.54f,wood);
                    rod2(x,51,x+s*28,20,2.4f,-.08f,.54f,wood);
                }
                pin(30.f*k,51,3,.24f,.42f,brass);
                pin(30.f*k,19.5f,2.4f,.29f,.37f,brass);
                block(0,k*77.f,9,9,.33f,.29f,bronze);
                pin(0,k*77.f,1.4f,.442f,.078f,gilt);
            }
            pin(0,19.5f,4.5f,.325f,.33f,gilt);
        }
        finish();
    }
    void ironwork(){
        // 160 x 80, ornamental wrought iron on the canal frontage.
        for(int j:{-1,1}){
            block(0,j*36.f,160,4,0,.97f,bronze);
            block(0,j*30.f,160,1.4f,0,.46f,brass);
            block(j*77.f,0,4,78,0,.93f,bronze);
        }
        for(int j=-2;j<=2;j++){
            float x=30.f*j;
            block(x,0,2,72,0,.49f,bronze);
            ring(x,0,11.25f,2.3f,0,.53f,bronze,4,.27f);
            for(int s:{-1,1}){
                bend(xy(x+s*15,29),xy(x,26),xy(x,12),2.4f,0,.4f,bronze);
                bend(xy(x+s*15,-29),xy(x,-26),xy(x,-12),2.4f,0,.4f,bronze);
            }
            pin(x,0,3.5f,0,.77f,gilt);
        }
        finish();
    }
    void dial(){
        pin(0,0,48,-.18f,.32f,bronze);
        pin(0,0,43,-.06f,.22f,blue);
        ring(0,0,46,5.6f,.002f,.57f,ivory,0,0,64);
        ring(0,0,41,2,0,.39f,gilt,0,0,64);
        ring(0,0,28.5f,2.9f,.04f,.37f,brass);
        for(int i=0;i<32;i++){
            V a=polar(tau*i/32);
            rod2(a.x*34,a.y*34,a.x*38,a.y*38,i%4?.88f:1.9f,.145f,.16f,gilt);
        }
        star(0,0,37,.163f,.246f,gilt);
        pin(0,0,5,.304f,.26f,brass);
        pin(0,0,3,.394f,.16f,ivory);
        finish();
    }
    void bead(){
        block(0,0,160,4,-.34f,.28f,blue);
        for(int i=0;i<8;i++){
            float x=20.f*i-70;
            ring(x,0,6.72f,2,0,.68f,trim,4,.25f,28);
            pin(x,0,2.55f,.09f,.61f,gilt);
        }
        for(int i:{-1,1})block(0,12.f*i,160,3,0,.68f,ivory);
        finish();
    }
};
inline void prepareOrnaments(){
    if(formCount)return;
    Workshop(Arcade,"Star arcade",160,68).gallery();
    Workshop(Lancet,"Twin lancet",240,360).pointed();
    Workshop(Mullion,"Oak mullion",120,168).timber(false);
    Workshop(Fanlight,"Lead and oak",120,168).timber(true);
    Workshop(Grille,"Ironwork",160,80).ironwork();
    Workshop(Compass,"River compass",100,100).dial();
    Workshop(Moulding,"Frieze",160,28).bead();
    formCount=PatternCount;
}
