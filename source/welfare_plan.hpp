#pragma once
namespace welfare {
struct Parcel {int plot,kind,area,number;float east,north;};
constexpr Parcel plots[]={
#include "welfare_sites.hpp"
};
constexpr int n=int(std::size(plots));
inline bool before=false;
inline bool enabled(){return care::enabled()&&!before;}
struct Position {
    V door,x,z;
    float half,depth;
    V at(V q)const{return door+x*q.x+up(q.y)+z*q.z;}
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
    }
}
inline V at(int k,V q){return frames[k].at(q);}
}
