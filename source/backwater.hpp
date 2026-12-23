#pragma once
namespace backwater {
constexpr int swimmer=-92,raft=-93,ribbon=-94,fly=-95;
constexpr float fishTravel=.71f,fryTravel=.29f,driftTravel=1.42f;
// Order matches the four rows in resources/river_fish/provenance.json.
enum Species {Trout,Roach,Perch,Gudgeon};
static_assert(Gudgeon+1==loom::fishCount);
enum Reach {Gate,Bend,Fan,Basin,Outfall,reaches};
struct Station {float x,z,depth,size,yaw;Species species=Roach;Reach reach=Gate;};
// Nose marks, measured from the sill. Leave a clear lead-in to the hook.
// A single adult trout, ten roach in the lee, six gudgeon on the shoal
// and four juvenile perch in the shelter of the basket and timber piles.
constexpr Station schools[]={
    {11.794f,8.831f,.269f,.615f,.32f,Trout},
    {9.14f,11.80f,.116f,.157f,.18f},{9.26f,11.62f,.182f,.198f,.09f},
    {9.58f,11.89f,.142f,.135f,.39f},{9.49f,11.46f,.136f,.159f,-.08f},
    {9.86f,11.66f,.206f,.193f,.04f},{9.82f,12.10f,.121f,.159f,.56f},
    {9.16f,12.20f,.164f,.171f,-.28f},{9.69f,12.37f,.257f,.138f,.14f},
    {8.79f,11.94f,.168f,.178f,.35f},{9.04f,11.48f,.243f,.164f,.19f},
    {11.63f,10.48f,.459f,.169f,.15f,Gudgeon},{11.88f,10.71f,.446f,.144f,-.24f,Gudgeon},
    {12.08f,10.35f,.451f,.17f,.09f,Gudgeon},{12.31f,10.62f,.432f,.156f,.28f,Gudgeon},
    {12.14f,10.84f,.443f,.158f,-.08f,Gudgeon},{12.73f,10.43f,.457f,.134f,-.12f,Gudgeon},
    {13.94f,10.23f,.179f,.176f,.14f,Perch},{14.12f,10.02f,.134f,.214f,-.06f,Perch},
    {14.58f,10.38f,.151f,.201f,.25f,Perch},{14.87f,10.12f,.184f,.164f,-.08f,Perch},
    // Vacant lies on the current seam and the upstream lip of the bar.
    {11.52f,9.15f,.61f,.366f,.08f,Trout,Gate},
    {12.39f,10.86f,.396f,.158f,-.14f,Gudgeon,Gate},
    {12.39f,10.37f,.414f,.149f,.11f,Gudgeon,Gate},
    {12.73f,10.78f,.425f,.145f,-.12f,Gudgeon,Gate},

    // Stone apron at the bend. Away from the gate, a bottom-feeder's
    // depth is clearance ABOVE the surveyed stones, not surface depth.
    {87.18f,-7.36f,1.82f,.461f,-.52f,Trout,Bend},
    {88.12f,-6.31f,2.21f,.318f,-.28f,Trout,Bend},
    {87.64f,-7.75f,1.65f,.184f,-.37f,Roach,Bend},
    {87.79f,-7.54f,1.77f,.166f,-.55f,Roach,Bend},
    {87.97f,-7.46f,1.68f,.171f,-.13f,Roach,Bend},
    {87.69f,-6.24f,2.22f,.266f,-.96f,Perch,Bend},
    {88.51f,-6.83f,1.98f,.221f,-.68f,Perch,Bend},
    {87.41f,-7.54f,.171f,.159f,-.42f,Gudgeon,Bend},
    {87.64f,-7.33f,.156f,.153f,-.20f,Gudgeon,Bend},
    {87.96f,-7.52f,.124f,.164f,-.49f,Gudgeon,Bend},

    {225.19f,-9.59f,1.99f,.424f,-.54f,Trout,Fan},
    {226.01f,-8.37f,1.77f,.186f,-.67f,Roach,Fan},
    {225.69f,-8.61f,1.86f,.196f,-.29f,Roach,Fan},
    {226.32f,-8.16f,1.64f,.199f,-.51f,Roach,Fan},
    {226.01f,-7.98f,1.88f,.164f,-.36f,Roach,Fan},
    {225.80f,-9.18f,2.18f,.276f,-.34f,Perch,Fan},
    {226.67f,-9.68f,2.05f,.225f,-.71f,Perch,Fan},
    {225.56f,-9.95f,.143f,.17f,-.28f,Gudgeon,Fan},
    {225.39f,-9.36f,.151f,.163f,-.52f,Gudgeon,Fan},
    {225.13f,-9.13f,.155f,.158f,-.71f,Gudgeon,Fan},
    {226.12f,-9.53f,.126f,.151f,-.39f,Gudgeon,Fan},

    // The dredge lane, its planted lip and two higher lies under the scow.
    {270.19f,49.12f,2.97f,.384f,.65f,Trout,Basin},
    {271.24f,48.41f,2.59f,.181f,.52f,Roach,Basin},
    {270.95f,48.25f,2.68f,.194f,.41f,Roach,Basin},
    {271.41f,48.07f,2.77f,.205f,.32f,Roach,Basin},
    {270.79f,48.46f,2.51f,.165f,.79f,Roach,Basin},
    {271.26f,48.72f,2.43f,.182f,.67f,Roach,Basin},
    {270.41f,53.12f,1.29f,.171f,-.48f,Roach,Basin},
    {270.22f,53.41f,1.14f,.164f,-.32f,Roach,Basin},
    {270.36f,48.53f,3.06f,.284f,.88f,Perch,Basin},
    {271.24f,49.11f,2.85f,.249f,.16f,Perch,Basin},
    {270.57f,53.58f,1.57f,.267f,-.59f,Perch,Basin},
    {270.73f,49.24f,.136f,.169f,.59f,Gudgeon,Basin},
    {270.98f,49.16f,.112f,.148f,.37f,Gudgeon,Basin},
    {270.38f,48.83f,.128f,.157f,.71f,Gudgeon,Basin},
    {271.30f,48.97f,.151f,.163f,.42f,Gudgeon,Basin},

    // Fish face back towards the mill. Leave the middle of the throat open.
    {327.76f,-17.85f,.92f,.396f,1.52f,Trout,Outfall},
    {326.61f,-18.40f,.73f,.255f,1.38f,Trout,Outfall},
    {327.19f,-17.25f,.63f,.166f,1.14f,Roach,Outfall},
    {327.32f,-17.44f,.71f,.179f,1.62f,Roach,Outfall},
    {327.05f,-17.66f,.61f,.195f,1.28f,Roach,Outfall},
    {326.95f,-17.38f,.80f,.163f,1.01f,Roach,Outfall},
    {326.82f,-17.99f,.69f,.173f,1.35f,Roach,Outfall},
    {327.35f,-18.39f,1.13f,.244f,1.88f,Perch,Outfall},
    {327.09f,-18.68f,1.04f,.182f,1.52f,Perch,Outfall},
    {327.84f,-17.35f,.16f,.154f,1.42f,Gudgeon,Outfall},
    {327.66f,-17.61f,.13f,.171f,1.16f,Gudgeon,Outfall},
    {327.54f,-17.11f,.15f,.148f,1.66f,Gudgeon,Outfall}
};
constexpr int residents=21,stock=int(std::size(schools)),joints=7;
struct Lie {float rise=0;bool absent=false;};
inline Lie lies[stock]{};
constexpr float bone[joints+1]={0,.125f,.257f,.436f,.623f,.755f,.852f,1};
inline float level(float x,float z){
    float y;
    if(island.surface(intake::at(x,0,z),y)<256)throw std::runtime_error("Dry pocket at west gate");
    return y;
}
inline V start(int index){
    auto a=schools[index];
    if(a.species==Gudgeon&&a.reach!=Gate){
        riverbed::Lead lead;
        if(!riverbed::survey({a.x,0,a.z},lead))throw std::runtime_error("Missing gudgeon bar");
        return intake::at(a.x,lead.datum+a.depth,a.z);
    }
    return intake::at(a.x,level(a.x,a.z)-a.depth,a.z);
}
inline V centreRise(){
    using namespace riverLife;
    return intake::at(riseX,level(riseX,riseZ),riseZ);
}
// Each link maps both boundary cross sections onto the same moving spine.
// Body bend builds toward the caudal fin, independent of frame rate.
struct Swim {
    Pose parts[joints]{};
    int index=-1;
    void evaluate(int id,V home,float t){
        using namespace intake;
        index=id;auto a=schools[id];float phase=2.1163f*id;
        bool mouth=a.reach==Outfall;
        float exposed=mouth?riverLife::outfall(a.x,a.z)*(mills::bare?0.f:mills::opening):
                           1-riverLife::shelter(a.x,a.z);
        float s=riverLife::feeding(t);
        float dart=id?0:smooth(-.57f,.004f,s)*smooth(.93f,.04f,s);
        float surge=id?0:smooth(-.64f,-.21f,s)*smooth(1.26f,.12f,s);
        float beat=t*(a.species==Trout?8.46f:14.52f+1.89f*sinf(phase))+phase+.43f*sinf(3.1f*t+phase)+
                   (id?0:4.17f*smooth(-.68f,.27f,s));
        // Shorter beats close to the gravel, a slower watch by the creel.
        if(a.species==Gudgeon)beat*=.68f;
        if(a.species==Perch)beat*=.82f;
        if(mouth)beat*=.68f+.53f*exposed;
        float tip=.035f*sinf(beat*.43f);
        float yaw=a.yaw+.176f*sinf(t*1.43f+phase)+.22f*cosf(.58f*t+.21f*phase)+tip;
        if(mouth)yaw+=.44f*(1-exposed)*sinf(t*.65f+phase);
        yaw=yaw*(1-dart)+.385f*dart;
        V tail=D*cosf(yaw)+L*sinf(yaw),across=L*cosf(yaw)-D*sinf(yaw);
        float pitch=.057f*sinf(t*2.6f+phase)-.508f*dart+.19f*surge*smooth(.16f,.38f,s);
        if(a.species==Gudgeon)pitch+=.106f+.103f*sinf(1.72f*t+phase);
        V reach=tail*cosf(pitch)+up(sinf(pitch)),lift=up(cosf(pitch))-tail*sinf(pitch);
        float pulse=.92f*t+phase+.27f*sinf(t+phase);
        // Hold against the stream with occasional short station corrections.
        V nose=home+D*(.052f*sinf(pulse)+.019f*sinf(2.71f*pulse))+
               L*(.038f*cosf(1.36f*pulse)+.038f*sinf(.81f*t))+
               up(.022f*cosf(1.97f*t+phase));
        if(a.species==Gudgeon)nose=mix(home,nose,.52f)-up(.024f*smooth(.2f,1.f,sinf(1.72f*t+phase)));
        if(!id)nose=mix(nose,centreRise()+up(.004f),dart);
        nose.y+=lies[id].rise;
        auto spine=[&](float u){
            float beatAt=beat-u*4.86f;
            float w=(.006f+u*u*(.085f+.031f*exposed+.065f*surge))*sinf(beatAt);
            return nose+(reach*u+across*w)*a.size;
        };
        V last=spine(0);
        for(int j=0;j<joints;j++){
            V next=spine(bone[j+1]);
            V dir=(next-last)/((bone[j+1]-bone[j])*a.size);
            V pivot=home+D*(a.size*bone[j]);
            parts[j]={pivot,last-pivot,dir*D.x+across*L.x,lift,dir*D.z+across*L.z};
            parts[j].hidden=lies[id].absent;
            last=next;
        }
    }
};
// The fly travels at the stream's pace, is taken just as the head surfaces,
// then stays hidden. Its rest pose is halfway along its drift.
inline V flyHome(){return centreRise()-intake::D*1.13f;}
inline Pose drift(V hub,float t){
    float s=riverLife::feeding(t);
    bool missing=s< -5.25f||s>.006f;
    float a=missing?0:s;
    float spin=2.27f*sinf(1.81f*a);
    V offset=intake::D*(1.13f+.43f*a)+intake::L*(.054f*sinf(3.62f*a))+up(.007f);
    Pose p{hub,offset,V(cosf(spin),0,sinf(spin)),up(),V(-sinf(spin),0,cosf(spin))};
    p.hidden=missing;return p;
}
inline Pose plant(const Mesh::Hand& h,float t){
    V p=h.hub;
    float slow=sinf(1.87f*t+h.initial),fast=sinf(3.716f*t+h.initial*.782f);
    if(h.door==raft){
        // Floating rosettes turn very slightly against the stems in the lee.
        float a=.106f*slow,horizontal=.018f*fast+.014f*slow;
        V flow=intake::D*horizontal+intake::L*(.015f*slow)+up(.0025f*fast);
        return {p,flow,V(cosf(a),0,sinf(a)),up(),V(-sinf(a),0,cosf(a))};
    }
    // Height shear pins the root and sweeps the tips downstream.
    V bend=intake::D*(h.period*(slow+.3f*fast))+intake::L*(h.period*.43f*fast);
    if(h.colony>=0&&!mills::bare){
        V site=riverbed::colonies[h.colony].p;
        float flow=mills::opening*riverLife::outfall(site.x,site.z);
        if(flow>0)bend=mix(bend,intake::L*(.28f+.071f*slow)+intake::D*(.052f*fast),flow);
    }
    Pose pose{p,V(),side(),up()+bend,along()};
    riverbed::rootPose(pose,h.colony);
    return pose;
}
inline Pose move(const Mesh::Hand& h,float t,Swim& fish){
    if(h.door==fly)return drift(h.hub,t);
    if(h.door!=swimmer)return plant(h,t);
    int id=int(h.initial);
    if(fish.index!=id)fish.evaluate(id,h.hub,t);
    return fish.parts[int(h.period)];
}
inline bool active(int tag){return tag<=swimmer&&tag>=fly;}
}
