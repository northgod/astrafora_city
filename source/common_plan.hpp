#pragma once
// One leaf swings into the room. The corridor remains passable at all angles.
constexpr float commonX=-15.099f,commonZ=15.91f,leafSpan=1.68f;
constexpr float pivotX=commonX-leafSpan*.5f;
constexpr float tableX=-12.42f,tableZ=20.53f;
inline bool commonClear(V p,float a){
    float t=a*pi*.5f;
    V d(cosf(t),0,sinf(t)),r(p.x-pivotX,0,p.z-commonZ);
    return len(r-d*std::clamp(dot(r,d),0.f,leafSpan))>.344f;
}
inline bool inCommon(V p){
    float x=p.x,z=p.z;
    if(x< -21.78f||x> -6.83f||z>23.10f||!commonClear(p,open[commonDoor]))return false;
    if(z<16.62f)return fabsf(x-commonX)<.485f;
    if(z<17.48f&&(x< -16.47f||x> -13.57f))return false;
    // Two clusters of seats leave a clear lane between them.
    if(x< -17.71f&&z>18.76f)return false;
    if(x> -8.02f&&z>17.694f)return false;
    if(z>22.87f&&x< -17.22f)return false;
    if(z>22.21f&&x> -10.67f)return false;
    if(x< -21.02f&&z>17.54f)return false;
    if(fabsf(x+13.01f)<.59f&&fabsf(z-19.213f)<.56f)return false;
    if(x< -17.28f&&z<17.59f)return false;
    float dx=x-tableX,dz=z-tableZ;
    if(dx*dx+dz*dz<1.08f)return false;
    for(float a:{.23f,1.69f,3.37f,4.81f}){
        V r=disk(a),q=V(dx,0,dz)-r*(a>3&&a<4?1.17f:.99f);
        if(fabsf(dot(q,r))<.62f&&fabsf(dot(q,disk(a+pi*.5f)))<.61f)return false;
    }
    return true;
}
