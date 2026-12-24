#pragma once
namespace housing {
enum Type{Cottage,Flats,Manor};
struct Site {int plot; Type type; float east,north,facing,half,depth;};
// With the same world axes as the orphanages. The third cottage looks
// across the lane, and the two gallery houses face away from the works.
constexpr Site sites[]={
    {5423,Cottage,1232.53f,163.21f,-1,5.62f,12.91f},
    {5413,Cottage,1263.44f,166.19f,-1,3.94f,14.34f},
    {5418,Cottage,1244.33f,202.68f, 1,4.12f,12.89f},
    {5466,Flats, 1277.70f,463.31f,-1,7.27f,11.12f},
    {5464,Flats, 1284.96f,448.21f,-1,5.62f,14.17f},
    {2152,Manor,-353.67f,520.81f,-1,9.67f,13.52f},
    // Continue the home lane, keeping the court of the children's home open.
    {5429,Cottage,1201.62f,160.23f,-1,4.84f,13.84f},
    {5427,Cottage,1217.07f,161.72f,-1,5.76f,11.12f},
    {5426,Cottage,1213.41f,199.70f,1,4.36f,13.05f},
    {5412,Cottage,1259.79f,204.17f,1,4.58f,13.13f},
    // The parallel lane south of the back gardens.
    {5431,Cottage,1188.31f,136.45f,1,4.72f,13.2f},
    {5430,Cottage,1203.76f,137.93f,1,4.24f,14.1f},
    {5428,Cottage,1219.22f,139.42f,1,4.83f,13.28f},
    {5424,Cottage,1234.68f,140.91f,1,4.36f,12.87f},
    {5420,Cottage,1250.14f,142.40f,1,4.97f,12.4f},
    {5414,Cottage,1265.59f,143.89f,1,5.38f,12.9f},
    {5425,Cottage,1238.34f,102.93f,-1,5.0f,11.37f},
    {5421,Cottage,1253.79f,104.42f,-1,5.63f,11.58f},
    {5415,Cottage,1269.25f,105.91f,-1,5.93f,11.02f},
    // Follow the bend in the old parcels on the west.
    {5068,Cottage,1160.70f,142.93f,1,4.02f,11.8f},
    {5064,Cottage,1154.50f,157.80f,1,4.13f,14.03f},
    {5060,Cottage,1148.29f,172.67f,1,5.62f,13.26f}
};
constexpr int n=int(std::size(sites));
enum Street {HomeLane, SouthLane, WestBend, Galleries, Estate, Streets};
constexpr Street street(int k){
    if(sites[k].type==Flats)return Galleries;
    if(sites[k].type==Manor)return Estate;
    return k<10?HomeLane:k<19?SouthLane:WestBend;
}
enum Detail { Rooms, Joinery, Fittings, Layers };
constexpr int pages=n*Layers;
constexpr int page(int house,Detail layer){return house+n*layer;}
inline bool before=false;
inline bool enabled(){return !previousTown&&!before;}
struct House:welfare::Position {
    Type type;
    int address=-1,annex=-1,built=0;
    float storey()const{return type==Manor?4.09f:type==Flats?3.34f:3.08f;}
    int steps()const{return type==Manor?24:type==Flats?19:18;}
    float start()const{return type==Manor?3.69f:3.14f;}
    float end()const{return start()+steps()*.266f;}
    float width()const{return type==Manor?1.854f:type==Flats?1.448f:1.067f;}
    float axis()const{return type==Flats?0:half-(type==Manor?2.064f:1.266f);}
};
inline House homes[n];
// The lot and its surveyed pose are stable even if the camera visits
// buildings in another order. The furnishing layouts live in Housing.
struct Recipe {
    struct Bloom { V base;float radius;int palette; };
    struct Opening { V sill,axis;float width,height;int panes; };
    struct Rail { V l,r;int divisions;float height; };
    struct Rose { V centre;float radius; };
    struct Shutter { V centre;float height; };
    House house{};
    uint32_t seed=0;
    std::vector<Bloom> blooms;
    std::vector<Opening> windows;
    std::vector<Rail> rails;
    std::vector<Shutter> shutters;
    std::vector<Rose> roses;
    size_t extraBytes()const{
        return blooms.capacity()*sizeof(Bloom)+windows.capacity()*sizeof(Opening)
            +rails.capacity()*sizeof(Rail)+shutters.capacity()*sizeof(Shutter)+roses.capacity()*sizeof(Rose);
    }
};
inline std::vector<int> refs;
inline void survey(){
    refs.assign(island.plots.size(),-1);
    for(int k=0;k<n;k++){
        auto s=sites[k];auto& r=homes[k];r=House{};
        const auto& q=island.plots.at(s.plot);
        if(fabsf(q[0]-s.east)>.06f||fabsf(q[1]-s.north)>.06f||refs[s.plot]>=0||
           welfare::refs.at(s.plot)>=0||q[4]<2*s.half+.81f||q[5]<s.depth+1.91f)
            throw std::runtime_error("Residential survey mismatch");
        if(enabled())refs[s.plot]=k;
        r.type=s.type;r.half=s.half;r.depth=s.depth;
        r.z=-unit(E*q[2]+N*q[3])*s.facing;r.x=rightOf(r.z);
        r.door=on(world(q[0],q[1])-r.z*(r.depth*.5f));
        r.rise=on(r.at(along(r.toe))).y-r.door.y+.207f;
    }
}
}
