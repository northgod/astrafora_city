// Inside city::ignis. Coordinates refer to the central 9.2 m stair bay,
// not to the 3.6 m rhythm of bedrooms on either side.
namespace baths {
namespace w=loom::waterworks;
using w::stairFoot;
using w::tread;
using w::landing;
constexpr float topGate=26.14f,lowGate=19.14f;
constexpr float chamber(int i){return 57.161f+i*1.342f;}
constexpr float vanity(int i){return 23.421f+1.213f*i;}
constexpr float gateLeft=58.785f,gateRight=60.20f;
constexpr float locker(int i){return 58.11f+i*.474f;}
inline int nearestRose(V site){
    int i=w::bayWing(site);
    if(i<0)return -1;
    V p=w::drawing(site,i);
    if(w::level(p.y)!=1||p.z<20.61f||p.z>23.17f||p.x<56.59f||p.x>61.81f)return -1;
    return (p.x>w::centre?2:0)+(p.z>w::firstPier+w::span?1:0);
}
inline void setTake(int id,int iWing=w::east){
    w::rinse={};
    w::rinse.owner=iWing;
    if(id==7)w::rinse.toggle(0,-.62f);
    if(id==14)for(int i=0;i<w::showers;i++)w::rinse.toggle(i,-2.9f+i*.71f);
}
inline bool footprint(V p){return p.x>55.926f&&p.x<62.01f&&p.z>17.46f&&p.z<26.81f;}
inline bool approachBay(V p,V q,int i){
    // Stair to the upper washroom and the bedroom passage. The upper
    // landing closes the space below it, so there is no through corridor.
    if(fabsf(q.x-55)<.93f&&q.z>=18.5f&&q.z<=52.43f)return true;
    if(p.x>=-57.73f&&p.x<=-37.86f&&p.z>=13.56f&&p.z<=14.51f)return true;
    if(i==0)return false;
    if(i==1)return fabsf(p.x+26.f)<.712f&&p.z>=13.68f&&p.z<=53.7f;
    if(i==3)return fabsf(p.x-30.f)<.718f&&p.z>=19.18f&&p.z<=53.7f;
    // Approach C beside the clock, then turn into its centre aisle.
    return (p.x> -3.04f&&p.x< -1.96f&&p.z>=21.41f&&p.z<28.51f)||
           (p.x> -3.04f&&p.x<.75f&&p.z>=27.04f&&p.z<28.51f)||
           (fabsf(p.x)<.75f&&p.z>=27.33f&&p.z<=54.7f);
}
inline float floorAt(V p){
    return w::floorAtHeight(p.y);
}
inline bool walk(V p){
    int tier=w::level(p.y);
    float x=p.x,z=p.z;
    if(x>61.54f||z<18.01f||z>26.427f)return false;
    // The works can be inspected from a dedicated camera only.
    if(!tier)return x>57.51f&&x<60.87f&&z>18.39f&&z<24.38f;
    if(x<56.81f)
        return tier==2?(z>25.779f&&z<26.426f):(z>18.685f&&z<19.548f);
    if(tier==2){
        if(x>60.866f&&z>22.63f)return false;
        if(z>22.142f&&z<22.847f&&x<59.841f)return false;
        if(x>61.19f&&z>20.51f&&z<23.21f)return false;
        if(z<19.96f){
            if(z<18.954f)return false;
            return fabsf(x-chamber(0))<.273f||fabsf(x-chamber(2))<.282f;
        }
        if(z>22.36f&&x<57.022f&&z<24.99f)return false;
        return true;
    }
    // A dry return behind the screen, then a straight aisle between the two arcades.
    if(z<18.547f||z>23.25f)return false;
    if(z<20.827f&&x>61.114f)return false;
    if(x>57.37f&&x<58.012f&&z<19.704f)return false;
    if(x>58.50f&&x<gateLeft+.31f&&z>19.136f&&z<20.827f)return false;
    if(z>20.122f&&z<20.827f&&x<gateLeft+.31f)return false;
    if(z>19.558f&&z<20.827f&&x>gateRight-.31f)return false;
    if(z>=20.827f&&(x<w::pillar(0)+.354f||x>w::pillar(1)-.354f)){
        if(x<57.032f||x>61.36f)return false;
        return fabsf(z-w::roseZ(0))<.314f||fabsf(z-w::roseZ(1))<.314f;
    }
    if(z>22.974f&&fabsf(x-w::centre)<1.04f)return false;
    return true;
}
}
