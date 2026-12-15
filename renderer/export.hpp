#pragma once
// Non-indexed, double-sided sRGB swatches converted to linear vertex colours. Right-handed, +Y up.
void exportGLB(const Mesh& m,const std::filesystem::path& path){
    if(std::filesystem::exists(path))throw std::runtime_error("Choose a new GLB file.");
    V mn=1e10f,mx=-1e10f;std::vector<V> vertices;
    std::vector<uint32_t> colors;vertices.reserve(m.tris.size()*3);colors.reserve(m.tris.size()*3);
    for(const auto& t:m.tris){
        V c=t.mat.albedo;
        auto u=[](float x){return (uint32_t)roundf(255*powf(sat(x),2.2f));};
        uint32_t col=u(c.x)|(u(c.y)<<8)|(u(c.z)<<16)|0xff000000;
        for(V p:{t.a,t.a+t.e,t.a+t.f}){
            p.z=-p.z;mn=lo(mn,p);mx=hi(mx,p);
            vertices.push_back(p);colors.push_back(col);
        }
    }
    uint32_t n=(uint32_t)vertices.size(),size=n*16;
    std::ostringstream stream;stream.precision(9);
    stream<<R"({"asset":{"version":"2.0","generator":"Scarlet Renderer"},"scene":0,"scenes":[{"nodes":[0]}],"nodes":[{"mesh":0,"name":"Astrafora Canal"}],"meshes":[{"primitives":[{"attributes":{"POSITION":0,"COLOR_0":1},"material":0}]}],"materials":[{"doubleSided":true,"pbrMetallicRoughness":{"metallicFactor":0,"roughnessFactor":0.85}}],"buffers":[{"byteLength":)"<<size
        <<R"(}],"bufferViews":[{"buffer":0,"byteLength":)"<<12*n<<R"(,"target":34962},{"buffer":0,"byteLength":)"<<n*4<<R"(,"byteOffset":)"<<n*12
        <<R"(,"target":34962}],"accessors":[{"bufferView":0,"componentType":5126,"count":)"<<n<<R"(,"type":"VEC3","min":[)"<<mn.x<<","<<mn.y<<","<<mn.z<<R"(],"max":[)"<<mx.x<<","<<mx.y<<","<<mx.z
        <<R"(]},{"bufferView":1,"componentType":5121,"normalized":true,"count":)"<<n<<R"(,"type":"VEC4"}]})";
    auto js=stream.str();while(js.size()%4)js+=' ';
    std::ofstream file(path,std::ios::binary);file.exceptions(std::ios::badbit|std::ios::failbit);
    auto ui=[&](uint32_t a){file.write((const char*)&a,4);};
    ui(0x46546c67);ui(2);ui((uint32_t)js.size()+size+28);ui((uint32_t)js.size());ui(0x4e4f534a);file.write(js.data(),js.size());
    ui(size);ui(0x004e4942);file.write((char*)vertices.data(),12*n);file.write((char*)colors.data(),4*n);file.close();
    printf("Wrote %u vertices\n",n);
}
