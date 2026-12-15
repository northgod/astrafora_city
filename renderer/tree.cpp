#include "core.hpp"
#include <atomic>
#include <future>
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
    std::atomic<int> depth{0},used{1};
    Builder(std::vector<Node>& n):nodes(n){}
    void split(int index,int a,int b,int level){
        Bounds total,centers;
        for(int j=a;j<b;j++){total.add(items[j].box);centers.add(items[j].center);}
        nodes[index]={total.low,a,total.high,b-a};
        int was=depth.load();while(was<level&&!depth.compare_exchange_weak(was,level)){};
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
        int left=used.fetch_add(2);
        nodes[index].count=0;nodes[index].start=left;
        if(level<3&&b-a>60000){
            auto job=std::async(std::launch::async,[=]{split(left,a,mid,level+1);});
            split(left+1,mid,b,level+1);job.get();
        }else{split(left,a,mid,level+1);split(left+1,mid,b,level+1);}
    }
};
}
void Mesh::build(){
    if(tris.empty())throw std::runtime_error("empty mesh");
    Builder b(tree);tree.resize(2*tris.size());b.items.reserve(tris.size());
    int i=0;for(auto &t:tris){
        Bounds bounds;bounds.add(t.a);bounds.add(t.a+t.e);bounds.add(t.a+t.f);
        if(t.mat.mode>=Card)bounds.add(t.a+t.e+t.f);
        bounds.low=bounds.low-V(.0002f);bounds.high=bounds.high+V(.0002f);
        b.items.push_back({bounds,(bounds.low+bounds.high)*.5f,i++});
    }
    b.split(0,0,i,0);tree.resize(b.used.load());
    std::vector<Tri> ordered;ordered.reserve(i);
    for(auto& item:b.items)ordered.push_back(tris[item.index]);tris.swap(ordered);
    printf("%d primitives (%zu leaf patches), %zu nodes, depth %d, %zu lamps\n",i,patches,tree.size(),b.depth.load(),lamps.size());
}
// Use the same geometry as the GPU for the longer street inspections.
bool Mesh::clear(V a,V b,float &distance)const{
    V d=unit(b-a);distance=len(b-a);
    if(tree.empty())throw std::runtime_error("Missing spatial index");
    const V inv(1/(fabsf(d.x)<1e-10f?1e-10f:d.x),1/(fabsf(d.y)<1e-10f?1e-10f:d.y),1/(fabsf(d.z)<1e-10f?1e-10f:d.z));
    int stack[64]={0},n=1;bool visible=true;
    while(n){
        const auto& node=tree[stack[--n]];
        V u=(node.low-a)*inv,v=(node.high-a)*inv,l=lo(u,v),h=hi(u,v);
        if(fmaxf(0,fmaxf(l.x,fmaxf(l.y,l.z)))>fminf(distance,fminf(h.x,fminf(h.y,h.z))))continue;
        if(!node.count){stack[n++]=node.start;stack[n++]=node.start+1;continue;}
        for(int j=node.start;j<node.start+node.count;j++){
            const auto& tri=tris[j];V g=cross(d,tri.f),s=a-tri.a; float det=dot(tri.e,g);
            if(fabsf(det)<1e-10f)continue;
            // A vertical ray may land exactly on a radial seam. Permit only roundoff at a shared edge.
            constexpr float epsilon=2e-6f;
            float x=dot(g,s)/det; if(x< -epsilon||x>1+epsilon)continue;
            V q=cross(s,tri.e);float y=dot(q,d)/det;if(y< -epsilon||(tri.mat.mode>=Card?y:x+y)>1+epsilon)continue;
            float z=dot(q,tri.f)/det;
            if(z>.0003f&&z<distance-.0003f){
                if(tri.mat.mode>=Card&&!atlasSample(atlas.data(),tri.mat.mode,x,y))continue;
                visible=false;distance=z;
            }
        }
    }
    return visible;
}
