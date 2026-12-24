#include "core.hpp"
#include "flex.hpp"
#include <atomic>
#include <future>
#include <cstring>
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

// The same six second Jolt track travels between adjacent streets. CPU cost
// scales with attachments, independent of their mesh resolution.
// The trunk and each fork stay in rest space. Integrate tangent angles
// along the branch. Share its final frame with the cards and the detailed
// leaf model, and keep a rigid control for matched shots.
static void poseBranch(const Rig& r,float time,bool flexible,Pose* end,float loadScale){
    V step=(r.root-r.start)/float(LimbSteps);
    float local=time-r.phase;
    if(!flexible){
        float a=(-.105f*flex::track(local).board+.006f*sinf(5*flex::phaseAt(local)+r.start.x))*r.gain;
        auto old=flex::rotated(r.start,V(),r.axis,a*loadScale);
        for(int j=0;j<=LimbSteps;j++){
            V point=j==LimbSteps?r.root:r.start+step*float(j);
            auto& p=end[j-LimbSteps];p=old;p.pivot=point;p.offset=old.point(point)-point;
        }
        return;
    }
    float phase=r.root.x*.88f+r.root.z*.62f;
    V axis=unit(r.axis+cross(up(),r.axis)*(.21f*sinf(phase)));
    auto angle=[&](float u){
        float t=local-r.lag*u;
        float phase6=flex::phaseAt(t);
        float load=-.196f*flex::track(t).board+.007f*sinf(5*phase6+r.start.x);
        float flutter=.007f*sinf(4*phase6+phase)+.0035f*sinf(7*phase6+phase*.76f);
        return r.gain*r.compliance*flex::weight(u)*(load+flutter*u)*loadScale;
    };
    V offset;
    for(int j=0;j<LimbSteps;j++){
        V a=r.start+step*float(j);
        V b=j+1==LimbSteps?r.root:r.start+step*float(j+1);
        V chord=b-a,bent=turn(chord,axis,angle((j+.5f)/LimbSteps));
        end[j-LimbSteps]=flex::span(a,offset,chord,bent);
        // Share the actual endpoint after rounding world coordinates. At
        // the outer walls one float step can exceed the joint tolerance.
        offset=end[j-LimbSteps].point(b)-b;
    }
    *end=flex::rotated(r.root,offset,axis,angle(1));
}

