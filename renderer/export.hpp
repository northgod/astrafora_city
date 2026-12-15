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
void exportGLB(const Mesh& m,const std::filesystem::path& path){
    if(std::filesystem::exists(path))throw std::runtime_error("Choose a new GLB file.");
    V mn=1e10f,mx=-1e10f;std::vector<V> vertices;
    std::vector<uint32_t> colors;vertices.reserve(m.tris.size()*3);colors.reserve(m.tris.size()*3);
    std::vector<uint32_t> indices;indices.reserve(m.tris.size()*3);
    std::unordered_map<Key,uint32_t,KeyHash> ids;ids.reserve(34000);
    for(const auto& t:m.tris){
        if(ids.size()>32000)ids.clear();
        V c=t.mat.albedo;
        auto u=[](float x){return (uint32_t)roundf(255*powf(sat(x),2.2f));};
        uint32_t col=u(c.x)|(u(c.y)<<8)|(u(c.z)<<16)|0xff000000;
        for(V p:{t.a,t.a+t.e,t.a+t.f}){
            p.z=-p.z;mn=lo(mn,p);mx=hi(mx,p);
            auto id=ids.emplace(Key{p,col},uint32_t(vertices.size()));
            if(id.second){vertices.push_back(p);colors.push_back(col);}
            indices.push_back(id.first->second);
        }
    }
    uint32_t n=(uint32_t)vertices.size(),idx=(uint32_t)indices.size(),size=n*16+4*idx;
    std::ostringstream stream;stream.precision(9);
    stream<<R"({"asset":{"version":"2.0","generator":"Scarlet Renderer"},"scene":0,"scenes":[{"nodes":[0]}],"nodes":[{"mesh":0,"name":"Astrafora City"}],"meshes":[{"primitives":[{"attributes":{"POSITION":0,"COLOR_0":1},"indices":2,"material":0}]}],"materials":[{"doubleSided":true,"pbrMetallicRoughness":{"metallicFactor":0,"roughnessFactor":0.85}}],"buffers":[{"byteLength":)"<<size
        <<R"(}],"bufferViews":[{"buffer":0,"byteLength":)"<<12*n<<R"(,"target":34962},{"buffer":0,"byteLength":)"<<n*4<<R"(,"byteOffset":)"<<n*12
        <<R"(,"target":34962},{"buffer":0,"byteLength":)"<<idx*4<<R"(,"byteOffset":)"<<n*16<<R"(,"target":34963}],"accessors":[{"bufferView":0,"componentType":5126,"count":)"<<n<<R"(,"type":"VEC3","min":[)"<<mn.x<<","<<mn.y<<","<<mn.z<<R"(],"max":[)"<<mx.x<<","<<mx.y<<","<<mx.z
        <<R"(]},{"bufferView":1,"componentType":5121,"normalized":true,"count":)"<<n<<R"(,"type":"VEC4"},{"bufferView":2,"componentType":5125,"count":)"<<idx<<R"(,"type":"SCALAR"}]})";
    auto js=stream.str();while(js.size()%4)js+=' ';
    std::ofstream file(path,std::ios::binary);file.exceptions(std::ios::badbit|std::ios::failbit);
    auto ui=[&](uint32_t a){file.write((const char*)&a,4);};
    ui(0x46546c67);ui(2);ui((uint32_t)js.size()+size+28);ui((uint32_t)js.size());ui(0x4e4f534a);file.write(js.data(),js.size());
    ui(size);ui(0x004e4942);file.write((char*)vertices.data(),12*n);file.write((char*)colors.data(),4*n);file.write((char*)indices.data(),idx*4);file.close();
    printf("Wrote %u vertices\n",n);
}
