#pragma once
// Compiled cartography. All geometry changes frame here, including the ground
// used for placing lots and following the roads. No disk dependency in flight.
struct Island {
    using Row4=std::array<float,4>;
    using Face=std::array<unsigned,4>;
    using Gate=std::array<float,5>;
    using Span=std::array<float,6>;
    using Plot=std::array<float,9>;
    std::vector<V> vertices,groves;
    std::vector<Face> faces;
    std::vector<Row4> edge,curtain,trace,postern;
    std::vector<Gate> gates,wharves;
    std::vector<Span> spans;
    std::vector<Plot> plots;
    static constexpr int bins=256;
    std::vector<std::vector<int>> tiles;
    int cell(float x) const {return std::clamp(int(floorf(x/40))+bins/2,0,bins-1);}
    struct Source {
        const unsigned char *next;
        size_t left;
        Source(){
            auto r=FindResourceW(nullptr,MAKEINTRESOURCEW(750),MAKEINTRESOURCEW(10));
            if(!r)throw std::runtime_error("Missing island resource");
            left=SizeofResource(nullptr,r);
            next=static_cast<const unsigned char*>(LockResource(LoadResource(nullptr,r)));
            if(!next||left<8||memcmp(next,"ELNE0002",8))throw std::runtime_error("Invalid island header");
            next+=8;left-=8;
        }
        void take(void* dest,size_t size){
            if(size>left)throw std::runtime_error("Truncated island layer");
            memcpy(dest,next,size);next+=size;left-=size;
        }
        template<class T> void read(std::vector<T>& rows){
            unsigned n,m;take(&n,4);take(&m,4);
            if(!n||n>left/sizeof(T)||m!=sizeof(T)/4)throw std::runtime_error("Invalid island table");
            rows.resize(n);take(rows.data(),n*sizeof(T));
        }
    };
    static float align(V p,float h){
        // Preserve the surveyed flagstones, stairs and courtyards. Blend back
        // to the island, keeping the old circular canals out of the north.
        float e=dot(p-S::clock,E),n=dot(p-S::clock,N),r=radiusOf(p);
        float w=smooth(196,147,r);
        if(n<40 && n>-1300 && e>-825 && e<650){
            float corridor=smooth(108,45,nearest(p))*smooth(35,-45,n)*smooth(-1300,-1170,n);
            w=fmaxf(w,corridor);
            w=fmaxf(w,smooth(200,156,fabsf(p.x))*smooth(211,154,fabsf(p.z)));
            for(V s:{S::ignis,S::chronos,S::azurite,S::quad,S::gate,S::arena})
                w=fmaxf(w,smooth(197,134,sqrtf(sq(p-s))));
        }
        if(w>0){
            float off,exact=designHeight(p,r,off);
            h+=(exact-h)*w;
        }
        for(V s:{S::council,S::sanctuary,S::annex}){
            float d=sqrtf(sq(p-s)),a=s.x==S::annex.x?138.f:73.f;
            h+=(s.y-h)*smooth(a+64,a,d);
        }
        return h;
    }
    void read(){
        Source input;
        input.read(vertices);input.read(faces);input.read(edge);input.read(curtain);
        input.read(gates);input.read(spans);input.read(plots);input.read(groves);
        input.read(wharves);input.read(trace);
        if(gates.size()!=4||spans.size()!=18)throw std::runtime_error("Check island bridge inventory");
        std::vector<bool> wet(vertices.size());
        for(const auto& t:faces)for(int j=0;j<3;j++){
            if(t[j]>=vertices.size())throw std::runtime_error("Bad surface index");
            if(t[3]>=256)wet[t[j]]=true;
        }
        for(size_t i=0;i<vertices.size();++i){
            auto& p=vertices[i];p=world(p.x,p.y,p.z);
            if(!wet[i])p.y=align(p,p.y);
        }
        for(auto& v:edge)for(int i:{0,1}){
            if(v[i]<0||v[i]>=vertices.size())throw std::runtime_error("Bad shoreline index");
            v[i+2]=align(vertices[int(v[i])],v[i+2]);
        }
        intake::refine(vertices,faces);
        mills::carve(vertices,faces,edge);
        tiles.clear();tiles.resize(bins*bins);
        for(int i=0;i<int(faces.size());i++){
            const auto& t=faces[i];V a=vertices[t[0]],b=vertices[t[1]],c=vertices[t[2]];
            int x0=cell(std::min({a.x,b.x,c.x})),x1=cell(std::max({a.x,b.x,c.x}));
            int z0=cell(std::min({a.z,b.z,c.z})),z1=cell(std::max({a.z,b.z,c.z}));
            for(int x=x0;x<=x1;x++)for(int z=z0;z<=z1;z++)tiles[x+bins*z].push_back(i);
        }
        const wchar_t* names[]={L"東門から議場通り",L"北門から丘へ",L"西門から旧市街",
                                 L"西取水口からアストラ川を下る",L"エルネ川・南の分流",L"門外の市から西南の実技校"};
        for(int k=7;k<=12;++k){
            auto& route=routes[k];route.title=names[k-7];route.path.clear();route.length=0;
            route.boatRadius=0;route.afloat=k==10||k==11;
            std::vector<std::array<float,2>> xy;input.read(xy);
            for(auto pt:xy){
                V p=world(pt[0],pt[1]);
                if(k==10){
                    // Follow the north arch of the twin-arched footbridge.
                    float dx=p.x-S::clock.x;
                    if(fabsf(dx)<248&&fabsf(p.z)<88)
                        p.z+=5.35f*smooth(248,172,fabsf(dx));
                }
                float y;
                if(surface(p,y)<0)throw std::runtime_error("Unmapped route");
                p.y=y;
                if(!route.path.empty()){
                    float l=len(route.path.back()-p);
                    if(l<.0001f)continue;
                    route.length+=l;
                }
                route.path.push_back(p);
            }
        }
        input.read(postern);
        if(input.left||postern.size()!=1)throw std::runtime_error("Unexpected island data");
        printf("Elne: %zu faces / %zu parcels / %zu spans / %zu forest trees\n",
            faces.size(),plots.size(),spans.size()+2,groves.size());
    }
    int surface(V p,float& y)const{
        for(int i:tiles[cell(p.x)+bins*cell(p.z)]){
            const auto& t=faces[i];
            V a=vertices[t[0]],u=vertices[t[1]]-a,v=vertices[t[2]]-a,w=p-a;
            float det=u.x*v.z-u.z*v.x;
            if(fabsf(det)<1e-8f)continue;
            float s=(w.x*v.z-w.z*v.x)/det;
            if(s<-.00002f||s>1.00002f)continue;
            float r=(u.x*w.z-u.z*w.x)/det;
            if(r<-.00002f||s+r>1.00002f)continue;
            y=a.y+s*u.y+r*v.y;return t[3];
        }
        return -1;
    }
    bool waterAt(V p)const{float y;return surface(p,y)>=256;}
    float crossing(V p,float h)const{
        for(auto& d:spans){
            V a=world(d[0],d[1]),b=world(d[2],d[3]);
            V dir=unit(b-a);
            if(dot(p-a,dir)>=0&&dot(p-b,dir)<=0&&fabsf(dot(p-a,rightOf(dir)))<d[4]*.5f)
                return d[5];
        }
        return h;
    }
};
Island island;