void Mesh::poseAt(float sec,Pose *poses,bool flexible,const squall::Flow& flow)const{
    float time=flow.clock(sec);
    float sag=0;
    for(size_t i=0;i<rigs.size();++i){
        auto &r=rigs[i];
        auto &p=poses[i];
        if(r.type==Limb)continue; // Filled by the branch immediately after these sections.
        if(r.type==Branches){poseBranch(r,time,flexible,&p,flow.power(r.start,sec,.38f));continue;}
        p={r.root,V(),side(),up(),along()};
        if(r.type==Hawser){
            V q=poses[r.parent].point(r.end);
            int j=int(r.phase);
            if(j==0){
                float low=0,high=r.slack*.5f;
                for(int k=0;k<16;k++){
                    float h=.5f*(low+high);
                    if(arcLength(r.start,q,h)<r.slack)low=h;else high=h;
                }
                sag=.5f*(low+high);
            }
            V a=ropeAt(r.start,q,sag,j/float(RopeCount));
            V b=ropeAt(r.start,q,sag,(j+1.f)/RopeCount);
            V d=(b-a-r.axis)/dot(r.axis,r.axis);
            p.offset=a-r.root;p.x+=d*r.axis.x;p.y+=d*r.axis.y;p.z+=d*r.axis.z;
            continue;
        }
        auto v=flex::track(time-r.phase);
        if(r.type==Keel){
            // The hull follows the longer waves. Preserve a small swell at
            // slack water and recompute the rope from the actual hull pose.
            float chop=.21f+.79f*flow.power(r.root,sec,1.91f);
            v=interpolate(Mechanism{},v,chop);
            auto rock=[&](V a){return turn(turn(turn(a,side(),v.roll),up(),v.yaw),along(),v.pitch);};
            p.x=rock(p.x);p.y=rock(p.y);p.z=rock(p.z);p.offset=V(0,v.heave,v.sway);
        }else{
            float a=(r.type==Blade?v.board:v.light)*r.gain*flow.power(r.root,sec,r.type==Blade?.48f:.67f);
            p.x=turn(p.x,r.axis,a);p.y=turn(p.y,r.axis,a);p.z=turn(p.z,r.axis,a);
            if(r.lamp>=0){p.lamp=r.lamp;p.light=p.point(lamps.at(r.lamp).p);}
        }
    }
}
// Compute component-wise conservative bounds for the rest mesh. For the entire
// loop keep the extrema of each column of (M-I) and of the translation.
struct MotionBound {
    V x,y,z,d;
    static V mag(V a){return hi(a,-a);}
    void add(const Pose &p){
        x=hi(x,mag(p.x-side()));y=hi(y,mag(p.y-up()));z=hi(z,mag(p.z-along()));d=hi(d,mag(p.offset));
    }
    V reach(V r)const{r=mag(r);return (x*r.x+y*r.y+z*r.z+d)*1.04f+V(.001f);}
};
void Mesh::auditPoses()const{
    int count[MovementCount]={};
    for(auto &r:rigs)count[r.type]++;
    std::vector<Pose> poses(rigs.size()),initial(rigs.size());
    poseAt(0,initial.data());
    float drift=0,loop=0,extension=0,travel[MovementCount]={};
    float maxTurn[2]={},minTurn[2]={},low=10,high=-10;
    for(int frame=0;frame<=WindFrames*2;frame++){
        poseAt(frame/(2.f*WindHz),poses.data());
        for(size_t i=0;i<poses.size();i++){
            auto &r=rigs[i];auto &p=poses[i];auto &s=initial[i];
            float delta=len(s.offset-p.offset)+len(p.y-s.y)+len(p.x-s.x);
            if(!std::isfinite(delta))throw std::runtime_error("Bad mechanical solution");
            travel[r.type]=fmaxf(travel[r.type],delta);
            if(frame==WindFrames*2)loop=fmaxf(loop,delta);
            if(r.type==Blade||r.type==ChainLight){
                float angle=atan2f(dot(cross(up(),p.y),r.axis),p.y.y)*(180.f/pi);
                maxTurn[r.type]=fmaxf(maxTurn[r.type],angle);minTurn[r.type]=fminf(minTurn[r.type],angle);
                drift=fmaxf(drift,len(p.point(r.root)-r.root));
                if(r.type==Blade){
                    V pivot=p.point(r.root-up(1.012f))+p.y*1.012f;
                    for(int k:{0,2})if(floorf(pivot[k]*2+.5f)!=floorf(r.root[k]*2+.5f))
                        throw std::runtime_error("Board patina seed drift");
                }
                if(r.lamp>=0)drift=fmaxf(drift,len(p.light-p.point(lamps[r.lamp].p)));
            }
            if(r.type==Keel){
                low=fminf(low,p.offset.y);high=fmaxf(high,p.offset.y);
            }
            if(r.type!=Hawser)continue;
            if(int(r.phase)==0){
                float length=0;V prev=r.start;
                for(int j=0;j<RopeCount;j++){
                    const auto &piece=poses[i+j];
                    V next=piece.point(piece.pivot+rigs[i+j].axis);
                    drift=fmaxf(drift,len(prev-piece.point(piece.pivot)));
                    length+=len(next-prev);prev=next;
                }
                drift=fmaxf(drift,len(prev-poses[r.parent].point(r.end)));
                extension=fmaxf(extension,fabsf(length-r.slack));
            }
        }
    }
    printf("MECHANICS signs %d lights %d boats %d crowns %d lines %d | %zu moving primitives | rest %zu B poses %zu B\n",
        count[Blade],count[ChainLight],count[Keel],count[Branches],count[Hawser]/RopeCount,parts.size(),parts.size()*sizeof(MovingPart),rigs.size()*sizeof(Pose));
    for(int i=0;i<MovementCount;i++)if(count[i]&&travel[i]<.0001f)throw std::runtime_error("Frozen rig");
    printf("RANGE sign %.2f..%.2f deg lamp %.2f..%.2f deg boat %.1f..%.1f mm\n",
        minTurn[0],maxTurn[0],minTurn[1],maxTurn[1],low*1000,high*1000);
    printf("MOORING drift %.7f m length error %.7f m | loop error %.7f\n",drift,extension,loop);
    if(drift>.0001f||extension>.0001f||loop>.0001f)throw std::runtime_error("Mooring or loop tolerance");
    // The same inverse must land on the same vein throughout the Jolt loop.
    if(count[Branches]>0){
        std::vector<int> members(trunks.size());
        int species[TreeForms]={};
        float error=0,join=0,lengthError=0;
        double energy[LimbSteps+1]={};
        for(const auto& p:plants)if(p.rig>=0){
            auto& r=rigs.at(p.rig);
            int kind=p.frame.mat.mode-Panel-MaxForms-FlowerForms;
            if(r.type!=Branches||kind<0||kind>=TreeForms||p.count!=6||p.diameter<=0||
               len(r.root-p.frame.a)>.00001f||p.rig<LimbSteps)throw std::runtime_error("Invalid bough");
            members.at(r.tree)++;species[kind]++;
            for(int j=1;j<=LimbSteps;j++)if(rigs.at(p.rig-j).type!=Limb)throw std::runtime_error("Missing limb");
        }
        for(int n:members)if(n!=9)throw std::runtime_error("Incomplete tree");
        if(count[Branches]!=int(trunks.size())*9||count[Limb]!=count[Branches]*LimbSteps)
            throw std::runtime_error("Incomplete crown");
        for(int frame=0;frame<WindFrames;frame++){
            poseAt(frame/float(WindHz),poses.data());
            for(const auto& plant:plants)if(plant.rig>=0){
                const auto& pose=poses[plant.rig];
                V p=plant.frame.a+plantExtent(plant);
                float drift=len(pose.unpose(pose.point(p))-p);
                if(!std::isfinite(drift)||drift>.0005f)throw std::runtime_error("Bough pose error");
                error=fmaxf(error,drift);
                auto& r=rigs[plant.rig];V step=(r.root-r.start)/float(LimbSteps);
                V prev=r.start;
                for(int j=0;j<=LimbSteps;j++){
                    auto& section=poses[plant.rig-LimbSteps+j];
                    V q=j==LimbSteps?r.root:r.start+step*float(j),now=section.point(q);
                    join=fmaxf(join,len(now-prev));
                    energy[j]+=dot(now-q,now-q);
                    if(j<LimbSteps){
                        V next=j+1==LimbSteps?r.root:r.start+step*float(j+1);
                        prev=section.point(next);
                        lengthError=fmaxf(lengthError,fabsf(len(prev-now)-len(next-q)));
                    }
                }
            }
        }
        printf("CANOPYCHECK %zu trees, %d linden %d maple %d oak %d willow, max error %.6f m\n",
            trunks.size(),species[Linden]/9,species[Maple]/9,species[Oak]/9,species[Willow]/9,error);
        printf("FLEX %d limbs, joint gap %.4f mm, length error %.4f mm, RMS mm",count[Branches],join*1000,lengthError*1000);
        for(int j=0;j<=LimbSteps;j++){
            printf(" %.4f",1000*sqrt(energy[j]/(WindFrames*count[Branches])));
            if((j&&energy[j]<=energy[j-1])||(!j&&energy[j]!=0))throw std::runtime_error("Branch compliance");
        }
        printf("\n");
        if(join>.00015f||lengthError>.00015f)throw std::runtime_error("Detached branch");
    }
}

