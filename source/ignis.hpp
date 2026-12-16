#pragma once
// In city::, after field.hpp. x runs towards the school, z runs uphill.
// Heights are absolute. Keep this in step with tools/ignis/measure.py.
namespace ignis {
inline const V axis=-unit(flat(S::stairTop-S::ignis)),across=rightOf(-axis),datum=flat(S::ignis);
inline V world(V p){return datum+across*p.x+up(p.y)+axis*p.z;}
inline V local(V w){V d=w-datum;return {dot(d,across),d.y,dot(d,axis)};}
constexpr float hallY=20.8f,roomY=24.4f,bay=3.6f,firstBay=26.8f;
constexpr float bedroom(int i){return firstBay+bay*(4.5f+i);}
constexpr float hinge(int i){return bedroom(i)-.7f;}
constexpr float columns[]={25.6f,31,36.4f},rows[]={-10.5f,2.3f};
struct Wing {float x,z;};
constexpr Wing wings[]={{-57,-16},{-26,24},{0,25},{30,24},{55,-10.4f}};
// Reserve just the actual intersecting background plots. Do not perturb
// the procedural RNG of the next lot, nor the addresses on the high street.
inline bool reserved(V base,V u,V v){
    V p=local(base);
    if(fabsf(p.x)>85||p.z< -40||p.z>110)return false;
    for(auto b:wings){
        V d=flat(base-world({b.x,0,b.z+32}));
        bool apart=false;
        for(V n:{across,axis,unit(u),unit(v)})
            apart|=fabsf(dot(d,n))>=fabsf(dot(u,n))+fabsf(dot(v,n))+7*fabsf(dot(n,across))+32*fabsf(dot(n,axis));
        if(!apart)return true;
    }
    return false;
}
inline float open[2]{};
inline float floorY(V p){
    return p.x>53.6f?hallY+3.6f*sat((p.z-20.1f)/6.2f):hallY;
}
inline bool clearOfLeaf(V p,int i,float a){
    float t=a*pi*.5f;
    V rel(p.x-56.4f,0,p.z-hinge(i)),dir(-sinf(t),0,cosf(t));
    return len(rel-dir*std::clamp(dot(rel,dir),0.f,.985f))>.235f;
}
// Coordinates below are clearances for the eye centre including a shoulder margin.
inline bool inside(V p){
    float x=p.x,z=p.z;
    auto box=[=](float l,float r,float a,float b){return x>=l&&x<=r&&z>=a&&z<=b;};
    if(z>26.65f&&x>53.6f){
        if(box(53.98f,56.06f,26.65f,52.43f)){
            for(int i=0;i<2;i++)if(!clearOfLeaf(p,i,open[i]))return false;
            return true;
        }
        for(int i=0;i<2;i++){
            float c=bedroom(i);
            if(!clearOfLeaf(p,i,open[i]))continue;
            if(box(56,56.86f,c-.41f,c+.02f))return true;
            if(!box(56.77f,61.59f,c-1.47f,c+1.47f))continue;
            if(z<c-.25f&&(x>59.13f||x<58.94f))return false;
            if(x<57.34f&&z>c+.34f)return false;
            if(i==0)return !(x>60.52f||box(58.15f,60.45f,c+.44f,c+2));
            return !(x>60.68f||box(57.46f,58.7f,c+.34f,c+2)||box(58.56f,60.64f,c+.86f,c+2));
        }
        return false;
    }
    if(box(54.07f,55.93f,18.5f,26.8f)||box(5,54.9f,18.53f,20.47f))return true;
    if(box(-5.2f,6,12.61f,23.36f))return !(x< -3.25f&&z>15);
    if(box(5,39.4f,12.56f,14.98f)||box(29.85f,32.15f,11.17f,12.9f))return true;
    if(box(39.26f,40.58f,.61f,2.39f)||box(40.47f,42.6f,-3.6f,4.6f))return true;
    if(!box(22.67f,39.26f,-18.23f,11.44f)||box(38.21f,40,4.42f,7.91f))return false;
    for(float u:columns)for(float w:rows)
        if(fabsf(x-u)<1.54f&&fabsf(z-w)<5.5f)return false;
    return true;
}
inline V glide(V eye,V delta){
    V p=local(eye);
    int n=1+int(len(delta)/.045f);
    V a=side(dot(delta,across)/n),b=along(dot(delta,axis)/n);
    for(int j=0;j<n;j++){
        if(inside(p+a))p+=a;
        if(inside(p+b))p+=b;
    }
    p.y=floorY(p)+1.6f;
    return world(p);
}
#include "ignis_set.hpp"
}
