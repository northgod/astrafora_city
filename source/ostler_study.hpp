#pragma once
namespace city::ostler {
inline void checkYard(const Mesh& mesh){
    int faults=0,floors=0,lateral=0,eyes=0,staff=0,shifts=0,steps=0;
    auto error=[&](const char* what,V p,float hit){
        V r=northgate::local(p);
        if(faults++<28)printf("MEWS %s (%.3f %.3f %.3f) t=%.4f\n",what,r.x,r.y,r.z,hit);
    };
    auto clear=[&](V p,V q){
        float t=0;
        if(!mesh.clear(p,q,t))error("collision",p,t);
        lateral++;
    };
    auto grade=[&](V p,float h){
        float t=0;
        if(mesh.clear(p+up(.236f),p-up(.26f),t)||fabsf(t-.236f)>.068f)error("grade",p,t);
        clear(p+up(.093f),p+up(h));floors++;
    };
    // Both bends, lane and returns to the avenue, including the cart body,
    // overhang at the ends of the axle and the driver's head.
    for(int i=-6;i<=6;i++){
        V last;
        for(int k=0;k<=736;k++){
            V p=course(-25+(endRun+50)*k/736,i*.373f);
            V q=yard(p.x,p.z);
            grade(q,3.78f);
            if(k)for(float h:{.28f,1.27f,2.63f})clear(last+up(h),q+up(h));
            last=q;
        }
    }
    // Walk through the gap in the rail to the open stalls. Then travel
    // along the clear aisle to the foot of the breakfast-house steps.
    for(float off:{-.64f,0.f,.64f}){
        for(int i=0;i<89;i++)grade(yard(43+.2f*i,86.31f+off),2.65f);
        for(int i=0;i<80;i++)grade(yard(54.55f+off,85.7f+.21f*i),2.56f);
    }
    for(float x:{-.74f,0.f,.74f}){
        for(int i=0;i<6;i++){
            V p=table({x,.682f-.165f*i,-2.88f-.403f*i});
            grade(p,2.11f);steps++;
        }
        for(int i=0;i<34;i++)grade(table({x,.684f,-2.669f+.198f*i}),2.12f);
    }
    for(int i=estuary::firstMews;i<estuary::count;i++){
        auto c=estuary::take(i).camera;
        clear(c.eye,c.eye+unit(c.look-c.eye)*.56f);eyes++;
    }
    for(auto& h:mesh.hands)if(h.door==shiftTag||h.door==staffTag){
        bool person=h.door==staffTag;
        if(person)staff++;else shifts++;
        if(h.first>=h.end||!state(h,20,true).hidden||state(h,8,true).hidden!=northgate::shut||
            state(h,8,false).hidden!=(person||northgate::shut))throw std::runtime_error("Yard shifts");
    }
    if(!northgate::shut&&(!awake(Breakfast,4.5f)||awake(Woodshop,4.5f)||awake(Forge,5.5f)||
         awake(Breakfast,13)||!awake(Forge,13)||!awake(DayRest,16.2f)))throw std::runtime_error("Yard hours");
    printf("MEWS %d ground, %d rays, %d steps, %d eyes, %d people %d timed groups, %d faults\n",
        floors,lateral,steps,eyes,staff,shifts,faults);
    if(faults||staff!=6||shifts!=6||mesh.frontage.size()!=properties.size())throw std::runtime_error("Yard clearance or addresses");
    int lamps=0;
    for(auto& h:mesh.hands)if(h.door==lanternTag){
        auto morning=state(h,5.3f,true),evening=state(h,19,true);
        if(morning.hidden!=northgate::shut||!evening.hidden||morning.lamp<0||morning.lamp>=int(mesh.lamps.size()))
            throw std::runtime_error("Breakfast lights");
        ++lamps;
    }
    if(lamps!=8)throw std::runtime_error("Breakfast lamp count");
    lane::Sounds library;
    auto mixer=std::make_unique<lane::Mixer>(library);
    auto heard=[&](V at,float hour,int beat,const lane::Clip* sample){
        lane::Listener q{};q.citySound=true;q.hour=hour;q.camera.eye=at;
        for(auto& v:mixer->voices)v.clip=nullptr;
        mixer->tick=beat;mixer->serviceLane(q);
        int hits=0;
        for(auto& v:mixer->voices)if(v.clip){
            if(v.clip!=sample||v.clip->wave.empty())throw std::runtime_error("Yard audio source");
            hits++;
        }
        if(hits!=int(sample&&!northgate::shut))throw std::runtime_error("Yard audio hours");
    };
    heard(cupAt,5.37f,113,&library.cups[0]);heard(cupAt,17,113,nullptr);
    heard(table({0,2,-2}),5.37f,113,nullptr);
    heard(coalAt,8,47,&library.sparks[0]);heard(coalAt,5.5f,47,nullptr);
    heard(rackAt,8,687,&mixer->shopSounds.iron);
    heard(spokeAt,8,277,&library.mallet[1]);heard(spokeAt,19,277,nullptr);
    printf("MEWS PASS through lane, stable aisle, counter, shifts, cameras, 8 lamps and 8 sound checks\n");
}
}
