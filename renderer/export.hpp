#pragma once
// Indexed, double-sided sRGB swatches converted to linear vertex colours. Right-handed, +Y up.
#include <unordered_map>
#include <cstring>
struct Key{
    V p;uint32_t c;
    bool operator==(const Key& b) const{return !memcmp(this,&b,sizeof(Key));}
};
struct KeyHash{
    size_t operator()(const Key &a) const{
        uint32_t k[4];memcpy(k,&a,sizeof(a));
        return scramble(k[0])^scramble(k[1]+7733u)^scramble(k[2]+84439u)^a.c;
    }
};

// Unpack the two slopes into an ordinary coverage mask for DCC tools.
static std::vector<unsigned> atlasBGRA(const Mesh& m){
    std::vector<unsigned> p(m.atlas.size());
    for(int j=0;j<AtlasWidth;++j)for(int i=0;i<AtlasWidth;++i){
        // V grows upwards in the renderer. Encode each tile upright for image editors.
        int row=(j/Tile)*Tile+(Tile-1-j%Tile);
        unsigned x=m.atlas[row*AtlasWidth+i];
        p[j*AtlasWidth+i]=x?(0xff000000u|((x&255)<<16)|(x&0xff00)|((x>>16)&255)):0;
    }
    return p;
}
static std::vector<unsigned char> pngBytesFor(int side,const unsigned* data){
    ComPtr<IWICImagingFactory> factory;
    expect(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)));
    ComPtr<IStream> stream;expect(CreateStreamOnHGlobal(nullptr,TRUE,&stream));
    encodePNG(factory.Get(),stream.Get(),side,side,data);
    STATSTG info{};expect(stream->Stat(&info,STATFLAG_NONAME));
    std::vector<unsigned char> bytes(size_t(info.cbSize.QuadPart));
    if(bytes.empty()||info.cbSize.HighPart)throw std::runtime_error("Invalid atlas size");
    expect(stream->Seek(LARGE_INTEGER{},STREAM_SEEK_SET,nullptr));
    ULONG count=0;expect(stream->Read(bytes.data(),info.cbSize.LowPart,&count));
    if(count!=bytes.size())throw std::runtime_error("Incomplete atlas");
    return bytes;
}
static std::vector<unsigned char> atlasPNG(const Mesh& m){
    auto p=atlasBGRA(m);return pngBytesFor(AtlasWidth,p.data());
}
static std::vector<unsigned char> printPNG(){
    std::vector<unsigned> p(InkSide*InkSide);
    for(size_t j=0;j<p.size();j++)p[j]=inkColor(inks[j]);
    return pngBytesFor(InkSide,p.data());
}
static uint32_t tint(V c){
    auto u=[](float x){return (uint32_t)roundf(255*powf(sat(x),2.2f));};
    return u(c.x)|(u(c.y)<<8)|(u(c.z)<<16)|0xff000000;
}
void exportGLB(const Mesh& m,const std::filesystem::path& path){
    if(std::filesystem::exists(path))throw std::runtime_error("Choose a new GLB file.");
    struct Bounds{ V mn=1e10f,mx=-1e10f; } bounds[3+MaxForms+loom::Count];
    std::vector<V> vertices;
    std::vector<uint32_t> colors,indices;
    std::vector<float> uv;
    vertices.reserve(m.tris.size()*5/4);colors.reserve(vertices.capacity());indices.reserve(m.tris.size()*3);
    auto vertex=[&](int layer,V p,uint32_t color){
        auto& b=bounds[layer];
        p.z=-p.z;b.mn=lo(b.mn,p);b.mx=hi(b.mx,p);
        vertices.push_back(p);colors.push_back(color);
    };
    std::unordered_map<Key,uint32_t,KeyHash> ids;ids.reserve(34000);
    std::vector<const Tri*> painted[loom::Count];
    for(const auto& t:m.tris){
        if(t.mat.mode==IgnisSilk){
            int layer=loom::index(t.mat.albedo);
            if(layer>=loom::Count)throw std::runtime_error("Unknown Ignis material");
            painted[layer].push_back(&t);
            continue;
        }
        if(t.mat.mode>=Card||t.mat.mode<0)continue;
        if(ids.size()>32000)ids.clear();
        // The live stream material carries a flow vector instead of a colour.
        uint32_t col=tint(t.mat.mode==Stream&&t.mat.albedo.y>.99f?rgb(0x195966):t.mat.albedo);
        for(V p:{t.a,t.a+t.e,t.a+t.f}){
            auto id=ids.emplace(Key{p,col},uint32_t(vertices.size()));
            if(id.second)vertex(0,p,col);
            indices.push_back(id.first->second);
        }
    }
    uint32_t n0=uint32_t(vertices.size()),i0=uint32_t(indices.size());
    // Four shared corners per patch. Atlas coordinates have their origin at the upper left.
    for(const auto& t:m.tris){
        if(t.mat.mode<Card||t.mat.mode>=Panel)continue;
        const int tile=t.mat.mode-Card;
        auto corner=[&](V p,int x,int y){
            vertex(1,p,tint(t.mat.albedo));
            uv.push_back(((tile%4)*Tile+.5f+x*(Tile-1))/AtlasWidth);
            uv.push_back(((tile/4)*Tile+.5f+(1-y)*(Tile-1))/AtlasWidth);
        };
        uint32_t base=uint32_t(vertices.size())-n0;
        corner(t.a,0,0);corner(t.a+t.e,1,0);corner(t.a+t.f,0,1);corner(t.a+t.e+t.f,1,1);
        for(int v:{0,1,2,3,2,1})indices.push_back(base+v);
    }
    uint32_t n1=uint32_t(vertices.size()),i1=uint32_t(indices.size());
    // One vertex per physical cloth sample, preserving the UVs used at t=0.
    auto mapInk=[&](int tile,float u,float v){
        if(tile==White)u=v=.043f;
        else if(loftSheet(tile)){
            V p=loftPrint(tile,u,v);tile=White;u=p.x;v=p.y;
        }
        uv.push_back(((tile%4)*InkTile+.5f+u*(InkTile-1))/InkSide);
        uv.push_back(((tile/4)*InkTile+.5f+v*(InkTile-1))/InkSide);
    };
    std::vector<int> clothIndex(m.threads.size(),-1);
    std::vector<Tri> standards;
    standards.reserve(std::count_if(m.seams.begin(),m.seams.end(),[](auto& f){return f.tile>=IgnisCourt;}));
    for(auto &face:m.seams){
        const auto& t=m.tris[face.tri];
        if(face.tile>=IgnisCourt){
            int slot=loom::court(face.tile-IgnisCourt);
            auto uvKey=[&](int j){auto& pt=m.threads[j];return loom::pack(pt.u,pt.v);};
            standards.push_back(t);
            standards.back().mat=loom::encode(slot,{uvKey(face.a),uvKey(face.b),uvKey(face.c)});
            painted[slot].push_back(&standards.back());
            continue;
        }
        for(int k:{face.a,face.b,face.c}){
            if(clothIndex[k]<0){
                auto &v=m.threads[k];
                clothIndex[k]=int(vertices.size()-n1);
                V tinting=t.mat.albedo;
                if(loftSheet(face.tile))tinting=mix(tinting,V(.97f),loftPrint(face.tile,v.u,v.v).z*.95f);
                vertex(2,windPoint(v,0,winds),tint(tinting));
                mapInk(face.tile,v.u,v.v);
            }
            indices.push_back(clothIndex[k]);
        }
    }
    uint32_t n2=uint32_t(vertices.size()),i2=uint32_t(indices.size());
    // The white atlas cell leaves the brass frame's vertex colours intact.
    struct Range {uint32_t first,count,begin,length,firstUV;bool painted;} ranges[MaxForms]{};
    for(int k=0;k<formCount;k++){
        ids.clear();
        auto& g=ranges[k];
        g.first=uint32_t(vertices.size());g.begin=uint32_t(indices.size());
        g.firstUV=uint32_t(uv.size()/2);
        g.painted=k>=city::SignBase&&k<city::SignBase+city::Trades;
        for(const Tri& t:forms[k].tris){
            uint32_t col=tint(t.mat.albedo);
            for(V p:{t.a,t.a+t.e,t.a+t.f}){
                auto id=ids.emplace(Key{p,col},uint32_t(vertices.size())-g.first);
                if(id.second){
                    vertex(3+k,p,col);
                    if(g.painted){
                        if(t.mat.mode>=InkBase)mapInk(t.mat.mode-InkBase,.5f+(p.z>0?p.x:-p.x),.5f-p.y);
                        else mapInk(White,.5f,.5f);
                    }
                }
                indices.push_back(id.first->second);
            }
        }
        g.count=uint32_t(vertices.size())-g.first;g.length=uint32_t(indices.size())-g.begin;
    }
    // Add primitives to the existing root mesh. Form and node indices
    // remain stable. UV seams are explicit, including all atlas boundaries.
    Range cloth[loom::Count]{};
    loom::Blob bitmaps[loom::Count]{};
    uint32_t offset[loom::Count+1]{};
    int sheets=previousTown?0:loom::Count;
    for(int k=0;k<sheets;k++){
        if(painted[k].empty())throw std::runtime_error("Unused texture in GLB");
        bitmaps[k]=loom::blob(k);
        V mean=loom::mapped(k)?V(1):loom::average(k);
        auto& g=cloth[k];
        g.first=uint32_t(vertices.size());g.begin=uint32_t(indices.size());
        g.firstUV=uint32_t(uv.size()/2);
        for(auto ptr:painted[k]){
            auto& t=*ptr;
            V data=loom::decode(t.mat.albedo),N=unit(cross(t.e,t.f));
            V normal(dot(N,city::ignis::across),N.y,dot(N,city::ignis::axis));
            uint32_t rgb=loom::mapped(k)?0xffffffffu:tint(V(data.x/mean.x,data.y/mean.y,data.z/mean.z));
            int j=0;
            for(V p:{t.a,t.a+t.e,t.a+t.f}){
                V st=loom::mapped(k)?loom::unpack(data[j]):loom::project(k,city::ignis::local(p),normal);
                uv.push_back(st.x);uv.push_back(st.y);
                indices.push_back(uint32_t(vertices.size())-g.first);
                vertex(3+MaxForms+k,p,rgb);
                j++;
            }
        }
        g.count=uint32_t(vertices.size())-g.first;g.length=uint32_t(indices.size())-g.begin;
    }
    auto png=atlasPNG(m),print=printPNG();
    uint32_t n=uint32_t(vertices.size()),idx=uint32_t(indices.size());
    uint32_t uvStart=n*16+4*idx,bytesUV=uint32_t(uv.size())*4,pngStart=uvStart+bytesUV;
    uint32_t pngBytes=uint32_t(png.size()),paintStart=(pngStart+pngBytes+3u)&~3u;
    uint32_t paintBytes=uint32_t(print.size()),size=(paintStart+paintBytes+3u)&~3u;
    offset[0]=size;
    for(int k=0;k<sheets;k++)size=offset[k+1]=(size+bitmaps[k].bytes+3u)&~3u;
    std::ostringstream s;s.precision(9);
    s<<R"({"asset":{"version":"2.0","generator":"Scarlet Renderer v046"},"scene":0,"scenes":[{"nodes":[0]}],"nodes":[{"mesh":0,"name":"Astrafora")";
    if(m.placements){
        s<<R"(,"children":[)";
        for(size_t j=1;j<=m.placements;++j)s<<(j==1?"":",")<<j;
        s<<"]";
    }
    s<<"}";
    for(const Tri& t:m.tris)if(t.mat.mode>=Panel){
        V x=t.e*t.f.x,z=facing(t)*t.f.z;
        // Reflect world Z and local Z. The local vertices are already right-handed.
        s<<R"(,{"mesh":)"<<1+t.mat.mode-Panel<<R"(,"matrix":[)"<<x.x<<",0,"<<-x.z<<",0,"
         <<"0,"<<t.f.y<<",0,0,"<<-z.x<<",0,"<<z.z<<",0,"<<t.a.x<<","<<t.a.y<<","<<-t.a.z<<",1]}";
    }
    s<<R"(],"meshes":[{"primitives":[)"
     <<R"({"attributes":{"POSITION":0,"COLOR_0":1},"indices":2,"material":0},)"
     <<R"({"attributes":{"POSITION":3,"COLOR_0":4,"TEXCOORD_0":6},"indices":5,"material":1},)"
     <<R"({"attributes":{"POSITION":7,"COLOR_0":8,"TEXCOORD_0":10},"indices":9,"material":2})";
    int baseAttr=11;
    for(int k=0;k<formCount;k++)baseAttr+=ranges[k].painted?4:3;
    for(int k=0;k<sheets;k++){
        int a=baseAttr+4*k;
        s<<R"(,{"attributes":{"POSITION":)"<<a<<R"(,"COLOR_0":)"<<a+1
         <<R"(,"TEXCOORD_0":)"<<a+3<<R"(},"indices":)"<<a+2<<R"(,"material":)"<<3+k<<"}";
    }
    s<<"]}";
    int nAttr=11;
    for(int k=0;k<formCount;++k){
        s<<R"(,{"name":")"<<forms[k].name<<R"(","primitives":[{"attributes":{"POSITION":)"<<nAttr
         <<R"(,"COLOR_0":)"<<nAttr+1;
        if(ranges[k].painted)s<<R"(,"TEXCOORD_0":)"<<nAttr+3;
        s<<R"(},"indices":)"<<nAttr+2<<R"(,"material":)"<<(ranges[k].painted?2:0)<<"}]}";
        nAttr+=ranges[k].painted?4:3;
    }
    s<<"],"
     <<R"("materials":[{"name":"City","doubleSided":true,"pbrMetallicRoughness":{"metallicFactor":0,"roughnessFactor":0.85}},)"
     <<R"({"name":"Garden","doubleSided":true,"alphaMode":"MASK","alphaCutoff":0.5,"pbrMetallicRoughness":{"metallicFactor":0,"roughnessFactor":1,"baseColorTexture":{"index":0}}},)"
     <<R"({"name":"Print and textile","doubleSided":true,"pbrMetallicRoughness":{"metallicFactor":0,"roughnessFactor":0.88,"baseColorTexture":{"index":1}}})";
    for(int k=0;k<sheets;k++)
        s<<R"(,{"name":")"<<(k>=loom::Fortis?"Ignis / ":k>=loom::HallCycle?"Dining / ":k>=loom::Pantry?"Kitchen / ":k>=loom::Azurite?"Houses / ":"Ignis / ")<<loom::names[k]<<R"(","doubleSided":true,"pbrMetallicRoughness":{"metallicFactor":0,"roughnessFactor":0.82,"baseColorTexture":{"index":)"<<2+k<<"}}}";
    s<<R"(],"images":[{"bufferView":4,"mimeType":"image/png"},{"bufferView":5,"mimeType":"image/png"})";
    for(int k=0;k<sheets;k++)s<<R"(,{"bufferView":)"<<6+k<<R"(,"mimeType":")"
        <<(k>=loom::Fortis?"image/png":"image/jpeg")<<R"("})";
    s<<R"(],"textures":[{"sampler":0,"source":0},{"sampler":0,"source":1})";
    for(int k=0;k<sheets;k++)s<<R"(,{"sampler":)"<<(loom::mapped(k)?1:2)<<R"(,"source":)"<<2+k<<"}";
    s<<R"(],"samplers":[{"magFilter":9729,"minFilter":9729,"wrapS":33071,"wrapT":33071},)"
     <<R"({"magFilter":9729,"minFilter":9987,"wrapS":33071,"wrapT":33071},)"
     <<R"({"magFilter":9729,"minFilter":9987,"wrapS":33648,"wrapT":33648}],)"
     <<R"("buffers":[{"byteLength":)"<<size<<R"(}],"bufferViews":[)";
    auto view=[&](uint32_t offset,uint32_t bytes,int target){
        s<<R"({"buffer":0,"byteOffset":)"<<offset<<R"(,"byteLength":)"<<bytes;
        if(target)s<<R"(,"target":)"<<target;
        s<<(target?"},":"}");
    };
    view(0,n*12,34962);view(n*12,n*4,34962);view(n*16,idx*4,34963);
    view(uvStart,bytesUV,34962);
    view(pngStart,pngBytes,0);s<<",";view(paintStart,paintBytes,0);
    for(int k=0;k<sheets;k++){s<<",";view(offset[k],bitmaps[k].bytes,0);}
    s<<R"(],"accessors":[)";
    auto layer=[&](int part,uint32_t first,uint32_t count,uint32_t begin,uint32_t len){
        auto& b=bounds[part];
        s<<R"({"bufferView":0,"byteOffset":)"<<12*first<<R"(,"componentType":5126,"count":)"<<count<<R"(,"type":"VEC3","min":[)"
         <<b.mn.x<<","<<b.mn.y<<","<<b.mn.z<<R"(],"max":[)"<<b.mx.x<<","<<b.mx.y<<","<<b.mx.z<<R"(]},)"
         <<R"({"bufferView":1,"byteOffset":)"<<4*first<<R"(,"componentType":5121,"normalized":true,"count":)"<<count<<R"(,"type":"VEC4"},)"
         <<R"({"bufferView":2,"byteOffset":)"<<4*begin<<R"(,"componentType":5125,"count":)"<<len<<R"(,"type":"SCALAR"})";
    };
    layer(0,0,n0,0,i0);s<<",";layer(1,n0,n1-n0,i0,i1-i0);
    s<<R"(,{"bufferView":3,"componentType":5126,"count":)"<<n1-n0<<R"(,"type":"VEC2"})";
    auto uvRange=[&](uint32_t start,uint32_t count){
        s<<R"(,{"bufferView":3,"byteOffset":)"<<start*8<<R"(,"componentType":5126,"count":)"<<count<<R"(,"type":"VEC2"})";
    };
    s<<",";layer(2,n1,n2-n1,i1,i2-i1);uvRange(n1-n0,n2-n1);
    for(int k=0;k<formCount;++k){
        const auto& g=ranges[k];s<<",";layer(3+k,g.first,g.count,g.begin,g.length);
        if(g.painted)uvRange(g.firstUV,g.count);
    }
    for(int k=0;k<sheets;k++){
        auto& g=cloth[k];s<<",";layer(3+MaxForms+k,g.first,g.count,g.begin,g.length);
        uvRange(g.firstUV,g.count);
    }
    s<<"]}";
    auto js=s.str();while(js.size()%4)js+=' ';
    std::ofstream file(path,std::ios::binary);file.exceptions(std::ios::badbit|std::ios::failbit);
    auto ui=[&](uint32_t a){file.write((const char*)&a,4);};
    ui(0x46546c67);ui(2);ui((uint32_t)js.size()+size+28);ui((uint32_t)js.size());ui(0x4e4f534a);file.write(js.data(),js.size());
    ui(size);ui(0x004e4942);file.write((char*)vertices.data(),12*n);file.write((char*)colors.data(),4*n);file.write((char*)indices.data(),idx*4);
    file.write((char*)uv.data(),bytesUV);file.write((char*)png.data(),pngBytes);
    file.write("\0\0\0",paintStart-pngStart-pngBytes);file.write((char*)print.data(),paintBytes);
    file.write("\0\0\0",offset[0]-paintStart-paintBytes);
    for(int k=0;k<sheets;k++){
        file.write((const char*)bitmaps[k].data,bitmaps[k].bytes);
        file.write("\0\0\0",offset[k+1]-offset[k]-bitmaps[k].bytes);
    }
    file.close();
    printf("GLB residences %d textures, %u bytes including alignment\n",sheets,size-offset[0]);
    printf("GLB %u vertices (%zu textured), %u triangles, %u PNG bytes\n",n,uv.size()/2,idx/3,pngBytes+paintBytes);
}
