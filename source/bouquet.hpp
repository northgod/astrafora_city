#pragma once
// Four reusable models for the renderer. The cards in flora.hpp are still
// the distant representation. Distances in each model are relative to its box.
#include "flex.hpp"
#include "breeze.hpp"
extern "C" void bindPlants(const Plant*,int,const LeafFace*,int,const FlexFace*,int);
extern "C" const Pose* evaluateTips(float time){
    // The reusable close-up meshes share one exposure on the school lane.
    auto& flow=squall::current;
    return garden::stems.solve(flow.clock(time),flexibleWind,flow.power(rain::world(0,10),time,.12f));
}

namespace garden {
struct Vertex { V p,n,uv;uint16_t bone=65535; };
struct Bouquet : Mesh {
    uint32_t seed;
    std::vector<LeafFace>& faces;
    std::vector<V> colours;
    int kind;
    uint16_t bone=0;
    size_t firstJoint=stems.joints.size();
    Bouquet(int variant,std::vector<LeafFace>& attributes):
        seed(scramble(5791+variant*372)),faces(attributes),kind(variant){}
    float pick(float a,float b){return a+(b-a)*rnd(seed);}
    void facet(Vertex a,Vertex b,Vertex c,V colour){
        V u=b.p-a.p,v=c.p-a.p;
        if(len(cross(u,v))<1.e-9f)return;
        // Mesh::build sorts the triangles. Carry the attribute key through
        // the sort in a spare component, then restore the pigment below.
        tris.push_back({a.p,u,v,Paint(V(float(faces.size())),Botanical)});
        auto bind=[&](Vertex v){return v.bone==65535?bone:v.bone;};
        stems.skin.push_back({a.p,u,v,bind(a),bind(b),bind(c),uint16_t(kind),-1});
        colours.push_back(colour);
        faces.push_back({a.n,b.n-a.n,c.n-a.n,a.uv,
                        V(b.uv.x-a.uv.x,b.uv.y-a.uv.y,0),V(c.uv.x-a.uv.x,c.uv.y-a.uv.y,0)});
    }
    // The curled tip and the central fold are geometry. The veins and the
    // change of colour from throat to petal edge are evaluated on the GPU.
    void blade(V root,V axis,V normal,float length,float width,float rise,
               float curl,V colour,int type,float phase){
        V across=unit(cross(axis,normal));
        const bool petal=type>=2;
        constexpr int steps=6,cuts=4;
        Vertex grid[steps+1][cuts+1];
        float bow=pick(-.17f,.17f),twist=pick(-.24f,.24f);
        for(int j=0;j<=steps;j++){
            float t=petal?.5f-.5f*cosf(pi*j/steps):float(j)/steps;
            float arc=sqrtf(fmaxf(0.f,4*t*(1-t)));
            float w=petal?(.085f+1.97f*sqrtf(t*(1-.90f*t))*(.49f+.73f*t)):(.015f+arc*(1.12f-.63f*t));
            float h=rise*t+curl*t*t;
            for(int i=0;i<=cuts;i++){
                float s=2.f*i/cuts-1.f;
                float scallop=petal?(.051f-.22f*s*s-.076f*expf(-17.f*s*s))*t*t*t*t:0;
                float y=petal?.29f*s*s-.123f*cosf(s*4.7f+phase)*t:
                              .29f*fabsf(s)-.105f*s*s+.056f*sinf(t*7+phase)*s;
                float edge=petal?0:.033f*sinf(14.f*t+phase)*fabsf(s);
                V p=root+axis*(length*(t+scallop))+
                    across*(width*(s*w*(1+edge)+bow*t*t))+
                    normal*(h+width*w*(y+s*twist*t));
                grid[j][i]={p,{},V(s,t,float(type))};
            }
        }
        if(!petal){
            // A ribbon can bend down over a pot. Walk outwards along its
            // midrib rather than deriving a weight from world-space height.
            uint16_t link=bone;
            for(int j=1;j<=steps;j++){
                float u=j/float(steps);
                link=stems.link(link,grid[j][cuts/2].p,across,.078f*flex::weight(u),
                                .14f+.14f*u,phase);
                for(auto& v:grid[j])v.bone=link;
            }
        }
        for(int j=0;j<=steps;j++)for(int i=0;i<=cuts;i++){
            V dx=grid[j][std::min(i+1,cuts)].p-grid[j][std::max(i-1,0)].p;
            V dy=grid[std::min(j+1,steps)][i].p-grid[std::max(j-1,0)][i].p;
            grid[j][i].n=unit(cross(dx,dy));
        }
        for(int j=0;j<steps;j++)for(int i=0;i<cuts;i++){
            auto &a=grid[j][i],&b=grid[j][i+1],&c=grid[j+1][i+1],&d=grid[j+1][i];
            facet(a,b,c,colour);facet(a,c,d,colour);
        }
    }
    void stem(V a,V b,float radius,uint16_t low,uint16_t high){
        V v=unit(b-a),x=tangent(v),z=cross(v,x),green=rgb(0x557038);
        auto point=[&](int i,int j){
            float t=(i%5)*tau/5;
            V n=x*cosf(t)+z*sinf(t);
            return Vertex{(j?b:a)+n*radius,n,V(0,float(j),0),j?high:low};
        };
        for(int i=0;i<5;i++){
            auto p=point(i,0),q=point(i+1,0),r=point(i+1,1),s=point(i,1);
            facet(p,q,r,green);facet(p,r,s,green);
        }
    }
    void pollen(V p,V n,float r,V color,int seg){
        V x=tangent(n),z=cross(n,x);
        auto point=[&](int i,float a){
            float t=(i%seg)*tau/seg;
            V v=x*cosf(t)+z*sinf(t);
            return Vertex{p+(v*sinf(a)+n*(.7f*cosf(a)))*r,unit(v*sinf(a)+n*cosf(a)),V(0,cosf(a),4)};
        };
        for(int j=0;j<3;j++)for(int i=0;i<seg;i++){
            float a=j*.576f,b=a+.576f;
            facet(point(i,a),point(i,b),point(i+1,b),color);
            if(j)facet(point(i,a),point(i+1,b),point(i+1,a),color);
        }
    }
    void head(V p,V n,float r,int flower){
        V x=tangent(n),z=cross(n,x);
        int count=kind==0?5:kind==1?9:6;
        float start=pick(0,tau);
        int type=flower%6==0?3:2;
        for(int j=0;j<count;j++){
            float t=start+tau*(j+pick(-.046f,.046f))/count;
            V d=x*cosf(t)+z*sinf(t);
            float w=r*(kind==1?.216f:kind==0?.441f:.344f);
            float open=pick(.31f,.72f)+.086f*sinf(start+t*3.f);
            blade(p+d*(.035f*r),d,n,r*pick(.82f,1.03f),w,open*r,
                  r*(kind==2?-.16f:-.36f),V(pick(.83f,1.08f)),type,t);
        }
        float c=r*(kind==2?.165f:.205f);
        pollen(p+n*.0036f,n,c,rgb(0xcb6524),12);
        for(int i=0;i<10;i++){
            float t=i*tau/10+start;
            V q=p+n*(.0036f+c*(.49f+.09f*cosf(i*1.87f)))+(x*cosf(t)+z*sinf(t))*(.765f*c);
            pollen(q,n,.137f*c,rgb(i%2?0xffb837:0xffdc78),6);
        }
    }
    void grow(){
        // Lower leaves spill over the rim. Outer stems lean outwards while
        // the taller centre flowers face slightly different patches of sky.
        const int shoots=kind==3?32:24;
        for(int i=0;i<shoots;i++){
            float phase=i*2.399963f+pick(-.20f,.20f);
            V dir=disk(phase);
            float rad=sqrtf((i+.5f)/shoots)*.363f;
            float height=.321f-rad*rad*1.55f+pick(-.07f,.083f);
            V root=dir*(.60f*rad)-up(.297f);
            V elbow=dir*(.76f*rad)+up(-.018f-rad*.12f);
            V tip=dir*rad+up(height);
            V line[]={root,mix(root,elbow,.5f),elbow,mix(elbow,tip,.5f),tip};
            uint16_t node[5]={};
            float length=len(elbow-root)+len(tip-elbow),distance=0;
            V axis=disk(.41f+.35f*sinf(phase));
            for(int j=1;j<=4;j++){
                distance+=len(line[j]-line[j-1]);
                float u=distance/length;
                node[j]=stems.link(node[j-1],line[j],axis,.122f*length*1.72f*flex::weight(u),
                                   u*.185f,phase);
                stem(line[j-1],line[j],j<=2?.005f:.0036f,node[j-1],node[j]);
            }
            for(int j=0;j<5;j++){
                float plane=phase+(j%2?-1:1)*pick(.53f,1.62f);
                V a=disk(plane);
                float u=(j+.42f)/6.f;
                V p=j==0?mix(root,elbow,.76f):mix(elbow,tip,u*.88f);
                bone=node[j==0?1:u*.88f<.5f?2:3];
                float length=pick(.114f,.195f)*(1-.075f*j);
                float width=length*pick(.25f,.43f);
                V col=rgb((j+i)%3==0?0x779944:(i%2?0x49804b:0x558541));
                V normal=unit(up()+disk(plane+pi*.5f)*pick(-.58f,.58f));
                blade(p,a,normal,length,width,length*pick(.72f,1.18f),
                      length*(j==0?-1.42f:pick(-.89f,-.24f)),col*pick(.75f,1.14f),1,phase);
            }
            if(rad>.25f&&i%3!=1){
                // Leaves growing away from the crown arch over the terracotta.
                V a=unit(dir+disk(phase+pi*.5f)*pick(-.31f,.31f));
                float length=.479f-rad*.71f;
                bone=node[2];
                blade(elbow,a,up(),length,length*.262f,.21f,pick(-.47f,-.35f),
                      rgb(i%2?0x487042:0x61873a),1,phase);
            }
            if(kind!=3&&i%7!=4){
                V n=unit(dir*pick(.45f,1.16f)+up(pick(.48f,1.14f)));
                bone=node[4]; // The flower head keeps its form.
                head(tip,n,pick(.051f,.085f),i);
            }
        }
        finish();
    }
    void finish(){
        V reach;
        for(const auto& t:tris)for(V p:{t.a,t.a+t.e,t.a+t.f})reach=hi(reach,hi(p,-p));
        float scale=.488f/fmaxf(reach.y,fmaxf(reach.x,reach.z));
        for(auto& t:tris){t.a=t.a*scale;t.e=t.e*scale;t.f=t.f*scale;}
        for(size_t i=firstJoint;i<stems.joints.size();i++)stems.joints[i].root=stems.joints[i].root*scale;
        build();
        auto& box=tree[0];
        for(int i=0;i<3;i++)if(box.low[i]<-.5f||box.high[i]>.5f)throw std::runtime_error("Plant bounds");
        int firstFace=int(faces.size()-colours.size());
        for(auto& t:tris){
            int k=int(t.mat.albedo.x);
            auto& binding=stems.skin.at(k);
            binding.a=t.a;binding.e=t.e;binding.f=t.f;binding.index=int(&t-tris.data());
            t.mat=Paint(colours.at(k-firstFace),k);
        }
    }
};
#include "bough.hpp"
inline void upload(const Mesh& city,bool auditOnly=false){
    stems=FrameSet{};
    std::vector<LeafFace> faces;
    auto send=[&](int i,const Bouquet& plant){
        if(i<0||i>=PlantForms||plant.tree.size()>0xffffff)throw std::runtime_error("Plant node overflow");
        if(!auditOnly)sendForm(MaxForms+i,plant.tris.data(),int(plant.tris.size()),plant.tree.data(),
                 int(plant.tree.size()),nullptr,nullptr,0,0);
    };
    int counts[TreeForms]={};
    for(const auto& p:city.plants)if(p.rig>=0)++counts[p.frame.mat.mode-Panel-MaxForms-FlowerForms];
    int total=0;
    for(int n:counts)total+=n;
    for(int i=0;i<FlowerForms;i++){
        Bouquet plant(i,faces);plant.grow();send(i,plant);
    }
    size_t flowers=faces.size();
    printf("GARDEN %zu clusters, %zu shared faces, %d variants\n",city.plants.size()-total,flowers,FlowerForms);
    if(total){
        for(int i=0;i<TreeForms;i++){
            Bough branch(i,faces);branch.grow();send(FlowerForms+i,branch);
            printf("BOUGH %d %d trees %zu faces\n",i,counts[i]/9,branch.tris.size());
        }
        printf("CANOPY %d branches, %zu shared faces, %d variants\n",total,faces.size()-flowers,TreeForms);
    }
    if(stems.skin.size()!=faces.size())throw std::runtime_error("Plant skin count");
    for(const auto& f:stems.skin)if(f.index<0||f.form>=PlantForms)throw std::runtime_error("Plant skin index");
    if(auditOnly)stems.check();
    else bindPlants(city.plants.data(),int(city.plants.size()),faces.data(),int(faces.size()),
                    stems.skin.data(),int(stems.joints.size()));
}
} // namespace garden
