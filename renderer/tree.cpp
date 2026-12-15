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
        Bounds bounds;
        if(t.mat.mode<0){
            auto &s=seams.at(-1-t.mat.mode);
            for(int k:{s.a,s.b,s.c}){
                auto &v=threads[k];V reach=motionMargin(v);
                bounds.add(v.rest-reach);bounds.add(v.rest+reach);
            }
        }else if(t.mat.mode>=Panel){
            const auto& f=forms[t.mat.mode-Panel];
            for(int j=0;j<8;j++){
                auto &root=f.tree[0];
                V p((j&1?root.high:root.low).x,(j&2?root.high:root.low).y,(j&4?root.high:root.low).z);
                bounds.add(toWorld(t,p));
            }
        }else{
            bounds.add(t.a);bounds.add(t.a+t.e);bounds.add(t.a+t.f);
            if(t.mat.mode>=Card)bounds.add(t.a+t.e+t.f);
        }
        bounds.low=bounds.low-V(.0002f);bounds.high=bounds.high+V(.0002f);
        b.items.push_back({bounds,(bounds.low+bounds.high)*.5f,i++});
    }
    b.split(0,0,i,0);tree.resize(b.used.load());
    std::vector<Tri> ordered;ordered.reserve(i);
    for(auto& item:b.items)ordered.push_back(tris[item.index]);tris.swap(ordered);
    for(int j=0;j<i;++j)if(tris[j].mat.mode<0)seams[-1-tris[j].mat.mode].tri=j;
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
            const auto& tri=tris[j];
            if(tri.mat.mode>=Panel){
                V p=toLocal(tri,a-tri.a),u=toLocal(tri,d);
                float local=0;
                if(!forms[tri.mat.mode-Panel].clear(p,p+u*distance,local)){
                    distance=local/len(u);visible=false;
                }
                continue;
            }
            V g=cross(d,tri.f),s=a-tri.a; float det=dot(tri.e,g);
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

// Precompute orthographic visibility on both faces, after partitioning
// the master BVH. Empty 8x8 blocks have no allocated texels. A sample
// identifies a real triangle and its depth across the unit volume.
void Form::bake(){
    build();
    if(tris.size()>=65535)throw std::runtime_error("Master exceeds 16-bit index");
    const int size=mapSize,grid=mapSize/Cell;
    if(size<=0||size%Cell||size>BakeSize)throw std::runtime_error("Invalid relief map size");
    index.clear();samples.assign(1,0);
    size_t live=0;
    for(int face=0;face<2;face++){
        std::vector<unsigned> slab(size*size,0);
        for(unsigned i=0;i<tris.size();++i){
            auto &t=tris[i];
            V a=t.a,b=a+t.e,c=a+t.f;
            V l=lo(a,lo(b,c)),h=hi(a,hi(b,c));
            if(l.x<-.5001f||l.y<-.5001f||l.z<-.5001f||h.x>.5001f||h.y>.5001f||h.z>.5001f)
                throw std::runtime_error("Master out of bounds: "+name+" "+std::to_string(i)+" xyz "+std::to_string(l.x)+","+std::to_string(l.y)+","+std::to_string(l.z)+" to "+std::to_string(h.x)+","+std::to_string(h.y)+","+std::to_string(h.z));
            float det=t.e.x*t.f.y-t.e.y*t.f.x;
            if(fabsf(det)<1e-12f)continue;
            auto cell=[size](float x){return std::clamp(int((x+.5f)*size),0,size-1);};
            for(int j=cell(l.y);j<=cell(h.y);++j)for(int k=cell(l.x);k<=cell(h.x);++k){
                float x=(k+.5f)/size-.5f-a.x,y=(j+.5f)/size-.5f-a.y;
                float u=(x*t.f.y-y*t.f.x)/det,v=(y*t.e.x-x*t.e.y)/det;
                if(u<-.00001f||v<-.00001f||u+v>1.00001f)continue;
                auto &pixel=slab[j*size+k];
                unsigned z=unsigned(sat(.5f+a.z+t.e.z*u+t.f.z*v)*65535+.5f);
                if(!pixel||(face?z>(pixel>>16):z<(pixel>>16)))pixel=(z<<16)|(i+1);
            }
        }
        for(int y=0;y<grid;y++)for(int x=0;x<grid;x++){
            unsigned base=unsigned(samples.size()),opaque=0;
            for(int row=0;row<Cell;row++)for(int col=0;col<Cell;col++){
                auto texel=slab[(y*Cell+row)*size+x*Cell+col];
                samples.push_back(texel);opaque+=texel!=0;
            }
            if(!opaque)samples.resize(base);
            index.push_back(opaque?base:0);
            live+=opaque;
        }
    }
    if(!live||!tree.size())throw std::runtime_error("Invalid master");
    printf("MASTER %s: %zu faces, %.2f%% holes, %.2f%% empty blocks, %zu bytes\n",name.c_str(),tris.size(),
        100.-50.*live/(size*size),100.*std::count(index.begin(),index.end(),0)/index.size(),
        sizeof(unsigned)*(samples.size()+index.size())+tree.size()*sizeof(Node)+tris.size()*sizeof(Tri));
}
