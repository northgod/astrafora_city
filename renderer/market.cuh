#pragma once
// Pigment layers are registered to the front of each actual shop, in metres.
// Reuse the shop window grid. A hash collision must never tint a distant wall.
__constant__ const int *spillBins;
namespace market {
__constant__ int enabled;
D float clamped(float x,float low,float high){return fminf(high,fmaxf(low,x));}
D float weight(float t,float fp){
    return (1-smooth(5.f,13.f,t))*(1-smooth(.003f,.015f,fp));
}
D float mask(int id,float x,float y,float fp){
    return loom::ink(id,x,y,fp);
}
D V crossStreet(const Upkeep& h){return V(-h.f.z,0,h.f.x);}
// The emitter is the spout lip, not the pixel. Most shops are outside
// the detailed runoff model: keep their historical stains but never invent
// discharge for a pipe outside the hydrology grid.
D float discharge(const Upkeep& h,float u){
    if(!storm.air||!storm.count)return 0;
    V lip=h.p+crossStreet(h)*u+h.f*.794f;
    for(int j=0;j<storm.count;j++){
        auto& o=storm.pipe[j];
        V delta=lip-V(o.x,o.y,o.z);
        if(dot(delta,delta)<.0025f)return sat(o.flow);
    }
    return 0;
}
D float offset(const Upkeep& h,float x){
    return (x<0?-1.f:1.f)*(.5f*h.width-.176f);
}
D bool hasPipe(const Upkeep& h,float x){
    return h.leaders==2||(h.leaders==1&&x>0);
}
// Registration follows the original 263 mm boards, latch and bronze kick strip.
// A worn central path and two dirt-catching ends coexist on the same sill.
__device__ __noinline__ V join(const Upkeep& h,V a,V base,V g,float fp,int k,V& n,float& gloss){
    float x=a.x+.328f*h.width,y=a.y,z=a.z,w=fabsf(x);
    float lot=h.lot,t=h.use,loss=h.age*(1-h.care);
    float centre=x-.074f-.076f*(lot-.5f);
    float path=(1-smooth(.075f,.31f+.43f*t,fabsf(centre)))*t;
    float side=smooth(.35f,.8f,w);
    float direction=lot<.5f?-1.f:1.f;
    V r=crossStreet(h);
    if(k==Marble&&y<.15f){
        float grit=mask(loom::MarketGrit,x*1.87f+lot*17,z*1.87f,1.87f*fp);
        float gritLine=smooth(.24f,.74f,grit+.21f*side);
        float shade=(.23f+.74f*side)*(1-.7f*path)*(.52f+.38f*loss);
        float stone=mask(loom::MarketSett,x*1.42f+lot*5,(z-y)*1.42f,fp*1.42f);
        float rake=mask(loom::MarketScuff,.5f+direction*centre*.59f,
                         .56f+(z-.593f)*1.59f+.38f*centre*centre,fp*1.82f);
        float wear=sat(3.2f*rake)*path;
        V paint=base*(1+fminf(.48f,4.12f*(stone-.55f))*(1-.4f*path));
        paint=mix(paint,V(.064f,.036f,.022f),shade*gritLine);
        paint=mix(paint,V(.96f,.787f,.542f),wear*.83f);
        if(g.y>.7f){
            gloss=sat(gloss+.36f*wear-.23f*shade*gritLine);
            n=unit(mix(n,g,wear*.61f)+r*((stone-.55f)*.73f)+h.f*((grit-.46f)*.18f*side));
        }
        return hi(paint,V(.002f));
    }
    if(z>.48f||w>1.008f||y<.06f)return base;
    float grip=len(V(x-.525f,y-1.13f,0));
    float palm=(1-smooth(.058f,.252f,grip))*t;
    float toe=1-smooth(.21f,.62f,y);
    float abrasion=mask(loom::MarketScuff,.5f+direction*centre*.61f,
                         .5f+(.363f+.083f*(lot-.5f)-y)*1.43f+.12f*x,1.64f*fp);
    float marks=sat(abrasion*5.2f)*toe;
    if(k==Gilt){
        float band=mask(loom::MarketSalt,x*2+lot*13,-y*2.3f+lot,2.3f*fp);
        float tarnish=smooth(.232f,.626f,band)*(.2f+.7f*side+.68f*loss);
        float bright=grip<.098f?.36f*palm:marks*path;
        gloss=sat(gloss+.36f*bright-.3f*tarnish);
        return mix(base*(1+.42f*bright),V(.051f,.087f,.054f),sat(tarnish)*(1-.92f*palm));
    }
    if(k!=Wood)return base;
    float board=fl((x+.1315f)/.263f);
    float u=x*2.27f+lot*9.1f+.318f*board;
    float v=-y*1.12f+lot*3.87f+.487f*board;
    float step=fmaxf(.0018f,fp*2.26f);
    float oak=mask(loom::MarketOak,u,v,step);
    float fibre=mask(loom::MarketOak,u+step,v,step)-oak;
    float groove=sat(4.2f*(.49f-oak));
    float scrape=mask(loom::MarketScuff,.52f+(x-.525f)*1.87f,.5f+(1.13f-y)*2.5f,fp*2.5f);
    float foot=toe*(.54f+.46f*t);
    float edge=1-smooth(.014f,.088f,fabsf(w-.653f));
    float scar=sat((oak-.505f)*12.4f+groove*.68f+.35f*edge);
    float exposed=sat((.21f+loss+.55f*palm+.52f*foot)*scar
                      +(marks*(.32f+.85f*path)+palm*scrape*4.f)*(.81f+.52f*loss));
    float dust=mask(loom::MarketGrit,x*1.43f+lot,-y*1.53f+lot*11,fp*1.55f);
    float soil=smooth(.26f,.76f,dust)*toe*(.19f+.51f*side+.21f*loss)*(1-.78f*path);
    V coat=base*clamped(1+(oak-.492f)*(4.6f-1.2f*h.care),.48f,1.42f);
    V revealed=mix(V(.19f,.077f,.026f),V(.74f,.449f,.188f),sat(.52f+4.8f*(oak-.5f)));
    V paint=mix(coat,revealed,exposed*.86f);
    paint=mix(paint,V(.046f,.026f,.018f),soil);
    gloss=sat(gloss+.19f*palm+.15f*marks-.29f*exposed-.2f*soil);
    n=unit(n+r*(clamped(fibre,-.13f,.13f)*.92f)+up((dust-.47f)*toe*.104f));
    return paint;
}
// The lower elbow has its own axial coordinate. Rotate with the pipe, not
// with the camera. Moisture and leaching gather immediately below each collar.
__device__ __noinline__ V leader(const Upkeep& h,V a,V base,V g,float fp,int k,V& n,float& gloss){
    V r=crossStreet(h);
    float u=offset(h,a.x),x=a.x-u,z=a.z-.491f,y=a.y;
    float bias=h.lot*5.76f+(u<0?.67f:0);
    float grime=h.age*(1-.72f*h.care);
    bool elbow=y<.436f&&z>.001f;
    float along=elbow?sat((.303f*z+.221f*(.373f-y))/.14065f):0;
    float radial=z-.303f*along;
    float forward=elbow?radial*.5893f+(y-.373f+.221f*along)*.8079f:z;
    float theta=atan2f(x,forward)/tau;
    float s=.5f+theta,hgt=elbow?.373f-.375f*along:y;
    float collar=fract((hgt-.47f)/2.85f+.50f)*2.85f-1.425f;
    float seam=1-smooth(.016f,.116f,fabsf(collar-.046f));
    float below=1-smooth(.025f,.41f,fabsf(collar+.035f));
    float heel=1-smooth(.03f,.34f,hgt);
    // Hide the unwrap seam on the wall-facing side. Break long mineral
    // trails with a second, finer-scale impression at the joints.
    float salt=mask(loom::MarketSalt,s,-hgt*.89f+bias,fp*1.73f);
    float layer=mask(loom::MarketSalt,1.82f*s+1.1f*bias,-hgt*2.13f,fp*3.41f);
    salt+=.63f*(layer-.249f);
    float pits=mask(loom::MarketGrit,s+bias,hgt*1.71f,fp*1.71f);
    float ageing=sat(.24f+.48f*grime+.32f*below+.45f*heel);
    float verd=smooth(.295f,.56f,salt+.107f*below+.08f*heel+.095f*grime+.064f*(pits-.46f));
    float oxide=sat(verd*(.57f+.63f*ageing));
    float drip=discharge(h,u);
    float trickle=smooth(.32f,.66f,salt+.092f*below)*(.28f+.72f*heel);
    float wet=drip*sat(.77f*trickle+.68f*heel);
    V copper=base*(.72f+.68f*pits-.38f*below+.26f*seam);
    V green=mix(V(.023f,.093f,.066f),V(.293f,.527f,.359f),smooth(.25f,.67f,salt));
    V result=mix(copper,green,oxide*(k==Gilt?.62f:.93f));
    float ridge=1-smooth(.003f,.012f+fp,fabsf(collar-.01f));
    result=result*(1-.47f*ridge-.29f*wet);
    gloss=sat(.13f+.14f*seam+.15f*pits-.27f*oxide+.49f*wet);
    V axis=elbow?unit(h.f*.303f-up(.221f)):up();
    V rounded=unit(r*x+(elbow?(h.f*.5893f+up(.8079f)):h.f)*forward);
    if(fabsf(dot(g,axis))<.36f)n=unit(mix(n,rounded,.66f)+up(.071f*(pits-.48f)));
    // A tarnished rolled lip around a shaded bore, within the real end cap.
    if(elbow&&along>.998f&&dot(g,axis)>.85f){
        float radius=len(V(x,forward,0));
        float inner=1-smooth(.070f-fp,.076f+fp,radius);
        result=mix(result,V(.010f,.006f,.005f)*(.47f+.53f*radius/.075f),inner);
        result+=V(.29f,.113f,.041f)*(1-smooth(.001f,.004f+fp,fabsf(radius-.081f)));
        gloss*=1-inner;
        n=unit(g+rounded*(.36f*inner));
    }
    return result;
}
__device__ __noinline__ V frontage(int id,int k,V base,V p,V g,float fp,float t,V& n,float& gloss){
    if(k!=Wood&&k!=Marble&&k!=Metal&&k!=Gilt)return base;
    const auto& h=houseData[id];
    if(h.trade<0)return base;
    float fade=weight(t,fp);
    if(fade<=0)return base;
    V a=localHouse(h,p);
    if(a.z<.104f||a.z>.88f||a.y<-.06f||a.y>h.height)return base;
    V old=n,paint;float before=gloss;
    if((k==Metal||k==Gilt)&&hasPipe(h,a.x)&&fabsf(a.x-offset(h,a.x))<.119f&&
       a.z>.37f&&a.y<h.height-.817f){
        if(a.y>.434f&&a.z>.62f)return base;
        paint=leader(h,a,base,g,fp,k,n,gloss);
    }else if(a.y<2.61f&&fabsf(a.x+.328f*h.width)<1.01f&&k!=Metal&&a.z<.761f){
        paint=join(h,a,base,g,fp,k,n,gloss);
    }else return base;
    n=unit(mix(old,n,fade));gloss=before+(gloss-before)*fade;
    return mix(base,paint,fade);
}
// Follow the original mortar and the forward axis of each shop. Work on
// the stone before the solver adds a water film and reflected lamp light.
__device__ __noinline__ V paving(V base,V p,float joint,float fp,float t,V& n,float& gloss){
    float fade=weight(t,fp);
    int cell=contactBin(contactCell(p.x),contactCell(p.z));
    int last=spillBins[cell+1];
    float district=0,bleed=0,wear=0,damp=0,edge=0;
    for(int j=spillBins[cell];j<last;j++){
        const auto& h=houseData[spillBins[j]];
        V a=localHouse(h,p);
        if(fabsf(a.y)>.69f||a.z<-.23f||a.z>6.42f||fabsf(a.x)>.5f*h.width+.88f)continue;
        float side=1-smooth(.5f*h.width-.22f,.5f*h.width+.88f,fabsf(a.x));
        float range=side*smooth(-.23f,.23f,a.z)*(1-smooth(4.32f,6.42f,a.z));
        district=fmaxf(district,range);
        edge=fmaxf(edge,(1-smooth(.58f,2.85f,a.z))*range);
        float u=a.x+.328f*h.width-.08f-.11f*a.z;
        float swept=(1-smooth(.18f,.48f+.53f*h.use,fabsf(u)))*(1-smooth(.76f,2.76f,a.z));
        wear=fmaxf(wear,swept*h.use);
        if(!hasPipe(h,a.x)||a.z>2.27f)continue;
        float off=offset(h,a.x),dx=a.x-off;
        if(fabsf(dx)>.84f)continue;
        float fall=a.z-.909f;
        float sideFlow=.5f+(dx+fall*.093f)*(.68f+.17f*h.lot);
        float wash=mask(loom::MarketDrop,sideFlow,.303f+fall*.515f,fp*.8f);
        float splash=smooth(.010f,.25f,wash);
        float tongue=mask(loom::MarketDrop,.5f-dx*1.54f,.30f+fall*.81f,fp*1.54f);
        splash=fmaxf(splash,smooth(.016f,.33f,tongue));
        float flow=discharge(h,off);
        float catchment=sat(splash+.29f*smooth(.006f,.12f,wash));
        bleed=fmaxf(bleed,catchment*(.64f+.33f*h.age));
        damp=fmaxf(damp,flow*catchment);
    }
    fade*=district;
    if(fade<=0)return base;
    float X=1.53f*p.x+.52f*p.z,Z=1.53f*p.z-.52f*p.x;
    float dd=fmaxf(fp*1.63f,.0016f);
    float stone=mask(loom::MarketSett,X,Z,dd);
    float sand=mask(loom::MarketGrit,p.x*1.76f,p.z*1.76f,fp*1.76f);
    float crack=mask(loom::MarketGrit,p.z*4.16f-.74f*p.x,p.x*4.16f+.74f*p.z,fp*4.29f);
    float chips=smooth(.32f,.61f,crack+stone*.62f-.245f);
    float pit=smooth(.01f,.086f,.539f-stone+.022f*(.5f-crack));
    float grit=joint*smooth(.2f,.79f,sand+crack*.36f);
    float moss=smooth(.44f,.72f,sand+.156f*crack)*sat(.95f*joint+.21f*pit+.56f*bleed)*
               (.22f+.78f*edge)*(1-.83f*wear);
    float polished=wear*(1-joint)*(1-pit);
    V c=base*(.99f+fminf(.49f,fmaxf(-.45f,4.24f*(stone-.55f)))*(1-.5f*wear)-.31f*pit);
    c=mix(c,V(.233f,.178f,.126f)*(.45f+.84f*crack),grit*.51f);
    c=mix(c,V(.471f,.366f,.226f),polished*(.07f+.11f*chips));
    // Old iron-brown sediment, pale chalk flecks, moss under the stone lip.
    c=mix(c,V(.081f,.044f,.021f)*(.31f+1.19f*sand),bleed*.82f);
    c=mix(c,V(.62f,.511f,.358f),bleed*chips*(1-joint)*.136f);
    c=mix(c,V(.141f,.211f,.046f)*(.24f+1.06f*crack),moss*.94f);
    c=c*(1-.32f*damp);
    float dx=mask(loom::MarketSett,X+dd,Z,dd)-stone;
    float dz=mask(loom::MarketSett,X,Z+dd,dd)-stone;
    float scale=.88f*fade*(1-.47f*wear)*(1-.83f*joint);
    n=unit(n+V(-dx+.34f*dz,0,-dz-.34f*dx)*scale);
    gloss=sat(gloss+fade*(.13f*polished-.118f*pit-.17f*moss+.37f*damp));
    return mix(base,c,fade);
}
}
