#pragma once
// Small moving instances in a separate hierarchy. The city BVH and the
// static export never depend on the hour or the number of leaves.
namespace drift {
constexpr int capacity=896;
struct Blade {
    V mid,side,tip; // midrib centre and two unit tangents
    float size,fold,wet,afloat,shade;
    unsigned kind,key;
};
struct Branch {V low;int first;V high;int next;};
struct Grove {const Blade* blades;const Branch* nodes;int count;};
}
void setDrift(const drift::Blade*,int,const drift::Branch*,int);
