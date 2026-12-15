#pragma once
#include "drift.hpp"
// In metres and seconds. The street solver owns all water volumes.
// These shapes sample the discharge for one exposure only.
namespace eaves {
struct Bead {
    V a,b;
    float radius,opacity;
    unsigned key;
};
struct Crest {
    V origin;
    float age,energy;
    int next;
};
constexpr int cols=32,rows=88;
// 50 cm buckets cover -8..8 across the road and -6..38 along it.
HD int column(V p){return int(floorf(2*rain::across(p)+16));}
HD int row(V p){return int(floorf(2*rain::alongStreet(p)+12));}
struct Frame {
    const Bead* beads;
    const drift::Branch* tree;
    const int* first;
    const Crest* waves;
    int count;
    bool enabled;
};
}
void setDrops(eaves::Frame,int beads,int waves);
