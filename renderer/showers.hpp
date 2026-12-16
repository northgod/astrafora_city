#pragma once
#include "eaves.hpp"

namespace eaves {
struct Flight {
    unsigned key=0;
    float release=-10,fall=0;
    V start,velocity,ground;
    bool blocked=false;
};
struct CanopyPoint {
    const Thread* stitch;
    int shop;
    // Six overlapping time slots, including a forming drop above the street.
    std::array<Flight,8> recent{};
};
inline float random01(unsigned key){return (scramble(key)>>8)*(1.f/16777216);}
constexpr float g=9.81f;
struct Shower {
    std::vector<CanopyPoint> hems;
    std::vector<Bead> beads;
    std::vector<drift::Branch> tree;
    std::vector<Crest> waves;
    std::array<int,cols*rows> first;
    int airborne=0,spouts=0,impacts=0,crowns=0;
    int contacts=0;
    void gather(){
        // Select the actual low point of each scallop on a shop canopy.
        // Its position at detachment uses the same wind samples as the GPU.
        for(auto& a:street->threads){
            if(a.kind!=Fringe||a.v<.999f||fabsf(a.u-.5f)>.01f)continue;
            float u=rain::across(a.rest),v=rain::alongStreet(a.rest);
            if(!drift::within({u,0,v}))continue;
            const auto& b=city::heroFront[u<0?city::Bakery:city::Kitchen];
            // Allow for the small offset between weather-grid centre and road centre.
            if(fabsf(dot(a.rest-b.origin,b.f)-2.104f)>.025f)continue;
            hems.push_back({&a,drift::shop({u,0,v})});
        }
    }
    void bead(V a,V b,float r,float alpha,unsigned id,bool stream=false){
        if(alpha>.018f&&r>.00012f)beads.push_back({a,b,r,alpha,(id&0x7fffffffu)|(stream?0x80000000u:0u)});
    }
    void pulse(V p,float age,float power){
        if(age<=0||age>=.69f||power<.01f)return;
        float radius=age*(.59f-.15f*age)+.037f+.11f*age;
        V x=side(.962689f*radius)-along(.270610f*radius);
        V z=side(.270610f*radius)+along(.962689f*radius);
        int left=std::max(0,column(p-x)),right=std::min(cols-1,column(p+x));
        int top=std::max(0,row(p-z)),bottom=std::min(rows-1,row(p+z));
        for(int j=top;j<=bottom;j++)for(int i=left;i<=right;i++){
            auto& item=first[j*cols+i];
            waves.push_back({p,age,power,item});item=int(waves.size())-1;
        }
        impacts++;
    }
    void splash(V p,float age,float strength,float depth,unsigned key){
        if(age<0||age>.69f||strength<.025f)return;
        pulse(p,age,strength*smooth(.04f,.74f,depth));
        if(age>.315f)return;
        const float lift=.72f+.28f*sat(depth);
        float phase=tau*random01(key);
        // Stagger the rebound of each bead on the rough surface.
        for(int i=0;i<9;i++){
            unsigned id=key*137+unsigned(i)*17;
            float a=phase+tau*(i+.49f*random01(id))/9;
            float s=age-.015f*random01(id+1);
            float v=(.53f+.98f*random01(id+2))*lift;
            if(s<0||s>=2*v/g)continue;
            V velocity=disk(a)*(.28f+.68f*random01(id+3))+up(v);
            auto arc=[&](float t){return p+velocity*t-up(.5f*g*t*t);};
            float r=.0018f+.0032f*random01(id+4);
            bead(arc(s),arc(fmaxf(0,s-.008f)),r,strength*(1-smooth(1.2f,2.f,s*g/v)),id);
            // Short-lived rim stretched up from the impact point.
            if(s<.076f){
                float h=.024f*sinf(pi*s/.076f)*lift;
                V base=p+disk(a)*(.004f+.61f*s);
                bead(base,base+disk(a)*.009f+up(h),.0041f,strength*(1-smooth(.03f,.076f,s)),id);
            }
            crowns++;
        }
    }
    float depth(const rain::Field& scene,V p)const{
        return rain::at(scene.road,rain::W,rain::H,drift::gx(rain::across(p)),drift::gz(rain::alongStreet(p))).water;
    }
    void pipe(const rain::Field& scene,const rain::Outlet& outlet,float clock,unsigned key){
        float flow=sat(outlet.flow);
        if(flow<.0004f)return;
        V f(outlet.dx,0,outlet.dz);
        V lip=V(outlet.x,outlet.y+.152f,outlet.z)-up(.014f);
        float jet=smooth(.10f,.57f,flow);
        float speed=.13f+1.30f*sqrtf(flow);
        V velocity=f*speed-up(.39f*speed);
        auto arc=[&](float t){return lip+velocity*t-up(.5f*g*t*t);};
        float duration=.13f,water=0;
        for(int i=0;i<3;i++){
            V road=city::on(arc(duration));
            water=depth(scene,road);
            float fall=fmaxf(.01f,lip.y-road.y-.001f*water);
            duration=(velocity.y+sqrtf(velocity.y*velocity.y+2*g*fall))/g;
        }
        if(jet>.005f){
            float phase=tau*random01(key);
            V last=lip,edge=lip;
            for(int k=1;k<=12;k++){
                float t=duration*k/12.f;
                float wobble=sinf(60.f*t-24.f*clock+phase)+.47f*sinf(116.f*t-41.f*clock-phase);
                V next=arc(t)+city::rightOf(f)*(.04f*t*wobble);
                float r=(.003f+.011f*flow)*(.98f+.18f*wobble)*sqrtf(len(velocity)/len(velocity-up(g*t)));
                bead(last,next,r,jet*.79f,key+k,true);last=next;
                float split=smooth(.14f,.91f,t/duration);
                V alongEdge=next+city::rightOf(f)*(.010f+.009f*split)-up(.005f*split);
                bead(edge,alongEdge,r*.35f,jet*split*(.41f+.29f*wobble),key+17+k,true);
                edge=alongEdge;
            }
            spouts++;
            // Use a constant event lattice. Changing cloud intensity never
            // changes the phase of a drop that is already falling.
            float tick=clock*12+random01(key)*19.f;
            int id=int(floorf(tick));
            for(int k=0;k<=9;k++){
                unsigned sample=key+unsigned(id-k)*701u;
                float age=(tick-(id-k)-.39f*random01(sample))/12;
                V centre=arc(duration)+disk(tau*random01(sample+4))*.012f;
                splash(centre,age,jet*(.57f+.41f*random01(sample+2)),water,sample);
            }
        }
        if(jet<.999f){
            float tick=clock*4.4f+random01(key);
            int id=int(floorf(tick));
            for(int k=-1;k<=5;k++){
                unsigned q=key+unsigned(id-k)*307u;
                float s=(tick-(id-k)-.43f*random01(q))/4.4f;
                float a=(1-jet)*smooth(.0004f,.012f,flow)*smooth(-.155f,.085f,3.2f*sqrtf(flow)-random01(q+1));
                if(s<-.165f||a<.016f)continue;
                if(s<0)bead(lip,lip-up(.017f*smooth(-.16f,0,s)),.009f*smooth(-.165f,-.02f,s),a,q);
                else if(s<duration)bead(arc(s),arc(fmaxf(0,s-.017f)),.0085f,a,q);
                else splash(arc(duration),s-duration,a*.78f,water,q);
            }
        }
    }
    void fringe(const rain::Field& scene,CanopyPoint& point,float flow,float clock,unsigned key){
        if(flow<.0004f)return;
        auto& anchor=*point.stitch;
        float period=.475f+.38f*random01(key);
        float tick=clock/period+random01(key+1);
        int id=int(floorf(tick));
        for(int k=-1;k<=4;k++){
            unsigned q=key*79+unsigned(id-k)*491u;
            float release=(id-k+.31f*random01(q)-random01(key+1))*period;
            float s=clock-release;
            if(s<-.315f||s>1.48f)continue;
            float a=smooth(.0004f,.01f,flow)*smooth(-.11f,.09f,1.32f*sqrtf(flow)-random01(q+1));
            if(a<.018f)continue;
            float r=.0052f+.0046f*random01(q+2);
            if(s<0){
                float w=smooth(-.315f,-.012f,s);
                V p=clothAt(anchor,clock,winds,squall::current);
                V tip=p-up(w*.022f);
                bead(p,tip,.0032f*w,a,q);
                bead(tip,tip+up(.005f*w),r*w,a,q);
                continue;
            }
            // Reconstruct from the release instant. A new sky or wind mode
            // at the same clock must not reuse an obsolete contact point.
            const auto& flowAtLip=squall::current;
            V start=clothAt(anchor,release,winds,flowAtLip)-up(.022f);
            V v=side(.063f)+along(-.028f)+disk(tau*random01(q+3))*.062f;
            if(flowAtLip.mode!=squall::Repeat){
                float speed=.29f*flowAtLip.power(start,release,.16f);
                v+=side(speed-.063f)+along(.028f+speed*flowAtLip.crosswind);
            }
            auto& flight=point.recent[unsigned(id-k)&7];
            V ds=flight.start-start,dv=flight.velocity-v;
            if(flight.key!=q||flight.release!=release||dot(ds,ds)+dot(dv,dv)>0){
                flight.key=q;flight.release=release;
                flight.start=start;flight.velocity=v;
                V ground=city::on(flight.start+flight.velocity*.675f);
                float fall=fmaxf(.01f,flight.start.y-ground.y);
                flight.ground=city::on(flight.start+flight.velocity*sqrtf(2*fall/g));
                V target=flight.ground+up(.015f);
                float hit;
                flight.blocked=!street->clear(flight.start,target,hit);
                contacts++;
                flight.fall=flight.blocked?hit*unit(flight.start-target).y:flight.start.y-flight.ground.y;
            }
            float water=flight.blocked?0:depth(scene,flight.ground);
            float duration=sqrtf(2*fmaxf(0,flight.fall-water*.001f)/g);
            auto arc=[&](float t){return flight.start+flight.velocity*t-up(.5f*g*t*t);};
            if(s<duration){
                bead(arc(s),arc(fmaxf(0,s-.006f)),r,a,q);
                airborne++;
            }else splash(arc(duration),s-duration,a*.67f,water,q);
        }
    }
    // Depth-first escape links allow the GPU to skip an entire subtree.
    int pack(int begin,int end){
        int at=int(tree.size());tree.push_back({});
        V low=beads[begin].a,high=low;
        for(int i=begin;i<end;i++){
            auto& b=beads[i];V extent(b.radius+.002f);
            low=lo(low,lo(b.a,b.b)-extent);high=hi(high,hi(b.a,b.b)+extent);
        }
        if(end-begin==1)tree[at]={low,begin,high,at+1};
        else{
            V span=high-low;
            int axis=span.y>span.x?1:0;
            if(span.z>span[axis])axis=2;
            int mid=(begin+end)/2;
            std::nth_element(beads.begin()+begin,beads.begin()+mid,beads.begin()+end,[axis](const Bead& a,const Bead& b){
                return a.a[axis]<b.a[axis];});
            pack(begin,mid);pack(mid,end);
            tree[at]={low,-1,high,int(tree.size())};
        }
        return at;
    }
    void expose(const rain::Field& scene,const double* roof,float clock){
        if(hems.empty())gather();
        first.fill(-1);beads.clear();tree.clear();waves.clear();
        contacts=airborne=spouts=impacts=crowns=0;
        for(int j=0;j<scene.count;j++)pipe(scene,scene.pipe[j],clock,scramble(scene.seed+5843*j));
        for(int j=0;j<int(hems.size());j++){
            auto& h=hems[j];
            fringe(scene,h,sat(float(roof[h.shop])*.0041f),clock,scramble(scene.seed+7147*j+17));
        }
        if(!beads.empty())pack(0,int(beads.size()));
        Frame f{beads.data(),tree.data(),first.data(),waves.data(),int(tree.size()),true};
        setDrops(f,int(beads.size()),int(waves.size()));
    }
};
inline Shower shower;
} // namespace eaves
