#pragma once
namespace imprint {inline bool enabled();}
namespace bookcourt {inline bool enabled();}
// The high side of the bend, beyond the last western wholesale shop.
// The two sills follow one contour. The foot passage descends between them.
namespace letters {
inline bool bare=false;
inline bool enabled(){return !bare&&ostler::enabled();}
const V X=unit(northgate::Z-northgate::X), Z=unit(-northgate::X-northgate::Z);
inline V base(){return northgate::floor(-26,162);}
inline V at(V p){return base()+X*p.x+Z*p.z+up(p.y);}
inline V ground(float x,float z){return on(at({x,0,z}));}
constexpr float floorY=.41f;
constexpr int dayTag=-4940,peopleTag=-4941;
enum Hours { Counter,Shutters,Ink,Blinds,Sacks,PartCount };
inline bool visible(int part,float hour){
    if(hour<0)hour=8;
    bool post=hour>=6&&hour<17.5f, writing=hour>=7&&hour<18.5f;
    switch(part){
        case Counter:return post;
        case Shutters:return !post;
        case Ink:return writing;
        case Blinds:return !writing;
        // The public window also handles local mail if the gate is shut.
        case Sacks:return !northgate::shut&&((hour>=6.25f&&hour<8.5f)||(hour>=14&&hour<15));
        default:return false;
    }
}
inline Pose state(const Mesh::Hand& h,float hour,bool people){
    Pose p{h.hub,{},side(),up(),along()};
    p.hidden=!visible(int(h.initial),hour)||(h.door==peopleTag&&!people);
    return p;
}
// Extend the sidewalk up to the arcade, following each terrain triangle.
// Split off a dark curb and a worn line toward the rear shortcut.
// Split the land outside the arcade once more. Behind the houses the
// lane turns between the last warehouse and the gable and meets the
// avenue again. On the high side it flares to meet the existing bend.
inline void verge(Mesh& m,northgate::Poly land,Paint soil,int index=0){
    if(land.n<3)return;
    if(index==(bookcourt::enabled()?6:3)){
        // The printer's apron meets the very end of the alley. Cut it
        // out of the same terrain faces so the lane has a single surface.
        if(imprint::enabled()){
            V o=northgate::gate,u=northgate::X,v=northgate::Z;
            auto outside=[&](V p,V n){northgate::lay(m,land.cut(p,n),soil,0);return land.n<3;};
            if(outside(o-u*65,u)||outside(o-u*38,-u)||
               outside(o+v*129,v)||outside(o+v*155.5f,-v))return;
            land.emit(m,Paint(0xb09a82,Street));
        }else northgate::lay(m,land,soil,0);
        return;
    }
    struct Link {float left,right,begin,end;};
    constexpr Link links[]={{-38,-14,140.8f,143.98f},{-38,-34.1f,143.98f,154.4f},{-26,0,155.11f,177.7f},
        {-104,-63.2f,126,141},{-94,-63.2f,141,165},{-65,-34.1f,154.4f,164}};
    auto q=links[index];
    V o=northgate::gate,u=northgate::X,v=northgate::Z;
    auto clip=[&](V p,V n){
        verge(m,land.cut(p,n),soil,index+1);
        return land.n<3;
    };
    if(clip(o+v*q.begin,v)||clip(o+v*q.end,-v)||clip(o+u*q.left,u))return;
    if(index==2){
        if(clip(o+v*q.begin-u*6.73f,-u+v*.3769f))return;
    }else if(clip(o+u*q.right,-u))return;
    land.emit(m,Paint(index==2?0xb19c89:0xb6a48d,Street));
}
inline bool pave(Mesh& m,V a,V b,V c,Paint soil){
    if(!enabled()||sq(a-northgate::gate)>280*280)return false;
    V o=base();
    auto code=[&](V p){
        V q=northgate::local(p);
        return (q.x<(bookcourt::enabled()?-104:imprint::enabled()?-65:-46)?1:q.x>2?2:0)|
               (q.z<(bookcourt::enabled()?126:imprint::enabled()?129:140)?4:q.z>183?8:0);
    };
    if(code(a)&code(b)&code(c))return false;
    northgate::Poly area;area.add(a);area.add(b);area.add(c);
    auto unpaved=[&](V origin,V normal){
        verge(m,area.cut(origin,normal),soil);
        return area.n<3;
    };
    V drop=up(.024f);
    m.triangle(a-drop,b-drop,c-drop,Paint(0x736252,Stone));
    if(unpaved(o-X*14,X)||unpaved(o+X*14,-X)||unpaved(o+Z*13,-Z)||
       unpaved(o-Z*15,Z)||unpaved(northgate::gate-northgate::X*6.9f,-northgate::X))return true;
    auto band=[&](float u,unsigned color){area.cut(o+X*u,X).emit(m,Paint(color,Street));};
    band(-13.7f,0x918071);band(-1.44f,0xb19c89);band(-1.22f,0x817062);
    band(1.22f,0xc6ae94);band(1.44f,0x817062);band(13.7f,0xb19c89);
    area.emit(m,Paint(0x918071,Street));
    return true;
}
}
