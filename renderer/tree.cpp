#include "core.hpp"
namespace {
struct Bounds {
    V low=1e15f, high=-1e15f;
    void add(V p){low=lo(low,p);high=hi(high,p);}
    void add(Bounds b){low=lo(low,b.low);high=hi(high,b.high);}
    float area()const{V d=hi(high-low,0);return d.x*d.y+d.y*d.z+d.z*d.x;}
};
struct Item {Bounds box;V center;int index;};
struct Builder {
    std::vector<Item> items;
    std::vector<Node> &nodes;
    int depth=0;
    void split(int index,int a,int b,int level){
        Bounds total,centers;
        for(int j=a;j<b;j++){total.add(items[j].box);centers.add(items[j].center);}
        nodes[index]={total.low,a,total.high,b-a};
        depth=std::max(depth,level);
        if(b-a<=5||level>=46)return;
        // Binned surface area heuristic. Children are adjacent, leaves refer to sorted triangles.
        constexpr int B=12;
        float best=1e32f,border=0;
        int axis=-1;
        for(int k=0;k<3;k++){
            float start=centers.low[k],range=centers.high[k]-start;
            if(range<.0001f)continue;
            Bounds bins[B],l,r;int counts[B]={},ln=0,rn=0;float scores[B]={};
            for(int j=a;j<b;j++){
                int id=std::min(B-1,int((items[j].center[k]-start)*(B/range)));
                counts[id]++;bins[id].add(items[j].box);
            }
            for(int j=0;j<B-1;j++){l.add(bins[j]);ln+=counts[j];scores[j]=l.area()*ln;}
            for(int j=B-1;j>0;j--){
                r.add(bins[j]);rn+=counts[j];float cost=r.area()*rn+scores[j-1];
                if(rn&&rn<b-a&&cost<best){best=cost;axis=k;border=start+range*j/B;}
            }
        }
        if(axis<0)return;
        int mid=int(std::partition(items.begin()+a,items.begin()+b,[&](const Item& it){return it.center[axis]<border;})-items.begin());
        if(mid<=a||mid>=b)mid=(a+b)/2;
        int left=int(nodes.size());nodes.resize(left+2);
        nodes[index].count=0;nodes[index].start=left;
        split(left,a,mid,level+1);split(left+1,mid,b,level+1);
    }
};
}
void Mesh::build(){
    if(tris.empty())throw std::runtime_error("empty mesh");
    Builder b{{},tree};tree.reserve(tris.size());tree.resize(1);b.items.reserve(tris.size());
    int i=0;for(auto &t:tris){
        Bounds bounds;bounds.add(t.a);bounds.add(t.a+t.e);bounds.add(t.a+t.f);
        bounds.low=bounds.low-V(.0002f);bounds.high=bounds.high+V(.0002f);
        b.items.push_back({bounds,(bounds.low+bounds.high)*.5f,i++});
    }
    b.split(0,0,i,0);
    std::vector<Tri> ordered;ordered.reserve(i);
    for(auto& item:b.items)ordered.push_back(tris[item.index]);tris.swap(ordered);
    printf("%d triangles, %zu nodes, depth %d, %zu lamps\n",i,tree.size(),b.depth,lamps.size());
}
bool Mesh::clear(V a,V b,float &distance)const{
    V d=unit(b-a);distance=len(b-a);bool visible=true;
    for(auto &tri:tris){
        V g=cross(d,tri.f),v=a-tri.a; float det=dot(tri.e,g);
        if(fabsf(det)<1e-10f)continue;
        float x=dot(g,v)/det; if(x<0||x>1)continue;
        V q=cross(v,tri.e);float y=dot(q,d)/det;if(y<0||x+y>1)continue;
        float z=dot(q,tri.f)/det;
        if(z>.0003f&&z<distance-.0003f){visible=false;distance=z;}
    }
    return visible;
}
