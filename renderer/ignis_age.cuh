#pragma once
// Lodge wood, masonry and bronze. Lengths below are in metres.
// No new texture slots, per-triangle data or draw calls.
__device__ int lodgeZone(V p);
namespace ignisAge {
struct Face {
    float u,v,length,width,seed;
};
// Mesh::quad uses (a,b,c), (a,c,d). Reconstruct the two edges from the
// common diagonal. Both triangles must agree even on a square panel.
__device__ __forceinline__ Face frame(const Tri& t,V pos){
    V a=t.e,b=t.f;
    if(dot(a,a)>dot(b,b))a=a-b;
    else b=b-a;
    float aa=dot(a,a),bb=dot(b,b);
    if(fminf(aa,bb)<.0004f||fabsf(dot(a,b))>.005f*sqrtf(aa*bb))return {};
    bool swap=aa<bb;
    if(fabsf(aa-bb)<.001f*fmaxf(aa,bb))
        swap=fabsf(a.y)+.35f*fabsf(a.x)<fabsf(b.y)+.35f*fabsf(b.x);
    float l=sqrtf(swap?bb:aa),w=sqrtf(swap?aa:bb);
    V q=pos-t.a,origin=lodgePoint(t.a);
    float seed=hash(int(roundf(origin.x*40))+31*int(roundf(origin.y*40)),int(roundf(origin.z*40)));
    return {dot(q,swap?b:a)/l,dot(q,swap?a:b)/w,l,w,seed};
}
// A band of finite width convolved with a pixel footprint. Thin grooves
// get fainter rather than growing wider or shimmering as the eye retreats.
__device__ __forceinline__ float band(float d,float radius,float px){
    float x=fabsf(d);
    return sat(.5f+.5f*(radius-x)/px)-sat(.5f-.5f*(radius+x)/px);
}
__device__ __forceinline__ float oval(float x,float y){
    return sat(1.f-x*x-y*y);
}
__device__ __forceinline__ float ring(float x,float y,float r,float px){
    float dist=sqrtf(x*x+y*y);
    return band(dist-r,.0023f,px+.0013f)*(.46f+.54f*smooth(-.04f,.015f,y+.34f*x))
        +.23f*band(dist-r-.004f,.006f,px+.004f);
}
// Small broken cuts at varied angles. Each cell holds one cut whose
// endpoints taper to zero inside the cell. The same seed survives a reframe.
__device__ __forceinline__ float nicks(float x,float y,float px,float variation){
    x=x*4.4f+.74f*variation;y=y*13.f-variation;
    x+=hash(int(fl(y)),47);
    float key=hash(int(fl(x)),int(fl(y)));
    float u=fract(x)-.5f,v=fract(y)-.5f;
    float cap=sat(1-fabsf(u)*(2.21f+key*3.13f));
    float cut=(v+.35f*u-.88f*key*u-.51f*(key-.5f))*.077f;
    return cap*band(cut,(.0009f+.0029f*key)*cap,px)*smooth(.27f,.76f,key);
}
// A pegged oak butterfly let into a single working post. Its ends bridge
// the split. The cutter has left a thin dark seam and two recessed heads.
__device__ __forceinline__ V butterfly(V colour,float x,float y,float px){
    float v=y+.079f*x, u=x-.079f*y;
    float r=fmaxf(fabsf(u)-.097f,fabsf(v)-.022f-.225f*fabsf(u))+.0016f*(noise(u*127,v*134)-.5f);
    float head=sqrtf((fabsf(u)-.068f)*(fabsf(u)-.068f)+v*v);
    float grain=noise(u*8.f,v*148.f);
    V inlay=V(.64f,.362f,.171f)*(.79f+.39f*grain);
    inlay=inlay*(1-.39f*smooth(.009f+px,.006f-px,head)+.14f*band(head-.009f,.0012f,px));
    return mix(colour,inlay,smooth(px,-px,r))*(1-.54f*band(r,.00165f,px)+.31f*band(r+.003f,.00133f,px));
}
__device__ __noinline__ V desk(V p,V c,float px){
    bool red=p.z>44.8f;
    // The two desks face different walls. The chair is towards negative v.
    V q=p-loom::writing::centre(red),t=p-loom::writing::candle(red),pot=p-loom::writing::flowers(red);
    float u=red?-q.z:q.x,v=red?q.x:q.z;
    float dx=red?-t.z:t.x,dy=red?t.x:t.z;
    float wick=ring(dx+.019f,dy-.011f,.084f,px);
    c=c*(1-.26f*wick-.27f*ring(pot.x+.039f,pot.z+.018f,.072f,px));
    float polish=oval(u*2.21f,(v+.277f)*6.72f);
    c=mix(c,V(.857f,.573f,.327f),.29f*polish);
    // Candle moved several times. Two solidified drops on the cool side.
    float wax=oval((dx+.084f)*46,(dy+.052f)*63)+oval((dx+.112f)*119,(dy+.074f)*125);
    c=mix(c,V(.886f,.722f,.453f),.72f*sat(wax));
    if(red){
        // Fine parallel rubs from sliding a heavy clasped book off the edge.
        float rub=band(v+.113f-.25f*u,.0014f,px)+band(v+.167f-.25f*u,.0018f,px);
        c=mix(c,V(.922f,.704f,.442f),.53f*rub*oval((u+.217f)*3.7f,(v+.174f)*7.4f));
    }else{
        // An old pen blot beside Alvina's green writing pad, not on the page.
        float x=u-.289f,y=v+.097f;
        float stain=oval(x*25,y*36)+.85f*oval((x-.025f)*39,(y+.016f)*62);
        stain+=oval((x+.034f)*130,(y-.042f)*109)+oval((x+.046f)*187,(y-.052f)*216);
        float ink=smooth(.03f,.54f,sat(stain)+.30f*(noise(x*241,y*246)-.5f)*sat(stain*8));
        c=mix(c,V(.14f,.093f,.146f),.69f*ink);
        c=c*(1-.27f*ring(u-.297f,v-.096f,.041f,px));
    }
    return c;
}
__device__ __noinline__ V timber(V p,V n,V c,int room,Face f,float px){
    if(f.length<.11f)return c;
    float end=fminf(f.u,f.length-f.u),edge=fminf(f.v,f.width-f.v);
    float u=f.u+7.73f*f.seed,v=f.v+2.16f*f.seed;
    float h=p.y-(room==2?24.4f:room==3?20.8f+loom::waterworks::stairRise(p.z):
                 room==12?loom::waterworks::floorAtHeight(p.y):20.8f);
    float broad=noise(u*1.81f,v*5.1f),grain=noise(u*8.3f,v*111.f);
    float fine=smooth(.014f,.002f,px);
    float worn=smooth(1.57f,.99f,h)*smooth(.12f,.69f,h);
    float rail=room==3&&p.z>19.88f&&p.z<loom::waterworks::landing+.16f&&fabsf(fabsf(p.x-55)-1.17f)<.11f?
        smooth(.18f,.04f,fabsf(p.y-21.747f-loom::waterworks::stairRise(p.z))):0;
    worn=fmaxf(worn,rail);
    // Open grain, a dark line behind the moulding and rounded edges where
    // hands, books or the ends of trays keep knocking off the old varnish.
    float oak=smooth(.075f,.23f,f.width);
    float grime=smooth(.083f+.037f*oak,.002f,end)*(.11f+.08f*broad);
    float nick=noise(u*15,v*43);
    float rim=smooth((.008f+.018f*worn)*(.39f+1.36f*nick)+px,.0001f-px,edge);
    float oil=smooth(.46f,.92f,broad*.64f+.36f*grain);
    float rub=(.12f+.37f*worn)*rim*smooth(.042f,.011f,px)+.15f*rail+.078f*worn*oil;
    float scratch=fine*nicks(u,v,px,f.seed)*(.18f+.32f*worn);
    c=c*(.943f+.14f*(broad-.21f)+.125f*fine*(grain-.5f)-grime);
    c=mix(c,V(.862f,.571f,.313f),sat(rub+scratch));
    // Small knots in structural timbers. Broken growth rings follow an
    // elongated darker centre. Never stamp knots on tiny mouldings or books.
    if(f.length>2.3f&&f.width>.142f&&f.width<.86f){
        float slot=f.u*.511f+f.seed;
        float seed=hash(int(fl(slot)),int(f.seed*1301));
        float du=fract(slot)-.28f-.44f*seed;
        float dv=f.v-f.width*(.27f+.46f*fract(seed*9.66f))+.064f*du;
        float r=sqrtf(du*du*.37f+dv*dv)*(.84f+.33f*seed);
        if(r<.111f&&seed>.28f){
            float k=r+.0058f*(nick-.5f)+.006f*(grain-.5f)*fine;
            float heart=smooth(.023f,.01f,k);
            float rings=band(k-.029f,.0026f,px)+.64f*band(k-.041f,.002f,px)+.27f*band(k-.053f,.0023f,px);
            c=c*(1-.46f*heart-.24f*rings+.13f*band(k-.023f,.005f,px)-.09f*smooth(.11f,.036f,r));
        }
    }
    if(f.width>.114f&&f.length>1.43f&&f.length>2.55f*f.width){
        // Hairline checks open from the ends of timbers and turn with the grain.
        float bias=.25f+.48f*f.seed;
        float t=f.v-f.width*bias+.013f*(noise(f.u*5.6f,f.seed*9)-.5f)+.003f*(nick-.5f);
        float amount=smooth(.26f+.67f*f.seed,0.f,end);
        float crack=band(t,.0033f*amount,px)*amount;
        float light=band(t+.003f,.0018f*amount,px)*amount;
        c=c*(1-.58f*crack+.22f*light);
        if(f.width>.18f&&f.width<.84f&&f.length>1.72f&&end<.26f){
            float ex=end-.119f,ey=fminf(f.v,f.width-f.v)-.061f;
            float r=sqrtf(ex*ex+ey*ey);
            c=c*(1-.35f*smooth(.019f+px,.014f-px,r)-.32f*band(r-.018f,.0027f,px)+.17f*band(r-.022f,.002f,px));
        }
    }
    if(h<.46f)c=c*mix(V(1),V(.71f,.637f,.567f),smooth(.087f+.216f*broad,.012f,h));
    if(room==4&&p.x< -3.42f&&p.x> -4.72f&&p.z>15.26f&&p.z<20.74f&&fabsf(p.y-22.0045f)<.012f){
        float pen=ring(p.x+4.202f,p.z-16.959f,.09f,px);
        float key=oval((p.x+3.628f)*5.2f,(p.z-17.43f)*3.01f);
        float scuff=smooth(.067f,.002f,p.z-15.27f)*.14f;
        c=mix(c,V(.87f,.595f,.329f),.34f*key+.32f*key*nicks(p.x,p.z,px,.24f)+scuff);
        c=mix(c,V(.103f,.067f,.113f),.56f*pen);
    }
    if(room==1){
        // The lanterns sit on projecting arms below the feet of the braces.
        if(h>3.82f&&h<6.48f&&fabsf(p.x-31)>7.6f){
            float offset=p.z+22.f;
            float axis=offset-loom::dining::bayStep*roundf(offset/loom::dining::bayStep);
            float soot=smooth(3.82f,4.43f,h)*smooth(6.48f,4.69f,h)*smooth(.51f,.115f,fabsf(axis)+.22f*(broad-.5f));
            c=c*(1-.47f*soot*(.65f+.48f*nick+.24f*grain));
        }
        // Face of the pillar beside the transverse aisle. The split extends
        // above the repaired area, but not into the stone foot.
        if(fabsf(p.x-22.5505f)<.001f&&fabsf(p.z+5.f)<.353f){
            float x=p.z+5.046f,y=h-1.467f;
            float check=x+.036f*y-.034f*(noise(4.5f*y,11)-.5f)-.009f*(nick-.5f)-.0036f*(noise(93*y,7)-.5f);
            float taper=smooth(.74f,.03f,fabsf(y))*(.62f+.49f*noise(y*24,9));
            float branch=check-.185f*(y-.117f)+.005f*(noise(31.f*y,13)-.5f);
            c=c*(1-.71f*band(check,.005f*taper,px)*taper+.27f*band(check-.004f*taper,.0017f,px)*taper
                 -.56f*band(branch,.0018f,px)*smooth(.46f,.14f,y)*smooth(.105f,.129f,y));
            c=butterfly(c,x,y,px);
        }
        if(fabsf(p.y-loom::dining::trestleTop)<.001f&&n.y>.9f){
            // Reduce wear under the place settings. Leave the incised star legible.
            c=c*(1-.08f*smooth(.054f,.006f,end));
        }
    }else if(room==2){
        if(n.y>.96f&&fabsf(p.y-loom::writing::top)<.0006f)c=desk(p,c,px);
        // Below each brass pull the fingers have lifted the finish.
        // The top and bottom drawers see less traffic than the middle two.
        float front=(p.z>44.8f?46.6f:43.f)-.951f;
        if(fabsf(p.z-front)<.001f&&fabsf(p.x-58.07f)<.58f){
            float drawer=roundf((h-.236f)/.476f);
            float x=p.x-58.07f,y=h-.236f-drawer*.476f;
            float press=oval((x+.012f)*9.f,(y+.014f)*12.f);
            float touch=oval((x-.013f)*11.f,(y+.039f)*19.f)*(.72f+.38f*grain);
            float use=drawer==1||drawer==2?1.f:.48f;
            c=mix(c*(1-.23f*press*use),V(.906f,.594f,.324f),use*touch*(.53f+.31f*nick));
        }
    }else if(room==6){
        // Ends of the practice wands graze the wainscot above the stand.
        // Pressure is strongest near the seven sockets and at hand height.
        float a=fabsf(p.x+31),z=p.z+2.5f;
        float railZ=z-5.5f*roundf(z/5.5f);
        if(a>7.65f&&fabsf(railZ)<.95f&&h<2.05f&&(p.x>-31||p.z>-10)){
            float index=roundf(railZ/.27f),socket=railZ-.27f*index;
            float grip=smooth(.032f,.011f,fabsf(socket))*smooth(.26f,.056f,fabsf(h-.61f));
            if(f.width<.085f)c=mix(c,V(.893f,.621f,.377f),.45f*grip);
            float key=hash(int(index),int(roundf(z/5.5f)));
            float hit=smooth(.102f,.016f,fabsf(socket+.042f*(nick-.5f)));
            float scuff=smooth(.32f,.017f,fabsf(h-1.275f))+.71f*smooth(.23f,.016f,fabsf(h-.277f));
            c=mix(c,V(.824f,.556f,.316f),hit*scuff*(.167f+.37f*oil+.12f*key));
            float across=a-(p.x<-31?8.022f:8.015f);
            bool shelf=fabsf(p.y-22.171f)<.001f||fabsf(p.y-21.104f)<.001f;
            if(shelf&&fabsf(across)<.185f&&n.y>.96f){
                // Limit grooves to the two supports, not the window ledge
                // behind them. Wands tip forward as they leave the stand.
                float y=socket+(.28f-.63f*key)*across+.005f*(nick-.5f);
                float scar=band(y-.041f,.0023f,px)+.73f*band(y+.034f,.0017f,px);
                float reach=smooth(.125f+.05f*key,-.034f,across);
                float groove=smooth(.048f,.008f,fabsf(y)+.021f*(grain-.5f));
                c=c*(1-.43f*groove*reach);
                c=mix(c,V(.89f,.646f,.412f),scar*(.23f+.49f*nick)*reach);
            }
            float cuts=nicks(p.z*1.2f+p.y*.87f,p.y+.29f*p.z,px,2.11f);
            c=mix(c,V(.922f,.667f,.37f),fine*.66f*cuts*scuff);
        }
        if(n.y>.97f&&fabsf(p.y-21.678f)<.001f)
            c=c*(1-.33f*ring(p.x+22.932f,p.z-.269f,.094f,px));
    }
    return c;
}
// Bronze guards only. These are shaded in linear colour after the metal
// response, so their worn lip catches light without tinting the wooden rods.
__device__ __noinline__ V rackGuard(V p,V c,float fp){
    if((p.x<-31&&p.z<-10)||p.z<-14.62f||p.z>9.62f)return c;
    float x=fabsf(p.x-(p.x<-31?-38.82f:-23.187f));
    float y=p.y-(p.y<21.5f?21.037f:22.104f);
    if(x>.027f||fabsf(y)>.036f)return c;
    float z=p.z+2.5f;
    z-=5.5f*roundf(z/5.5f);
    if(fabsf(z)>1.115f)return c;
    float fleck=noise(z*66.f,136.f*y+21.f*x);
    float socket=smooth(.095f,.025f,fabsf(z-.27f*roundf(z/.27f))+.037f*(fleck-.5f))*smooth(.99f,.84f,fabsf(z));
    float lip=smooth(.016f,.035f,y+.011f*(fleck-.5f));
    float s=nicks(z,y+.16f*z,.53f*fp,3.71f);
    return mix(c,c*(.82f+.23f*fleck)+V(.366f,.174f,.043f)*(.6f*s+lip*(.26f+socket*.79f)+.14f*socket),smooth(.016f,.005f,fp));
}
// Keep runs of boards consistent across the whole floor, including the
// threshold. Only the path through the room and the chair legs polish it.
__device__ __noinline__ V floorboards(V p,V c,int room,float px){
    float u=room==2?p.x:p.z,v=room==2?p.z:p.x;
    int i=int(fl(v/.204f));
    float a=fract(v/.204f)*.204f,b=fract((u+hash(i,22)*2.4f)/2.391f)*2.391f;
    float joint=fminf(fminf(a,.204f-a),fminf(b,2.391f-b));
    float path=room==2?oval((p.z-(p.z>44.8f?46.4f:42.96f))*.89f,(p.x-58.7f)*.35f):smooth(1.18f,.43f,fabsf(p.x-55.f));
    float patch=noise(u*3.f,v*8.f);
    c=c*(.865f+.18f*hash(i,61)+path*(.14f+.09f*patch)-.56f*band(joint,.0026f,px)+.152f*band(joint-.006f,.002f,px));
    if(room==2&&p.z<44.8f)c=mix(c,V(.879f,.607f,.317f),band(fabsf(p.x-59.24f)-.19f,.0041f,px)*oval(0,(p.z-43.72f)*2.4f)*(.16f+.42f*patch));
    return c;
}
__device__ __noinline__ V mineral(V p,V n,int room,V c,float px){
    float h=p.y-(room==2?24.4f:room==3?20.8f+loom::waterworks::stairRise(p.z):20.8f);
    bool top=fabsf(n.y)>.74f;
    if(top&&h>.04f)return c;
    float x=top||fabsf(n.z)>.71f?p.x:p.z,y=top?p.z:h;
    float blot=noise(1.6f*x,2.93f*y)*.55f+noise(x*6.7f,y*6.9f)*.3f+noise(x*22,y*16)*.15f;
    float speck=noise(x*59.f,y*73.f),dark=0.f,smoke=0.f;
    if(top){
        float wall=room==1?fabsf(fabsf(p.x-31)-8.43f):room==6?fabsf(fabsf(p.x+31)-8.46f):100.f;
        dark=.19f*smooth(.41f,.026f,wall+.24f*(blot-.5f));
        if(room==6){
            float z=p.z+2.5f;
            float rack=smooth(1.61f,.72f,fabsf(z-5.5f*roundf(z/5.5f)));
            float lane=smooth(.79f,.21f,fabsf(fabsf(p.x+31)-7.49f));
            dark+=lane*rack*(.23f*blot+.2f*nicks(x*1.33f,y+.35f*x,px,1.8f));
        }
    }else{
        // Water collecting just above the skirting, smoke above the candles
        // and blackening confined to the mouth of the kitchen and hall hearths.
        float rail=room==1&&p.x<22.48f?2.55f:room==2&&p.x<61.8f?.91f:room==6?1.26f:0;
        float above=h-rail;
        float wash=above-(.027f+.133f*blot+.071f*noise(x*12.f,y*2.3f));
        float run=smooth(.62f,.14f,above)*smooth(.48f,.79f,noise(x*22,y*1.2f)*.61f+blot*.39f);
        dark=(.153f*smooth(.072f,-.078f,wash)+.062f*band(wash,.007f,px+.006f)+.104f*run)*smooth(-.056f,.034f,above);
        if(room==1&&p.x<22.6f){
            float a=p.z+22.f,b=fabsf(a-4.25f*roundf(a/4.25f)),d=h-4;
            smoke=.31f*smooth(.05f,.58f,d)*smooth(2.18f,.57f,d)*smooth(.46f+.21f*d,.13f,b+.34f*(blot-.5f));
        }
        if(room==1&&p.x>39.32f&&fabsf(p.z-loom::dining::fireZ)<1.61f){
            float r=fabsf(p.z-loom::dining::fireZ);
            smoke+=.54f*smooth(1.67f,.74f,r)*smooth(2.81f,2.26f,h)*smooth(.6f,1.93f,h);
        }
        if(room==11&&p.z<-32.1f)smoke=.46f*smooth(2.28f,1.07f,fabsf(p.x-31))*smooth(.63f,1.82f,h)*smooth(5.f,2.53f,h);
        if(room==2&&p.x>61.76f){
            float z=fabsf(p.z-(p.z<44.8f?43.f:46.6f));
            dark+=smooth(.39f,.03f,fabsf(z-.87f))*smooth(2.63f,.76f,h)*(.06f+.18f*blot);
        }
    }
    c=c*(1+.114f*(blot-.52f)+.04f*(speck-.5f)*smooth(.014f,.003f,px));
    return c*mix(V(1),V(.46f,.264f,.083f),sat(dark*1.36f))*(1-smoke*(.53f+.82f*blot));
}
__device__ __noinline__ V finish(V p,V n,V tint,Face f,int room,int id,float fp){
    float px=fmaxf(.00025f,.53f*fp);
    V c=tint;
    if(id==loom::Walnut||id==loom::Oak||id==loom::Boards){
        if((room==2||room==3)&&n.y>.96f&&fabsf(p.y-24.4f)<.001f)c=floorboards(p,c,room,px);
        else c=timber(p,n,c,room,f,px);
    }else c=mineral(p,n,room,c,px);
    return mix(tint,lo(hi(c,V(.007f)),V(1)),smooth(.064f,.012f,fp));
}
} // namespace ignisAge
