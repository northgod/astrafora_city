#pragma once
#include "rain.hpp"

// The weather map evolves in meteorological minutes (or the day calendar).
// The gusts travel in exposure seconds. Neither depends on the camera or fps.
namespace squall {
enum Mode { Natural, Sheltered, Gale, Repeat };
struct Flow {
    const rain::Tile* air;
    int mode;
    float phase, speed, crosswind;
    HD float power(V p,float sec,float lag=0)const{
        if(mode==Repeat)return 1;
        // Sample the same cloud / precipitation map as the sky and ground.
        // The front precedes the wet core. A wet day can also be nearly still.
        float base=.37f,spread=.32f;
        if(mode==Sheltered){base=.115f;spread=.093f;}
        else if(mode==Gale){base=.81f;spread=.32f;}
        else if(air){
            auto a=rain::skyCell(air,p);
            float cloud=smooth(.20f,1.50f,a.a),rainBand=smooth(2.2f,22.f,a.b);
            base=.235f+.19f*sat((speed-10.f)/7.f)+.17f*cloud+.28f*rainBand;
            spread=.23f+.09f*cloud+.10f*rainBand;
        }
        // Low-pass the short eddies as the response time grows. Sampling the
        // delayed waveform analytically also works on the first frame of a cut.
        float t=sec-lag-(p.x+crosswind*(p.z+68.f))/(.77f*speed);
        float gust=.67f*sinf(.467f*t+phase)+.38f*sinf(.803f*t-.71f*phase)
                  +.23f*sinf(1.72f*t+.18f*phase)/(1+2*lag);
        return sat(base+spread*gust);
    }
    HD float wave(V p,float sec)const{
        if(mode==Repeat)return 1;
        return .22f+1.32f*power(p,sec,1.12f);
    }
    // A bounded phase offset, never elapsed time multiplied by the current
    // speed: the six-second Jolt carriers keep moving forward at gust edges.
    HD float clock(float sec)const{
        if(mode==Repeat)return sec;
        return sec+.34f*sinf(.51f*sec+phase)+.145f*sinf(1.17f*sec-.6f*phase);
    }
};
#ifndef __CUDACC__
inline constexpr Flow loop{nullptr,Repeat,0,14,.2f};
inline Flow current=loop;
#endif
}
