#pragma once
// A bottom for the western reach. Work in the weir's survey frame so seeds,
// clearance probes, plant roots and the shore are independent of the lens.
namespace riverbed {
inline V local(V p){
    V d=p-intake::gate;
    return {dot(d,intake::D),p.y,dot(d,intake::L)};
}
inline V worldAt(V p){return intake::at(p.x,p.y,p.z);}
constexpr float start=-6,finish=389,left=-60,right=88;
inline bool within(V p){return p.x>=start&&p.x<=finish&&p.z>=left&&p.z<=right;}
inline bool enabled=true;
struct Shelf {
    V a,b,c;
    V wa,wb,wc;
    BedHeight heights(int face,V fill)const{
      float y=a.y+dot(wa,fill);
      return {face,y,b.y+dot(wb,fill)-y,c.y+dot(wc,fill)-y};
    }
};
struct Lead {
    float datum;
    V weights;
    float level(V fill)const{return datum+dot(weights,fill);}
};
struct Month {
    V fill; // approach, scow cut, undisturbed margin (m)
    float organic=0,cover=0;
    int last=0,works=0;
    bool waiting=false;
    // Equivalent thickness in metres at the deep sounding. Keep a separate
    // ledger for material that passed through and material taken by boat.
    double sand=0,mud=0,arrived=0,outflow=0,lifted=0;
};
constexpr int limit=12000;
constexpr int span=limit+1;
inline std::vector<Month> history;
// The audio thread needs a consistent reading, including during a seek.
// The survey and the journal are immutable while the viewer is running.
inline std::atomic<int> page{0};
inline int elapsed(){return page.load()%span;}
inline bool idle(){return page.load()>=span;}
inline const Month& current(){return history[page.load()];}
inline void seek(int month);
struct Colony {
    V p;
    Lead root;
    float threshold; // negative for an established clump
    float rise=0,scale=1;
};
inline std::vector<Colony> colonies;
inline void rootPose(Pose& pose,int id){
    if(id<0)return;
    const auto& c=colonies[id];
    pose.offset.y+=c.rise;
    pose.hidden=c.scale==0;
    pose.x=pose.x*c.scale;pose.y=pose.y*c.scale;pose.z=pose.z*c.scale;
}
struct Bank {V p,dir;float span;};
inline std::vector<Bank> shore;
constexpr int cols=168,rows=78;
inline std::vector<Shelf> facets;
inline std::vector<std::vector<int>> bottom;
inline int column(float x){return std::clamp(int((x-start)*.25f+std::clamp(x-5,0.f,13.f)*4),0,cols-1);}
inline int row(float z){return std::clamp(int((z-left)*.25f+std::clamp(z-6,0.f,9.f)*4),0,rows-1);}
// Interpolate the actual built facets. No guess based on the colour of a pixel.
inline bool survey(V p,Lead& lead){
    if(bottom.empty()||!within(p))return false;
    for(int id:bottom[column(p.x)+cols*row(p.z)]){
      const auto& f=facets[id];
        V u=f.b-f.a,v=f.c-f.a,w=p-f.a;
        float det=u.x*v.z-u.z*v.x;
        float s=(w.x*v.z-w.z*v.x)/det,t=(u.x*w.z-u.z*w.x)/det;
        if(s>=-.0004f&&t>=-.0004f&&s+t<=1.0004f){
          lead={f.a.y+u.y*s+v.y*t,f.wa+(f.wb-f.wa)*s+(f.wc-f.wa)*t};
          return true;
        }
    }
    return false;
}
inline bool level(V p,float& y){
    Lead lead;
    if(!survey(p,lead))return false;
    y=history.empty()?lead.datum:lead.level(current().fill);
    return true;
}
inline float immersion(V eye){
    if(!enabled||eye.y>1.f||eye.y< -6.f||bottom.empty())return 0;
    if(eastlock::beside(eye)&&eastlock::channel(eastlock::local(eye)))return eastlock::immersion(eastlock::local(eye));
    if(!within(local(eye)))return fmaxf(ports::immersion(eye),fmaxf(sail::immersion(eye),slip::immersion(eye)));
    float h,bed;
    if(island.surface(eye,h)<256||eye.y>=h||!level(local(eye),bed))return 0;
    return eye.y>=bed-.002f?h-eye.y:0;
}
inline float distanceToBank(V p){
    float r=32*32;
    for(const Bank& e:shore){
        V d=flat(p)-e.p;
        d=d-e.dir*std::clamp(dot(d,e.dir),0.f,e.span);
        r=fminf(r,dot(d,d));
    }
    return sqrtf(r);
}
struct Profile {float depth,deposit,gravel,cut,relief;};
// Month zero, just after the scow's pass. Use this fixed datum for both
// the mesh and the keeper's comparisons; sediment is added in bed_cycle.
inline Profile profile(V p){
    float x=p.x,z=p.z,bank=distanceToBank(p);
    float pond=smooth(199,241,x)*smooth(384,337,x);
    float edge=1-smooth(.45f,8.f+pond*8,bank);
    float stripe=sinf(.75f*x+.68f*z+1.26f*sinf(z*.43f));
    float lip=1-smooth(0.f,1.f,fabsf(z+16-.38f*(x-206))/(7+.27f*fmaxf(0,x-206)));
    float fan=smooth(199,224,x)*smooth(303,230,x)*lip;
    float lane=riverLife::dredgeOffset(x,z),cut=riverLife::dredged(x,lane);
    float settling=pond*(.452f+.097f*stripe+.19f*sinf(.122f*x+.141f*z));
    float bankLoad=.08f+.58f*edge+settling+.81f*fan;
    float deposit=bankLoad*(1-.95f*cut);
    float incised=cut*(.15f+.041f*cosf(lane*5.23f)+.022f*sinf(2.7f*x+.63f*z));
    float base=2.94f+pond*.42f-1.43f*edge;
    float depth=base-deposit+incised+.067f*stripe+.067f*sinf(z*.583f-x*.211f);
    float gravel=.21f+.43f*fan+.18f*stripe-.23f*deposit;
    // Leave rock exposed below the gates and allow the bank to rise to
    // the keeper's steps. Preserve the measured 545 mm crest under the fry.
    float gate=smooth(-6,2,x)*smooth(30,16,x);
    float lee=riverLife::shelter(x,z),bar=riverLife::gravel(x,z);
    float chute=smooth(9.8f,4.f,fabsf(z));
    float bowl=1.71f+.97f*chute+.15f*stripe-.093f*sinf(x*1.55f-z*.76f);
    float pocket=bowl+(.477f+.038f*stripe-bowl)*smooth(.02f,.85f,lee);
    pocket+=smooth(8.7f,2.2f,x)*smooth(16,10,fabsf(z))*.51f;
    pocket+=(riverLife::gravelDepth-pocket)*bar;
    depth+=gate*(pocket-depth);
    gravel+=gate*(.92f-.48f*lee+.45f*bar-gravel);
    return {fmaxf(.32f,depth),deposit,sat(gravel),cut,.95f*cut*bankLoad+incised};
}
inline V lower(V p){return p-up(profile(p).depth);}

using Polygon=std::vector<V>;
// Intersect the same planes, in the same order, on both sides of a shared
// edge. Subdivision is denser under the angler and in the dredge track.
inline Polygon clip(const Polygon& poly,int axis,float plane,float sign){
    Polygon out;
    if(poly.empty())return out;
    V a=poly.back();
    for(V b:poly){
        float u=(a[axis]-plane)*sign,v=(b[axis]-plane)*sign;
        if((u<0&&v>0)||(v<0&&u>0)){
            V q=a[axis]<b[axis]?mix(a,b,u/(u-v)):mix(b,a,v/(v-u));
            if(axis==0)q.x=plane;else q.z=plane;
            out.push_back(q);
        }
        if(v>=0)out.push_back(b);
        a=b;
    }
    return out;
}
inline std::vector<float> stations(bool longitudinal){
    std::vector<float> r;
    for(float t=longitudinal?start:left;t<(longitudinal?finish:right);){
        r.push_back(t);
        float step=longitudinal?(t>=4&&t<18?.1953125f:t<29?.5f:t>=264&&t<277?.32f:t>=238&&t<298?1.25f:2.f)
                               :(t>=7&&t<14?.17f:t>=46&&t<51?.18f:t>=45&&t<61?.39f:1.45f);
        t+=step;
    }
    r.push_back(longitudinal?finish:right);return r;
}
template<class Fn> inline void bands(const Polygon& poly,int axis,const std::vector<float>& cuts,Fn f){
    float m=1e6f,M=-1e6f;
    for(V p:poly){m=fminf(m,p[axis]);M=fmaxf(M,p[axis]);}
    if(M<=cuts.front()||m>=cuts.back())return;
    auto hi=std::max(cuts.begin()+1,std::upper_bound(cuts.begin(),cuts.end(),m));
    for(;hi!=cuts.end()&&*(hi-1)<M;hi++){
        auto piece=clip(clip(poly,axis,*(hi-1),1),axis,*hi,-1);
        if(piece.size()>=3)f(piece);
    }
}
inline void build(Mesh& m){
    bottom.clear();shore.clear();history.clear();page=0;colonies.clear();facets.clear();
    m.bedFaces.clear();
    if(!enabled)return;
    bottom.resize(cols*rows);
    for(auto& e:island.edge){
        V a=flat(local(island.vertices[int(e[0])])),b=flat(local(island.vertices[int(e[1])]));
        if(!within(a)&&!within(b))continue;
        shore.push_back({a,unit(b-a),len(b-a)});
        // Retain the existing upper courses and continue below their toes.
        m.quad(worldAt(a-up(.51f)),worldAt(b-up(.51f)),worldAt(b-up(4.7f)),worldAt(a-up(4.7f)),Paint(0x665941,Stone));
    }
    auto xs=stations(true),zs=stations(false);
    size_t first=m.tris.size();
    for(auto& t:island.faces){
        if(t[3]<256)continue;
        V a=local(island.vertices[t[0]]),b=local(island.vertices[t[1]]),c=local(island.vertices[t[2]]);
        if(hi(a,hi(b,c)).x<start||lo(a,lo(b,c)).x>finish||hi(a,hi(b,c)).z<left||lo(a,lo(b,c)).z>right)continue;
        bands({a,b,c},0,xs,[&](const Polygon& slab){
            bands(slab,2,zs,[&](Polygon poly){
                for(auto& q:poly)q=lower(q);
                V v=poly.front();
                for(size_t j=2;j<poly.size();j++){
                    V w=poly[j-1],r=poly[j];
                    float det=cross(w-v,r-v).y;
                    if(fabsf(det)<1e-7f)continue;
                    if(det<0)std::swap(w,r);
                    V mn=lo(v,lo(w,r)),mx=hi(v,hi(w,r));
                    Profile s=profile((v+w+r)/3);
                    V earth=mix(rgb(0x96845e),rgb(0x655035),sat(s.deposit));
                    V base=mix(earth,rgb(0x8c886d),s.gravel);
                    int face=int(m.tris.size());
                  m.triangle(worldAt(v),worldAt(w),worldAt(r),Paint(base,RiverBed));
                    if(int(m.tris.size())==face)continue;
                    m.bedFaces.push_back(face);
                    auto weight=[](V p){return riverLife::siltWeights(p.x,p.z,mills::bare?0.f:mills::opening);};
                    auto id=int(facets.size());
                    facets.push_back({v,w,r,weight(v),weight(w),weight(r)});
                    for(int i=column(mn.x);i<=column(mx.x);i++)for(int k=row(mn.z);k<=row(mx.z);k++)
                        bottom[i+cols*k].push_back(id);
                }
            });
        });
    }
    printf("WEST BED %zu facets / %zu revetments\n",m.tris.size()-first,shore.size());
}
}
