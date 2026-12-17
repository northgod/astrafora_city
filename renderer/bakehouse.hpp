#pragma once
// Slot numbers follow the original geometry. Removing one edge degenerates
// a triangle in place, inside its old bounds, for *every* kind of ray.
namespace bake {
constexpr int trays=4,rolls=9*trays,lower=rolls,jars=lower+21,upper=jars+21,sticks=upper+21,items=sticks+10;
constexpr int crust=24, mouth=23,oldCuts=items;
static_assert(crust+rolls<=LookingGlass && mouth>JetWater && crust>mouth);
struct Face {V edge; int index,slot,mode;};
struct Point {
    float x,y,z;
    HD V at()const{return {x,y,z};}
};
inline Point point(V p){return {p.x,p.y,p.z};}
struct Site {Point flue,front,buns[rolls]; int address;};
struct Frame {
    int enabled;
    float flame,heat,smoke,steam[trays],flour[trays],breeze;
    unsigned mask[4];
    HD bool has(int id)const{return (mask[id>>5]>>(id&31))&1;}
};
void bind(const Site& site,const Face* faces,int n);
void publish(const Frame& scene);
} // namespace bake
