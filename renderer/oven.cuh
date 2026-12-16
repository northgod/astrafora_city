#pragma once
namespace bake {
__constant__ Site site;
__constant__ Frame now;
__global__ void stock(Tri* tris,const Face* faces,int count){
    int i=blockIdx.x*blockDim.x+threadIdx.x;
    if(i>=count)return;
    auto a=faces[i];
    auto& t=tris[a.index];
    t.e=(!now.enabled||now.has(a.slot))?a.edge:V(0);
    t.mat.mode=now.enabled&&a.slot<rolls?crust+a.slot:a.mode;
}
// The nearest rolls use their own ellipsoid coordinates. A light dusting
// through a quatrefoil stencil echoes the ironwork one floor above.
__device__ __noinline__ V honey(int id,V p,V& n,float& gloss,float fp){
    V q=(p-site.buns[id].at())*V(1/.129f,1/.096f,1/.119f);
    V front=site.front.at(),side=V(-front.z,0,front.x);
    float u=dot(q,side),v=dot(q,front);
    float angle=(hash(id,31)-.5f)*.81f;
    float x=u*cosf(angle)-v*sinf(angle),z=u*sinf(angle)+v*cosf(angle);
    float aa=fminf(.26f,.018f+fp*8.5f);
    float spot=noise(5*x+42*id+1.94f*q.y,6*z+2*q.y);
    float crumb=.49f*noise(38*x,36*z+33*q.y)+.51f*noise(47*z+31*x,52*q.y-25*x);
    float top=smooth(.16f,.78f,q.y);
    float warm=.4f*spot+.36f*hash(id,19)+.24f*crumb;
    V base=mix(V(.33f,.055f,.009f),V(1,.457f,.075f),sat(warm*1.33f-.19f*q.y));
    base=base*(.4f+.6f*smooth(-.72f,.03f,q.y));
    float print=0,score=0;
    if((id%9==4||id%9==2||id%9==6)){
        float a=fmaxf(fabsf(x),fabsf(z))-.356f,b=fminf(fabsf(x),fabsf(z));
        float d=sqrtf(a*a+b*b)+.041f*(spot-.5f);
        print=(1-smooth(.226f-aa,.226f+aa,d))*(.69f+.34f*crumb);
        print+=.9f*(1-smooth(.072f-aa,.072f+aa,len(V(x,z,0))));
    }else{
        float a=fabsf(x+z*.38f+.05f*(spot-.5f));
        float d=fminf(a,fabsf(a-.369f))+.21f*z*z;
        score=1-smooth(.075f-aa,.104f+aa,d);
        base=base*(.56f+.44f*smooth(.094f,.201f,d));
    }
    float flour=top*sat(print+.31f*smooth(.66f,.88f,crumb+spot*.19f));
    n=unit(mix(n,unit(q*V(.93f,1.24f,1)),.82f));
    gloss=.151f*top*(1-flour);
    return mix(mix(base,V(1,.572f,.14f),score*top),V(1,.883f,.641f),flour);
}
// Old boards receive fresh flour around the feet of today's rolls. The
// broken rings remain after a sale until the baker brushes off the board.
__device__ __noinline__ V counter(V color,V q,int k,V normal,float fp){
    if(k==Wood&&normal.y>.99f&&fabsf(q.y-1.104f)<.002f&&fabsf(q.z-1.48f)<.403f){
        int tray=int(floorf((q.x-.0619f)/.85f+.5f));
        if(tray<0||tray>=trays||now.flour[tray]<=0)return color;
        float u=q.x-.0619f-.85f*tray,v=q.z-1.48f;
        float x=u-.24f*floorf(u/.24f+.5f),z=v-.23f*floorf(v/.23f+.5f);
        float r=sqrtf(x*x+z*z);
        float dust=noise(64*q.x,63*q.z),patch=noise(17*q.x,16*q.z);
        float ring=1-smooth(.004f,.023f,fabsf(r-.098f-.012f*(patch-.5f)));
        float powder=sat(.58f*ring*patch+.18f*smooth(.47f,.67f,patch))*(.48f+.52f*dust);
        float crumb=smooth(.75f,.95f,dust)*(1-smooth(.001f,.005f,fp));
        return mix(color,mix(V(.87f,.71f,.488f),V(1,.39f,.07f),crumb),now.flour[tray]*sat(powder+.8f*crumb));
    }
    if((k==Metal||k==Wall)&&q.x> -1.36f&&q.x<3.78f&&fabsf(q.z-.521f)<.096f&&fabsf(q.y-1.45f)<.142f){
        int jar=int(floorf((q.x+1.25f)/.246f+.5f));
        float x=q.x+1.25f-.246f*jar,y=q.y-1.393f;
        if(k==Metal)return color*(jar<7?V(.87f,.81f,.67f):jar<14?V(.52f,.19f,.39f):V(1.24f,1.28f,.67f));
        V ink=jar<7?V(.43f,.066f,.019f):jar<14?V(.239f,.031f,.094f):V(.04f,.201f,.105f);
        if(y>.137f)return mix(ink*.76f,ink*1.42f,noise(x*70,y*35));
        float u=fabsf(x),v=fabsf(y-.033f);
        float medallion=fabsf(sqrtf(u*u+v*v)-.021f);
        float leaf=len(V(fmaxf(u,v)-.01f,fminf(u,v),0));
        float draw=1-smooth(.001f,.003f+fp,fminf(medallion,fabsf(v-.026f)));
        return mix(color,ink,fmaxf(draw,1-smooth(.004f,.007f+fp,leaf)));
    }
    return color;
}
__device__ __noinline__ V coals(V p,float sec){
    float x=p.x+1.21f,y=p.y-1.04f;
    float drift=noise(6*x,5*y-2.6f*sec)-.5f;
    float flame=noise(x*9+drift*1.6f,y*2.6f-sec*2.2f);
    float tongue=.56f*flame+.38f*drift+.092f-y-.55f*x*x;
    float light=smooth(-.1f,.17f,tongue)*now.flame;
    float ash=smooth(.16f,.79f,noise(22*x,19*y))*(1-smooth(.054f,.14f,y));
    return V(.034f,.009f,.006f)+V(4.64f,.34f,.018f)*(light+ash*now.heat)
         +V(4.35f,1.76f,.19f)*(light*smooth(.07f,.38f,tongue));
}
// Intersect a compact soft volume in world space. Clip the visible part of
// its chord to the foreground, including the chimney lip, beams and bread.
D float chord(V delta,V d,float limit,float r,V& q){
    float t=dot(d,delta);
    q=d*t-delta;
    float w=1-dot(q,q)/(r*r);
    if(w<=0||t< -r||t>limit+r)return 0;
    float span=r*sqrtf(w);
    float clip=sat((fminf(limit,t+span)-fmaxf(0,t-span))/(2*span));
    return w*w*clip;
}
D bool nearRay(V delta,V ray,float limit,float radius){
    float t=fminf(limit,fmaxf(0,dot(ray,delta)));
    V offset=delta-ray*t;
    return dot(offset,offset)<radius*radius;
}
__device__ __noinline__ V plume(V eye,V d,float limit,const Film& f,V bg){
    V vent=site.flue.at(),base=vent-eye;
    if(!nearRay(base+V(2,4,0),d,limit,9))return bg;
    float sec=f.time;
    float density=0,rim=0;
    // Successive updrafts bend east with the passing weather. Wave phases
    // travel with a parcel, which leaves the volume at zero opacity.
    constexpr int knots=16;
    for(int i=0;i<knots;i++){
        float tick=sec*.158f+float(i)/knots;
        float a=fract(tick),h=7.4f*a;
        float birth=sec-a/.158f;
        float gust=.89f+.12f*sinf(2.0944f*birth)+.09f*sinf(3.14159f*birth-.95f);
        float sway=sinf(2.75f*birth)+.52f*cosf(5.43f*birth);
        float wind=h*(.117f+.74f*a)*now.breeze*gust;
        V drift(wind+a*.48f*sway,h,.28f*wind+a*.78f*sinf(1.86f*birth));
        float r=(.326f+h*.165f)*(.98f+.108f*sway);
        V q;
        float w=chord(base+drift,d,limit,r,q);
        if(w<=0)continue;
        q=q/r;
        float folds=noise(q.x*2.2f+q.z*.7f+birth*2,q.y*2+q.z);
        float body=smooth(.19f,.8f,folds+.33f*w);
        w*=smooth(0,.16f,h)*(1-smooth(.42f,1,a))*(.92f+.65f*body)/(.75f+2*a);
        density+=w;
        rim+=w*sat(.49f+.73f*dot(f.sun,q)+.27f*folds);
    }
    const auto& sky=nocturne::clockFace.sky;
    float lit=sky.beam*(1-cover(vent)*.83f);
    float light=rim/fmaxf(.0001f,density);
    V grey=mix(V(.086f,.112f,.185f),V(.376f,.438f,.551f),1-evening(f.dusk));
    V pearl=V(.183f,.242f,.365f)*sky.silver+V(1,.531f,.351f)*sky.dawn
           +mix(V(1.54f,.82f,.48f),V(.95f,1.1f,1.36f),sat(sky.sun.y*3))*lit;
    V tint=grey*(.73f+.63f*light)+pearl*(.29f+.95f*light);
    float alpha=(1-expf(-1.58f*now.smoke*density))*(1-smooth(92,170,len(base)));
    return mix(bg,tint,alpha);
}
__device__ __noinline__ V vapour(V eye,V ray,float limit,const Film& f,V bg){
    float tauV=0;
    V front=site.front.at(),axis=V(-front.z,0,front.x);
    // Steam rises only above a hot tray. Integrate several thin, curling
    // columns independently, so they separate in parallax at grazing angles.
    for(int i=0;i<trays;i++){
        if(now.steam[i]<=0)continue;
        V base=site.buns[9*i+4].at()-eye;
        if(!nearRay(base+up(.41f),ray,limit,.72f))continue;
        for(int j=0;j<3;j++){
            int id=9*i+j*3+(j+1)%3;
            if(!now.has(id))continue;
            V delta=site.buns[id].at()-eye;
            float phase=f.time*2.65f+id*4.28f;
            float heat=now.steam[i]*(.67f+.25f*sinf(phase*.62f));
            for(int k=0;k<11;k++){
                float h=.106f+k*.039f;
                float turn=phase-h*18;
                V curl=axis*(.155f*h*sinf(turn)+.087f*h*cosf(.72f*turn+phase*.29f))
                      +front*(.184f*h*cosf(turn*.77f)+.24f*h*h);
                float r=.027f+.105f*h;
                V q;
                float w=chord(delta+up(h)+curl,ray,limit,r,q);
                tauV+=w*heat*(1-smooth(.148f,.485f,h))*(.65f+.34f*sinf(phase-h*17));
            }
        }
    }
    float dew=sat(storm.humidity);
    float alpha=(1-expf(-.275f*tauV*(.76f+.43f*dew)))*(1-smooth(8,21,len(eye-site.buns[13].at())));
    return mix(bg,mix(V(.85f,.87f,.95f),V(1.4f,.76f,.379f),sat(.6f*lampsOn(f.dusk)+.44f*nocturne::clockFace.sky.dawn)),alpha);
}
D V air(V eye,V ray,float limit,const Film& f,V colour,bool& moving){
    if(now.smoke>0){
        V to=site.flue.at()-eye;
        if(dot(to,to)<180*180&&nearRay(to+up(4),ray,limit,11)){
            moving=true;
            colour=plume(eye,ray,limit,f,colour);
        }
    }
    if(now.steam[0]+now.steam[1]+now.steam[2]+now.steam[3]>0){
        V to=site.buns[13].at()-eye;
        if(dot(to,to)<24*24&&nearRay(to+up(.45f),ray,limit,2.35f)){
            moving=true;
            colour=vapour(eye,ray,limit,f,colour);
        }
    }
    return colour;
}
} // namespace bake
