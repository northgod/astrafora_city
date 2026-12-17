#pragma once
// Metres in the same lodge frame as the desk and dining hall.
// The grass is a raised surface with a shallow stitched bevel.
constexpr float practiceX=-31,practiceZ=-2.5f,halfGate=1.44f;
constexpr float mirrorZ=-16.55f;
constexpr int libraryCopy=-3;
inline bool borrowed=false;
inline const V firstMark{practiceX,0,1.4f},farMark{practiceX,0,-6.4f};
inline float matHeight(V p){
    float edge=fminf(6.3f-fabsf(p.x-practiceX),9.f-fabsf(p.z-practiceZ));
    return .082f*smooth(-.15f,.14f,edge);
}
inline bool hallClear(V p,float a){
    return gateClear(p-side(practiceX),a,halfGate);
}
inline bool westWing(V p){
    float x=p.x,z=p.z;
    if(z>15.22f||x< -39.22f||z< -28.31f)return false;
    if(z>11.38f&&z<13.84f&&!hallClear(p,open[studio]))return false;
    // Path in front of the reception desk and the future common room.
    if(z>=12.54f&&x> -38.29f&&x<= -4.54f){
        if(z<13.19f&&x> -22.5f)return false;
        if(z>14.87f&&x> -22.5f)return false;
        if(z>14.88f&&x< -22.5f)return false;
        return true;
    }
    if(z>11.22f)return fabsf(x-practiceX)<1.018f;
    if(x> -22.84f)return false;
    if(z> -16.12f){
        if(x> -23.74f||x< -38.29f)return false;
        if(x< -36.61f&&z>5.25f&&z<8.19f)return false; // sandglass
        if(x< -37.65f&&z< -9.32f&&z> -14.93f)return false;
        if(z>10.33f&&fabsf(x-practiceX)>2.81f)return false;
        return true;
    }
    // The return screens the changing bays from the mirror and the gallery.
    if(z> -17.49f)return x< -37.04f&&x> -38.29f;
    if(z> -19.21f)return x> -38.29f&&x< -32.21f&&
        (z>= -18.96f||x> -36.08f);
    if(z> -20.62f)return x> -33.98f&&x< -32.21f;
    if(z> -26.03f&&x> -38.28f&&x< -23.72f){
        if(z< -22.94f&&z> -24.39f&&(fabsf(x+36)<1.8f||fabsf(x+26.3f)<1.8f))return false;
        return true;
    }
    return false;
}
