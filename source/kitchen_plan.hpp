#pragma once
// Local metres, on the entrance floor. Only the staff arch connects the
// halls at foot level. The three pass windows are for trays and sightlines.
constexpr float serviceX=28.22f;
constexpr float passX[]={dining::passI,dining::passII,dining::passIII};
constexpr float potX[]={30.32f,32.06f};
constexpr float potZ=loom::hearthZ;
enum class BenchLayout { Pair, Apart, Row };
inline BenchLayout layout=BenchLayout::Pair;
inline V benchCentre(int i){
    float s=i?-1.f:1.f;
    if(layout==BenchLayout::Row)return {29.15f+s*2.15f,hallY,-28.08f};
    return {30.4f,hallY,-27.65f+s*(layout==BenchLayout::Apart?1.36f:.688f)};
}
// Stage the same bench first for chopping, then cleared, then for service.
// The bakery and the return bay operate independently of this schedule.
constexpr int chopping=-4,plating=-5,cleared=-6;
constexpr int tablePhase(float h){
    if((h>=3.5f&&h<5.5f)||(h>=9.5f&&h<11.25f)||(h>=15.5f&&h<17.5f))return chopping;
    if((h>=5.75f&&h<8.75f)||(h>=11.5f&&h<13.5f)||(h>=17.75f&&h<20.25f))return plating;
    return cleared;
}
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
    for(int i=0;i<2;i++){
        V c=benchCentre(i);
        if(fabsf(x-c.x)<loom::benchW*.5f+.30f&&fabsf(z-c.z)<loom::benchD*.5f+.30f)return false;
    }
    if(x>34.32f&&x<37.05f&&z< -26.36f&&z> -29.41f)return false;
    return true;
}
