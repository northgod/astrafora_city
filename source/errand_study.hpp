#pragma once
namespace city::errand {
inline void check(const Mesh& mesh){
    auto need=[](bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);};
    int hands[Count]{};
    for(const auto& h:mesh.hands)if(h.door==propertyTag){
        int k=int(h.initial);
        need(k>=0&&k<Count&&h.first<h.end&&h.visibilityOnly,"Errand binding");
        ++hands[k];
    }
    for(int k=0;k<Count;k++){
        need(hands[k]==(k==Lesson?2:1),"Missing or repeated prop");
        for(int m:{slots[k].begin-1,slots[k].begin,slots[k].end-1,slots[k].end})
            need(visible(k,m/60.f,true)==(!northgate::shut&&m>=slots[k].begin&&m<slots[k].end),"Handover minute");
    }
    // One pail, one float and one visitor's seat. A pause in transit is
    // intentional. A second copy even for a single minute is not.
    int minutes=0;
    for(bool today:{false,true})for(int i=0;i<1440;i++){
        float h=(i+.5f)/60;
        int pail=0,cork=0,seat=0;
        for(int k=Ready;k<=Returned;k++)pail+=visible(k,h,today);
        for(int k=Blank;k<=Kept;k++)cork+=visible(k,h,today);
        cork+=visible(Lesson,h,today);
        seat=visible(Built,h,today)+visible(Lesson,h,today);
        need(pail<=1&&cork<=1&&seat<=1,"Duplicate load");
        if(!today)need(!cork&&!seat,"Lesson repeated");
        if(northgate::shut)need(!pail&&!cork&&!seat,"Delivery during closure");
        ++minutes;
    }
    int required[]={Blank,Packed,OnWagon,AtSacks,Unwrapped,Answer,Built,Lesson,Lesson,Lesson};
    static_assert(std::size(required)==std::size(estuary::errandStops));
    for(int j=0;j<int(std::size(required));++j){
        int k=estuary::firstErrand+j;
        auto take=estuary::take(k);
        daybook::prepare(take);rain::skyClock=take.observation;
        need(errandToday(),"Story date");
        need(visible(required[j],float(take.observation.hour),errandToday())!=northgate::shut,"Story stop");
        rain::skyClock.advance(24);
        need(!errandToday(),"Calendar rollover");
        auto c=take.camera;
        float hit=0;
        need(mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.59f,hit)&&riverbed::immersion(c.eye)<.01f,"Errand lens");
    }
    angling::verifyCast(mesh,angling::Cast::Keeper);
    angling::verifyCast(mesh,angling::Cast::Apprentice);
    float late=9.13f+rippleField::learnerDelay;
    need(rippleField::nibble(late)<.01f&&rippleField::nibble(late-rippleField::learnerDelay)>.95f,"Second dip");
    printf("ERRAND PASS %s, %d minutes, %d handovers, %zu views, both lines\n",northgate::shut?"closed":"open",minutes,Count,std::size(required));
}
}
