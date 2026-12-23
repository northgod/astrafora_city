#pragma once
namespace cityMap {
D V history(int i){
    towerMap::Sample s=state.weather[i];
    return V(s.moss,s.mark,s.damp)*(1.f/255.f);
}
// The atlas stores moisture and growth. The visible finish respects the
// existing mortar, replaced blocks, door traffic and maintenance decisions.
__device__ __noinline__ V paint(Face lookup,int address,int k,V paint,V p,V n,float& shine,
                              float seam,float repair,float d,float fp){
    int id=abs(int(lookup.signedKey))-1;
    bool roof=k==Shingle,road=k==Street,wood=k==Wood;
    bool paving=road||k==CivicStep;
    bool flat=fabsf(n.y)>.78f;
    float y=p.y-lookup.foot*(1.f/32.f);
    float foot=(flat||roof)?0:smooth(1.82f,.04f,y);
    float care=paving?.7f:.38f,traffic=0,drain=0;
    float u=dot(p,flat?side():unit(V(-n.z,0,n.x))),v=flat?p.z:p.y;
    if(address>=0){
        const Upkeep& h=houseData[address];
        care=h.care;
        if(h.trade>=-1&&!roof){
            V local=localHouse(h,p);
            if(local.z>-.35f){
                float x=local.x+.328f*h.width;
                traffic=h.use*smooth(1.56f,.48f,fabsf(x))*smooth(2.7f,1.28f,y);
                if(market::hasPipe(h,local.x)){
                    float dx=fabsf(local.x-market::offset(h,local.x));
                    drain=smooth(.63f,.072f,dx)*smooth(3.8f,.27f,y);
                }
            }
        }
    }
    V age=mix(history(id),history(id+classes),foot);
    float sunlight=float((id/sectors)%solar)/(solar-1);
    float time=centuries(age.z,age.y);
    float recent=sat(state.years*.2f);
    float keep=(1.f-.68f*care)*(1.f-.83f*traffic)*(1.f-.81f*repair);
    float far=smooth(2200.f,90.f,d);
    // Distant roofs and town blocks keep the large colour masses.
    float cycle=(.36f*age.z*recent+.64f*age.y);
    float dye=(.17f*cycle+.41f*time)*keep;
    V worn=paint*V(1-.83f*dye,1-.69f*dye,1-.65f*dye);
    float bleach=(roof?.37f:wood?.25f:.14f)*time*sunlight*(1-.7f*care);
    worn=mix(worn,V(.43f,.374f,.29f),bleach);
    if(paving)worn=mix(paint,worn,.39f);
    float close=smooth(114.f,24.f,d);
    if(close<=0)return mix(paint,worn,far);
    float detail=smooth(.072f,.006f,fp);
    float soft=noise(.75f*u+.42f*v,.83f*v-.21f*u);
    float grit=tooth(u+.047f*soft,v,fp,18.f)+.68f*tooth(u,v,fp,61.f);
    float spot=noise(u*4.48f+soft,v*4.1f+grit*.19f);
    float trickle=noise(u*4.36f+.48f*spot,(flat?1.78f:.39f)*v+soft*.42f);
    float grain=detail*(.65f*tooth(u+.041f*spot,v*.51f,fp,8.f)+.35f*tooth(u+v*.26f,v,fp,38.f));
    float run=detail*smooth(.49f,.78f,noise(u*13.f+.6f*spot+grit*.18f,v*1.14f)+.31f*grain);
    float track=smooth(.49f,.79f,.76f*trickle+.24f*soft+.055f*grit);
    float path=flat?0.f:sat(drain+.57f*track*(.29f+.71f*age.y));
    age=mix(age,history(id+2*classes),path);
    float pore=.26f*(soft-.5f)+.27f*(trickle-.5f)+.22f*(spot-.5f)+.26f*grit+.19f*grain+.28f*seam;
    float margin=.071f+.14f*(1-detail);
    float cover=age.x*(.054f+.94f*smooth(-margin,margin,pore+.79f*(age.x-.8f)+.112f*foot+.11f*path));
    float wash=age.y*(.15f*soft+.25f*track+.4f*path+.27f*seam+run*(.13f+.43f*path));
    float scab=smooth(.62f,.87f,.53f*soft+.47f*spot+.144f*grit+.37f*seam);
    float use=keep*(.39f+.61f*close);
    if(paving){
        // Feet scrub the faces and leave the recesses. The rain system
        // still owns the moving wet film on top.
        use*=.19f+.81f*seam;
        cover*=.56f;wash*=.46f;
    }else if(wood){cover*=.27f;wash*=.82f;}
    else if(roof){cover*=.64f;}
    V surface=worn*(1-sat(use*(.61f*wash+time*(.41f*scab+.14f*track+.33f*run*track))));
    if(!wood&&!roof){
        float salt=smooth(.43f,.69f,soft+.32f*grit)*smooth(.64f,.31f,spot)*(.72f+.51f*run);
        surface=mix(surface,V(.685f,.596f,.445f),use*time*salt*.37f);
    }
    V green=mix(V(.049f,.087f,.03f),V(.21f,.26f,.076f),sat(.73f-.56f*cover+.8f*grit));
    surface=mix(surface,green*(1-.36f*seam+.67f*grit),sat(use*cover));
    shine*=1-close*use*sat(.62f*cover+.28f*scab*time);
    return mix(paint,mix(worn,surface,close),far);
}
}
