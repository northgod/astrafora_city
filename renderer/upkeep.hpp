#pragma once
// GPU address data, aligned with the existing gable orientation. No triangle
// or texture coordinate is needed for the additional layers of paint.
struct Upkeep {
    V p,f;
    float width,height,depth;
    float use,care,age,lot;
    int trade; // -1 private home, -2 distant massing, otherwise shop index
    unsigned char leaders=0; // 0 absent, 1 right side, 2 both sides
    signed char quay=-1;
    unsigned short pitchMM=0; // rise from the header, in mm
};
extern "C" void bindUpkeep(const Upkeep*,int);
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
