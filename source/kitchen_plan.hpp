#pragma once
// Local metres, on the entrance floor. Only the staff arch connects the
// halls at foot level. The three pass windows are for trays and sightlines.
constexpr float serviceX=28.22f;
constexpr float passX[]={25.44f,31.f,36.56f};
constexpr float potX[]={30.32f,32.06f};
constexpr float potZ=-28.38f;
inline bool scullery(V p){
    float x=p.x,z=p.z;
    if(x<22.67f||x>38.48f||z< -33.44f)return false;
    if(z> -22.49f){
        if(z< -18.90f)return fabsf(x-serviceX)<(z> -21.08f?.225f:.496f);
        return true;
    }
    if(z> -23.65f&&fabsf(x-serviceX)>.50f)return false;
    if(x<23.63f||x>37.71f||z< -32.64f)return false;
    if(z< -31.54f&&x>33.23f)return false;
    if(z< -32.04f&&x<27.79f)return false;
    if(x>29.31f&&x<33.07f&&z< -27.36f&&z> -29.46f)return false;
    if(x>24.31f&&x<27.56f&&z< -25.32f&&z> -28.58f)return false;
    if(x>34.32f&&x<37.05f&&z< -25.01f&&z> -28.06f)return false;
    return true;
}
