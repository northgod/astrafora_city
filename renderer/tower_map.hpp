#pragma once
// The four elevation maps are in survey metres. Columns follow world
// east (S/N) or north (E/W). Fine courses at the foot, broad ones aloft.
namespace towerMap {
constexpr int W=144,H=128,area=W*H,cells=4*area,bins=24,rays=8;
constexpr int layers=4,years[layers]={0,1,3,5};
// The first four slots stay compatible with the locked clock study.
constexpr int stored=layers+3; // century, millennium, launch value
HD float height(int j){
    return j<64?j*.125f:j<88?8.f+(j-64)*.5f:20.f+(j-88)*3.f;
}
HD float row(float y){
    return (y<8?y*8:y<20?64+(y-8)*2:88+(y-20)/3)-.5f;
}
HD float at(int i){return (i+.5f)*.25f-18;}
HD int index(int side,int i,int j){return side*area+j*W+i;}
struct Exposure {
    float depth,rain,ledge;
    float sun[bins]; // equivalent hours at normal incidence under clear skies
};
// Packed samples stay resident. Depth is shared by all four ages. A zero
// depth is an opening. Moss, water marks and moisture are linear indices.
struct Sample {unsigned char moss,mark,damp,depth;};
}

namespace cityMap {
// 8 compass sectors and sky-facing surfaces. The daily water balance
// is shared by surfaces with the same incidence, shelter and drip edge.
constexpr int sectors=9,solar=16,slants=4,edges=3;
constexpr int classes=sectors*solar*slants*edges;
constexpr int bands=3,count=classes*bands; // field, plinth, drainage path
HD int key(int bearing,int light,int rain,int lip){
    return bearing+sectors*(light+solar*(rain+slants*lip));
}
struct Face {short signedKey,foot;}; // sign selects exterior, foot in 1/32 m
struct State {
    const Face *surface;
    const towerMap::Sample *weather;
    int years;
};
static_assert(sizeof(Face)==4&&sizeof(towerMap::Sample)==4);
}
