#pragma once
// All 64 surface codes are occupied. IgnisSilk has a 6-bit index spread
// across the high two bits of three fixed-point values. Each remaining
// 22-bit payload holds a tint channel or an explicit pair of 11-bit UVs.
// Values are exact multiples of 2^-24. No increase to Tri, even off campus.
namespace loom {
enum Finish : int {
    Standard = 0, Mantel, TealRug, RoseRug, Volume, Folio, Logbook, Notice, Sketch, Door,
    Oak, Walnut, Lime, Damask, Wool, Boards, Limestone, Hide, Brickwork, TileRoof, Relief, Balcony, Azurite, Chronos, Pantry, Broth, End
};
constexpr int Count=End-Standard;
enum Medium:int { Ripple=Count, Cumulus, Nebula, Lunar, Lace, Cirrus,
    MarketOak, MarketSett, MarketSalt, MarketGrit, MarketScuff, MarketDrop,
    Trowel, Kiln, Bead, Streak, Drip, Mend, Crack, Soot, LaceEdge,
    Moss, Keelwood, Ashlar, ScaleRoof, Alloy, Amber, Well, Fire, Orbit,
    Herbal, Passage, Cinder, Locks, Phases, Dial, Total };
constexpr float hearthZ=-32.68f, frontGully=-24.55f, backGully=-30.65f;
constexpr float benchW=4.28f,benchD=1.36f;
constexpr float stockBase=.52f,stockDepth=.76f,stockRadius=.44f,stockFill=.60f;
constexpr float stockSurface=20.8f+stockBase+stockFill;
HD float toGully(float z){return fminf(fabsf(z-frontGully),fabsf(z-backGully));}
// Fire, rising steam, window glow and sound follow one service clock.
HD float busy(float h){
    return smooth(3.75f,4.23f,h)*smooth(8.74f,8.0f,h)
         + smooth(10.15f,11.07f,h)*smooth(13.58f,12.72f,h)
         + smooth(16.05f,17.36f,h)*smooth(20.12f,19.22f,h);
}
// Keep the footprint on the flour board aligned with the baked roll
// while using a single analytic contact ellipse instead of a shadow mesh.
HD V bunAt(int j){
    return V(35.05f+.401f*(j%3)+.027f*sinf(j*11.f),21.806f,-28.156f+.426f*int(j/3)+.025f*cosf(j*7.11f));
}
HD int court(int style){return style==0?Standard:style==1?Azurite:Chronos;}
HD float density(int k){
    return k==Wool?2.4f:k==Hide?2.1f:k==Lime||k==Boards?.36f:k==Brickwork?.72f:.98f;
}
static_assert(Total<=64);
HD int index(V p){return int(p.x*4)+4*int(p.y*4)+16*int(p.z*4);}
HD V decode(V p){
    p=p*4;
    return V(p.x-int(p.x),p.y-int(p.y),p.z-int(p.z));
}
HD Paint encode(int k,V a){
    V code(float(k&3),float((k>>2)&3),float(k>>4));
    return Paint((code+lo(hi(a,V(0)),V(1-1.f/4194304)))*.25f,IgnisSilk);
}
HD bool mapped(int k){return k<Oak||k>=Relief&&k<End;}
HD int response(int k){
    if(k==Relief)return Gilt;
    if(k==Door||k==Oak||k==Walnut||k==Boards)return Wood;
    if(k==Lime)return Wall;
    if(k==Limestone)return Stone;
    if(k==Brickwork)return Brick;
    if(k==TileRoof)return Shingle;
    return Fabric;
}
HD float pack(float u,float v){
    return float(int(.5f+2047*sat(u))+2048*int(.5f+2047*sat(v)))/4194304;
}
HD V unpack(float c){int i=int(c*4194304);return V(float(i&2047),float(i>>11),0)*(1.f/2047);}
HD V project(int k,V p,V n){
    bool horizontal=fabsf(n.y)>fmaxf(fabsf(n.x),fabsf(n.z));
    float u=horizontal||fabsf(n.x)<fabsf(n.z)?p.x:p.z;
    float v=horizontal?p.z:-p.y;
    if(k==Oak||k==Walnut){
        if(!horizontal&&k==Walnut)return V(v*.661f,u*1.18f,0);
        return V(u*.715f,v*1.21f,0);
    }
    if(k==Boards)return V(p.x*.252f,(p.z-16.07f+.1635f)/(8*.327f),0);
    if(k==TileRoof)return V(p.z*.39f,-p.y*.69f,0);
    float scale=k==Lime?.345f:k==Wool?2.4f:k==Hide?2.1f:k==Damask?.97f:
                k==Brickwork?.694f:.93f;
    return V(u*scale,v*scale,0);
}
}
