#pragma once
// Circular mean orbits for the fictional calendar. Both bodies take the same
// turn about the surveyed polar axis as the star catalogue. Only their
// motion along the tilted ecliptic differs. All trig here runs on the host.
namespace astro {
constexpr double lunation=29.530589,autumn=year*.5,fullDate=autumn+1;
struct Direction {
    float x,y,z;
    HD V vector()const{return {x,y,z};}
};
inline Direction xyz(V v){return {v.x,v.y,v.z};}
struct Orbit {
    Direction sun,moon,lunarUp;
    float cue,beam,silver,lit,age,dawn,hour,drift,cirrus,weather,house;
    int enabled; // 0 studio, 1 v028, 2 neighbourhood hours
    float urban;
    // A finite minimum slope bounds the cloud projection near the horizon.
    // Use the true, unclamped directions for disks and the terminator.
    HD V source()const{
        V v=sun.y<-.2f?moon.vector():sun.vector();
        v.y=fmaxf(.054f,v.y);
        return unit(v);
    }
};
inline Orbit orbit(const Epoch& t){
    if(!t.cycle)return {};
    const double date=t.day+t.hour/24.,elapsed=date-fullDate;
    const double solar=turn*(date-.5)/year,spin=solar+turn*(t.hour-12)/24.;
    const double phase=.5+elapsed/lunation;
    const double age=phase-std::floor(phase);
    const double lunar=solar+turn*age;
    const double tilt=turn*23.4/360,inclination=turn*5.1/360,node=.79;
    V zero=cross(polar(),east());
    V along=east()*float(std::cos(tilt))+polar()*float(std::sin(tilt));
    V axis=polar()*float(std::cos(tilt))-east()*float(std::sin(tilt));
    auto ecliptic=[&](double l){return zero*float(std::cos(l))+along*float(std::sin(l));};
    auto localRay=[&](V v){return unit(rotate(v,float(std::cos(spin)),float(std::sin(spin))));};
    V rising=ecliptic(node),quadrant=ecliptic(node+turn/4);
    V lifted=quadrant*float(std::cos(inclination))+axis*float(std::sin(inclination));
    V pole=axis*float(std::cos(inclination))-quadrant*float(std::sin(inclination));
    V sun=localRay(ecliptic(solar));
    V moon=localRay(rising*float(std::cos(lunar-node))+lifted*float(std::sin(lunar-node)));
    float lit=sat(.5f-.5f*dot(sun,moon)),y=sun.y;
    // The original paint studies stay available as manual lighting keys.
    // Here the sun crosses the horizon at .78. Twilight lasts to -11.5 deg.
    float cue=.29f+.24f*(1-smooth(.06f,.68f,y))+.25f*(1-smooth(0,.19f,y))+
              .22f*(1-smooth(-.20f,0,y));
    float beam=smooth(-.009f,.073f,y);
    float silver=lit*lit*smooth(.0f,.17f,moon.y)*(1-smooth(-.31f,-.20f,y));
    float dawn=smooth(-.12f,.05f,y)*(1-smooth(.052f,.349f,y))*smooth(.1f,.5f,dot(sun,east()));
    // Advect the fair-weather detail above the fixed, replayable local
    // forecast. No daily reseed, even when crossing the end of a year.
    // All low cloud noise octaves (1, 3.76, 4.4) tile after 25 base
    // widths. Bound the float range in double precision before upload.
    float drift=float(std::remainder(1080*elapsed+79*std::sin(elapsed*4.4),1590.*25));
    float cirrus=float(3240*std::sin(elapsed*.34)+474*std::sin(elapsed*.61));
    float weather=float(.07*std::sin(2.84*elapsed)+.057*std::sin(.93*elapsed));
    float house=float(.5+.5*std::sin(elapsed*2.11));
    return {xyz(sun),xyz(moon),xyz(localRay(pole)),cue,beam,silver,lit,
            float(age*lunation),dawn,float(t.hour),drift,cirrus,weather,house,t.living?2:1,
            t.living?.23f+.77f*smooth(3.8f,7.16f,float(t.hour))*(1-smooth(19.9f,23.7f,float(t.hour))):1.f};
}
// One shift per room, shared by the pane, transmitted light and reflections.
// The shop closes before the flat above it. No all-night random exceptions.
HD float occupied(float hour,float season,float home,int trade,float room){
    float jitter=.22f*(season-.5f)+.41f*(room-.5f);
    float rise=trade==0?3.83f:trade==4?5.28f:trade<0?5.53f+1.82f*home:6.28f+1.56f*home;
    float rest=trade==0?19.39f:trade==4?23.11f:trade<0?20.46f+2.76f*home:18.12f+2.68f*home;
    return smooth(rise+jitter,rise+jitter+.21f,hour)*(1-smooth(rest+jitter,rest+jitter+.23f,hour));
}
} // namespace astro
