#pragma once
// Built and consumed by the same object files. Resource 8724 is deliberately
// independent of the renderer's camera order and contains no mesh buffers.
namespace staging {
constexpr int catalogueId=8724;
constexpr uint32_t format=0x32524841; // AHR2, one bank per detail layer
constexpr uint32_t homesCount=city::housing::pages;
static_assert(std::extent_v<decltype(Mesh::lastRoom)> == city::housing::Layers);
inline uint32_t pageKey(int k){
    return city::housing::sites[k%city::housing::n].plot | (uint32_t(k/city::housing::n)<<24);
}

inline void compileRooms(const Mesh& m){
    // The standalone public build has no parent project's janitor. Only
    // the bootstrap executable, in its own build directory, writes an index.
    wchar_t exe[4096]{};
    auto length=GetModuleFileNameW(nullptr,exe,DWORD(std::size(exe)));
    if(m.roomIndex.size()!=homesCount||m.fromCatalogue()||
       FindResourceW(nullptr,MAKEINTRESOURCEW(catalogueId),MAKEINTRESOURCEW(10))||
       !length||length>=std::size(exe)||!std::filesystem::equivalent(exe,L"RoomCompiler.exe")||
       std::filesystem::exists("rooms.idx"))
        throw std::runtime_error("Room index is generated only in a fresh build");
    std::ofstream file;
    file.exceptions(std::ios::failbit|std::ios::badbit);
    file.open("rooms.idx",std::ios::binary);
    auto put=[&](const void* ptr,size_t n){file.write(static_cast<const char*>(ptr),std::streamsize(n));};
    auto u32=[&](uint32_t n){put(&n,4);};
    u32(format);u32(homesCount);
    for(int k=0;k<int(homesCount);k++){
        const auto& r=m.roomIndex[k];
        auto& q=m.tree.at(m.roomPages[k].root);
        u32(pageKey(k));
        u32(uint32_t(r.faceCount()));u32(uint32_t(r.nodeCount()));
        put(&q.low,sizeof(V));put(&q.high,sizeof(V));
        put(r.order.data(),4*r.order.size());put(r.leaves.data(),2*r.leaves.size());
    }
    file.close();
}
inline void loadRooms(Mesh& m){
    auto id=FindResourceW(nullptr,MAKEINTRESOURCEW(catalogueId),MAKEINTRESOURCEW(10));
    auto ptr=id?static_cast<const unsigned char*>(LockResource(LoadResource(nullptr,id))):nullptr;
    if(!ptr)throw std::runtime_error("Missing room index. Rebuild the viewer.");
    size_t remaining=SizeofResource(nullptr,id);
    auto take=[&](size_t bytes){
        if(bytes>remaining)throw std::runtime_error("Short room index");
        auto p=ptr;ptr+=bytes;remaining-=bytes;return p;
    };
    auto u32=[&](){uint32_t v;std::memcpy(&v,take(4),4);return v;};
    if(u32()!=format||u32()!=homesCount)throw std::runtime_error("Unexpected room index format");
    m.roomIndex.resize(homesCount);
    for(int k=0;k<int(homesCount);k++){
        auto& r=m.roomIndex[k];
        if(u32()!=pageKey(k))throw std::runtime_error("Detail index order mismatch");
        r.faces=u32();r.nodes=u32();
        if(!r.faces||r.faces>1000000||!r.nodes||r.nodes>=2*r.faces)
            throw std::runtime_error("Invalid recipe size");
        std::memcpy(&r.bounds.low,take(sizeof(V)),sizeof(V));
        std::memcpy(&r.bounds.high,take(sizeof(V)),sizeof(V));
        r.packed=take(4*r.faces+2*r.nodes);
    }
    if(remaining)throw std::runtime_error("Trailing room index data");
    m.emitRoom=city::Block::Housing::replay;
}
}
