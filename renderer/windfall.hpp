#pragma once
#include "drift.hpp"
#include "rain.hpp"

// All positions in a Journey are in the bakery's (u, height above road, v)
// frame. Weather minutes drive motion, including airborne rotation. The
// camera and the number of samples taken for a film frame never advance it.
namespace drift {
using namespace rain;
constexpr int number=866;
static_assert(number<=capacity);
struct Journey {
    V p,velocity;
    float angle,roll,wet,afloat,travel;
    int caught; // -1 free, 0..7 grate, 8 sheltered by a pot
};
struct Litter {
    std::vector<Journey> leaves;
    float trapped[8]{};
};
struct Pattern {
    float release,length,rust,phase,curl;
    unsigned kind,key;
};
struct Obstacle {V p; float radius;};
struct Current {float u,v;};
inline V local(V p){return {across(p),0,alongStreet(p)};}
inline int shop(V p){return 2*std::clamp(int(floorf(p.z/10.4f+.5f)),0,3)+(p.x>0);}
inline V grate(int bay){return {(bay&1)?4.02f:-4.02f,0,2.1f+10.4f*(bay/2)};}
inline bool within(V p){return fabsf(p.x)<7.16f&&p.z>start+.08f&&p.z<start+H*cell-.08f;}
inline float gx(float u){return u/cell+(W-1)*.5f;}
inline float gz(float v){return (v-start)/cell-.5f;}
inline float rand01(unsigned key){return (scramble(key)>>8)*(1.f/16777216);}
struct Street {
    std::vector<Pattern> cuts;
    std::vector<Obstacle> obstacles;
    std::vector<Current> flux;
    std::vector<Blade> blades;
    std::vector<Branch> nodes;
    float care[8]{};
    int crowns=0;
    void scatter(Litter& s,unsigned seed){
        unsigned state=scramble(seed^0x4a1fe1u);
        auto draw=[&](){return rnd(state);};
        flux.resize(N);
        obstacles.clear();cuts.resize(number);s.leaves.resize(number);
        for(auto& a:city::streetContacts){
            V p=local(a.p);
            if(within(p)&&(a.kind==FlowerPot||a.kind==Cask||a.kind==FlowerBed))
                obstacles.push_back({p,a.rx});
        }
        const int trades[]={city::Bakery,city::Kitchen,city::MilkCafe,city::Bindery,
                          city::Flowers,city::Remedies,city::Orrery,-1};
        for(int k=0;k<8;k++)care[k]=trades[k]<0?.48f:city::mainShops[trades[k]].care;
        // Existing crowns supply the overhead releases. Other leaves have
        // already blown in from outside the lane before the first frame.
        std::vector<std::pair<V,int>> sources;
        for(auto& tree:street->plants){
            int kind=tree.frame.mat.mode-(Panel+MaxForms+FlowerForms);
            if(kind<0||kind>=TreeForms)continue;
            V p=local(tree.frame.a);
            if(within(p)){
                p.y=tree.frame.a.y-city::height(tree.frame.a.x,tree.frame.a.z);
                if(p.y>2.7f)sources.push_back({p,kind});
            }
        }
        crowns=int(sources.size());
        for(int i=0;i<number;i++){
            unsigned key=scramble(i*7051u+seed*131u);
            float sign=(i&1)?1.f:-1.f;
            float u=sign*(.09f+6.98f*draw()),v=start+.24f+41.5f*draw();
            float release=-1,y=0;
            unsigned kind=unsigned(draw()*3.27f);
            if(i<174){
                // Prior sweeping changes the distribution beside a door.
                // It must not remove a leaf once the shower has begun.
                u=sign*(5.18f+1.82f*draw());
                int bay=shop({u,0,v});
                if(draw()<care[bay]){
                    if((i%5)<2&&!obstacles.empty()){
                        auto& b=obstacles[key%obstacles.size()];
                        V pos=b.p+disk(draw()*tau)*(b.radius+.05f+.29f*draw());
                        u=pos.x;v=pos.z;
                    }else u=sign*(3.65f+.77f*draw());
                }
            }else if(i<284){
                // Windrows along the line of setts, upstream of the outlets.
                V slot=grate(i%8);
                u=slot.x+(.5f-draw())*.91f;v=slot.z-1.48f*draw()-.17f;
            }else if(i>=364){
                release=draw()*98.f;
                if(i%4==0)release=19.f+draw()*19.f;
                if(!sources.empty()&&(i%3)){
                    auto src=sources[key%sources.size()];
                    u=src.first.x;v=src.first.z;y=src.first.y;
                    const unsigned family[]={1,0,2,3};kind=family[src.second];
                }else{
                    u=-4.32f+6.91f*draw();v=-3.72f+35.f*draw();y=3.8f+2.66f*draw();
                }
            }
            // The south-west opening admits a second gust under the bunting.
            // Leaves enter above the kerb or against the upstream wall.
            // Nothing is placed at its eventual point of rest.
            if(i>=596){
                kind=key%3;
                if(i<673){
                    u=-4.86f+.94f*draw();v=-4.95f+6.52f*draw();
                    y=0;release=-1;
                }else if(i<792){
                    u=-5.36f+1.09f*draw();v=-5.12f+8.45f*draw();
                    y=3.66f+1.63f*draw();release=9.f+draw()*35.f;
                }else{
                    u=-6.88f+1.71f*draw();v=(i&1?4.52f:-4.86f)+1.1f*draw();
                    y=0;release=-1;
                }
            }
            V p(std::clamp(u,-7.04f,7.04f),y,std::clamp(v,-5.32f,36.31f));
            for(auto& obstacle:obstacles){
                V diff=p-obstacle.p;
                if(len(diff)<obstacle.radius+.082f)p=obstacle.p+unit(diff+side(.00001f))*(obstacle.radius+.086f);
            }
            cuts[i]={release,.106f+.097f*draw(),draw(),tau*draw(),.069f+.227f*draw(),kind,key};
            s.leaves[i]={p,{},draw()*tau,0,0,0,0,-1};
        }
    }
    // Signed transported depth through the four faces of a cell. Both
    // sides of an edge see the same flow vector, not opposite water deltas.
    void transfer(int a,int b,float h,bool east){
        if(east){flux[a].u+=h;flux[b].u+=h;}
        else {flux[a].v+=h;flux[b].v+=h;}
    }
    V current(float x,float z)const{
        x=std::clamp(x,0.f,W-1.001f);z=std::clamp(z,0.f,H-1.001f);
        int k=int(x)+W*int(z);
        auto v=[&](int i){return V(flux[i].u,0,flux[i].v);};
        return mix(mix(v(k),v(k+1),x-int(x)),mix(v(k+W),v(k+1+W),x-int(x)),z-int(z));
    }
    void move(Litter& s,const rain::Tile* ground,const rain::Tile* air,float t,float step,float wind){
        std::fill(s.trapped,s.trapped+8,0.f);
        for(int i=0;i<number;i++){
            auto& leaf=s.leaves[i];auto& cut=cuts[i];V& p=leaf.p;
            if(t+step<=cut.release||!within(p))continue;
            float span=fminf(step,t+step-cut.release);
            float x=gx(p.x),z=gz(p.z),phase=cut.phase;
            auto wet=at(ground,W,H,x,z);
            auto cloud=skyCell(air,world(p.x,p.z));
            float exposure=1-awning(p.x,p.z);
            float rain=exposure*sat(cloud.b/12);
            float groundWater=p.y<.02f?sat(wet.water*2+wet.pores*.52f):0.f;
            float drive=fmaxf(groundWater,rain);
            leaf.wet=sat(leaf.wet+span*(drive*.52f-(1-drive)*(.024f+.053f*(1-sat(cloud.a)))));
            float breeze=.53f*sinf(2*tau*t/6-.73f)+.24f*sinf(3*tau*t/6-.27f*phase)
                         +.16f*sinf(5*tau*t/6+phase)+.07f*sinf(8*tau*t/6-phase);
            float gust=wind*.042f*(.79f+.64f*breeze+.27f*sinf(.57f*t+.2f*p.z));
            V draft(gust*.68f+.17f*sinf(t+phase),0,gust+.31f*cosf(.653f*t+.23f*p.z+phase));
            if(p.y>.001f){
                float flutter=sinf(t*5.07f+phase);
                V aim=draft*1.44f+V(.72f*flutter,-1.24f-.65f*leaf.wet+.33f*flutter,.67f*cosf(t*4.74f+phase));
                leaf.velocity=mix(leaf.velocity,aim,1-expf(-span*5.3f));
                leaf.angle+=span*(2.44f+1.23f*flutter);
                leaf.roll+=span*(3.6f+1.48f*cosf(phase+3.7f*t));
                p+=leaf.velocity*span;
                if(p.y<=.001f){p.y=0;leaf.velocity=city::flat(leaf.velocity)*.44f;}
                continue;
            }
            float lift=smooth(.23f+.34f*cut.rust,1.46f+.64f*cut.rust,wet.water);
            leaf.afloat=lift;
            V stream=current(x,z)*(.5f*cell/(step*fmaxf(.44f,wet.water)));
            float free=sat(1-1.48f*leaf.wet-1.06f*groundWater);
            float kick=free*smooth(.13f+.24f*cut.rust,.69f,len(draft))*(.13f+.87f*exposure);
            // Smoother in the cart lane, more sheltered along the facades.
            float wall=smooth(3.23f,5.72f,fabsf(p.x));
            kick*=1-.76f*wall;
            draft.x*=1-.71f*wall;
            V aim=draft*(kick*.73f)+stream*(1.62f*lift)+draft*(.043f*lift);
            if(leaf.caught>=0){
                if(free>.61f&&gust>.52f)leaf.caught=-1;
                else aim=V();
            }
            leaf.velocity=mix(leaf.velocity,aim,1-expf(-span*(6.f+9.f*leaf.wet)));
            V change=leaf.velocity*span;
            if(len(change)>.135f)change=unit(change)*.135f;
            p+=change;
            if(!within(p))continue;
            leaf.travel+=len(change)*lift;
            leaf.angle+=span*(kick*(1.21f+2.39f*breeze)+lift*(.047f+.32f*sinf(t+phase)));
            leaf.roll+=span*kick*4.18f;
            if(fabsf(p.x)>3.6f)for(const auto& b:obstacles){
                V r=p-b.p;float clearance=b.radius+cut.length*.39f;
                if(dot(r,r)>=clearance*clearance)continue;
                p=b.p+unit(r+side(.00001f))*clearance;
                leaf.velocity=V();leaf.caught=8;
            }
            int slot=shop(p);
            V delta=p-grate(slot);
            if(leaf.caught<0&&lift>.04f&&dot(delta,delta)<.045f)leaf.caught=slot;
            if(leaf.caught>=0&&leaf.caught<8)
                s.trapped[leaf.caught]+=leaf.wet*cut.length*cut.length*5.8f;
        }
    }
    // Preorder nodes with an escape index keep traversal stackless.
    int pack(int a,int b){
        int index=int(nodes.size());nodes.push_back({});
        if(a+1==b){
            auto& q=blades[a];
            auto extent=[&](int c){return q.size*(.615f*fabsf(q.side[c])+.79f*fabsf(q.tip[c])+
                .62f*q.fold*fabsf(cross(q.side,q.tip)[c]))+.0002f;};
            V r(extent(0),extent(1),extent(2));
            nodes[index]={q.mid-r,a,q.mid+r,index+1};
        }else{
            V low=blades[a].mid,high=low;
            for(int i=a+1;i<b;i++){low=lo(low,blades[i].mid);high=hi(high,blades[i].mid);}
            V box=high-low;
            int axis=box.y>box.x?1:0;
            if(box.z>box[axis])axis=2;
            int m=(a+b)/2;
            std::nth_element(blades.begin()+a,blades.begin()+m,blades.begin()+b,[axis](const Blade& x,const Blade& y){
                return x.mid[axis]==y.mid[axis]?x.key<y.key:x.mid[axis]<y.mid[axis];
            });
            int l=pack(a,m),r=pack(m,b);
            nodes[index]={lo(nodes[l].low,nodes[r].low),-1,hi(nodes[l].high,nodes[r].high),int(nodes.size())};
        }
        return index;
    }
    void draw(const Litter& a,const Litter& b,float u,float minute,const rain::Tile* view,bool calendar=false){
        blades.clear();nodes.clear();
        for(int i=0;i<number;i++){
            auto& cut=cuts[i];if(minute<cut.release)continue;
            const auto& x=a.leaves[i];const auto& y=b.leaves[i];
            V p=mix(x.p,y.p,u);
            if(!within(p))continue;
            float wet=x.wet+(y.wet-x.wet)*u,angle=x.angle+(y.angle-x.angle)*u;
            float roll=x.roll+(y.roll-x.roll)*u;
            float lift=x.afloat+(y.afloat-x.afloat)*u;
            V mid=city::on(world(p.x,p.z));
            auto ground=at(view,W,H,gx(p.x),gz(p.z));
            float depth=ground.water*.001f;
            if(calendar){
                wet=sat(ground.pores*.73f+ground.water);
                lift=smooth(.08f,.71f,ground.water);
            }
            float fly=smooth(.005f,.19f,p.y);
            float spin=1.49f*sinf(.77f*roll)*fly+.18f*sinf(roll)*(1-wet)*(1-fly);
            mid+=up(p.y+.0021f+.0028f*cut.rust+fminf(depth,.054f)*lift+
                    (1-fly)*cut.length*fabsf(sinf(spin))*.63f);
            V tip=disk(angle);float slope=(city::on(mid+tip*.1f).y-city::on(mid-tip*.1f).y)*5.f;
            tip=unit(tip+up(slope+.49f*sinf(roll*.83f)*fly));
            V xaxis=unit(cross(tip,up()));
            V axis=xaxis*cosf(spin)+cross(xaxis,tip)*sinf(spin);
            blades.push_back({mid,axis,tip,cut.length,cut.curl*(1-.63f*wet),wet,lift,cut.rust,cut.kind,cut.key});
        }
        if(!blades.empty())pack(0,int(blades.size()));
        setDrift(blades.data(),int(blades.size()),nodes.data(),int(nodes.size()));
    }
};
inline Street lane;
} // namespace drift
