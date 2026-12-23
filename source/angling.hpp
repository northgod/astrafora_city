#pragma once
// Local coordinates are those of the west sluice. The current presses the
// cork downstream against a slack line; the returning eddy swings it across.
namespace angling {
constexpr int tackle=-91,sections=12;
constexpr float travel=.58f,deck=1.045f;
inline float pull=1; // matching weight for the dip and the two renderer rings
// A shared reach, with a separate rest line, flow sample and bite per rod.
enum class Cast { Keeper, Apprentice };
constexpr int guestTackle=-4939;
inline V tip(Cast c=Cast::Keeper){
    return c==Cast::Keeper?intake::at(12.18f,2.428f,8.34f):intake::at(14.12f,2.205f,8.89f);
}
inline V bob(float advance=0,float sideSlip=0,Cast c=Cast::Keeper){
    V p=c==Cast::Keeper?intake::at(12.97f+advance,0,7.73f+sideSlip)
                       :intake::at(14.63f+advance,0,8.31f+sideSlip);
    if(island.surface(p,p.y)<256)throw std::runtime_error("Cork outside canal");
    return p;
}
inline V filament(int i,V eyelet,float bow,Cast c=Cast::Keeper){
    float u=float(i)/sections;
    return mix(tip(c),eyelet,u)+(intake::D*.72f+intake::L*.65f-up(.22f))*(4*u*(1-u)*bow);
}
inline V rest(int i,Cast c=Cast::Keeper){return filament(i,bob(0,0,c)+up(.164f),.086f,c);}
struct Motion {
    bool ready=false;
    Pose joints[sections+1]{};
    void evaluate(float t,const squall::Flow& wind,Cast c=Cast::Keeper){
        using namespace rippleField;
        using namespace intake;
        V anchor=bob(0,0,c);
        float swell=wind.wave(anchor,t),breeze=wind.power(anchor,t,.39f);
        float eddy=.56f*t+.27f*sinf(.41f*t)+.21f*sinf(1.16f*t);
        if(c==Cast::Apprentice)eddy+=1.84f;
        float snap=nibble(c==Cast::Keeper?t:t-learnerDelay)*pull;
        float push=(.182f+.076f*swell)*sinf(eddy)+.045f*sinf(1.56f*t)+.04f*snap;
        float across=.105f*cosf(eddy)+.036f*sinf(primary(anchor,t))-.063f*snap;
        V water=bob(push,across,c);
        float a=primary(water,t),b=secondary(water,t),stream=curl(water,t);
        float rise=-(.019f*sinf(a)+.011f*sinf(b))*swell-.017f*sinf(stream)-.108f*snap;
        V axis=unit(up()+D*(.166f+.109f*cosf(stream)+.113f*cosf(a)*swell+.201f*snap)
                    +L*(.162f*sinf(eddy)+.122f*cosf(b)*swell));
        V u=unit(cross(axis,along())),v=cross(u,axis);
        joints[0]={anchor,water+up(rise)-anchor,u,axis,v};
        V eye=joints[0].point(anchor+up(.164f));
        float bow=.051f+.056f*breeze+.023f*cosf(eddy)-.043f*snap;
        // Each piece maps both endpoints exactly, so the silk stays attached
        // even at the bottom of the dip. No accumulated per-frame state.
        V a0=rest(0,c),p0=tip(c);
        for(int i=1;i<=sections;i++){
            V a1=filament(i,anchor+up(.164f),.086f,c),p1=filament(i,eye,bow,c);
            V d=a1-a0,stretch=(p1-p0-d)/dot(d,d);
            joints[i]={a0,p0-a0,side()+stretch*d.x,up()+stretch*d.y,along()+stretch*d.z};
            a0=a1;p0=p1;
        }
        ready=true;
    }
};
}
