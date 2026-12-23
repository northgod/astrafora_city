#pragma once
namespace city::northgate {
inline void check(const Mesh& mesh){
    int faults=0,count=0,barriers=0;
    auto error=[&](const char* what,V p,float hit){
        if(faults++<48||faults%30==0){
            V q=local(p);
            printf("NORTH %s %.3f %.3f %.3f hit %.5f\n",what,q.x,q.y,q.z,hit);
        }
    };
    auto probe=[&](V p,float h){
        V foot=on(p);
        float t=0;
        if(mesh.clear(foot+up(.183f),foot-up(.29f),t)||fabsf(.183f-t)>.071f)error("Paving",foot,t);
        if(!mesh.clear(foot+up(.102f),foot+up(h),t))error("Clearance",foot,t);
        count++;
    };
    // Two directions of travel. A completely different track is reserved
    // for people under the smaller arches. Inspect the full width of both.
    for(int i=0;i<roadPoints;i++){
        auto& r=patches()[i];
        int steps=int(ceilf(len(r.b-r.a)*2.5f));
        for(int j=0;j<=steps;j++){
            float t=float(j)/steps;
            V p=mix(r.a,r.b,t),x=mix(r.x,r.y,t);
            if(shut&&fabsf(local(p).z)<5.69f)continue;
            for(float v:{-5.75f,-4.16f,-3.18f,-2.3f,-.8f,0.f,.8f,2.3f,3.18f,4.16f,5.75f})
                probe(p+x*v,4.42f);
            for(float s:{-1.f,1.f}){
                float f=smooth(29,10,fabsf(local(p).z));
                for(float v:{-.952f,0.f,.952f})probe(p+x*(s*(8.16f+f*1.57f+v)),2.39f);
            }
        }
    }
    // A vertical probe inside an old wall can miss both wall faces.
    // Follow each passage across both doors and the old abutments too.
    int tracks=0;
    if(!shut)for(float s:{-1.f,1.f}){
        for(float off:{1.2f,3.18f,5.67f,8.72f,9.72f,10.62f}){
            for(float h:{.29f,1.55f,2.23f}){
                for(int z=-14;z<22;z++){
                    V a=floor(s*off,float(z))+up(h),b=floor(s*off,float(z+1))+up(h);
                    float t=0;
                    if(!mesh.clear(a,b,t))error("Along passage",a,t);
                    ++tracks;
                }
            }
        }
    }
    for(float z:{-3.58f,3.58f})for(float x:{-10.91f,-9.72f,-8.51f,-6.07f,-3.f,0.f,3.f,6.07f,8.51f,9.72f,10.91f}){
        for(float h:{.32f,1.7f,2.6f}){
            V p=point({x,h,z});float t=0;
            if(mesh.clear(p-Z*.62f,p+Z*.62f,t)==shut)error("Shutter",p,t);
            barriers++;
        }
    }
    for(const auto& h:houses){
        for(float d:{-1.2f,0.f,1.2f})probe(floor(9.172f*h.sign,h.z+d),2.31f);
        if(!serving(h.trade,9)&&!shut)throw std::runtime_error("Missing morning stall");
        if(serving(h.trade,21))throw std::runtime_error("Night stall");
    }
    for(int i=estuary::firstNorthGate;i<estuary::count;i++){
        auto c=estuary::take(i).camera;float t=0;
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.59f,t)||riverbed::immersion(c.eye)>.01f)error("Camera",c.eye,t);
    }
    int vendors=0,shops=0,carts=0;
    for(const auto& h:mesh.hands){
        if(h.door==staff)vendors++;
        else if(h.door==bushels){
            if(int(h.initial)==3&&local(h.hub).z<0)carts++;
            else shops++;
        }else continue;
        if(h.first>=h.end||state(h,9).hidden!=shut||!state(h,23).hidden)throw std::runtime_error("North street hours");
    }
    printf("NORTH %s: %d pavement/headroom, %d passage rays, %d shutter rays, %d lenses, %d shops %d people, %d faults\n",
        shut?"shut":"open",count,tracks,barriers,estuary::count-estuary::firstNorthGate,shops,vendors,faults);
    fflush(stdout);
    if(faults||shops!=11||carts!=2||vendors!=17)throw std::runtime_error("North road clearance or shift");
    printf("NORTH PASS cart lanes, footways, twin curtains and traders\n");
}
}
