#pragma once
__constant__ ContactMap localMarks;
// Same outlines as the masters. Positive y points towards the hanging rail.
D float edgeRadius(int id,float x,float y){
    float a=fabsf(x),b=fabsf(y);
    if(id==2||id==4)return fmaxf(fmaxf(a/.44f,b/.37f),(a+b)/.66f);
    if(id==3||id==5){
        float h=y>0?fmaxf((.526316f*a+y)/.46f,(.25f*a+y)/.4075f):
                   fmaxf((.478261f*a-y)/.45f,(1.166667f*a-y)/.608333f);
        return fmaxf(a/.35f,h);
    }
    float u=a/(id==6?.37f:.44f),v=b/(id==0?.36f:.44f);
    float r=sqrtf(u*u+v*v);
    return id==7?r/(.94f+.061f*cosf(8*atan2f(v,u))):r;
}
// The hinge is fixed in world space. Weathering and the two hangers are
// evaluated in board coordinates on both the actual and reflected ray.
__device__ __noinline__ V wornBoard(V dye,V p,V hinge,int id,float fp,bool painted){
    float strength=1-smooth(.008f,.044f,fp);
    if(strength<=0)return dye;
    float lot=hash(int(fl(hinge.x*2+.5f)),int(fl(hinge.z*2+.5f)));
    float age=.57f+.26f*lot+(id==2||id==5?.19f:id==7||id==3?-.15f:0.f);
    float x=p.x,y=p.y,u=x+lot*21,v=y+(p.z>0?1.61f:6.37f);
    float r=edgeRadius(id,x,y);
    float wash=fbm(7*u,6*v)-.5f;
    float grit=noise(113*u,118*v)-.5f;
    float fine=(noise(284*u,286*v)-.5f)*(1-smooth(.001f,.004f,fp));
    float rain=noise(82*u,6*v)-.5f;
    float stain=wash+.186f*grit+.151f*fine+.233f*rain;
    if(!painted){
        // Verdigris catches on the inner lip. The outside is rubbed brighter.
        float oxide=smooth(.072f,.273f,stain-.28f*y+.051f*(r<.95f));
        V body=mix(dye*(.88f+.38f*stain+.15f*grit),V(.185f,.338f,.291f),oxide*.88f);
        body=mix(body,V(.95f,.741f,.407f),smooth(.21f,.38f,-stain+grit*.31f)*.72f);
        return mix(dye,body,strength*sat(age));
    }
    float rim=smooth(.50f,.91f,r);
    float grain=noise(u*11,(v+.009f*wash)*243)-.5f;
    float exposure=smooth(-.21f,.27f,wash+.31f*rain+.51f*y);
    float chalk=.043f+.127f*exposure+.052f*rim;
    V wood=V(.44f,.267f,.141f)*(.97f+.58f*grain+.52f*wash);
    V face=mix(dye,V(.729f,.626f,.462f),chalk)*(.952f+.27f*wash+.104f*rain+.17f*grain+.086f*grit+.082f*fine);
    // Water running from the fixings leaves two unequal, tapered trails.
    float top=id==0?.223f:.261f;
    float dx=fabsf(x)-.212f,dy=top-y;
    float rust=sat(1-dy*3.12f)*(1-smooth(.003f,.035f+fp,fabsf(dx+.008f*rain)+dy*.036f));
    if(dy>0)face=mix(face,V(.294f,.148f,.068f),rust*(.48f+.49f*grit));
    float scars=noise(u*28+6*v,v*34)-.5f;
    float chip=1.28f*stain+.166f*grain+.13f*fine+.30f*scars+.247f*(age-.71f)+.403f*rim-.23f*y;
    float feather=.059f+fp*9.f;
    float loss=smooth(.573f-feather,.573f+feather,chip);
    float inner=smooth(.639f-feather,.639f+feather,chip);
    face=mix(face,mix(V(.769f,.643f,.433f),wood,inner),loss*(.18f+.82f*smooth(.35f,.7f,r)));
    // Old joinery shows through the varnish. A broken highlight on the lower edge.
    float seam=fract(4.66f*y+.48f*lot+.021f*grain+.012f*wash);
    float split=(1-smooth(.002f,.021f+fp*4,fabsf(seam-.5f)))*smooth(-.32f,.12f,stain+.38f*rim);
    face=face*(1-split*(.135f+.49f*rim));
    if(seam<.49f)face+=V(.19f,.133f,.064f)*split;
    float pin=sqrtf(dx*dx+dy*dy);
    face=mix(face,V(.178f,.088f,.039f),1-smooth(.014f,.022f+fp,pin));
    face=mix(face,V(.8f,.562f,.24f)*(.97f-dy*34),1-smooth(.0085f,.013f+fp,pin));
    return mix(dye,face,strength*sat(age+.19f));
}

