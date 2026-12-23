#pragma once
// All dimensions in metres. The covered diversion on the right of the intake
// reappears inside the city wall. The only exposed drop is at the wheel.
namespace mills {
inline bool bare=false;
inline float opening=1;
constexpr float head=.708f,tail=.264f,hubY=3.97f,radius=3.96f;
constexpr int drive=-4380,stamp=-4381,stoneRig=-4382;
constexpr float centre=289,off=-46;
static_assert(centre+37==riverLife::outletX,"Align mill jet with the surveyed leat");
inline V at(float x,float y,float z){return intake::at(centre+x,y,off+z);}
inline V local(V p){V v=p-at(0,0,0);return {dot(v,intake::D),p.y,dot(v,intake::L)};}
inline float discharge(float gate){return 2.25f*gate;}
inline float kw(float gate){return 9.81f*discharge(gate)*(head-tail)*.34f;}
inline float speed(float gate){return gate>0?sqrtf(gate)/18.f:0;}
inline float turns(float t){return t*speed(opening);}
inline float phase(float t,int i){return 4*turns(t)+i/3.f;}
inline float dropPhase(){return .060f*18*speed(opening);}
inline float lift(float t,int i){
    if(opening==0)return 0;
    float x=phase(t,i);x-=floorf(x);
    // The cam picks up the tail gradually. The nose drops free, then rests.
    float hold=smooth(.33f,.925f,x),drop=sat((x-.925f)/dropPhase());
    return .326f*hold*(1-drop*drop);
}
inline Pose motion(const Mesh::Hand& h,float t){
    float a=h.door==stamp?asinf(lift(t,int(h.initial))/1.91f):
            tau*fmodf(turns(t)*(h.door==stoneRig?-12.f:1.f),1.f);
    return {h.hub,V(),turn(side(),h.normal,a),turn(up(),h.normal,a),turn(along(),h.normal,a)};
}
inline float level(float x){
    // At shut-off only the headrace remains backed up against the slide.
    if(opening==0&&x>=-5.41f)return tail-(x+5.41f)*.00076f;
    if(x< -3)return head+(-3-x)*.001f;
    if(x< -2.25f)return head-(head-tail)*smooth(-3,-2.25f,x);
    return tail-(x+2.25f)*.00082f;
}
// Remove just the two arms of the leat from dry ground triangles, then
// join its outfall to the unsimplified segments of the pond. The tile index,
// walks, rendered water and reflection rays see the same boundary.
template<class Face,class Edge>
void carve(std::vector<V>& vertices,std::vector<Face>& faces,std::vector<Edge>& edge){
    if(bare)return;
    using Poly=std::vector<V>;
    auto append=[&](const Poly& p,unsigned material){
        if(p.size()<3)return;
        auto first=unsigned(vertices.size());
        vertices.insert(vertices.end(),p.begin(),p.end());
        for(unsigned i=2;i<p.size();i++){
            float d=cross(p[i-1]-p[0],p[i]-p[0]).y;
            if(fabsf(d)<.000003f)continue;
            unsigned a=first+i-1,b=first+i;
            if(d>0)std::swap(a,b);
            faces.push_back({first,a,b,material});
        }
    };
    auto subtract=[&](float xmin,float xmax,float zmin,float zmax){
        const size_t count=faces.size();size_t keep=0;
        for(size_t i=0;i<count;i++){
            Face f=faces[i];
            if(f[3]>=256){faces[keep++]=f;continue;}
            V a=vertices[f[0]],b=vertices[f[1]],c=vertices[f[2]];
            V u=local(a),v=local(b),w=local(c);
            if(std::max({u.x,v.x,w.x})<=xmin||std::min({u.x,v.x,w.x})>=xmax||
               std::max({u.z,v.z,w.z})<=zmin||std::min({u.z,v.z,w.z})>=zmax){
                faces[keep++]=f;continue;
            }
            Poly in{a,b,c};
            for(int k=0;k<4&&in.size()>=3;k++){
                auto dist=[&](V p){
                    V h=local(p);
                    return k==0?h.x-xmin:k==1?xmax-h.x:k==2?h.z-zmin:zmax-h.z;
                };
                Poly out,next;V prev=in.back();float g=dist(prev);
                for(V q:in){
                    float d=dist(q);
                    if((g<0)!=(d<0)){V j=mix(prev,q,g/(g-d));out.push_back(j);next.push_back(j);}
                    (d<0?out:next).push_back(q);prev=q;g=d;
                }
                append(out,f[3]);in.swap(next);
            }
        }
        if(keep<count)faces.erase(faces.begin()+keep,faces.begin()+count);
    };
    subtract(-22,41,-4,4);
    subtract(33,41,4,26);
    auto az=[](V d){return 256u+unsigned(int(roundf(atan2f(dot(d,N),dot(d,E))*256/tau))&255);};
    unsigned main=az(intake::D),back=az(intake::L);
    float a=-22;
    for(float b:{-5.54f,-5.41f,-3.f,-2.89f,-2.75f,-2.5f,-2.36f,-2.25f,0.f,33.f,41.f}){
        append({at(a,level(a),-4),at(b,level(b),-4),at(b,level(b),4),at(a,level(a),4)},main);a=b;
    }
    float mouth=0;
    std::vector<Edge> rim;
    for(auto e:edge){
        V p=vertices[int(e[0])],q=vertices[int(e[1])],u=local(p),v=local(q);
        if(u.z<15||u.z>30||std::min(u.x,v.x)>=41||std::max(u.x,v.x)<=33){
            rim.push_back(e);continue;
        }
        if(u.x>v.x){std::swap(p,q);std::swap(u,v);std::swap(e[0],e[1]);std::swap(e[2],e[3]);}
        float l=fmaxf(33,u.x),r=fminf(41,v.x);
        auto split=[&](float x,bool left){
            float f=(x-u.x)/(v.x-u.x);V point=mix(p,q,f);
            if(f>0&&f<1){
                float height=e[2]+f*(e[3]-e[2]),k=float(vertices.size());
                vertices.push_back(point);
                if(left)rim.push_back({e[0],k,e[2],height});
                else rim.push_back({k,e[1],height,e[3]});
            }
            return point;
        };
        V first=split(l,true),last=split(r,false);
        append({at(l,level(l),4),at(r,level(r),4),last,first},back);
        mouth+=r-l;
    }
    if(fabsf(mouth-8.f)>.002f)throw std::runtime_error("Survey the mill outfall again");
    edge.swap(rim);
}
}
