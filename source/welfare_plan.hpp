#pragma once
namespace welfare {
struct Parcel {int plot,kind,area,number;float east,north;};
constexpr Parcel plots[]={
#include "welfare_sites.hpp"
};
constexpr int n=int(std::size(plots));
inline bool before=false;
inline bool outfitted=true;
inline bool enabled(){return care::enabled()&&!before;}
struct Position {
    V door,x,z;
    float half,depth;
    float rise=0;
    V at(V q)const{return door+x*q.x+up(q.y)+z*q.z;}
    V room(V q)const{return at(q+up(rise));}
    static constexpr float toe=-3.487f;
    V path(float u,float v)const{
        V p=room({u,0,v});
        if(v<0)p.y+=(on(at({u,0,toe})).y+.052f-p.y)*(v/toe);
        return p;
    }
};
inline Position frames[n];
inline int address[n],annex[n],built[n];
inline std::vector<int> refs;
inline void survey(){
    refs.assign(island.plots.size(),-1);
    for(int k=0;k<n;k++){
        auto p=plots[k];
        const auto& q=island.plots.at(p.plot);
        if(refs[p.plot]>=0||fabsf(q[0]-p.east)>.06f||fabsf(q[1]-p.north)>.06f)
            throw std::runtime_error("Welfare parcel survey changed");
        address[k]=annex[k]=-1;built[k]=0;
        if(enabled())refs[p.plot]=k;
        V center=world(q[0],q[1]),f=E*q[2]+N*q[3];
        // Prefer a clear, level approach. Reverse the gable on lots where
        // the opposite end faces a wider space between neighbouring roofs.
        float best=-1e6f;
        for(float t:{1.f,-1.f}){
            // The north-east end of P2558 backs onto a tall blind wall.
            // Put the clinic entrance on its open south-west side.
            if(p.plot==2557&&t<0)continue;
            V front=f*t,sideway=rightOf(-front);
            float half=q[4]*.5f-.36f,d=q[5]-2.58f;
            V door=on(center+front*(d*.5f));
            float score=25;
            for(auto& b:island.plots){
                if(&q==&b)continue;
                V gap=world(b[0],b[1])-flat(door);
                if(sq(gap)>45*45||dot(gap,front)<0)continue;
                V g=E*b[2]+N*b[3];
                float left=fabsf(dot(gap,sideway))-.5f*(b[4]*fabsf(dot(g,front))+b[5]*fabsf(dot(g,sideway)));
                float away=dot(gap,front)-.5f*(b[5]*fabsf(dot(g,front))+b[4]*fabsf(dot(g,sideway)));
                if(left<3.7f)score=fminf(score,away);
            }
            score-=fabsf(on(door+front*3).y-door.y)*3.6f;
            if(score>best){
                best=score;
                frames[k]={door,sideway,-front,half,d};
            }
        }
        // Set the sill by the street, not by the highest uphill corner.
        auto& r=frames[k];
        if(outfitted)r.rise=on(r.at(along(Position::toe))).y-r.door.y+.211f;
    }
}
inline V at(int k,V q){return frames[k].at(q);}
// Excavate only the interior of the footings. Keep the surveyed terrain,
// including the sill and wheel tracks, for all neighbouring street queries.
template<class Lots>inline bool cutFoundations(Mesh& mesh,V a,V b,V c,Paint old,const Lots& lots){
    for(auto& r:lots){
        if(sq(a-r.door)>136*136)continue;
        float w=r.half-.23f;
        auto code=[&](V p){
            float x=dot(p-r.door,r.x),z=dot(p-r.door,r.z);
            return (x<-w?1:x>w?2:0)|(z<r.toe+.05f?4:z>r.depth-.15f?8:0);
        };
        if(code(a)&code(b)&code(c))continue;
        northgate::Poly land;land.add(a);land.add(b);land.add(c);
        auto trim=[&](V p,V n){land.cut(r.at(p),n).emit(mesh,old);return land.n<3;};
        if(trim(side(-w),r.x)||trim(side(w),-r.x)||
           trim(along(r.toe+.05f),r.z)||trim(along(r.depth-.15f),-r.z))return true;
        return true;
    }
    return false;
}
inline bool foundation(Mesh& mesh,V a,V b,V c,Paint old){
    return outfitted&&enabled()&&cutFoundations(mesh,a,b,c,old,frames);
}
}
