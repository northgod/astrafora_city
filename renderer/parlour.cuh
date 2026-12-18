#pragma once
// Primary rays into a fitted room and rays out to the actual street meet on
// one threshold. Neither pass calls pixel() recursively.
struct DoorMotion {int lot;float sine,cosine;int fitted;};
__constant__ DoorMotion cafeDoor;
namespace parlour {
D V point(const Upkeep& h,V eye){
    V p=localHouse(h,eye);
    return V(p.x*(10/h.width),p.y,.265f-p.z);
}
D V ray(const Upkeep& h,V d){
    return V(dot(V(-h.f.z,0,h.f.x),d)*(10/h.width),d.y,-dot(h.f,d));
}
D Tri frame(int id){
    return {V(0,1.66f,2.8f),side(),V(10,3.32f,5.6f),
            Paint(V(.1f,1/3.32f,1/5.6f),Panel+RoomFirst+id)};
}
D V unturn(V p){return V(cafeDoor.cosine*p.x+cafeDoor.sine*p.z,p.y,
                         cafeDoor.cosine*p.z-cafeDoor.sine*p.x);}
D V turn(V p){return V(cafeDoor.cosine*p.x-cafeDoor.sine*p.z,p.y,
                       cafeDoor.cosine*p.z+cafeDoor.sine*p.x);}
D float sq(float v){return v*v;}
D float litShop(){
    auto& sky=nocturne::clockFace.sky;
    if(sky.enabled!=2)return 1.f;
    return .018f+.982f*smooth(4.93f,5.21f,sky.hour)*(1-smooth(18.4f,19.13f,sky.hour));
}
// A nearest hit in the room or the moving leaf. A miss sees real exterior geometry.
__device__ __noinline__ bool shade(const Geo& g,const Film& f,V o,V r,V& col){
    float t=48;
    const Tri suite=frame(ParlourRoom);
    unsigned id=ornament(suite,o,r,t,g,t,false);
    V pivot(-3.97f,0,0);
    bool leaf=false;
    if(fminf(o.x,o.x+r.x*t)<-2.28f&&fminf(o.z,o.z+r.z*t)<1.61f){
        unsigned hit=ornament(frame(HingeRoom),unturn(o-pivot),unturn(r),t,g,t,false);
        if(hit){leaf=true;id=hit;}
    }
    if(!id)return false;
    Tri face=catalog[RoomFirst+(leaf?HingeRoom:ParlourRoom)].tri[id-1];
    V size(10,3.32f,5.6f),n=unit(cross(face.e*size,face.f*size)),q=o+r*t;
    if(leaf)n=turn(n);
    if(dot(r,n)>0)n=-n;
    int k=face.mat.mode;
    V base=face.mat.albedo*face.mat.albedo;
    float on=litShop(),day=1-evening(f.dusk);
    const auto& clock=nocturne::clockFace.sky;
    if(clock.enabled)day=sat(.23f*day+1.12f*clock.beam);
    V gold(1.28f,.734f,.336f);
    V cool=mix(V(.52f,.66f,.94f),V(1.22f,.797f,.559f),smooth(.57f,.8f,f.dusk));
    float front=sat(.31f+.54f*n.y-.65f*n.z)*expf(-.57f*fmaxf(0,q.z));
    float crease=smooth(0,.38f,fminf(4.96f-fabsf(q.x),5.42f-q.z));
    float floor=smooth(.135f,.78f,q.y);
    V diffuse=(V(.044f,.049f,.095f)+V(.16f,.115f,.094f)*on+
        cool*((.25f+1.42f*front)*day))*(.76f+.24f*floor)*(.58f+.42f*crease);
    // Cool light through the sash, and a narrow warm trapezoid at the door.
    V beam=unit(V(.42f,.66f,-1));
    float sky=sat(dot(n,beam));
    if(sky>0&&q.z>.16f&&day>.003f){
        V a=q+beam*(q.z/-beam.z);
        float dx=a.x-(fl(a.x/2.5f)+.5f)*2.5f;
        float aa=.024f+.028f*q.z;
        float edge=fminf(1.038f-fabsf(dx),.995f-fabsf(a.y-1.58f));
        float stripe=a.x>-2.5f?smooth(-aa,aa,edge)*(.35f+.65f*paneGrid(dx/2.075f,(a.y-1.58f)/1.99f,aa*.41f)):0;
        float door=smooth(-aa,aa,fminf(.69f-fabsf(a.x+3.28f),1.19f-fabsf(a.y-1.335f)))*cafeDoor.sine;
        float light=sky*(stripe+door);
        if(light>.002f){
            float range=q.z/(-beam.z)-.154f;
            if(range>0&&ornament(suite,q+n*.004f,beam,range,g,range,true))light*=.19f;
            diffuse+=V(2.66f,1.73f,.817f)*(light*day);
        }
    }
    // Short deterministic visibility samples anchor crockery to linen and
    // keep shelf recesses cool. Limit the cost to fitted-room primary hits.
    float shade=0;
    if(k!=Bulb&&k!=Wick){
        V b=tangent(n),u=cross(b,n);
        for(int j=0;j<5;j++){
            V w=j==4?n:unit(n*.63f+(j<2?b:u)*(j%2?1.f:-1.f));
            float l=.49f;
            if(ornament(suite,q+n*.002f,w,l,g,l,false))shade+=.191f*(1-smooth(.012f,.49f,l));
        }
    }
    float facing=sat(-dot(n,unit(r))),glint=0;
    float metal=k==Gilt||k==Metal?1.f:k==Marble?.56f:k==Wood?.14f:.026f;
    V sparkle;
    for(int j=0;j<7;j++){
        V lamp=j<4?V((j-1.5f)*2.42f-.19f,2.237f,3.618f):
            V((j-5)*2.45f+1.54f,2.099f,1.655f);
        V delta=lamp-q;
        float d2=dot(delta,delta),lenD=sqrtf(d2+.00001f);
        V l=delta/lenD;
        float incidence=sat(dot(n,l)),shadow=1;
        if(d2<3.4f&&incidence>.07f&&k!=Bulb&&on>.12f){
            float edge=lenD-.119f;
            if(ornament(suite,q+n*.003f,l,edge,g,edge,true))shadow=.24f;
        }
        float fall=1/(.48f+d2*1.46f);
        glint+=fall*(.029f+.81f*incidence*shadow);
        if(metal>.04f&&incidence>.014f)
            sparkle+=gold*(powf(sat(dot(n,unit(l-unit(r)))),k==Wood?32.f:62.f)*metal*shadow*fall*1.9f);
        V w=lamp+up(.166f)-o;
        float a=dot(w,r)/dot(r,r);
        if(a>0&&a<t+.147f){
            V gap=w-r*a;
            sparkle+=V(.28f,.096f,.02f)*expf(-dot(gap,gap)*10.4f);
        }
    }
    diffuse+=gold*(on*glint);
    float cavity=1-.87f*sat(shade);
    diffuse=diffuse*V(cavity,cavity,cavity*.84f+.16f);
    if(q.z>4.67f)diffuse=diffuse*mix(V(1),V(.54f,.61f,.8f),smooth(4.67f,5.33f,q.z));
    if(k==Gilt)base=base*.65f;
    if(sw::active&&t<6&&q.y>.968f&&q.y<1.22f&&(k==Tea||k==Marble)){
        bool atCounter=q.z>3.45f;
        int j=q.x<0?0:q.x<2.49f?1:2;
        float cx=j==0?-1.21f:j==1?1.25f:3.68f;
        float side=q.x<cx?-1.f:1.f;
        V c=atCounter?V(q.x< -1.5f?-1.925f:-1.09f,1.074f,3.73f):V(cx+.453f*side,.974f,j==1?1.675f+.052f*side:1.855f+.052f*side);
        float scale=atCounter?.88f:1.f;
        V local=(q-c)/scale;
        float fp=t/(f.h*scale*fmaxf(.2f,fabsf(dot(r,n))))*len(f.vertical);
        if(k==Tea)base=sw::enamel(sw::coffee,base,.5f+local.x*5,.5f+local.z*5,5*fp,.86f);
        else if(local.y>.048f&&local.y<.126f&&fabsf(local.x)<.065f&&fabsf(local.z)<.11f&&fabsf(n.z)>.68f){
            float u=local.x*(local.z>0?1:-1)*3.42f+.25f+(j==1?.5f:0);
            float v=(.09f-local.y)*4.75f+.25f+(side>0?.5f:0);
            float4 art=sw::fetch(sw::cats,u,v,fp*4.75f);
            V dye=hi(V(0),sw::rgbAt(art)-V(.48f,.455f,.38f))*1.96f;
            base=mix(base,lo(dye*dye,V(1)),art.w*smooth(.007f,.0014f,fp));
        }
    }
    if(k==Tea){
        V mirror=reflected(unit(r),n);
        sparkle+=V(.49f,.31f,.134f)*smooth(.4f,.77f,-mirror.z)*(.6f+.37f*sinf(q.x*32+q.z*8));
    }
    if(k==Wood){
        V s=leaf?unturn(q-pivot):q;
        float h=fabsf(n.y)>.64f?s.z:leaf?s.x:s.y;
        float m=fabsf(n.x)>.6f?s.z:s.x;
        float line=h+.044f*noise(m*.85f,h*3)+.009f*sinf(m*3+h*9);
        float grain=noise(m*1.7f,line*72)+.5f*noise(m*3.2f,line*188);
        base=base*(.774f+.233f*grain);
        if(leaf){
            float chips=noise(s.x*49,s.y*33);
            float wear=(1-smooth(.15f,.57f,s.y))*(1-smooth(.25f,.65f,chips));
            float touch=expf(-15*(sq(s.x-1.19f)+sq(s.y-1.142f)));
            base=mix(base*(.68f+.28f*noise(s.x*23,s.y*4)),V(.217f,.083f,.037f),sat(wear+.47f*touch));
            if(s.z<.02f)diffuse+=V(.61f,.71f,.84f)*day*(.44f+.56f*sat(-n.z));
        }
        if(q.y<.145f){
            float plank=q.x*4.75f;
            float joint=fminf(grid(plank)*.211f,grid(.58f*q.z+.34f*fl(plank))*1.72f);
            float patina=expf(-sq(q.x+3.323f)*1.84f-.25f*q.z);
            base=base*(.8f+.38f*noise(fl(plank),2))*(.49f+.51f*smooth(.001f,.008f,joint));
            base+=V(.045f,.031f,.016f)*patina;
        }
    }else if(k==Fabric){
        base=base*(.85f+.14f*noise(q.x*43,q.z*69)+.076f*sinf(q.z*231+q.y*155));
        if(q.y<.165f)base=base*(.72f+.28f*smooth(.025f,.094f,grid(q.z*5.6f)));
    }else if(k==Wall)base=base*(.87f+.27f*noise(q.x*4+q.z*3.6f,q.y*3.6f));
    if(q.y<.167f){
        for(int i=0;i<3;i++){
            float dx=q.x-(i*2.445f-1.21f),dz=q.z-(i==1?1.675f:1.855f);
            float feet=sq(fabsf(dx)-.63f)+sq(fabsf(dz)-.33f);
            base=base*(1-.55f*expf(-83*feet)-.37f*expf(-sq(dx*.93f)-sq(dz*1.67f)));
        }
    }
    if(k==Fabric&&q.y>.959f&&q.y<.995f&&n.y>.99f){
        float bay=fl(q.x/2.46f)+1.f;
        float dx=q.x-(bay*2.445f-1.21f),dz=q.z-(bay==1?1.675f:1.855f);
        float dish=sq(fabsf(dx)-.453f)+sq(dz-copysignf(.052f,dx));
        base=base*(1-.68f*expf(-dish*38)-.52f*expf(-72*(sq(dx)+sq(dz-.07f))));
    }
    if(q.y>1.052f&&q.y<1.081f&&n.y>.98f&&q.z>3.32f&&q.z<4.264f){
        float stain=sq(q.x+1.49f)+sq(q.z-3.75f);
        float saucer=sq(fabsf(q.x+1.51f)-.417f)+sq(q.z-3.73f);
        base=base*(1-.76f*expf(-12*stain)-.68f*expf(-39*saucer));
    }
    col=base*diffuse+sparkle*on*(1-.57f*shade);
    col+=cool*(metal*.56f*sq(1-facing)*(.11f+day*front));
    // Use the moving hinge frame for both sides. The real knob is an
    // ellipsoid, protruding 93 mm from the recessed wooden escutcheon.
    if(leaf&&market::enabled&&f.finish&&f.upkeep&&f.weathered&&t<13){
        V s=unturn(q-pivot);
        float fp=t*len(f.vertical)/(f.h*sqrtf(fmaxf(.086f,facing)));
        float amount=market::weight(t,fp);
        float hand=len(V(s.x-1.197f,s.y-1.137f,0));
        float reach=1-smooth(.096f,.252f,hand);
        float zSign=s.z>.059f?1.f:-1.f;
        float dust=market::mask(loom::MarketSalt,.72f*s.x+.17f,-s.y*2.23f,fp*2.23f);
        V local=col;
        if(k==Wood){
            float oak=market::mask(loom::MarketOak,2.28f*s.x,-1.13f*s.y,fp*2.28f);
            float rub=market::mask(loom::MarketScuff,(s.x-1.197f)*1.65f+.5f,
                                    .52f+(1.137f-s.y)*1.58f,fp*1.65f);
            float kick=market::mask(loom::MarketScuff,1.017f-.71f*s.x,.96f-1.37f*s.y,fp*1.37f);
            float hair=smooth(.501f,.57f,oak);
            float nick=sat((.49f*hair+2.9f*rub)*reach+kick*2.59f+.11f*hair);
            local=col*market::clamped(1+(oak-.493f)*4.92f,.51f,1.51f);
            local=mix(local,V(.451f,.242f,.085f)*(.52f+.58f*day+glint*.39f),nick*.86f);
            local=local*(1-.33f*smooth(.24f,.64f,dust)*reach);
        }
        if(k==Gilt&&hand<.193f){
            V a=s-V(1.197f,1.137f,.059f+zSign*.15f);
            V sphere(a.x/.081f,a.y/.079f,a.z/.091f);
            if(fabsf(dot(sphere,sphere)-1)<.082f&&hand<.084f){
                V norm=turn(unit(V(a.x/.006561f,a.y/.006241f,a.z/.008281f)));
                if(dot(norm,r)>0)norm=-norm;
                V ray=reflected(unit(r),norm);
                float sky=smooth(-.085f,.28f,ray.y);
                float cut=smooth(-.49f,-.18f,ray.y)*(1-smooth(-.17f,-.067f,ray.y));
                float pane=powf(sat(dot(norm,unit(V(-.47f,.69f,-.71f)-unit(r)))),52.f);
                float lower=powf(sat(dot(norm,unit(V(.7f,-.29f,-.64f)-unit(r)))),19.f);
                float age=smooth(.28f,.56f,dust)*(.41f-.3f*norm.y);
                local=mix(V(.29f,.107f,.018f),V(.89f,.563f,.19f),sky)*(.33f+.82f*day+.19f*on);
                local=local*(1-.63f*cut-.34f*age)+sparkle*.54f;
                local+=V(1.7f,1.34f,.816f)*(pane*(.14f+day)+lower*.19f);
                local+=gold*(.42f*sq(1-sat(-dot(norm,unit(r))))*(.21f+.79f*day));
            }else local=mix(col,V(.067f,.069f,.025f),smooth(.29f,.58f,dust)*.72f);
        }
        col=mix(col,local,amount);
    }
    if(k==Bulb)col=base*V(1.35f,.86f,.42f)*(.163f+4.1f*on);
    if(k==Wick)col=base*(.004f+on*(4.4f+.379f*sinf(9*f.time+q.x)));
    // A wisp above the window cup, integrated only up to the visible hit.
    if(on>.2f&&o.z>1.81f&&r.z<-.12f){
        float s=(1.803f-o.z)/r.z;
        V p=o+r*s;
        float h=p.y-1.096f;
        if(s>0&&s<t&&h>0&&h<.36f){
            float u=p.x+1.663f+.023f*sinf(h*22-f.time*2.7f)+.034f*sinf(h*11+f.time*1.9f);
            col+=V(.246f,.213f,.173f)*((1-smooth(0,.031f+h*.13f,fabsf(u)))*smooth(0,.062f,h)*(1-smooth(.05f,.36f,h)));
        }
    }
    return true;
}
__device__ __noinline__ bool inside(const Geo& g,const Film& f,V& origin,V d,V& result,float& glass){
    const auto& h=houseData[cafeDoor.lot];
    V o=point(h,origin);
    if(o.z<0||o.z>5.4f||o.y<.144f||o.y>3.252f||fabsf(o.x)>4.935f)return false;
    V r=ray(h,d);
    if(shade(g,f,o,r,result))return true;
    // Start the second segment just beyond the opaque, static street facade.
    if(r.z<-.0001f){
        float exit=-o.z/r.z;
        V a=o+exit*r;
        if(a.x>-2.46f){
            float x=a.x-(fl(a.x/2.5f)+.5f)*2.5f;
            float edge=fminf(1.0375f-fabsf(x),.995f-fabsf(a.y-1.58f));
            glass=.04f+.13f*(1-smooth(0,.13f,edge))+.12f*sq(1-dot(d,h.f));
        }
        origin+=d*(exit+(glass>0?.018f:.21f)/(-r.z));
        return false;
    }
    result=V(.087f,.049f,.031f);
    return true;
}
} // namespace parlour
