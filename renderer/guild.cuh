#pragma once
// Wall coordinates, weather marks and printed objects use different scales.
// Nothing here writes back to the weather solver or the house registry.
namespace guild {
__constant__ int enabled,bookshop;
using loom::ink;
D V pigment(int id,float u,float v,float fp){
    auto m=loom::library[id];
    float4 q=tex2DLod<float4>(m.handle,u,v,loom::level(m,fp,fp)-m.first);
    return V(q.x,q.y,q.z);
}
D float dampness(V p){
    if(!storm.air)return 0;
    auto w=weather(p);
    return sat(.78f*smooth(.08f,5.f,w.b)+.34f*smooth(.055f,.81f,w.water)+.16f*smooth(.3f,2.f,w.pores));
}
// The two halves are fixed to the pane. Running trails evolve downwards;
// resting drops change the direction of the existing single reflection ray.
__device__ __noinline__ void rainGlass(V p,float x,float y,float fp,float t,bool lower,float seed,float clock,
                                       float& ax,float& ay,float& water,float& shine){
    auto w=weather(p);
    float rate=smooth(.064f,5.5f,w.b),hold=smooth(.05f,.83f,w.water+.12f*w.pores);
    float amount=sat(rate+.43f*hold)*market::weight(t,fp)*(lower?.57f:1);
    if(amount<.002f)return;
    float u=x*1.65f+seed*2.67f,v=-1.24f*y+.47f+seed;
    float dx=fmaxf(.0015f,fp*1.65f);
    float bead=ink(loom::Bead,u,v,dx);
    float du=ink(loom::Bead,u+dx,v,dx)-bead;
    float dv=ink(loom::Bead,u,v+dx,dx)-bead;
    float run=ink(loom::Streak,.56f*u,v*.847f,fp);
    float trickle=smooth(.052f,.189f,run)*(.64f+.36f*sinf(23*v-3.25f*clock+11*seed));
    float lens=sat(bead*2.86f+.67f*trickle);
    ax+=amount*(du*7.2f+trickle*.76f);ay-=amount*dv*7.4f;
    water=sat(water+amount*lens);
    shine+=amount*(.53f*fabsf(dv-du*.36f)+.136f*lens+.12f*trickle*rate);
}
// A single leaded light in the last uncurtained bay of each named shop.
// Keep the sash, the street reflection and the original room's closing hours.
__device__ __noinline__ void lights(const Upkeep& h,float slot,float x,float y,float width,float glow,
                                    float day,float fp,float t,V& inside,float& ratio){
    if(h.leaders!=2)return;
    float weight=market::weight(t,fp);
    if(weight<=0)return;
    float u=.5f+x/width,v=.5f-y/1.68f;
    if(h.trade==1&&slot==3&&v<.36f){
        float thread=ink(loom::LaceEdge,u,v/.36f,fp*1.8f);
        thread*=.18f+.96f*smooth(.714f,.896f,thread);
        V linen=V(.91f,.85f,.69f)*(.036f+.48f*day)+V(1,.577f,.235f)*glow*.94f;
        inside=mix(inside,linen,weight*sat(1.2f*thread)*.91f);
        return;
    }
    if(slot!=(h.trade==3?0:3))return;
    int sheet=h.trade==2?loom::Fire:h.trade==3?loom::Well:h.trade==8?loom::Orbit:-1;
    if(sheet<0)return;
    V paint=pigment(sheet,u,v,fp*.76f);
    V hot=V(1.12f,.84f,.54f)*glow;
    V cold=V(.39f,.47f,.64f)*day;
    V image=paint*paint*(V(.013f)+cold+hot*2.8f)+inside*paint*.105f;
    inside=mix(inside,image,weight*.99f);
    ratio*=1-.62f*weight;
}
// These six volumes already have separate boards and pages. Test the exact
// top plane to keep the gold lettering off neighbouring paper and hands.
__device__ __noinline__ V books(V p,V g,V base,float& gloss,float fp,float t){
    if(bookshop<0||g.y<.994f)return base;
    auto& h=houseData[bookshop];
    V a=localHouse(h,p);
    int i=int(floorf((a.x+1.066f)/.81f+.5f));
    if(i<0||i>5||fabsf(a.y-(.908f+.098f*(1+i%3)))>.002f)return base;
    float u=.5f+(a.z-1.35f)/.39f,v=.5f-(a.x+1.066f-.81f*i)/.672f;
    if(u<0||u>1||v<0||v>1)return base;
    V dye=pigment(loom::Herbal+i%3,i>2?1-u:u,i>2?1-v:v,fp*1.85f);
    float foil=smooth(.45f,.78f,dye.x)*smooth(.24f,.64f,dye.y);
    float coverage=market::weight(t,fp);
    gloss=gloss*(1-coverage)+coverage*(.17f+.68f*foil);
    return mix(base,dye*dye*1.24f+V(.15f,.062f,.013f)*foil,coverage*.989f);
}
__device__ __noinline__ V lime(const Upkeep& h,V a,V p,V gn,V c,V& n,float& gloss,float fp){
    bool front=dot(gn,h.f)>.95f;
    float x=fabsf(dot(gn,h.f))>.71f?a.x:a.z;
    float X=x*.521f+.037f*a.y+13*h.lot,Y=-a.y*.551f+.037f*x+7*h.lot;
    float dd=fmaxf(.001f,.57f*fp);
    float top=ink(loom::Trowel,X,Y,dd);
    float drag=ink(loom::Trowel,.71f-Y*2.67f,1.98f*X,dd*2.67f);
    float grain=fminf(.379f,fmaxf(-.367f,(top-.681f)*4.86f+(drag-.678f)*1.63f));
    float loss=h.age*(1-h.care);
    float exposure=dampness(p);
    float faded=.58f+.45f*loss;
    c=c*(1+grain*faded);
    float dx=ink(loom::Trowel,X+dd,Y,dd)-top,dy=ink(loom::Trowel,X,Y+dd,dd)-top;
    n=unit(n+(unit(cross(gn,up()))*dx+up(dy))*(1.48f*faded));
    gloss=sat(gloss*.69f+.047f+.24f*exposure*sat(.46f-grain));
    if(!front||a.y<3.4f||a.y>=h.height||a.z>.25f)return c;
    float row=floorf(a.y/3.32f);
    float bay=h.width/(h.width>7.7f?4.f:3.f);
    float slot=fl((x+.5f*h.width)/bay);
    float offset=x+.5f*h.width-(slot+.5f)*bay;
    float halfWidth=.5f*fminf(1.24f,bay*.59f);
    float y=a.y-3.32f*row-1.6932f;
    float roll=fract(slot*.631f+h.lot+.197f*row);
    float flip=roll>.5f?1.f:-1.f;
    float edge=offset*flip-halfWidth;
    // A cascade begins just under a sill, never halfway up a blank gable.
    float fall=-y-.866f;
    float stain=0;
    if(fall>0&&fall<.86f){
        float u=.5f+offset/(2.91f*halfWidth);
        float v=.065f+fall*(.73f+.37f*roll);
        float a1=ink(loom::Drip,u,v,fp);
        float a2=ink(loom::Drip,.52f+(fabsf(offset)-halfWidth-.13f)*1.96f,.088f+fall*.924f,fp*1.8f);
        stain=sat(.93f*sqrtf(a1)+1.32f*sqrtf(a2))*smooth(0,.072f,fall)*(1-smooth(.62f,.86f,fall));
        stain*=.47f+.64f*loss+.39f*exposure;
        c=mix(c,c*V(.23f,.312f,.327f),sat(stain));
        gloss=sat(gloss+.39f*exposure*stain);
    }
    float crack=0;
    if(edge>-.25f&&edge<.57f){
        float u=.5f+(edge-.244f)*1.175f;
        float v=(.93f-y)*.64f+.078f;
        crack=sat(3.96f*ink(loom::Crack,u,v,fp*1.18f))*sat(.08f+loss*1.54f);
        c=c*(1-crack*(.83f+.16f*exposure));
    }
    float repairX=fabsf(offset)-halfWidth-.282f;
    float patch=ink(loom::Mend,.5f+repairX*flip/.94f,.5f-(y+.1f-.78f*(roll-.5f))/.84f,fp*1.17f);
    if((offset>0)!=(flip>0))patch*=.48f;
    patch*=smooth(.16f,.44f,roll+.18f*h.care);
    float repair=smooth(.065f,.9f,patch)*h.care*h.age;
    V fresh=mix(c,V(.926f,.755f,.55f),.46f+grain*.17f);
    return mix(c,fresh*(.97f+.22f*patch),repair);
}
// Gesso and gilding are fixed to real surfaces. Keep the metal's glint
// and preserve the difference between the three colours of honey jars.
__device__ __noinline__ V goods(const Upkeep& h,V q,V gn,V c,int k,float& gloss,float fp){
    float x=q.x,y=q.y,z=q.z;
    if(k==Gilt){
        V brass=pigment(loom::Alloy,2.37f*x+.87f*z,-1.98f*y-.97f*z,fp*2.5f);
        c=c*(.29f+1.26f*brass.y);
        gloss=sat(gloss*(.41f+.96f*brass.y));
    }
    if(h.leaders!=2)return c;
    if(h.trade==0&&k==Wall&&fabsf(y-1.4265f)<.034f&&x> -1.35f&&x<3.77f&&fabsf(z-.521f)<.096f){
        float jar=fl((x+1.25f)/.246f+.5f),dx=x+1.25f-jar*.246f;
        float phi=atan2f(dx,z-.521f);
        V wrap=pigment(loom::Amber,.25f+phi*2.0f/tau,.25f+(1.4265f-y)*7.43f,fp*7.43f);
        V stain=jar<7?V(1,.88f,.77f):jar<14?V(.88f,.65f,.96f):V(.61f,1,.76f);
        return mix(c,wrap*wrap*stain,.966f);
    }
    if(h.trade==3&&(k==Wall||k==Marble)&&fabsf(z-.6695f)<.002f&&dot(gn,h.f)>.98f){
        float column=fl((x-2.036f)/.728f+.5f);
        float u=.5f+(x-2.036f-column*.728f)/.579f;
        float v=.5f+(1.375f+(y>1.74f?.737f:0)-y)/.681f;
        if(u>.001f&&u<.999f&&v>.001f&&v<.999f){
            V chart=pigment(loom::Locks,(column+u)/3.f,(v+(y>1.74f?0:1))*.5f,fp*.57f);
            return mix(c,chart*chart,.85f);
        }
    }
    if(h.trade==8&&k==Wood&&dot(gn,h.f)>.97f&&fabsf(z-1.761f)<.002f){
        float u=(x-1.135f)/1.058f;
        float slot=fl(u+.5f);
        float U=(u-slot)*1.17f,V0=(.431f-y)/.44f;
        if(fabsf(U)<.49f&&fabsf(V0)<.5f){
            float size=slot==0?1.7f:1.f;
            if(slot==0)U*=2.05f;
            if(slot==0&&U*U+V0*V0>.081f)return c;
            V gold=pigment(slot==0?loom::Dial:loom::Phases,.5f+U*size,.5f+V0*size,fp*2.8f);
            gloss=.09f+.73f*gold.x;
            return mix(c,gold*gold*1.53f,.97f);
        }
    }
    return c;
}
__device__ __noinline__ V surface(int id,int k,V p,V gn,V base,V& n,float& gloss,float fp,float t){
    using namespace loom;
    auto& h=houseData[id];
    V q=localHouse(h,p);
    float fade=market::weight(t,fp),before=gloss;
    V c=base,old=n;
    if(k==Wall&&fabsf(gn.y)<.14f&&q.y>3.15f&&q.z<.251f){
        c=lime(h,q,p,gn,c,n,gloss,fp);
    }else if(k==Brick&&q.y>h.height){
        float down=h.height+.001f*h.pitchMM-.11f-q.y;
        float u=dot(gn,h.f);
        float x=fabsf(u)>.6f?q.x:q.z;
        float soot=ink(Soot,x*1.071f+.61f*h.lot,sat(down*.345f),fp);
        float deposit=sat(soot*3.34f)*(.69f+.21f*h.age+.09f*(h.trade==2));
        c=c*(1-.91f*deposit);
        gloss*=1-.74f*deposit;
    }else if(k==Shingle&&gn.y>.16f){
        float u=q.z*.67f,v=-q.y*.86f;
        float dust=ink(Kiln,u,h.lot+v,fp);
        float mineral=smooth(.49f,.72f,dust);
        if(h.quay==2||h.quay==6){
            // Lay scales down the slope. The clay grid underneath would
            // make a second set of seams crossing the scalloped copper.
            float U=q.z*.45f,T=(h.height+.001f*h.pitchMM-q.y)*.56f;
            V scale=pigment(ScaleRoof,U,T,fp*.56f);
            float dd=fmaxf(fp*.56f,.0014f);
            float du=pigment(ScaleRoof,U+dd,T,dd).y-scale.y;
            float dt=pigment(ScaleRoof,U,T+dd,dd).y-scale.y;
            n=unit(gn+(unit(up()-gn*gn.y)*dt-h.f*du)*1.7f);
            c=scale*scale*(.77f+.23f*mineral);
        }else c=c*fmaxf(.58f,fminf(1.62f,1+(dust-.55f)*4.91f));
        gloss=sat(gloss+.23f*mineral+.32f*dampness(p));
    }else if(h.quay>=0&&q.y<.5f&&q.z>.009f){
        if(k==Wood&&fabsf(q.y+.004f)<.023f&&gn.y>.8f){
            V wash=pigment(Keelwood,.533f*q.x,1.73f*q.z+h.lot,fp*1.74f);
            c=mix(c,wash*wash*(.64f+.74f*h.care),.72f);
        }else if(k==Stone||k==Marble||k==Wood){
            V block=pigment(Ashlar,.431f*q.x,.29f-.51f*q.y+h.lot,fp*.52f);
            V moss=pigment(Moss,.88f*q.x-.21f*q.z,-.86f*q.y+.17f*q.z+h.lot,fp);
            float green=smooth(.24f,.47f,moss.y)*smooth(.34f,-.45f,q.y)*(.39f+.65f*h.age);
            if(k==Stone)c=mix(c,c*(block*block*2.8f),.9f);
            c=mix(c,moss*moss*.76f,sat(green));
            gloss=sat(gloss+.29f*smooth(.31f,-.13f,q.y)-.22f*green);
        }
    }else if(h.trade>=0&&q.y<3.6f)c=goods(h,q,gn,c,k,gloss,fp);
    else return base;
    n=unit(mix(old,n,fade));gloss=before+(gloss-before)*fade;
    return mix(base,c,fade);
}
}
