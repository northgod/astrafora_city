#pragma once
// GPU address data, aligned with the existing gable orientation. No triangle
// or texture coordinate is needed for the additional layers of paint.
HD float quarterLevels(float h){return fmaxf(2.f,fminf(6.f,floorf(h/3.08f+.5f)));}
struct Upkeep {
    V p,f;
    float width,height,depth;
    float use,care,age,lot;
    int trade; // -1 private home, -2 distant massing, otherwise shop index
    unsigned char leaders=0; // 0 absent, 1 right side, 2 both sides
    signed char quay=-1;
    unsigned char style=0,life=0,wardTone=0;
    float landing=0;
    unsigned short pitchMM=0; // rise from the header, in mm
};
extern "C" void bindUpkeep(const Upkeep*,int);
namespace booklight {
extern "C" void bindCourt(int,V,V,V,float,float,float,float,bool);
}
// School street. One shared frame for the display, the lamps and their light.
namespace bookseller {
constexpr float rise=.137f,rear=7.8f;
HD bool open(float hour){return hour<0||(hour>=8&&hour<18);}
HD V pendant(int i){
    return i==0?V(-.78f,2.198f,-3.08f):i==1?V(2.68f,2.205f,-5.23f):V(-2.51f,2.27f,-6.57f);
}
HD V cover(int i){return {1.896f+.329f*i,1.071f,.898f};}
constexpr float tilt=.338f,lift=.941f;
extern "C" void bindBookseller(V centre,bool enabled);
}
// Tagged, static triangles occupy a reserved part of the negative mode space.
// Cloth uses -1-index. Ordinary triangles (including tagged ones) remain below
// Card for traversal. Decode before shading, never in a per-BVH-node loop.
constexpr int HouseStart=-(1<<30),HouseStop=-(1<<29);
HD bool hasHouse(int k){return k>=HouseStart&&k<HouseStop;}
HD int baseMode(int k){return hasHouse(k)?(k-HouseStart)%Card:k;}
HD int readHouse(int& k){
    if(!hasHouse(k))return -1;
    int code=k-HouseStart;k=code%Card;return code/Card;
}
HD bool structural(int k){
    return k==Wood||k==Shingle||k==Wall||k==Stone||k==Marble||k==Brick||k==Gilt||k==Metal||k==Town;
}
HD int withHouse(int id,int k){return HouseStart+id*Card+k;}
