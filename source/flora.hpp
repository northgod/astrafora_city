#pragma once
// Sixteen world-anchored foliage patterns. The high byte contains two four-bit
// normal components, with zero reserved for a gap. No camera-dependent rotation.
struct Nursery {
    std::vector<unsigned>& pixels;
    int tile=0;
    uint32_t state=0;
    float pick(float lo,float hi){return lo+(hi-lo)*rnd(state);}
    static V xy(float angle){return {cosf(angle),sinf(angle),0};}
    static int coord(float x){return int((.5f+.5f*x)*(Tile-1));}
    static unsigned eight(float x){return unsigned(sat(x)*255+.5f);}
    void ink(int i,int j,V col,float nx,float ny){
        if(i<2||i>=Tile-2||j<2||j>=Tile-2)return;
        unsigned x=unsigned(std::clamp(8+int(roundf(7*nx)),1,15));
        unsigned y=unsigned(std::clamp(8+int(roundf(7*ny)),1,15));
        pixels[(j+(tile/4)*Tile)*AtlasWidth+(i+(tile%4)*Tile)] =
            eight(col.x)|(eight(col.y)<<8)|(eight(col.z)<<16)|(x<<24)|(y<<28);
    }
    // Sweep a tapered pinna or petal. The midrib, vein and two halves have
    // different shades and local slopes. The same paint is used for GLB export.
    void blade(V p,V axis,float radius,float width,V color,bool petal=false){
        if(radius<.0001f)return;
        V n(-axis.y,axis.x,0);
        float normal=pick(-.54f,.54f),bend=pick(-.16f,.16f);
        V sz=hi(axis*radius,-axis*radius)+hi(n*width,-n*width)*1.32f;
        for(int y=std::max(2,coord(p.y-sz.y));y<=std::min(Tile-3,coord(p.y+sz.y)+1);y++){
            for(int x=std::max(2,coord(p.x-sz.x));x<=std::min(Tile-3,coord(p.x+sz.x)+1);x++){
                V v(x*2.f/(Tile-1)-1-p.x,y*2.f/(Tile-1)-1-p.y,0);
                float a=dot(v,axis)/radius;
                if(fabsf(a)>1)continue;
                float b=dot(v,n)/width-bend*(1-a*a);
                float cut=1-a*a;
                if(b*b>cut*(petal?1.04f:cut+.023f))continue;
                float slope=b>0?.23f:-.23f;
                float value=.92f+(petal?.09f:.12f)*a+.1f*slope+
                    (fabsf(b)<.075f?.19f:0)+(.08f*fabsf(b));
                V uv=axis*normal+n*(slope+.34f*b)+p*.51f;
                ink(x,y,color*value,uv.x,uv.y);
            }
        }
    }
    void twig(V a,V b,float w,V col){
        V v=b-a;
        blade((a+b)*.5f,unit(v),len(v)*.64f,w,col,true);
    }
    void bloom(V p,float r,V tint){
        float phase=pick(0,pi);
        int num=5+(tile==10||tile==12);
        for(int j=0;j<num;j++){
            V n=xy(phase+tau*j/num);
            blade(p+n*(r*.49f),n,r*.53f,r*.361f,tint*pick(.88f,1.19f),true);
        }
        blade(p,xy(phase),r*.25f,r*.244f,rgb(0xffc644),true);
        blade(p,xy(phase),r*.113f,r*.108f,rgb(0xfff4ae),true);
    }
    void tuft(V p,float rad,V tint,int number){
        float t=pick(0,tau);
        for(int i=0;i<number;i++){
            V a=xy(t+i*2.39996f+pick(-.26f,.26f));
            V q=p+a*(rad*pick(.03f,.72f));
            float w=rad*pick(.17f,.42f);
            blade(q,unit(a+up(.4f)),w,w*pick(.31f,.68f),tint*pick(.73f,1.29f));
        }
    }
    void crown(){
        unsigned hue[]={0x77984b,0x59854a,0x89a951,0x528257};
        V green=rgb(hue[tile]);
        for(int k=0;k<2;k++){
            for(int i=0;i<19;i++){
                float angle=tau*i/19+pick(-.28f,.28f);
                V d=xy(angle),p=d*pick(.26f,.84f);
                V a=V(0,-.34f,0)+d*.11f;
                twig(a,p,.009f,rgb(0x64512d));
                for(int j=0;j<6;j++){
                    V h=mix(a,p,(j+1)/6.f)+xy(pick(0,tau))*pick(.005f,.112f);
                    V shade=green*((k?.92f:.75f)+.26f*h.y)*pick(.84f,1.12f);
                    tuft(h,pick(.086f,.185f),shade,12);
                }
            }
        }
        for(int j=0;j<18;j++){
            V p=xy(j*2.4f)*pick(.05f,.74f);
            tuft(p,.156f,green*pick(.95f,1.23f),15);
        }
    }
    void fir(){
        V hue=rgb(tile==4?0x356548:0x447856);
        twig({0,-.87f,0},{0,.87f,0},.041f,rgb(0x573c21));
        for(int j=0;j<25;j++){
            float t=j/25.f;
            V a(0,-.63f+1.53f*t,0);
            for(int s:{-1,1}){
                V b=a+V(s*pick(.66f,.94f)*(1-t),-(1-t)*pick(.07f,.26f),0);
                twig(a,b,.024f,hue*.61f);
                for(int k=0;k<19;k++){
                    V q=mix(a,b,k/19.f);
                    float u=(1-k/24.f)*(.94f-.7f*t);
                    V v=q+V(.18f*u*s,pick(-.21f,.12f)*u,0);
                    twig(q,v,.024f,hue*.86f);
                    tuft(v,u*.137f+.025f,hue*pick(.75f,1.33f),14);
                }
            }
        }
    }
    void strand(){
        for(int k=0;k<4;k++){
            float x=pick(-.43f,.43f),l=k?pick(.83f,1.68f):1.74f;
            V a(x,.966f,0);
            for(int i=0;i<26;i++){
                float y=.946f-(i+1)*l/26;
                V b(x+.14f*sinf(y*7+k),y,0);
                twig(a,b,.013f,rgb(0x446431));
                V v=xy(pick(0,tau));
                V p=b+v*pick(.04f,.19f);
                tuft(p,.156f*(1-i*.016f),rgb(0x67963b)*pick(.67f,1.14f),8);
                if(tile==7&&i%9==0)bloom(p,.067f,rgb(0xffc3d3));
                a=b;
            }
        }
    }
    void bed(){
        V tones[]={rgb(0xdf3654),rgb(0xea8161),rgb(0xfdbd44),rgb(0xfff1da),
                   rgb(0x9a81e9),rgb(0xef5891),rgb(0xe8d891),rgb(0xc3a0ef)};
        for(int i=0;i<81;i++){
            float x=pick(-.83f,.83f);
            V a(.79f*x,-.71f+pick(-.09f,.08f),0);
            V b(x,pick(-.3f,.57f)-x*x*.34f,0);
            twig(a,b,.014f,rgb(0x608943));
            for(int j=0;j<6;j++){
                V h=mix(a,b,(j+.7f)/6.f),d=xy((j%2?.34f:2.72f)+pick(-.58f,.48f));
                float len=pick(.057f,.154f);
                blade(h+d*len,d,len,len*pick(.33f,.65f),rgb(j%3==0?0x698f41:0x44723a)*pick(.63f,1.37f));
            }
        }
        if(tile!=14){
            int num=tile==15?9:23;
            for(int i=0;i<num;i++){
                float x=pick(-.8f,.8f);
                V p(x,pick(-.32f,.79f)-x*x*.33f,0);
                twig(p-up(.29f),p,.017f,rgb(0x55803a));
                V c=tones[tile-8];
                if(i%6==0)c=rgb(tile==11?0xf69c9d:0xfff2cc);
                bloom(p,pick(.067f,.137f),c*pick(.9f,1.18f));
            }
        }
    }
    void bake(){
        pixels.assign(AtlasWidth*AtlasWidth,0);
        for(tile=0;tile<16;tile++){
            state=scramble(35141+tile);
            if(tile<4)crown();else if(tile<6)fir();else if(tile<8)strand();else bed();
        }
    }
};
