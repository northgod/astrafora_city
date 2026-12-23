#pragma once
// A shooting convention, independent of the city's weather and animation clocks.
// Local mean solar time. Day 0 at 22h is the orientation of the v025 sky.
namespace astro {
constexpr double year=365.2422,turn=6.283185307179586,rate=1.+1./year;
constexpr int field=35401,figures=5,count=9,size=field+figures*count;
constexpr int poleStar=field+4*count+7; // surveyed axis of the northern clock
struct Epoch {
    double day=0,hour=22;
    int era=0; // 0 original frozen sky, 1 present, 2 historical reconstruction
    float guide=0; // progress through the reveal, including mid-fade photographs
    bool fine=true;
    bool cycle=false; // Unwrapped calendar for the moon and successive days.
    bool living=false; // v029 calendar weather and the night watch.
    bool hold=false; // Still allow a fixed short weather study under the moving sky.
    bool bakery=false; // v030. Off for all older shooting records.
    double seasonalDay()const{return day-year*std::floor(day/year);}
    bool valid()const{
        if(bakery&&!living)return false;
        return (!hold||living)&&(!living||cycle)&&(cycle?(fine&&std::abs(day)<1.e7):(day>=0&&day<year))&&hour>=0&&hour<24&&era>=1&&era<=2&&guide>=0&&guide<=1&&(fine||guide==0||guide==1);
    }
    void advance(double hours){
        hour+=hours;
        double days=std::floor(hour/24.);
        hour-=24*days;
        day+=days;
        if(!cycle)day-=year*std::floor(day/year);
    }
    int season()const{return int(seasonalDay()*4/year+.5)%4;}
};
HD V north(){return V(-.28734789f,0,.95782629f);}
HD V east(){return V(.95782629f,0,.28734789f);}
HD V polar(){return north()*.629320391f+up(.777145961f);} // latitude +51 degrees
HD V rotate(V ray,float c,float s){
    V p=polar();
    return ray*c+cross(p,ray)*s+p*((1-c)*dot(p,ray));
}
} // namespace astro
#include "orbits.hpp"
namespace astro {
struct Dial {float c,s;int era;float guide;int fine;Orbit sky;int season;};
inline Dial dial(Epoch t){
    // The integer daily turn drops out. Date may have a fractional offset
    // for phase-exact quarter years. Midnight adds a day in advance().
    double a=turn*(t.day/year+(t.hour-22)*rate/24.);
    return {float(std::cos(a)),float(std::sin(a)),t.era,t.guide,int(t.fine),orbit(t),t.season()};
}
HD V local(V ray,Dial d){return rotate(ray,d.c,d.s);}
HD V fixed(V ray,Dial d){return rotate(ray,d.c,-d.s);}
HD bool absent(int id){return id>=field&&id<field+4*count&&(id-field)%count==4;}

// Tangent-plane sketches in hundredths of the focal length. The fifth
// figure is circumpolar. Parent indices encode strokes with branches.
struct Mark {int x,y,parent;};
constexpr Mark ink[figures][count]={
    {{-7,-23,-1},{-4,-13,0},{-1,-5,1},{-12,2,2},{-21,14,3},{-6,11,4},{1,3,5},{12,16,6},{25,19,7}},
    {{-30,-6,5},{-16,-15,0},{14,-15,1},{31,-4,2},{2,-7,3},{-22,-6,4},{-1,22,4},{-18,2,6},{17,1,6}},
    {{-33,13,-1},{-21,10,0},{-10,-1,1},{-3,3,2},{3,11,3},{7,2,4},{15,7,5},{31,8,6},{0,-15,3}},
    {{-9,9,6},{-2,20,0},{9,12,1},{13,5,2},{4,-15,3},{-9,-18,4},{-14,3,5},{1,2,6},{-2,-6,7}},
    {{-19,6,6},{-9,13,0},{4,15,1},{16,6,2},{14,-6,3},{4,-13,4},{-10,-9,5},{0,0,6},{5,9,7}}
};
inline V mark(int g,int i){
    const auto& m=ink[g][i];
    V f=g==4?polar():unit(-north()+up(.79f));
    V r=unit(cross(up(),f)),u=cross(f,r);
    V ray=unit(f+.01f*(r*float(m.x)+u*float(m.y)));
    return fixed(ray,dial({(g%4)*year/4,22,1}));
}
void setDial(Dial d);
V direction(int id);
} // namespace astro
