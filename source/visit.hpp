#pragma once
// One reference frame for the floor, acoustic boundaries and camera tracks.
// x runs along the facade, z into the shop. Local zero is the outside of the door.
namespace rooms {
struct Interior {
    V origin,right,inward; float width,depth,height;
    V world(V a)const{return origin+right*(a.x*width*.1f)+up(a.y)+inward*a.z;}
    V local(V p)const{
        V a=p-origin;
        return V(dot(right,a)*10/width,a.y,dot(inward,a));
    }
    bool contains(V p)const{
        V a=local(p);
        return fabsf(a.x)<5&&a.z>=0&&a.z<depth&&a.y>=0&&a.y<height;
    }
};
inline Interior cafe(){
    const auto& c=city::heroFront[city::MilkCafe];
    return {c.pt(0,0,.265f),city::rightOf(c.f),-c.f,c.width,5.42f,3.26f};
}
constexpr int visitID=3,visitSeconds=18;
inline float doorAt(float t){
    return smooth(1.43f,2.41f,t)*(1-smooth(5.71f,7.06f,t));
}
inline float level(float z){return 1.569f+.14f*smooth(-.79f,-.18f,z);}
inline Camera tour(float t){
    auto room=cafe();
    float step=smooth(.42f,6.99f,t);
    float z=-3.112f+5.985f*step;
    float x=-3.025f-.086f*step+2.729f*smooth(6.66f,13.49f,t);
    float turn=.088f-.114f*smooth(.14f,3,t)+.32f*smooth(3.65f,6.38f,t)+
        .696f*smooth(6.24f,8.86f,t)+.55f*smooth(9.89f,12.11f,t)+
        2.21f*smooth(11.87f,16.91f,t);
    float tilt=.018f+.062f*smooth(4,6.15f,t)-.362f*smooth(6.64f,9.39f,t)
              +.24f*smooth(10,12.3f,t)-.123f*smooth(12.53f,16.27f,t);
    V v(sinf(turn),tilt,cosf(turn));
    V p(x,level(z)-.191f*smooth(12.72f,16.26f,t),z-.196f*smooth(13.81f,17.17f,t));
    return {room.world(p),room.world(p+v),57-8*smooth(6.5f,9,t)+7*smooth(10,12.45f,t)-5*smooth(13.57f,17.6f,t)};
}
// A grounded, silent dolly. Buffer furniture and the entire door sweep by
// the camera radius. The landing outside belongs to the cafe walk.
inline bool navigable(V p,float door){
    if(p.z< -3.86f||p.z>3.16f||fabsf(p.x)>4.54f)return false;
    if(p.z<-.38f)return p.x>-4.09f&&p.x< -2.49f;
    if(p.z<.38f&&(p.x< -3.745f||p.x> -2.804f))return false;
    if(p.z<2.614f&&p.x> -2.634f)return false;
    if(p.z<2.39f&&p.x< -3.919f)return false;
    V d(cosf(door*1.29f),0,sinf(door*1.29f));
    V q(p.x+3.97f,0,p.z);
    return len(q-d*std::clamp(dot(q,d),0.f,1.398f))>.284f;
}
inline bool canSwing(V p){
    return p.x>=-4.22f&&p.x< -2.35f&&p.z> -2.48f&&p.z<2.87f&&
        (p.z<-.266f||len(V(p.x+3.97f,0,p.z))>1.71f);
}
inline V glide(V eye,V delta,float door){
    Interior space=cafe();V p=space.local(eye),step=space.local(eye+delta)-p;
    int pieces=1+int(len(step)/.043f);step=step/float(pieces);
    for(int i=0;i<pieces;i++){
        if(navigable(p+side(step.x),door))p.x+=step.x;
        if(navigable(p+along(step.z),door))p.z+=step.z;
    }
    p.y=level(p.z);
    return space.world(p);
}
} // namespace rooms
