#pragma once
namespace city::letters {
static_assert(dayTag<angling::guestTackle&&peopleTag<dayTag,"Keep parcel and tackle visibility independent");
inline void check(const Mesh& mesh){
    int faults=0,probes=0,faces[PartCount]{},actors=0;
    auto bad=[&](const char* what,V p,float hit){
        V d=p-base();
        if(faults++<16)printf("LETTERS %s at %.3f %.3f %.3f t=%.3f\n",what,dot(d,X),d.y,dot(d,Z),hit);
    };
    auto clear=[&](V p,V q){
        float hit=0;if(!mesh.clear(p,q,hit))bad("blocked",p,hit);
    };
    auto floor=[&](V p,float h){
        float hit=0;
        if(mesh.clear(p+up(.211f),p-up(.29f),hit)||fabsf(hit-.211f)>.047f)bad("step",p,hit);
        clear(p+up(.082f),p+up(h));++probes;
    };
    // Check horizontal as well as vertical clearance under the loft and
    // on the small parcel ramp to the west window.
    for(int i=-4;i<=4;i++){
        for(bool ramp:{false,true}){
            float x=(ramp?-9.49f:0)+i*(ramp?.217f:.302f);
            V low=ground(x,-5.462f)+up(.024f),high=at({x,floorY+.001f,-2.592f});
            V last{};
            for(int j=0;j<=180;j++){
                float z=-12+(ramp?10.85f:24.f)*j/180;
                V p=ground(x,z);
                if(ramp&&z>=-5.462f)p=z>=-2.592f?at({x,floorY,z}):mix(low,high,(z+5.462f)/2.87f);
                floor(p,2.13f);
                if(j)for(float y:{.16f,.846f,1.81f})clear(last+up(y),p+up(y));
                last=p;
            }
        }
    }
    // Follow the connected route from the avenue to the back of the loft
    // and out through the front onto the street again, both shoulders too.
    for(int i=-1;i<=1;i++){
        V offset=V(i*.478f,0,i*.478f);
        V points[]={{-8,0,142.34f},{-36,0,142.34f},{-36,0,151.98f},
                    {-26,0,162},{-15.45f,0,172.55f},{1,0,172.55f}};
        for(size_t j=1;j<std::size(points);j++)for(int k=0;k<=74;k++){
            V p=mix(points[j-1],points[j],k/74.f)+offset;
            floor(northgate::floor(p.x,p.z),2.16f);
        }
    }
    for(int i=estuary::firstLetter;i<estuary::firstPress;i++){
        auto c=estuary::take(i).camera;
        clear(c.eye,c.eye+unit(c.look-c.eye)*.677f);
    }
    for(auto& h:mesh.hands)if(h.door==dayTag||h.door==peopleTag){
        bool staff=h.door==peopleTag;
        int k=int(h.initial);
        if(k<0||k>=PartCount||h.first>=h.end||!h.visibilityOnly)throw std::runtime_error("Letter court binding");
        if(staff)++actors;else ++faces[k];
        for(int minute=0;minute<1440;minute++){
            bool post=minute>=360&&minute<1050,scribe=minute>=420&&minute<1110;
            bool load=!northgate::shut&&((minute>=375&&minute<510)||(minute>=840&&minute<900));
            bool expected[]={post,!post,scribe,!scribe,load};
            float t=minute/60.f;
            if(state(h,t,true).hidden==expected[k]||state(h,t,false).hidden!=(staff||!expected[k]))
                throw std::runtime_error("Letter court hours");
        }
    }
    for(int n:faces)if(n!=1)throw std::runtime_error("Missing or duplicate shop phase");
    if(actors!=3)throw std::runtime_error("Letter court staff");
    lane::Sounds library;
    auto checkVoice=[&](float hour,bool people,bool expected){
        auto mixer=std::make_unique<lane::Mixer>(library);
        lane::Listener q{};q.citySound=true;q.squareVoices=people;q.hour=hour;
        q.camera.eye=at({-5.5f,1.971f,-1.42f});
        mixer->marketVoices(q);
        int heard=0;
        for(auto& v:mixer->voices)if(v.square==0&&v.clip){
            if(v.clip->wave.empty()||len(v.pos-q.camera.eye)>.01f||v.level<=0)
                throw std::runtime_error("Letter court voice source");
            ++heard;
        }
        if(heard!=int(expected))throw std::runtime_error("Letter court voice hours");
    };
    checkVoice(7.5f,true,true);checkVoice(7.5f,false,false);checkVoice(17.5f,true,false);
    printf("LETTERS %s: %d ramp and passage probes, %zu lenses, %d people, 1440 minutes, %d faults\n",
        northgate::shut?"shut":"open",probes,std::size(estuary::letterStops),actors,faults);
    fflush(stdout);
    if(faults)throw std::runtime_error("Letter court access");
}
}
