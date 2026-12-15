#pragma once
// Rasterise vector paths directly into material space. Y points upward on
// the drawing, toward the bottom of the page in the atlas. No mesh is built.
struct Press {
    static constexpr int S=InkTile*2;
    std::vector<V> rgb;
    std::vector<float> order;
    static V xy(float x,float y){return {x,y,0};}
    static V polar(float a){return {cosf(a),sinf(a),0};}
    static V ortho(V v){return {-v.y,v.x,0};}
    void start(Paint ground){
        rgb.assign(S*S,ground.albedo);order.assign(S*S,-1.f);
    }
    // Even/odd scan conversion also handles the notches in a flame or crown.
    void die(const std::vector<V>& path,float layer,Paint paint){
        float y0=50,y1=-50;
        for(auto a:path){y0=fminf(y0,a.y);y1=fmaxf(y1,a.y);}
        std::vector<float> span;span.reserve(path.size());
        for(int y=std::max(0,int((.5f-y1*.01f)*S)); y<std::min(S,int((.5f-y0*.01f)*S)+1);++y){
            float h=50-(y+.5f)*100/S;
            V a=path.back();span.clear();
            for(V b:path){
                if((a.y>h)!=(b.y>h))
                    span.push_back((a.x+(h-a.y)*(b.x-a.x)/(b.y-a.y))*(S*.01f)+S*.5f);
                a=b;
            }
            std::sort(span.begin(),span.end());
            for(int j=1;j<int(span.size());j+=2){
                int first=std::max(0,int(ceilf(span[j-1]-.5f)));
                for(int x=first;x<S&&x+.5f<span[j];x++){
                    int i=y*S+x;
                    if(layer>=order[i]){rgb[i]=paint.albedo;order[i]=layer;}
                }
            }
        }
    }
    void block(float x,float y,float a,float b,float z,float d,Paint p){
        V u=xy(x,y),v=xy(a*.5f,0),w=xy(0,b*.5f);
        die({u-v-w,u+v-w,u+v+w,u-v+w},z+d*.5f,p);
    }
    void star(float x,float y,float r,float z,float d,Paint p){
        std::vector<V> shape;
        for(int k=0;k<16;k++)shape.push_back(xy(x,y)+polar(k*pi/8)*(r*(k%2?.255f:(k%4?.71f:1.f))));
        die(shape,z+d,p);
    }
    void strip(const std::vector<V>& path,float w,float z,float d,Paint p,bool loop=false){
        int n=int(path.size());
        for(int j=1;j<n+int(loop);++j){
            V a=path[j-1],b=path[j%n],v=unit(b-a)*w*.5f,u=ortho(v);
            a=a-v*.21f;b=b+v*.21f;
            die({a-u,a+u,b+u,b-u},z+d*.5f,p);
        }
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
    static unsigned short pack(V c){
        return (int(sat(c.x)*31+.5f)<<11)|(int(sat(c.y)*63+.5f)<<5)|int(sat(c.z)*31+.5f);
    }
    void commit(int tile){
        for(int y=0;y<InkTile;y++)for(int x=0;x<InkTile;x++){
            int i=2*x+2*y*S;
            V c=(rgb[i]+rgb[i+1]+rgb[i+S]+rgb[i+S+1])*.25f;
            inks[(y+tile/4*InkTile)*InkSide+x+tile%4*InkTile]=pack(c);
        }
    }
    void mipmaps(){
        int base=0;
        for(int level=1;level<InkLevels;level++){
            int w=InkSide>>level,src=base; base+=w*w*4;
            for(int y=0;y<w;y++)for(int x=0;x<w;x++){
                int i=src+y*4*w+2*x;
                inks[base+y*w+x]=pack((unpackInk(inks[i])+unpackInk(inks[i+1])+
                    unpackInk(inks[i+2*w])+unpackInk(inks[i+2*w+1]))*.25f);
            }
        }
    }
};
inline unsigned inkColor(unsigned short c){
    V a=unpackInk(c);
    return 0xff000000u|(unsigned(a.x*255+.5f)<<16)|(unsigned(a.y*255+.5f)<<8)|unsigned(a.z*255+.5f);
}
