#pragma once
// Local metres, on the entrance floor. Only the staff arch connects the
// halls at foot level. The three pass windows are for trays and sightlines.
constexpr float serviceX=28.22f;
constexpr float passX[]={25.85f,31.f,36.56f};
constexpr float potX[]={30.32f,32.06f};
constexpr float potZ=loom::hearthZ;
constexpr float troughHalf=.126f, fall=.026f;
constexpr float ridge=(loom::frontGully+loom::backGully)*.5f;
// Each of the four stone aprons is a plane. Match the foot plane to
// the top of the removable covers rather than the channel underneath.
inline float washFloor(float z){
    float g=z>ridge?loom::frontGully:loom::backGully;
    float peak=z>g?(g==loom::frontGully?-22.f:ridge):(g==loom::frontGully?ridge:-34.f);
    return hallY-fall*(1-sat((fabsf(z-g)-troughHalf)/(fabsf(peak-g)-troughHalf)));
}
inline bool scullery(V p){
    float x=p.x,z=p.z;
    if(x<22.57f||x>38.48f)return false;
    if(z> -21.14f)return true;
    if(z> -23.13f)return fabsf(x-serviceX)<.532f;
    if(z< -31.52f||x>37.44f)return false;
    if(x<23.47f)return false;
    // Entry into the wash bay is from the rear. The side partition
    // keeps dirty dishes apart from the clean rack and the first pass.
    if(z> -26.78f&&x>=24.04f&&x<24.73f)return false;
    if(x>=24.7f&&x<26.02f&&z> -26.32f&&z< -24.97f)return false;
    if(x>24.96f&&x<28.78f&&z< -27.87f&&z> -30.39f)return false;
    if(x>28.81f&&x<33.69f&&z< -25.25f&&z> -27.23f)return false;
    if(x>34.32f&&x<37.05f&&z< -26.36f&&z> -29.41f)return false;
    return true;
}
