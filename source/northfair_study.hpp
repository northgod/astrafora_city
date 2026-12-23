#pragma once
namespace city::northfair {
inline void check(Mesh& mesh){
    if(!enabled())throw std::runtime_error("Missing food quay");
    int calls=0,faults=0,wet=0;
    auto fail=[&](const char* why,V p,float hit){
        if(faults++<24)printf("FAIR %s %.3f %.3f %.3f hit %.4f\n",why,p.x,p.y,p.z,hit);
    };
    auto walk=[&](V p,float height=2.77f){
        float t=0;
        if(mesh.clear(point(p+up(.118f)),point(p-up(.22f)),t)||fabsf(.118f-t)>.046f)fail("Foot",p,t);
        if(!mesh.clear(point(p+up(.105f)),point(p+up(height)),t))fail("Head",p,t);
        ++calls;
    };
    auto axle=[&](V p,V q){
        for(float h:{.38f,1.41f,2.59f}){
            float t=0;if(!mesh.clear(point(p+up(h)),point(q+up(h)),t))fail("Cart",p,t);
        }
    };
    for(float dx:{-1.46f,-.83f,0.f,.83f,1.46f}){
        for(float x=-26;x<28;x+=.4f)walk(floor(x,7.96f+dx));
        for(float z=4.5f;z<54;z+=.25f)walk(floor(lane+dx,z));
        for(int i=0;i<=48;i++)walk(turn(i/48.f,dx));
        for(float x=bend;x<54.89f;x+=.32f)walk(floor(x,62+dx));
    }
    for(float z=5;z<54;z+=.37f)axle(floor(lane-1.46f,z),floor(lane+1.46f,z));
    for(int i=0;i<=48;i++)axle(turn(i/48.f,-1.46f),turn(i/48.f,1.46f));
    for(float x=bend;x<54;x+=.34f)axle(floor(x,60.54f),floor(x,63.46f));
    for(float d:{-.857f,0.f,.857f}){
        for(float z=6.2f;z<54;z+=.26f)walk(floor(-4+d,z),2.21f);
        for(float x=-4;x<14;x+=.26f)walk(floor(x,51.96f+d),2.21f);
        for(int i=0;i<5;i++)walk({7.064f+d,paving-.177f*(i+1),11.92f-.369f*i},2.07f);
    }
    for(int j=0;j<9;j++)walk({-9.17f+.336f*j,(frame().water+ports::railDeck)*(j+1)/9.f,-1.089f},2.11f);
    // Query the same rig-to-triangle mapping as the viewer. At each foot
    // position first require the actor, then mask just that body's faces.
    // All other people, cargo, beams and the walking surface must stay put.
    for(size_t i=0;i<mesh.hands.size();++i){
        auto& h=mesh.hands[i];
        if(h.door!=staff)continue;
        float t=0;
        V foot=local(h.hub);
        if(mesh.clear(h.hub+up(.105f),h.hub+up(1.76f),t))fail("Missing actor",foot,t);
        std::vector<const MovingPart*> body;
        int id=int(mesh.rigs.size()+i);
        for(auto& part:mesh.parts)if(part.rig==id)body.push_back(&part);
        if(body.size()!=h.end-h.first||body.empty())throw std::runtime_error("Market actor rig");
        // A zero-length edge cannot intersect rays. Keep the tree bounds
        // unchanged and restore the exact rest edges before the next test.
        for(auto face:body)mesh.tris[face->index].e=V();
        walk(foot,2.07f);
        for(auto face:body)mesh.tris[face->index].e=face->e;
    }
    // The loading side of the scales is level with the retail court.
    for(float z=18.25f;z<24.f;z+=.23f)walk({7.064f,paving,z},2.07f);
    // The hill must be under the paving all the way round the bend.
    for(int i=0;i<=48;i++)for(float dx:{-1.46f,0.f,1.46f}){
        V p=point(turn(i/48.f,dx));
        if(p.y<on(p).y+.014f)fail("Turf",local(p),p.y-on(p).y);
    }
    for(float x=-25;x<24;x+=.5f)for(float z=-34;z<=-26;z+=.5f){
        V p(x,frame().water,z);
        float t=0;
        if(!mesh.clear(point(p+up(.08f)),point(p+up(14)),t))fail("Air",p,t);
        if(!mesh.clear(point(p-up(.095f)),point(p-up(2.24f)),t))fail("Draft",p,t);
        if(ports::immersion(point(p-up(1.27f)))<1.16f||mesh.clear(point(p-up(1.27f)),point(p-up(5.05f)),t))
            fail("Bed",p,t);
        wet++;
    }
    for(int i=estuary::firstFair;i<estuary::firstTrade;i++){
        auto c=estuary::take(i).camera;float t=0;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.405f,t)||riverbed::immersion(c.eye)>.01f)
            fail("Lens",V(float(i),0,0),t);
    }
    int people=0,cast[Count]={},groups[Count]={};
    for(auto& h:mesh.hands)if(h.door==staff||h.door==goods){
        int type=int(h.initial);
        if(type<0||type>=Count)throw std::runtime_error("Market goods rig");
        if(h.door==staff){people++;cast[type]++;}
        else groups[type]++;
        if(state(h,8.4f,true).hidden!=(type==Empties)||state(h,16.25f,true).hidden!=(type!=Empties)||
           !state(h,22.f,true).hidden||state(h,8.4f,false).hidden!=(type==Empties||h.door==staff)||
           state(h,5.85f,true).hidden!=(type!=Arrival)||state(h,10.4f,true).hidden!=(type!=Sale&&type!=Dispatch))
            throw std::runtime_error("Market shift or figure switch");
    }
    for(int j:groups)if(j==0)throw std::runtime_error("Missing market phase");
    if(people!=25||cast[Arrival]!=5||cast[Sale]!=17||cast[Dispatch]!=3||cast[Empties])throw std::runtime_error("Market cast");
    printf("FAIR walk %d, water %d, %d viewpoints, %d people, goods %d/%d/%d/%d, faults %d\n",
        calls,wet,estuary::firstTrade-estuary::firstFair,people,groups[0],groups[1],groups[2],groups[3],faults);
    fflush(stdout);
    if(faults)throw std::runtime_error("Market clearance");
    ::lane::Sounds bank;
    auto a=estuary::take(estuary::firstFair+5);daybook::prepare(a);rain::skyClock=a.observation;
    for(double hour:{5.79,8.34,10.9,13.2,17.3})for(bool heard:{false,true}){
        auto mix=std::make_unique<::lane::Mixer>(bank);
        ::lane::PCM b{};
        auto q=::lane::listener(a.camera,a.observation,true,a.time);
        q.citySound=true;q.hour=hour;q.squareVoices=heard;
        for(int j=0;j<26;j++)mix->render(q,b);
        int active=0;
        for(auto& v:mix->voices)if(v.square>=0&&v.clip&&v.level>.00001f){
            ++active;
            if(v.square>=northfair::groups||len(v.pos-point(talks[v.square]))>.02f)
                throw std::runtime_error("Market source");
        }
        int expected=heard?(hour<6?1:hour<9?3:hour<12?2:hour<14?1:0):0;
        if(active!=expected)throw std::runtime_error("Market audio: "+std::to_string(active)+" expected "+std::to_string(expected));
    }
    printf("FAIR PASS ten checks for arrival, trade, dispatch, closing and clean plates\n");fflush(stdout);
}
}