// Terra cotta replaces the masonry finish on the tapered bodies of the pots.
// The bands follow the hand-thrown profile even at an oblique viewing angle.
__device__ __noinline__ V earthenware(V p,float y,float fp,float seed){
    float speck=noise(177*p.x+58*p.y,177*p.z-167*p.y)-.5f;
    float firing=fbm(6*p.x+2*y,7*p.z+1.4f*y)-.5f;
    float drip=noise(64*p.x+3*y,64*p.z-2*y)-.5f;
    float wheel=sinf((y+.007f*firing)*255.f)*(1-smooth(.002f,.019f,fp));
    float neck=y+.008f*firing+.0018f*speck;
    float ridge=smooth(.002f,.007f+fp,fabsf(neck-.37f));
    float salt=smooth(.162f,.36f,firing+.33f*drip+.33f*speck+.37f*(y-.28f));
    float earth=1-smooth(.012f,.169f,y+.19f*firing+.049f*speck);
    V clay=mix(V(.244f,.067f,.040f),V(.569f,.161f,.076f),seed);
    clay=mix(clay,V(.62f,.389f,.203f),salt*.37f);
    clay=clay*(.98f+.58f*firing+.18f*drip+.14f*speck+.074f*wheel);
    clay=mix(clay,V(.172f,.067f,.028f),1-ridge);
    float stripe=1-smooth(.003f,.006f+fp,fminf(fabsf(neck-.409f),fabsf(neck-.457f)));
    V slip=seed>.63f?V(.071f,.145f,.109f):V(.776f,.512f,.267f);
    clay=mix(clay,slip,stripe*sat(.73f+speck+.44f*drip));
    return mix(clay,V(.068f,.030f,.014f),earth*.82f);
}
// A few fragments caught by the joints. Seeds stay fixed when the camera or
// sun moves. A cell's silhouette is inscribed so there is no seam on its border.
D V litter(V base,V p,float density,float fp){
    if(density<.035f||fp>.018f)return base;
    float x=p.x*6.7f,z=p.z*6.7f;
    int i=int(fl(x)),j=int(fl(z));
    float r=hash(i,j);
    if(r>.245f)return base;
    float a=hash(j-17,i),b=hash(i+74,j),c=cosf(89*a),s=sinf(89*a);
    float u=fract(x)-.3f-.4f*a,v=fract(z)-.3f-.4f*b;
    float l=(u*c+v*s)*(.73f+2.8f*r),w=(u*s-v*c)*2.02f;
    float leaf=sqrtf(l*l+w*w)+.26f*fabsf(l);
    float mask=(1-smooth(.125f,.184f+fp*5.f,leaf))*density*(1-smooth(.004f,.018f,fp));
    V petal=r<.09f?V(.86f,.267f,.132f):r<.15f?V(.99f,.691f,.424f):V(.389f,.286f,.047f);
    return mix(base,petal*(w<0?.71f:1.18f),mask);
}
// Scuff the existing grass surface in the local axes of a yard. A sweep,
// a damp rim and a cart rut have different widths but never add a layer
// of geometry above the ground. Keep the footprint stable during motion.
__device__ __noinline__ V gardenGround(V base,V p,float fp,float distance){
    int cell=contactBin(contactCell(p.x),contactCell(p.z));
    float sweep=0,rut=0,soil=0,paving=0,stone=0;
    int end=localMarks.start[cell+1];
    for(int i=localMarks.start[cell];i<end;i++){
        const Contact& m=localMarks.source[localMarks.ids[i]];
        if(m.kind<YardSweep)continue;
        V q=p-m.p;
        if(m.kind==QuarterWalk){
            if(fabsf(q.y)>1.7f)continue;
            float u=dot(q,m.out),v=q.z*m.out.x-q.x*m.out.z;
            if(v<-.11f||v>m.rz||fabsf(u)>m.rx)continue;
            float edge=fminf(1.26f-fabsf(v-2.64f),m.rx-fabsf(u));
            float entry=fminf(1.005f-fabsf(u),2.46f-v);
            float mask=smooth(-.236f,.18f,fmaxf(edge,entry)+.24f*(noise(p.x*3.f,p.z*3.f)-.5f));
            if(mask>paving){
                // Stagger the small setts and retain an irregular grassy edge.
                float row=fl(v*3.4f),col=fl(u*1.97f+.5f*row);
                float joint=fmaxf(fabsf(fract(v*3.4f)-.5f),fabsf(fract(u*1.97f+.5f*row)-.5f));
                float mortar=smooth(.408f,.486f,joint)*smooth(.065f,.012f,fp);
                stone=.76f+.39f*noise(.792f*row,1.09f*col)-.352f*mortar;
                paving=mask;
            }
            continue;
        }
        if(fabsf(q.y)>.14f)continue;
        float x=dot(q,m.out)/m.rx,z=(q.z*m.out.x-q.x*m.out.z)/m.rz;
        float d=x*x+z*z;
        if(d>1.7f)continue;
        float width=fminf(.35f,fp/fminf(m.rx,m.rz));
        float fray=(noise(p.x*7.6f,p.z*6.5f)-.5f)*.54f;
        float a=1-smooth(.23f-width,1.07f+width,d+fray);
        if(m.kind==YardSweep)sweep=fmaxf(sweep,a);
        if(m.kind==YardRut)rut=fmaxf(rut,a);
        if(m.kind==YardSoil)soil=fmaxf(soil,a);
    }
    if(sweep+rut+soil+paving==0)return base;
    float variation=noise(p.x*2.9f,p.z*3.1f)-.5f;
    float grain=(noise(p.x*63,p.z*69)-.5f)*smooth(.028f,.003f,fp);
    float flecks=noise(p.x*21,p.z*23)-.5f;
    float tint=1+.41f*variation+.37f*flecks+.49f*grain;
    float fade=1-smooth(17.f,42.f,distance);
    base=mix(base,V(.405f,.334f,.251f)*stone*(.8f+.2f*tint),paving*.95f*fade);
    V paint=mix(base,V(.454f,.344f,.181f)*tint,.69f*sweep*fade);
    paint=mix(paint,V(.199f,.115f,.059f)*tint,.76f*rut*fade);
    return mix(paint,V(.088f,.045f,.021f)*tint,.89f*soil*fade);
}
__device__ __noinline__ V contactFinish(int k,V base,V p,V n,float seam,float fp,float& gloss,V& normal,float range,bool garden=false){
    int cell=contactBin(contactCell(p.x),contactCell(p.z));
    int last=localMarks.start[cell+1];
    float fade=(1-smooth(11,24,range))*(1-smooth(.022f,.072f,fp));
    V out=base;
    float earth=0,moss=0,rings=0,polish=0,fallen=0,shade=0;
    bool street=n.y>.72f;
    for(int a=localMarks.start[cell];a<last;a++){
        const Contact& m=localMarks.source[localMarks.ids[a]];
        if(m.kind>=YardSweep)continue;
        V q=p-m.p;
        if(q.y<-.32f||q.y>1.26f)continue;
        if(m.kind==Doorstep||m.kind==Drain){
            float u=dot(q,V(-m.out.z,0,m.out.x)),v=dot(q,m.out);
            if(v<-.17f||v>2.32f||fabsf(u)>1.36f)continue;
            if(m.kind==Drain){
                if(!street||fabsf(q.y)>.18f||v>1.46f||fabsf(u)>.7f)continue;
                float falloff=1-smooth(.32f,1.43f,v);
                float flow=fbm(5*p.x,6*p.z)-.5f;
                float span=.138f+.26f*flow+.18f*seam+.036f*v;
                float wet=falloff*(1-smooth(.012f,span+.11f,fabsf(u+.113f*v+.216f*flow)));
                shade=fmaxf(shade,.85f*wet);
                moss=fmaxf(moss,wet*seam*smooth(-.19f,.25f,flow));
                gloss=fmaxf(gloss,wet*fade);
                continue;
            }
            if(!street&&q.y<.56f&&v<(k==Marble?.428f:.227f)){
                // Boots nick the door at its foot. Kick plates are kept bright
                // in the middle, with a dark film at the ends.
                float dirt=fbm(u*5,q.y*14)-.5f;
                float scratches=noise(37*u,123*q.y)-.5f;
                float foot=1-smooth(.146f,.49f,q.y-.268f*dirt-.12f*scratches);
                if(k==Wood&&fabsf(u)<1.29f){
                    float bare=smooth(.134f,.31f,dirt+.39f*scratches)*foot;
                    V chipped=mix(base*(1-.41f*foot),V(.327f,.159f,.062f),bare);
                    return mix(base,chipped,fade);
                }
                if(k==Gilt){
                    float ends=smooth(.29f,.754f,fabsf(u)+.29f*dirt);
                    V brass=mix(base,V(.124f,.086f,.042f),.23f+.51f*ends+.28f*dirt);
                    if(fabsf(v-.023f)<.005f&&fabsf(q.y-.293f)<.05f){
                        float pin=len(V(fabsf(u)-.642f,q.y-.293f,0));
                        brass=mix(brass,V(.069f,.037f,.022f),1-smooth(.012f,.02f+fp,pin));
                        brass=mix(brass,V(.654f,.354f,.096f),1-smooth(.006f,.012f+fp,pin));
                    }
                    return mix(base,brass*(.95f+.32f*scratches),fade);
                }
                if(k==Marble&&fabsf(u)<.978f)
                    return base*(1-fade*(.19f+.19f*dirt+.14f*scratches+.23f*smooth(.4f,.86f,fabsf(u))));
                continue;
            }
            if(!street||fabsf(q.y)>.205f)continue;
            float trail=1-smooth(.28f,1.f,fabsf(u-.19f*v+.137f*noise(p.x*3,p.z*3))+.16f*noise(7*p.x,7*p.z));
            polish=fmaxf(polish,trail*(1-smooth(.68f,2.32f,v))*(1-seam));
            if(k==Marble&&fabsf(u)<.97f&&v<.425f){
                float ash=fbm(10*u,13*v)-.5f;
                float tread=noise(102*u,24*v)-.5f;
                float scuff=smooth(.073f,.38f,ash+.58f*tread+.45f*(1-trail));
                out=mix(out,V(.172f,.100f,.059f),scuff*.72f);
                shade=fmaxf(shade,.58f*(1-trail)+.136f*scuff);
            }
            continue;
        }
        if(k==Gilt||k==Wood)continue;
        bool bed=m.kind==FlowerBed,pot=m.kind==FlowerPot;
        float x=fabsf(q.x)-m.rx,z=fabsf(q.z)-m.rz;
        if(x>1.62f||z>1.62f)continue;
        float dx=fmaxf(0,x),dz=fmaxf(0,z);
        float edge=bed?sqrtf(dx*dx+dz*dz)+fminf(0,fmaxf(x,z)):sqrtf(q.x*q.x+q.z*q.z)-m.rx;
        float seed=hash(int(fl(m.p.x*8)),int(fl(m.p.z*8)));
        if(sw::active&&pot&&range<10){
            float w=sw::fade(range,fp);
            if(street&&fabsf(q.y)<.065f&&edge>-.05f&&edge<.48f*m.rx){
                float u=.288f/fmaxf(.05f,m.rx);
                V dirt=sw::enamel(sw::ring,V(1),.5f+q.x*u,.5f+q.z*u,fp*u,w);
                out=out*mix(V(1),dirt,.69f);
            }
        }
        if(pot&&(k==Brick||k==Marble)&&q.y>=0){
            float size=m.rx/.24f;
            float y=q.y/size;
            V radial=unit(V(q.x,0,q.z));
            if(garden&&street&&k==Marble&&y>.628f&&y<.632f&&edge<.134f*size){
                float r=(edge+m.rx)/size;
                float grain=noise(152*p.x,152*p.z)-.5f;
                float soil=1-smooth(.327f,.356f+fp,r+.011f*grain);
                V earth=V(.109f,.053f,.025f)*(.48f+.47f*fbm(16*p.x,16*p.z)+.38f*grain);
                if(sw::active&&range<10)earth=sw::enamel(sw::soil,earth,p.x*3,p.z*3,fp*3,.78f*sw::fade(range,fp));
                float rim=smooth(.327f,.345f,r)*(1-smooth(.347f,.362f,r));
                gloss*=1-.94f*soil*fade;
                return mix(base,mix(base*(1-.39f*rim),earth,soil),fade);
            }
            if(k==Marble&&y>=.529f&&y<.631f&&edge<.19f*size&&edge>.15f*size){
                float wear=fbm(12*p.x,12*p.z)-.5f;
                float lime=noise(134*p.x,134*p.z)-.5f;
                float rim=1-smooth(.002f,.009f+fp,fabsf(y-.56f+.01f*wear));
                V slip=mix(base*V(.849f,.737f,.623f),V(.212f,.095f,.037f),rim*.72f);
                if(!street)normal=unit(mix(normal,radial,.57f*fade));
                return mix(base,slip*(.87f+.34f*wear+.22f*lime),fade);
            }
            if(k==Brick&&!street&&y<.58f&&fabsf(edge-.26f*q.y)<.035f*size){
                V clayN=unit(mix(n,unit(radial-up(.26f)),.86f)+up(.046f*cosf(y*255)));
                normal=unit(mix(normal,clayN,fade));
                V clay=earthenware(p,q.y/size,fp,seed);
                if(sw::active&&range<10)
                    clay=sw::grain(sw::potsalt,clay,(q.x+q.z)*2.4f,-q.y*2.4f,fp*2.4f,.8f*sw::fade(range,fp));
                gloss=.036f;return mix(base,clay,fade);
            }
        }
        if(!street&&(!bed||k!=Stone||fabsf(edge)>.035f))continue;
        if(street&&fabsf(q.y)>.25f)continue;
        if(edge>1.54f||edge<-.12f)continue;
        float d=fmaxf(0,edge)+(street?0:fmaxf(q.y,0)*1.36f);
        float wash=fbm(3.4f*p.x+q.y*2,3.4f*p.z-q.y*4)-.5f;
        float grit=noise(64*p.x-36*q.y,65*p.z+55*q.y)-.5f;
        float flecks=(noise(165*p.x+130*q.y,171*p.z)-.5f)*(1-smooth(.0025f,.009f,fp));
        float damp=wash+.31f*grit+.24f*flecks;
        // Dissolved soil travels farther down joints. Overlapping deposits
        // take the strongest value, so a crowded stand does not turn black.
        float run=d-.24f*seam-.55f*wash;
        float plume=1-smooth(.13f,.71f,run-.145f*grit-.092f*flecks);
        float soil=smooth(-.13f,.205f,damp+.27f-.48f*d+.125f*seam);
        shade=fmaxf(shade,1-smooth(.008f,.138f,d+.061f*damp));
        if(pot||bed){
            earth=fmaxf(earth,plume*(.48f+.52f*soil));
            float spread=(bed?.176f:.047f)+.098f*seed+.267f*seam+.43f*damp+.168f*grit+.19f*flecks;
            float green=(1-smooth(spread-.063f,spread+.052f+2*fp,d))*smooth(-.25f,.17f,damp+.26f*seam);
            moss=fmaxf(moss,green);
            fallen=fmaxf(fallen,1-smooth(.27f,1.31f,run));
        }
        if(street&&!bed){
            float band=1-smooth(.008f,.039f+fp,fabsf(edge-.061f-.026f*wash));
            // A pot put back a hand's breadth away leaves part of its old mark.
            float t=seed*6.283185f;
            float ox=q.x-.223f*cosf(t),oz=q.z-.223f*sinf(t);
            float old=1-smooth(.004f,.033f+fp,fabsf(sqrtf(ox*ox+oz*oz)-m.rx-.019f*grit));
            rings=fmaxf(rings,(band+(pot?1.04f*old:0))*smooth(-.27f,.03f,damp));
        }
    }
    if(earth+moss+rings+shade+polish+fallen<=0)return base;
    float grit=noise(p.x*97+p.y*71,p.z*96-p.y*59);
    float stain=sat(earth*.79f+.91f*rings);
    out=mix(out,V(.145f,.063f,.028f)*(.63f+.56f*grit),stain);
    out=out*(1-.42f*sat(rings));
    V green=mix(V(.047f,.082f,.016f),V(.229f,.272f,.064f),grit*grit);
    out=mix(out,green,moss*.93f);
    out=out*(1-.46f*shade);
    out=mix(out,out*1.26f+V(.048f,.032f,.014f),polish*.83f);
    if(street)out=litter(out,p,fallen,fp);
    gloss+=fade*(.33f*polish-gloss*(.83f*moss+.13f*earth));
    return mix(base,out,fade);
}
