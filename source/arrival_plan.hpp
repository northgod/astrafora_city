// Included in city::ignis. All dimensions in metres from the forecourt.
namespace arrival {
constexpr int bob=-66;
inline const V dial{0,24.112f,22.838f},pivot{0,23.026f,22.78f};
constexpr float drop=1.455f,halfBeat=terrace::interval;
using loom::arcade::first;
using loom::arcade::pitch;
using loom::arcade::inner;
using loom::arcade::outer;
using loom::arcade::bays;
using loom::arcade::lane;
using loom::arcade::soffit;
using loom::arcade::halfRoof;
using loom::arcade::overhang;
using loom::arcade::lanternY;
using loom::arcade::covered;
constexpr float gap(int bay){return first+(bay+.5f)*pitch;}
inline Pose pendulum(float t){
    float angle=.112f*cosf(t*pi/halfBeat);
    V pole=-axis;
    return {world(pivot),V(),turn(side(),pole,angle),turn(up(),pole,angle),turn(along(),pole,angle)};
}
// The diagonal track ends between piers two and three. Its worn edges
// extend beyond the walkable strip by a shoe width on each side.
using loom::arcade::shortcut;
constexpr float lawnEdge=7.11f,lawnBack=17.44f;
inline const V meetingPoint{.12f,0,spring.z};
constexpr float roseRadius=2.59f;
inline float grassHeight(float x,float z){
    float path=smooth(.95f,.21f,fabsf(z-shortcut(x)));
    float shoulder=smooth(lawnEdge,lawnEdge+.33f,x)*smooth(lawnBack,lawnBack-.33f,x);
    return .087f-.04f*path-.037f*path*(1-shoulder);
}
inline bool underCover(V p){
    float x=fabsf(p.x),z=p.z;
    // Keep the two crossings in the axes of the first and fifth arch.
    if(z<first+.5f||z>8.28f||x>outer-.48f)return false;
    if(x>inner+.56f)return true;
    if(x>=inner-.56f&&fabsf(z-first-pitch*roundf((z-first)/pitch))<.61f)return false;
    if(x>17.79f)return true;
    if(x<8.66f&&fabsf(z-6.f)<.51f)return false;
    if(fabsf(x-16.f)<.94f&&(fabsf(z)<.96f||fabsf(z+12.f)<.96f))return false;
    if(fabsf(z-shortcut(x))<.55f)return true;
    if(fabsf(z-3.48f)<1.12f||fabsf(z+20.43f)<.85f)return true;
    return false;
}
inline bool inHall(V p){
    if(p.x< -3.14f&&p.z>15.f)return false;
    if(fabsf(p.x)<1.49f&&p.z>22.12f)return false;
    if(p.z>22.58f&&fabsf(p.x)>1.49f)return false;
    return !(p.x>3.77f&&p.z>20.91f);
}
}
