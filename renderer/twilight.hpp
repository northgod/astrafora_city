#pragma once
// The art timings are deliberately independent of simulation time. The same
// pose can be proofed four ways, including during a locked camera move.
constexpr float lightingKeys[]={0.f,.30f,.81f,.96f};
inline int lightingKey(float value){
    return value<.18f?0:value<.55f?1:value<.84f?2:3;
}
inline const wchar_t *lightingName(float value){
    const wchar_t *names[]={L"    朝霧",L"    晴れ間",L"    残照",L"    宵灯り"};
    return names[lightingKey(value)];
}
inline float nextLight(float value,bool backwards=false){
    return lightingKeys[(lightingKey(value)+(backwards?3:1))%4];
}
