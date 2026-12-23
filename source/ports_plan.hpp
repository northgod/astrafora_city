#pragma once
// +z goes inland from the outer lip; the datum is the dry working apron.
// The two river banks follow the survey. The third is inside the lock.
namespace ports {
enum Bank {East, Timber, Sea, Banks};
inline bool bare=false,bareFair=false,bareTrade=false;
struct Frame {
    V o,x,z;
    float water,half;
    V point(V p)const{return o+x*p.x+up(p.y)+z*p.z;}
    V local(V p)const{V q=p-o;return {dot(q,x),q.y,dot(q,z)};}
};
inline Frame banks[Banks]{};
inline bool ready=false;
inline void survey(){
    ready=false;
    // Even a comparison with the old massing needs the same camera frames.
    if(island.wharves.size()!=2)throw std::runtime_error("Elne wharf inventory");
    banks[East]={slip::point({-72,.32f,-37}),relay::inland,-relay::upstream,-3.704f,27};
    for(int k=Timber;k<=Sea;k++){
        auto &d=island.wharves[k-1];
        V z=unit(E*d[2]+N*d[3]);
        banks[k]={world(d[0],d[1],d[4]+2.54f)-z*9,-rightOf(z),z,-2.54f,47};
    }
    ready=!bare;
}
constexpr float railDeck=.998f;
inline float apron(int k,float z){return k==East?0.f:.05f*z;}
inline float road(int k,float z){
    // Run out to the two old cart roads, leaving space between the sheds.
    if(k==East)return 0.f; // straight through the gap between the central pair
    return (k==Timber?-9.4f:9.4f)*smooth(11,32,z);
}
inline float bed(int k,float x,float z){
    if(k==East){
        // Exact seam on the shipwright's last row, x=-54 in his frame.
        return slip::bed(-72-z,x-37)-.32f-.34f*smooth(-18,-6,z)*smooth(-5,-10,z);
    }
    float wave=.083f*sinf(x*.92f+z*.51f)+.05f*cosf(.65f*x-z*.43f);
    return banks[k].water-4.28f+wave+1.35f*smooth(-16,0,z);
}
inline float ramp(int k,float x,float z){
    if(k==East){
        float street=on(banks[k].point({x,0,36})).y-banks[k].o.y+.025f;
        return street*sat((z-30)/6.f);
    }
    if(z<=21.f)return apron(k,z);
    float ground=on(banks[k].point({x,0,z})).y-banks[k].o.y;
    return ground+.032f+(apron(k,21)-ground-.032f)*smooth(36,21,z);
}
inline int reach(V eye){
    if(!ready||bare)return -1;
    for(int k=0;k<Banks;k++){
        const Frame& b=banks[k];
        bool fair=k==Timber&&!bareFair;
        bool trade=fair&&!bareTrade;
        if(sq(eye-b.o)>(trade?326*326:fair?115*115:90*90))continue;
        V p=b.local(eye);
        if(k==East){
            // Continue into the already modelled floor of the repair bay.
            if(p.x>-28.99f&&p.x<29.99f&&p.z<0&&p.z>=-30.1f)return k;
        }else if(p.x>(trade?-315.f:fair?-102.f:-50.f)&&p.x<50&&p.z<0&&p.z>-46)return k;
    }
    return -1;
}
inline float immersion(V eye){
    int k=reach(eye);
    if(k<0)return 0;
    V p=banks[k].local(eye);float h;
    return p.y>=bed(k,p.x,p.z)-.1f&&island.surface(eye,h)>=256&&eye.y<h?h-eye.y:0.f;
}
inline int beside(V eye){
    if(ready&&!bare)for(int k=0;k<Banks;k++)
        if(sq(eye-banks[k].o)<82*82||(k==Timber&&!bareFair&&sq(eye-banks[k].point({-75,0,0}))<48*48))return k;
    return -1;
}
}