void Mesh::build(bool decorate){
    if(tris.empty())throw std::runtime_error("empty mesh");
    Builder b(tree);tree.resize(2*tris.size());b.items.reserve(tris.size());
    std::vector<int> owner;
    std::vector<MotionBound> motion(rigs.size());
    if(!parts.empty()){
        owner.assign(tris.size(),-1);
        for(auto &a:parts){
            int &id=owner.at(a.index);
            if(id>=0)throw std::runtime_error("Duplicate moving part");
            id=a.rig;
        }
        std::vector<Pose> poses(rigs.size());
        for(int k=0;k<WindFrames*2;k++){
            for(bool flexible:{true,false}){
                poseAt(k/(2.f*WindHz),poses.data(),flexible);
                for(size_t j=0;j<poses.size();j++)motion[j].add(poses[j]);
            }
        }
    }
    // Only the first card of a group must also enclose the detailed plant.
    size_t nextPlant=0;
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
        if(decorate&&nextPlant<plants.size()&&plants[nextPlant].first==i){
            const Plant& plant=plants[nextPlant++];
            if(plant.rig>=0&&(owner.at(i)!=plant.rig||rigs.at(plant.rig).type!=Branches))
                throw std::runtime_error("Detached crown");
            V ext=plantExtent(plant);
            bounds.add(plant.frame.a-ext);bounds.add(plant.frame.a+ext);
        }
        if(!owner.empty()&&owner[i]>=0){
            int id=owner[i];V root=rigs[id].root;
            V ext=hi(motion[id].reach(bounds.low-root),motion[id].reach(bounds.high-root));
            bounds.low=bounds.low-ext;bounds.high+=ext;
        }
        // The survey is built at its lowest datum. Enclose all later fills
        // without rebuilding the city's spatial index on a calendar change.
        if(t.mat.mode==RiverBed)bounds.high.y+=.9f;
        bounds.low=bounds.low-V(.0002f);bounds.high=bounds.high+V(.0002f);
        b.items.push_back({bounds,(bounds.low+bounds.high)*.5f,i++});
    }
    roomPages.clear();
    if(!fromCatalogue())roomIndex.clear();
    auto join=[&](int at,int left){
        auto &l=tree[left],&r=tree[left+1];
        tree[at]={lo(l.low,r.low),left,hi(l.high,r.high),0};
    };
    if(fromCatalogue()){
        if(!splitRooms||!emitRoom||!roomSpans.empty())throw std::runtime_error("Mixed room storage");
        int n=int(roomIndex.size());
        if(n%std::size(lastRoom))throw std::runtime_error("Missing detail bank");
        b.used=2*n+1;
        b.split(1,0,i,1);
        int base=i,nextNode=b.used.load();
        for(int k=0;k<n;k++){
            const auto& r=roomIndex[k];
            int root=n+1+k,end=base+int(r.faces),endNode=nextNode+int(r.nodes)-1;
            tree[root]={r.bounds.low,0,r.bounds.high,-1-k};
            roomPages.push_back({root,base,end,nextNode,endNode});
            base=end;nextNode=endNode;
        }
        for(int j=n;j>=2;j--)join(j,2*j-1);
        join(0,1);
    }else if(!splitRooms||roomSpans.empty())b.split(0,0,i,0);
    else{
        // Keep the original order until material stamping is complete.
        // Static room runs are the tail of both sorted arrays.
        std::vector<std::vector<Item>> rooms;
        size_t prev=0;
        for(auto span:roomSpans){
            if(span.first<prev||span.end>tris.size()||span.first>=span.end||span.id<0||
               size_t(span.id)>=roomSpans.size())throw std::runtime_error("Invalid static room span");
            if(span.id>=int(rooms.size()))rooms.resize(span.id+1);
            for(size_t j=span.first;j<span.end;j++){
                if((!owner.empty()&&owner[j]>=0)||tris[j].mat.mode<0||tris[j].mat.mode>=Card||
                   tris[j].mat.mode==RiverBed)throw std::runtime_error("Non-static room detail");
            }
            for(auto& hand:hands)if(hand.first<span.end&&hand.end>span.first)
                throw std::runtime_error("Animated room detail");
            rooms[span.id].insert(rooms[span.id].end(),b.items.begin()+span.first,b.items.begin()+span.end);
            prev=span.end;
        }
        int base=int(roomSpans.front().first),tail=base;
        for(auto span:roomSpans){
            for(;tail<int(span.first);tail++)b.items[base++]=b.items[tail];
            tail=int(span.end);
        }
        for(;tail<i;tail++)b.items[base++]=b.items[tail];
        // 0 = union, 1 = city, 2..2n = breadth-first page directory.
        int n=int(rooms.size());
        b.used=2*n+1;
        b.split(1,0,base,1);
        for(int k=0;k<n;k++){
            if(rooms[k].empty())throw std::runtime_error("Missing residential detail layer");
            int root=n+1+k,end=base+int(rooms[k].size()),first=b.used.load();
            std::copy(rooms[k].begin(),rooms[k].end(),b.items.begin()+base);
            int level=1;for(int a=root-1;a>1;a/=2)++level;
            b.split(root,base,end,level);
            roomPages.push_back({root,base,end,first,b.used.load()});
            if(emitRoom){
                // Map a replay's emission order to the exact production
                // BVH order. The original spans increase monotonically.
                auto& index=roomIndex.emplace_back();
                index.order.reserve(end-base);
                const auto& raw=rooms[k];
                for(int j=base;j<end;j++){
                    auto it=std::lower_bound(raw.begin(),raw.end(),b.items[j].index,
                        [](const Item& a,int id){return a.index<id;});
                    if(it==raw.end()||it->index!=b.items[j].index)
                        throw std::runtime_error("Lost room primitive");
                    index.order.push_back(uint32_t(it-raw.begin()));
                }
                index.leaves.reserve(1+b.used.load()-first);
                auto save=[&](auto&& visit,int at)->void{
                    const auto& node=tree[at];
                    if(node.count>65535)throw std::runtime_error("Room leaf too large");
                    index.leaves.push_back(uint16_t(node.count));
                    if(!node.count){visit(visit,node.start);visit(visit,node.start+1);}
                };
                save(save,root);
            }
            base=end;
        }
        if(base!=i)throw std::runtime_error("Incomplete room partition");
        for(int j=n;j>=2;j--)join(j,2*j-1);
        join(0,1);
    }
    tree.resize(b.used.load());
    std::vector<Tri> ordered;ordered.reserve(i);
    for(auto& item:b.items)ordered.push_back(tris[item.index]);tris.swap(ordered);
    if(!owner.empty()){
        for(int j=0;j<i;j++)owner[b.items[j].index]=j;
        for(auto &part:parts)part.index=owner[part.index];
    }
    for(int j=0;j<i;++j)if(tris[j].mat.mode<0)seams[-1-tris[j].mat.mode].tri=j;
    // Material stamps are only used by the renderer. Reuse the inverse
    // permutation after all cloth and mechanical references are resolved.
    if(decorate){
        if(seams.size()>=size_t(-HouseStop))throw std::runtime_error("Cloth ID overflow");
        if(owner.empty()){
            owner.resize(tris.size());
            for(int j=0;j<i;++j)owner[b.items[j].index]=j;
        }
        for(auto& id:bedFaces)id=owner.at(id);
        if(nextPlant!=plants.size())throw std::runtime_error("Plant order mismatch");
        for(int id=0;id<int(plants.size());id++){
            auto& plant=plants[id];
            for(int j=0;j<plant.count;j++){
                int& mode=tris[owner.at(plant.first+j)].mat.mode;
                bool valid=plant.rig<0?mode>=Card+8&&mode<Panel:mode>=Card&&mode<Card+4;
                if(!valid)throw std::runtime_error("Unexpected plant card");
                mode=PlantCode+32*id+(j==0?16:0)+mode-Card;
            }
        }
        for(auto span:trunks)for(size_t j=span.first;j<span.end;++j){
            auto& t=tris[owner.at(j)];
            if(t.mat.mode!=Wood)throw std::runtime_error("Unexpected trunk material");
            if(fabsf(unit(cross(t.e,t.f)).y)<.5f)t.mat.mode=TreeBark;
        }
        size_t decorated=0;
        for(auto r:frontage){
            if(r.id<0||r.id>=(HouseStop-HouseStart)/Card)throw std::runtime_error("House ID overflow");
            for(size_t k=r.first;k<r.end;++k){
                int& m=tris[owner[k]].mat.mode;
                if(!structural(m)&&m!=Glass)continue;
                int label=withHouse(r.id,m),code=label;
                if(readHouse(code)!=r.id||code!=m)throw std::runtime_error("House ID round trip");
                m=label;++decorated;
            }
        }
        // Address and material codes are final. No changes to the GLB or
        // spatial partition, even when loading a pre-shop photograph.
        for(auto span:goods)for(size_t j=span.first;j<span.end;j++){
            int k=owner.at(j);
            const auto& t=tris[k];
            if(span.id<0||span.id>bake::oldCuts||baseMode(t.mat.mode)<0||t.mat.mode>=Card)
                throw std::runtime_error("Invalid shop item");
            shopFaces.push_back({t.e,k,span.id,t.mat.mode});
        }
        // Keep the original BVH partition for legacy films. Only after
        // sorting, expand the affected ancestors to enclose a full turn.
        // The regular per-frame refit then tightens the moving leaves.
        if(!hands.empty()){
            std::vector<int> which(tris.size(),-1);
            for(size_t j=0;j<hands.size();++j){
                const auto& hand=hands[j];
                for(size_t k=hand.first;k<hand.end;++k){
                    int index=owner.at(k);
                    // Static props appearing by time of day never leave their rest bounds.
                    if(!hand.visibilityOnly||hand.travel>0)which[index]=int(j);
                    const auto& t=tris[index];
                    if(!hand.visibilityOnly)for(V p:{t.a,t.a+t.e,t.a+t.f})
                        if(len(p-hand.hub)+hand.depth>=9.5f)throw std::runtime_error("Clock swept bounds");
                    parts.push_back({t.a,t.e,t.f,index,int(rigs.size()+j)});
                }
            }
            for(int i=int(tree.size());i-->0;){
                Node &b=tree[i];
                if(b.count){
                    for(int k=b.start;k<b.start+b.count;k++)if(which[k]>=0){
                        const auto& hand=hands[which[k]];
                        if(hand.travel>0){
                            const auto& t=tris[k];
                            V span(hand.travel);
                            for(V a:{t.a,t.a+t.e,t.a+t.f}){
                                b.low=lo(b.low,a-span);b.high=hi(b.high,a+span);
                            }
                            continue;
                        }
                        V hub=hand.hub;
                        b.low=lo(b.low,hub-V(9.5f));b.high=hi(b.high,hub+V(9.5f));
                    }
                }else for(int k:{b.start,b.start+1}){
                    b.low=lo(b.low,tree[k].low);b.high=hi(b.high,tree[k].high);
                }
            }
        }
        printf("TAGGED %zu faces, %zu addresses\n",decorated,frontage.size());
    }
    printf("%d primitives (%zu leaf patches), %zu nodes, depth %d, %zu lamps\n",i,patches,tree.size(),b.depth.load(),lamps.size());
}
size_t Mesh::indexBytes()const{
    size_t bytes=roomIndex.capacity()*sizeof(RoomIndex);
    // Include the resource header, plot, lengths and both corners per lot.
    if(fromCatalogue())bytes+=8+roomIndex.size()*(12+2*sizeof(V));
    for(auto& r:roomIndex)
        bytes+=r.faceCount()*sizeof(uint32_t)+r.nodeCount()*sizeof(uint16_t);
    return bytes;
}
void Mesh::rebuildRoom(int k,Mesh& out)const{
    auto& index=roomIndex.at(k);
    std::vector<Tri> emitted;
    emitRoom(*this,k,emitted);
    if(emitted.size()!=index.faceCount())throw std::runtime_error("Room recipe changed triangle count");
    out.roomKey=k;
    out.tris.resize(emitted.size());
    out.tree.resize(index.nodeCount());
    int next=1,token=0,face=0;
    auto fit=[&](auto&& visit,int at)->void{
        int count=index.leaf(token++);
        auto& q=out.tree.at(at);
        if(count){
            if(face+count>int(emitted.size()))throw std::runtime_error("Room leaf beyond buffer");
            q.start=face;q.count=count;
            Bounds box;
            for(int j=0;j<count;j++,face++){
                auto& t=out.tris[face]=emitted.at(index.rank(face));
                box.add(t.a);box.add(t.a+t.e);box.add(t.a+t.f);
            }
            q.low=box.low-V(.0002f);q.high=box.high+V(.0002f);
        }else{
            int a=next;next+=2;
            visit(visit,a);visit(visit,a+1);
            auto& l=out.tree[a];auto& r=out.tree[a+1];
            q={lo(l.low,r.low),a,hi(l.high,r.high),0};
        }
    };
    fit(fit,0);
    if(face!=int(out.tris.size())||next!=int(out.tree.size())||token!=next||
       (index.packed&&(len(out.tree[0].low-index.bounds.low)>.00001f||len(out.tree[0].high-index.bounds.high)>.00001f)))
        throw std::runtime_error("Incomplete room replay");
}
void Mesh::checkRoomIndex(bool verify){
    if(!emitRoom||roomPages.empty())return;
    if(fromCatalogue()){
        if(verify)for(int k=0;k<int(roomIndex.size());k++){Mesh unit;rebuildRoom(k,unit);}
        printf("RECIPE catalogue %zu pages, 0 detail triangles at startup, %zu permanent\n",roomPages.size(),tris.size());
        return;
    }
    if(roomIndex.size()!=roomPages.size()||int(tris.size())!=roomPages.back().end||
       int(tree.size())!=roomPages.back().endNode)throw std::runtime_error("Invalid room tails");
    if(verify){
        // Before eviction check every stamped primitive and every BVH node,
        // including leaves hidden from the review cameras.
        for(int k=int(roomPages.size());k-->0;){
            const auto& p=roomPages[k];
            Mesh replay;rebuildRoom(k,replay);
            for(int j=0;j<p.end-p.first;j++)
                if(std::memcmp(&tris[p.first+j],&replay.tris[j],sizeof(Tri)))
                    throw std::runtime_error("Room "+std::to_string(k)+" changed face "+std::to_string(j));
            for(int j=0;j<=p.endNode-p.beginNode;j++){
                Node q=replay.tree[j];
                q.start+=q.count?p.first:p.beginNode-1;
                auto& expected=tree[j?p.beginNode+j-1:p.root];
                if(std::memcmp(&q,&expected,sizeof(Node)))
                    throw std::runtime_error("Room "+std::to_string(k)+" changed bound "+std::to_string(j));
            }
        }
        printf("RECIPE source match %zu pages %zu triangles %zu nodes PASS\n",roomPages.size(),
               tris.size()-roomPages.front().first,tree.size()-roomPages.front().beginNode+roomPages.size());
    }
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
        if(node.count<0){
            // Off-camera shadows and collisions can visit an evicted house.
            // Keep one immutable mesh per layer for adjacent queries, independent
            // of the shot list. Concurrent readers keep their own lifetime.
            int k=-node.count-1;
            auto& recent=lastRoom[k/(roomPages.size()/std::size(lastRoom))];
            auto room=std::atomic_load(&recent);
            if(!room||room->roomKey!=k){
                auto made=std::make_shared<Mesh>();rebuildRoom(k,*made);
                room=made;std::atomic_store(&recent,room);
            }
            float local;
            if(!room->clear(a,b,local)&&local<distance){distance=local;visible=false;}
            continue;
        }
        if(!node.count){stack[n++]=node.start;stack[n++]=node.start+1;continue;}
        for(int j=node.start;j<node.start+node.count;j++){
            const auto& tri=tris[j];
            // Decorated plants store an instance ID above the tile index.
            // Decode the far silhouette exactly as in the GPU tracer.
            int mode=tri.mat.mode;
            if(mode>=PlantCode)mode=Card+(mode&15);
            if(mode>=Panel&&mode<Panel+MaxForms){
                V p=toLocal(tri,a-tri.a),u=toLocal(tri,d);
                float local=0;
                if(!forms[mode-Panel].clear(p,p+u*distance,local)){
                    distance=local/len(u);visible=false;
                }
                continue;
            }
            V g=cross(d,tri.f),s=a-tri.a; float det=dot(tri.e,g);
            if(fabsf(det)<1e-10f)continue;
            // A vertical ray may land exactly on a radial seam. Permit only roundoff at a shared edge.
            constexpr float epsilon=2e-6f;
            float x=dot(g,s)/det; if(x< -epsilon||x>1+epsilon)continue;
            V q=cross(s,tri.e);float y=dot(q,d)/det;if(y< -epsilon||(mode>=Card?y:x+y)>1+epsilon)continue;
            float z=dot(q,tri.f)/det;
            if(z>.0003f&&z<distance-.0003f){
                if(mode>=Card&&!atlasSample(atlas.data(),mode,x,y))continue;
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
