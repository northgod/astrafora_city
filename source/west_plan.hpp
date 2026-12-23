#pragma once
// Two survey frames. x = downstream along the local reach, z = left bank.
// The fall is inlet.dropAt (38% of 490.613 m), not the city wall crossing.
namespace intake {
const V gate=world(-1683.6484f,560.9263f),pond=world(-1420,441);
const V D=unit(E*.87178547f-N*.48988784f),L=rightOf(D);
const V A=unit(E*.8660254f-N*.5f),B=rightOf(A);
inline V at(float x,float y,float z){return gate+D*x+up(y)+L*z;}
inline V pool(float x,float y,float z){return pond+A*x+up(y)+B*z;}
inline V strike(int i){return at(1.1f,.49f,(i<2?-1.f:1.f)*((i&1)?12.44f:6.68f));}
inline V landing(){return pool(-28,.5f,32);}

// Break up only the water triangles at the sill. The coarse survey averages
// the 58 cm step across the canal. Keep the central boat chute on a long
// grade. Both ray tracing and the route sampler use these very same faces.
template<class Face>
void refine(std::vector<V>& vertices,std::vector<Face>& faces){
    auto x=[](V p){return dot(p-gate,D);};
    auto z=[](V p){return dot(p-gate,L);};
    auto level=[&](V p){
        float u=x(p),v=fabsf(z(p));
        float influence=smooth(22,11,fabsf(u))*smooth(23,17,v);
        float fall=sat(u/.82f);
        float spill=smooth(3.28f,4.16f,v);
        float step=.8334f-.58f*(smooth(-11,11,u)*(1-spill)+fall*fall*spill);
        p.y+=(step-p.y)*influence;
        return p;
    };
    using Poly=std::vector<V>;
    const size_t original=faces.size();
    int count=0;
    for(size_t i=0;i<original;i++){
        Face t=faces[i];if(t[3]<256)continue;
        V a=vertices[t[0]],b=vertices[t[1]],c=vertices[t[2]];
        if(sq(a-gate)>200*200)continue;
        auto outside=[&](auto s,float w){return std::min({s(a),s(b),s(c)})>w||std::max({s(a),s(b),s(c)})< -w;};
        if(outside(x,22)||outside(z,23))continue;
        std::vector<Poly> polys{{a,b,c}};
        auto split=[&](auto s,float cut){
            for(size_t j=0,n=polys.size();j<n;j++){
                auto& poly=polys[j];Poly low,high;
                V p=poly.back();float d=s(p)-cut;
                for(V q:poly){
                    float h=s(q)-cut;
                    if(d*h<0){
                        V v=p+(q-p)*(d/(d-h));
                        low.push_back(v);high.push_back(v);
                    }
                    if(h<=0)low.push_back(q);
                    if(h>=0)high.push_back(q);
                    p=q;d=h;
                }
                if(low.size()>=3&&high.size()>=3){
                    poly=std::move(low);polys.push_back(std::move(high));
                }
            }
        };
        for(float s:{-22.f,-11.f,-5.f,0.f,.21f,.42f,.63f,.82f,1.15f,2.f,5.f,11.f,22.f})split(x,s);
        for(float s:{-17.f,-4.16f,-3.28f,3.28f,4.16f,17.f})split(z,s);
        bool first=true;
        for(auto& poly:polys){
            unsigned k=unsigned(vertices.size());
            for(V v:poly)vertices.push_back(level(v));
            for(unsigned j=2;j<poly.size();j++){
                V u=vertices[k+j-1]-vertices[k],v=vertices[k+j]-vertices[k];
                if(fabsf(u.x*v.z-u.z*v.x)<1e-7f)continue;
                Face f{k,k+j-1,k+j,t[3]};
                if(first){faces[i]=f;first=false;}else faces.push_back(f);
            }
        }
        if(first)throw std::runtime_error("Degenerate west intake");
        count++;
    }
    if(!count)throw std::runtime_error("Missing west intake");
}
}
