#pragma once
// City-scale acoustic geometry. Created once on the main thread after the
// house ledger is complete. The audio thread traverses only immutable arrays.
namespace lane::acoustic {
struct Limits {
    V low{1.e8f},high{-1.e8f};
    void add(const Limits& b){low=lo(low,b.low);high=hi(high,b.high);}
    // Clip a finite segment. Returning its entry and exit also lets a thin
    // grazing intersection fade in instead of toggling the whole source.
    bool clip(V p,V d,float& a,float& b)const{
        for(int i=0;i<3;i++){
            if(fabsf(d[i])<1.e-6f){
                if(p[i]<low[i]||p[i]>high[i])return false;
            }else{
                float u=(low[i]-p[i])/d[i],v=(high[i]-p[i])/d[i];
                a=fmaxf(a,fminf(u,v));b=fminf(b,fmaxf(u,v));
                if(a>b)return false;
            }
        }
        return true;
    }
};
struct Envelope {
    V mid,right,front,half;
    Limits bounds;
    int lot;
    Envelope(const Upkeep& p,int id):front(p.f),lot(id){
        right=city::rightOf(front);
        // Detailed facades start at p. The distant massing ledger stores
        // centres. Both sets of dimensions come from the visible buildings.
        bool centered=p.trade==-2;
        mid=p.p+up(p.height*.5f)-front*(centered?0.f:p.depth*.5f);
        half=V(p.width,p.height,p.depth)*.5f;
        V a=right*half.x,b=front*half.z;
        V pad=hi(a,-a)+hi(b,-b)+up(half.y);
        bounds={mid-pad,mid+pad};
    }
    V local(V p)const{return {dot(p,right),p.y,dot(p,front)};}
    bool contains(V p)const{
        V q=local(p-mid);
        return fabsf(q.x)<half.x&&fabsf(q.y)<half.y&&fabsf(q.z)<half.z;
    }
    float thickness(V eye,V ray,float length)const{
        V p=local(eye-mid),d=local(ray);
        float a=0,b=1;
        if(!Limits{-half,half}.clip(p,d,a,b))return 0;
        if(a==0&&b==1)return 0; // two points in the same room
        return fmaxf(0.f,(b-a)*length);
    }
};
struct Blockers {
    float solid=0;
    int room=-1,wall=-1;
    int crossings=0;
};
struct Index {
    struct Branch {Limits box;int begin,end,left=-1,right=-1;};
    std::vector<Envelope> bodies;
    std::vector<Branch> tree;
    int split(int begin,int end){
        Branch n{{},begin,end};
        for(int i=begin;i<end;i++)n.box.add(bodies[i].bounds);
        int k=int(tree.size());tree.push_back(n);
        if(end-begin>6){
            V ext=n.box.high-n.box.low;
            int axis=ext.x>ext.z?0:2,m=(begin+end)/2;
            std::nth_element(bodies.begin()+begin,bodies.begin()+m,bodies.begin()+end,
                [axis](const Envelope& a,const Envelope& b){
                    return a.mid[axis]==b.mid[axis]?a.lot<b.lot:a.mid[axis]<b.mid[axis];
                });
            int l=split(begin,m),r=split(m,end);
            tree[k].left=l;tree[k].right=r;
        }
        return k;
    }
    void build(){
        tree.clear();bodies.clear();
        bodies.reserve(city::properties.size());
        for(const auto& p:city::properties)bodies.emplace_back(p,int(bodies.size()));
        if(!bodies.empty())split(0,int(bodies.size()));
    }
    void visit(int index,V eye,V ray,float dist,int skip,Blockers& hit)const{
        auto& n=tree[index];float a=0,b=1;
        if(!n.box.clip(eye,ray,a,b))return;
        if(n.left>=0){
            visit(n.left,eye,ray,dist,skip,hit);
            if(hit.solid<10)visit(n.right,eye,ray,dist,skip,hit);
        }else for(int k=n.begin;k<n.end;k++){
            const Envelope& item=bodies[k];
            if(dist==0){if(item.contains(eye))hit.room=item.lot;}
            else if(item.lot!=skip){
                float length=item.thickness(eye,ray,dist);
                if(length>0){hit.solid+=length;hit.wall=k;hit.crossings++;}
            }
        }
    }
    Blockers query(V eye,V source,int skip=-1)const{
        Blockers hit;
        if(!tree.empty())visit(0,eye,source-eye,len(source-eye),skip,hit);
        return hit;
    }
};
inline Index town;
inline V ripple(float x=0){return V(x,.34f,-5.52f);}
inline V innerTable(){
    const auto& c=city::heroFront[city::MilkCafe];
    return c.pt(-1.21f-.481f,.927f,-1.59f);
}
inline V threshold(){
    const auto& c=city::heroFront[city::MilkCafe];
    return c.pt(-.328f*c.width,1.36f,.22f);
}
inline float visitOpening(float t){
    return smooth(0,.62f,t)*(1-smooth(2.32f,3.48f,t));
}
inline bool openForService(double hour){return hour>5.1&&hour<18.4;}
inline float spanScale(){return len(city::S::bridgeN-city::S::bridgeS)/31.32f;}
// Ellipse used by Block::viaduct. An unobstructed crossing has both clipped
// endpoints inside the SAME convex opening. The centre pier separates them.
inline float ceiling(float z){
    float u=(fabsf(z)/spanScale()-5.52f)/4.865f;
    return fabsf(u)>=1?0:.46f+3.18f*sqrtf(1-u*u);
}
inline float pier(V p,V q){
    float a=0,b=1,w=city::S::bridgeWidth*.5f;
    V d=q-p;
    if(!Limits{{-w,-.35f,city::S::bridgeS.z},{w,5,city::S::bridgeN.z}}.clip(p,d,a,b))return 0;
    V l=p+d*a,r=p+d*b;
    if(l.z*r.z>0&&l.y<ceiling(l.z)&&r.y<ceiling(r.z))return 0;
    return (b-a)*len(d);
}
struct Space {
    float indoors=0,vault=0,clearance=0;
    explicit Space(V eye){
        if(!previousTown){
            V p=city::meridian::local(eye);
            if(p.x> -54&&p.x< -44&&fabsf(p.z)<30&&p.y> -1&&p.y<10){
                vault=.64f*smooth(-44,-48,p.x);indoors=.16f*vault;clearance=8.11f;
                return;
            }
            float rim=fmaxf(fabsf(p.x),fabsf(p.z));
            if(rim<16.7f&&p.y> -1.f&&p.y<14.6f){
                vault=.88f*smooth(16.7f,9.2f,rim);
                indoors=.24f*vault;clearance=11.43f;
                return;
            }
        }
        if(!previousTown){
            using namespace city::chronos;
            V a=local(eye);
            if(a.y>level&&a.y<level+4.8f&&a.z>entry-.4f&&a.z<back+.18f&&a.x> -7.11f&&a.x<11.69f){
                float depth=smooth(entry-.4f,entry+2.53f,a.z);
                if(a.x>7.11f){
                    vault=.72f*depth*smooth(back+.18f,back-1.86f,a.z);
                    indoors=.23f*vault;clearance=2.12f;
                }else{
                    float air=smooth(4.62f,7.1f,a.x)*smooth(3.1f,1.18f,fabsf(a.z-delivery));
                    indoors=(.82f-.58f*air)*depth;vault=(.31f+.28f*air)*depth;clearance=2.76f;
                }
                return;
            }
        }
        if(!previousTown){
            using namespace city::azurite;
            V a=local(eye);
            if(a.y>level&&a.y<level+9.5f&&a.z>entry-.4f&&a.z<back+.18f){
                float depth=smooth(entry-.4f,entry+2.41f,a.z);
                if(fabsf(a.x)<7.13f){
                    // Open doors and a carpet between walls of books.
                    float draft=smooth(3.14f,1.28f,fabsf(a.z-sideDoor))*smooth(-4.18f,-7.13f,a.x);
                    float rug=smooth(3.21f,2.38f,len(city::flat(a-along(deskZ))));
                    indoors=(.76f+.16f*rug)*depth*(1-.62f*draft);
                    vault=(.29f-.19f*rug)*depth;
                    clearance=3.61f;
                    return;
                }
                if(a.x> -12.91f&&a.x<= -7.13f&&a.y<level+4.8f){
                    vault=.66f*depth*smooth(back+.18f,back-1.68f,a.z);
                    indoors=.26f*vault;clearance=2.1f;
                    return;
                }
            }
        }
        V p=city::ignis::local(eye);
        int bay=loom::waterworks::bayWing(p);
        if(!previousTown&&bay>=0){
            p=loom::waterworks::drawing(p,bay);
            int tier=loom::waterworks::level(p.y);
            float wet=tier==1?smooth(19.93f,21.64f,p.z):0.f;
            indoors=.94f;
            vault=tier==0?.715f:tier==2?.308f:.144f+.394f*wet;
            clearance=tier==0?1.72f:tier==2?1.183f:1.33f+.54f*wet;
            return;
        }
        if(!previousTown&&(loom::waterworks::newHall(p)||loom::waterworks::newStair(p))){
            indoors=.84f;vault=.222f;clearance=1.42f;return;
        }
        if(!previousTown&&p.y>=20.8f&&p.y<28.1f){
            if(p.x>=-40&&p.x<-6){
                if(p.x> -23&&p.z>=16&&p.z<24&&p.y<25.67f){
                    float cloth=smooth(2.6f,1.1f,len(V(p.x+12.42f,0,p.z-20.53f)));
                    vault=.18f-.098f*cloth;indoors=.85f+.11f*cloth;clearance=1.54f;return;
                }
                if(p.z>=12&&p.z<16){vault=.23f;indoors=.62f;clearance=2.1f;return;}
                if(p.x< -22&&p.z<12&&p.z>=-29){
                    float hall=smooth(-18,-16,p.z);
                    float soft=city::ignis::matHeight(p)/.082f;
                    vault=.08f+hall*(.72f-.23f*soft);
                    indoors=.92f-.68f*hall;clearance=1.23f+2.29f*hall;return;
                }
            }
            if(p.x>=22&&p.x<=39&&p.z>=-34&&p.z< -22&&p.y<26.4f){
                indoors=.88f;vault=.32f;clearance=1.92f;return;
            }
            if(p.x>=22&&p.x<=41.5f&&p.z>=-22&&p.z<12){
                float air=1-smooth(38.9f,40.85f,p.x);
                vault=.79f*air;indoors=.18f*air;clearance=3.72f;return;
            }
            if(p.x>=6&&p.x<15.52f&&p.z>15.5f&&p.z<18&&p.y<24.32f){
                float rug=smooth(7.1f,9.f,p.x)*smooth(14.78f,12.f,p.x);
                indoors=.84f+.13f*rug;vault=.124f-.082f*rug;clearance=1.16f;return;
            }
            if(fabsf(p.x)<6&&p.z>=12&&p.z<24){
                vault=.57f;indoors=.39f;clearance=3.1f;return;
            }
            if(p.x>=53.6f&&p.x<62&&p.z>=17.5f&&p.z<53.6f){
                indoors=p.x>56.4f?1.f:.81f;return;
            }
            if(p.x>=6&&((p.z>=18&&p.z<21&&p.x<53.6f)||(p.z>=12&&p.z<15.5f&&p.x<40))){
                indoors=p.z>18?.42f:.71f;vault=.15f;clearance=1.64f;return;
            }
        }
        indoors=town.query(eye,eye).room>=0?1.f:0.f;
        clearance=ceiling(eye.z)-eye.y;
        float edge=city::S::bridgeWidth*.5f-fabsf(eye.x);
        vault=smooth(-1.7f,1.2f,edge)*smooth(.05f,.78f,clearance)*smooth(-.12f,.15f,eye.y);
    }
};
struct Route {
    V point;
    float gain=1,cut=1;
};
inline Route route(V ear,V source,float opened){
    Route answer{source};
    if(len(source-ear)<.001f)return answer;
    const int id=city::shopLots[city::MilkCafe];
    const auto& cafe=city::properties[id];
    const Envelope shell(cafe,id);
    const bool listenerInside=shell.contains(ear),sourceInside=shell.contains(source);
    const V outside=listenerInside?source:ear,inside=listenerInside?ear:source;
    const bool doorway=listenerInside!=sourceInside&&dot(outside-cafe.p,cafe.f)>0;
    auto hit=town.query(ear,source,doorway?id:-1);
    float stone=pier(ear,source),depth=hit.solid+stone;
    if(depth>0){
        float shade=smooth(0,1.24f,depth);
        answer.gain=1-shade*(.72f+.213f*smooth(1,8,depth));
        answer.cut=1-shade*(.875f+.082f*smooth(1,8,depth));
    }
    // One visible exterior corner. A low-passed path around that edge can
    // dominate transmission through several metres of building. Neither
    // endpoint may be indoors and both legs must clear neighbouring lots.
    if(!doorway&&hit.crossings==1&&stone==0){
        const auto& wall=town.bodies[hit.wall];
        V e=wall.local(ear-wall.mid),v=wall.local(source-wall.mid);
        for(float x:{-wall.half.x,wall.half.x})for(float z:{-wall.half.z,wall.half.z}){
            if(!((e.x*x>x*x&&v.z*z>z*z)||(v.x*x>x*x&&e.z*z>z*z)))continue;
            V edge=wall.mid+wall.right*x+wall.front*z;
            float l=len(city::flat(ear-edge)),r=len(city::flat(source-edge));
            edge.y=ear.y+(source.y-ear.y)*l/fmaxf(.01f,l+r);
            if(fabsf(edge.y-wall.mid.y)>wall.half.y)continue;
            float path=len(ear-edge)+len(source-edge),excess=fmaxf(0,path-len(source-ear));
            float gain=.36f/(1+.19f*excess);
            if(gain<=answer.gain||town.query(ear,edge,wall.lot).solid>.01f||
               town.query(edge,source,wall.lot).solid>.01f)continue;
            float blend=smooth(0,.14f,gain-answer.gain);
            answer.point=mix(answer.point,ear+unit(edge-ear)*path,blend);
            answer.cut=fmaxf(answer.cut,.29f/(1+.15f*excess));
            answer.gain=gain;
        }
    }
    if(doorway){
        // Closed facade transmits a faint low band. The alternate path goes
        // from the room via the lintel to the street (or in reverse).
        V gate=threshold();
        float d=len(outside-gate),extra=fmaxf(0,d+len(inside-gate)-len(ear-source));
        float cosine=sat(dot(unit(outside-gate),cafe.f));
        float aperture=opened*(.22f+.78f*sqrtf(cosine))/(1+.088f*extra);
        answer.gain*=.066f+.89f*aperture;
        answer.cut*=.063f+.86f*aperture;
        V dir=unit(gate-ear);
        if(len(dir)>.1f)answer.point=mix(source,ear+dir*(len(source-ear)+extra),smooth(0,.38f,aperture));
    }
    return answer;
}
// Smooth propagation changes in the mono signal before either panner.
// Each source owns a filter history. A reused slot never inherits the last
// note, and the downstream HRTF still drains its own convolution tail.
struct Shade {
    float gain=1,cut=1,low=0;
    Route path{};
    void aim(V ear,V source,float opening,bool on,bool fresh){
        path=on?route(ear,source,opening):Route{source};
        if(fresh){gain=path.gain;cut=path.cut;low=0;}
        if(path.gain==1&&gain>.99995f)gain=1;
        if(path.cut==1&&cut>.99995f)cut=1;
    }
    float process(float x){
        if(gain==1&&cut==1&&path.gain==1&&path.cut==1){low=x;return x;}
        gain+=.00124f*(path.gain-gain);
        cut+=.00124f*(path.cut-cut);
        low+=cut*(x-low);
        return gain*low;
    }
};
} // namespace lane::acoustic
