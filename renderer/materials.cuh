#pragma once
// Hand-set blockwork, limewash and hewn timbers. All coordinates in metres.
// Fade detail by projected pixel size. Shop pigment is applied separately below.
D float tooth(float a,float b,float footprint,float rate){
    return (noise(a*rate,b*rate)-.5f)*(1-smooth(.29f,1.05f,rate*footprint));
}
D V longSide(V a,V b){
    // The middle of the three lengths is the long leg of the rectangular
    // face. Flip it into one canonical direction across the two triangles.
    V c=a-b;float u=dot(a,a),v=dot(b,b),w=dot(c,c);
    V e=((u<=v&&u>=w)||(u>=v&&u<=w))?a:((v<=u&&v>=w)||(v>=u&&v<=w))?b:c;
    return unit(e)*(fabsf(e.y)>.55f*len(e)?(e.y<0?-1.f:1.f):
                 fabsf(e.x)>fabsf(e.z)?(e.x<0?-1.f:1.f):(e.z<0?-1.f:1.f));
}
D bool dressed(int k){
    return k==Street||k==Stone||k==Brick||k==Wood||k==Wall||k==Shingle||k==Marble;
}
struct Finish { V paint, normal; float shine; float seam=0,repair=0; };

__device__ __noinline__ Finish dressedBlock(int k,V dye,V p,V n,float fp,float dusk,int lot,float distance,float response){
    bool road=k==Street,brick=k==Brick,tile=k==Shingle;
    bool path=fabsf(n.y)>.8f&&!tile;
    V tangent=path?side():unit(V(n.z,0,-n.x)),bit=path?along():unit(cross(n,tangent));
    bool lane=road&&path&&p.z<-19.f&&p.z>-149.f&&fabsf(p.x-.281f*p.z-4.44f)<12.f;
    if(lane){
        tangent=V(.96275f,0,-.2704f);bit=V(.2704f,0,.96275f);
    }
    float x=dot(p,tangent),y=dot(p,bit);
    // A narrow course of setts follows each shop front and the bridge rail.
    float band=lane?fabsf(x-4.20f)-4.02f:fabsf(x)-2.96f;
    bool gutter=road&&path&&((lane&&p.z<-29&&p.z>-110)||(!lane&&fabsf(p.z)<15.64f&&fabsf(p.x)<4))&&fabsf(band)<.244f;
    float wash=fbm(.53f*x,.59f*y);
    float grain=tooth(x,y,fp,82.f),pepper=tooth(x+6.7f,y,fp,231.f);
    float flake=tooth(x,y,fp,24.6f);
    float large=tooth(x,y,fp,5.2f);
    float joint=road?.0165f:brick?.008f:tile?.008f:.0175f;
    // Stagger the rows, then taper the corners independently. A low
    // frequency distortion bends both sides of every shared seam together.
    float h=road?.202f:brick?.103f:tile?.178f:.356f;
    float v=(y+joint*((noise(x*1.82f,y*2.03f)-.5f)*2.62f+.65f*flake+1.09f*large))/h;
    if(road)v+=.133f*(noise(y*1.97f,x*.83f)-.5f);
    if(gutter)v=(y+.006f*large)/.179f;
    int row=int(fl(v));
    float w=road?.266f+.102f*hash(row,31):brick?.234f:tile?.242f:.54f+.32f*hash(47,row);
    float u=x/w+.5f*(row&1)+(road||k==Stone?.52f*hash(row,56):0)
            +joint/w*(.81f*large+.46f*flake+1.74f*(noise(x*2.6f,y*3.5f)-.5f));
    if(road||k==Stone)u+=(noise(x*1.35f,31.41f+row*9.1f)-.5f)*.41f;
    if(gutter){u=band/.488f+.50f+.011f*large;h=.179f;w=.488f;dye=dye*V(.72f,.831f,.92f);}
    int col=int(fl(u));float hu=fract(u)-.5f,hv=fract(v)-.5f;
    float warm=hash(col+91,row-197),value=hash(col,row);
    float dx=w*(.5f-fabsf(hu)),dy=h*(.5f-fabsf(hv));
    float corner=joint*(.64f+warm*(road?2.87f:1.48f));
    float s=sat(.5f+.5f*(dy-dx)/corner);
    float rim=(dy+(dx-dy)*s-corner*s*(1-s))/joint+.48f*grain+.23f*flake;
    float aa=fminf(.95f,fp/joint*.48f);
    float face=smooth(.14f-aa,.76f+aa,rim);
    float roll=smooth(.16f-aa,.63f+aa,rim)*(1-smooth(.56f,1.82f+aa,rim));
    float full=1-smooth(.025f,road?.157f:.119f,fp);
    float relief=1-smooth(.005f,.047f,fp);
    float bevel=(tile?.13f:road?.4f:.34f)*roll*relief;
    float rough=(.046f*flake+.024f*grain+.050f*large);
    float tx=(hu>0?1.f:-1.f)*bevel*s+(hu*.110f+rough+.033f*(warm-.5f))*full;
    float ty=(hv>0?1.f:-1.f)*bevel*(1-s)+(hv*.104f+.042f*(value-.5f)+grain*.035f-.061f*flake)*full;
    if(tile)ty+=.059f*full;
    V cut=unit(n+tangent*tx+bit*ty);
    // Temper warm limestone with small groups of blue-grey repairs.
    V pigment=mix(V(.74f,.923f,1.127f),V(1.135f,1.026f,.891f),warm);
    float tint=.714f+.564f*wash+large*.19f+flake*.215f+grain*.122f+.174f*pepper;
    if(tile)tint*=.71f+.44f*fract(v);
    float fissure=(1-smooth(.014f,.066f+fp*12.f,fabsf(noise(x*12,y*7)-.471f)));
    float pits=smooth(.227f,.449f,grain+pepper*.4f)*relief;
    V mineral=dye*mix(V(1),pigment,full*(tile?.42f:.83f))*
            (tint*(1+full*(value-.5f)*(tile?.66f:.59f))*(1-.24f*pits-.067f*fissure*relief));
    float damp=fminf(1.f,(!road&&!brick&&!tile?1-smooth(.11f,1.65f+1.35f*wash+large*.51f,p.y):0.f));
    float climate=road?.76f+.22f*seaMist(dusk)-.35f*smooth(.12f,.27f,dusk)*(1-lampsOn(dusk)):damp;
    float pooling=smooth(.375f,.68f,.71f*noise(.655f*x,.54f*y)+.29f*wash+.15f*large+.061f*flake+.094f*(.5f-value));
    float wet=climate*(.114f+.87f*pooling);
    if(gutter)wet=fminf(1.f,wet+.25f);
    if(road&&response>0){
        // The crown dries first. A darker porous bed and the low sides
        // keep a film of water between showers. Never light the moss itself.
        float basin=sat(.64f*pooling+.27f*(1-value)+.18f*wash+.14f*large+.06f*flake);
        float dew=seaMist(dusk),late=lampsOn(dusk);
        float edge=sat(1-smooth(.55f,2.45f,rim));
        float moisture=sat((.22f+.64f*dew+.48f*late)*(.18f+.9f*basin)
                         +(.28f+.19f*dew)*edge+(gutter?.18f:0)-.09f*value);
        wet+=(moisture-wet)*response*full;
    }
    if(road&&storm.air)wet=climate=0;
    float moss=smooth(.5f,.74f,wash+.33f*large+.19f*flake)*(road?.76f:damp);
    V seam=mix(dye*(road?.211f:brick?.67f:tile?.14f:.394f),V(.071f,.098f,.039f),moss);
    mineral=mineral*(1-.288f*wet);
    if(road&&response>0){
        float amount=response*full;
        seam=seam*(1-.39f*amount*climate);
        mineral=mineral*mix(V(1),V(.61f,.70f,.82f),amount*wet);
    }
    if(damp>0)mineral=mix(mineral,V(.048f,.104f,.082f)*(.643f+.5f*value+.13f*large),damp*(.57f+.32f*moss));
    if(tile&&lot>=0)mineral=mendRoof(mineral,lot,p-tangent*(hu*w)-bit*(hv*h),n,row,col,fp,distance);
    // Preserve each existing stone and its mortar. Only its crown loses
    // tooth, darkens less in the damp and picks up a grazing reflection.
    float polish=0;
    if(road&&path&&oldCourse.footfall>0&&fabsf(p.x-oldCourse.courtX)<11&&fabsf(p.z-oldCourse.courtZ)<11){
        float a=p.x-oldCourse.courtX,b=p.z-oldCourse.courtZ;
        float u=a*oldCourse.courtDX+b*oldCourse.courtDZ,v=b*oldCourse.courtDX-a*oldCourse.courtDZ;
        if(fabsf(u)<6.05f&&v> -7.27f&&v<5.32f){
            float r=oldChannel::craft::traffic(u+.29f*large,v+.184f*flake);
            float feet=oldCourse.footfall*sat(r*(.78f+.46f*value+.23f*large)+.34f*r*(wash-.5f));
            // Chalky flecks remain on the high spots. An isolated new sett
            // interrupts the patina, and grit gathers where a sole won't fit.
            float high=smooth(.64f,1.48f+aa,rim+.13f*large);
            float spare=1-smooth(.91f,.963f,value);
            polish=feet*high*full*spare;
            float stain=sat(.37f+.54f*wash+.24f*large+.21f*grain);
            float fringe=smooth(3.3f,5.72f,fabsf(u))+smooth(2.6f,5.1f,v);
            float dampEdge=sat(fringe)*sat(1-feet*1.5f)*stain;
            mineral=mineral*(1-.23f*dampEdge);
            mineral=mix(mineral,mineral*V(1.02f,.99f,.89f)+V(.451f,.379f,.259f)*(.81f+.32f*stain),polish);
            cut=unit(mix(cut,n,polish*.87f));
            seam=mix(seam,V(.055f,.083f,.032f),dampEdge*smooth(.42f,.79f,stain));
            seam=mix(seam,dye*.48f,feet*.88f);
            face=smooth(.14f-aa-.08f*feet,.76f+aa-.19f*feet,rim);
        }
    }
    V colOut=mix(seam,mineral*(1+roll*relief*.16f),face);
    colOut=mix(mineral*.888f,colOut,full);
    // Select repairs from the same row, stone and bevel as the original
    // dressed face. A replacement must never cross a mortar joint.
    float repair=(value>.53f&&value<.579f)?face*full:0.f;
    return {colOut,cut,(wet+(road?.10f:.02f))*(.22f+face*.78f)+polish*.57f,(1-face)*full,repair};
}

// Lime pigment, pores and mineral streaks break up the broad facades. The
// knots and fibres in the structural timber follow the long side of the beam.
__device__ __noinline__ Finish rubbed(int k,V dye,V p,V n,V axis,float fp){
    V tx=fabsf(n.y)>.9f?side():unit(V(n.z,0,-n.x)),ty=unit(cross(n,tx));
    float sparse=1-smooth(.008f,.044f,fp);
    if(k==Wood){
        float x=dot(p,axis),y=dot(p,unit(cross(n,axis)));
        float section=dot(p,n);
        y+=section*.343f;
        float stain=fbm(x*.7f,y*3.4f),drift=noise(x*1.57f,y*6.78f);
        float offset=.15f*hash(int(fl(x*.85f)),int(fl(y*2.3f)));
        float a=fract(x*.85f)-.5f,b=fract(y*2.3f)-.38f-offset;
        float knot=a*a*62.f+b*b*59.f;
        float bulb=expf(-knot);
        float q=y+.016f*stain+.012f*drift+.002f*noise(x*7.f,y*14)+b*bulb*.41f;
        float ring=.5f+.5f*cosf(q*243.f+4.f*stain+1.35f*drift);
        float fibre=(noise(x*2.34f,q*116.f)-.5f)*(1-smooth(.003f,.012f,fp));
        float grain=.663f+.58f*stain+.17f*drift+.41f*fibre+.137f*tooth(x,y,fp,99.f);
        grain-=sparse*(.222f*ring*ring*ring+.545f*bulb*bulb);
        V wood=dye*V(1.057f,1.01f,.97f)*grain;
        V chalk=V(.22f,.132f,.076f)*smooth(.572f,.93f,stain+.39f*fibre+.24f*ring*sparse)*.24f;
        wood+=chalk;
        return {wood,unit(n+unit(cross(n,axis))*((.026f*(ring-.5f)+fibre*.168f)*sparse)),.115f*sparse};
    }
    float x=dot(p,tx),y=dot(p,ty);
    float wash=fbm(.84f*x,.84f*y),flour=tooth(x,y,fp,38),pores=tooth(x,y,fp,132);
    float grain=tooth(x+.25f*y,y,fp,12);
    float lime=.674f+.61f*wash+.182f*grain+.161f*flour+.176f*pores;
    float worn=smooth(.555f,.665f,wash+.27f*grain+.14f*flour);
    V pigment=mix(dye,V(.72f,.59f,.436f),worn*(k==Marble?.09f:.23f));
    float run=noise(x*6.7f,y*.97f+wash*.55f);
    float bloom=smooth(.5f,.78f,grain*.4f+wash*.46f+run*.54f+pores*.33f);
    pigment=pigment*lime*V(1-.16f*bloom,1-.193f*bloom,1-.176f*bloom);
    if(k==Marble){
        float vein=fabsf(noise(3*x+wash*2.7f,2*y)-.512f);
        pigment=pigment*(1-.097f*sparse*(1-smooth(.006f,.092f,vein)));
    }
    return {pigment,unit(n+(tx*(.103f*flour+.082f*pores)+ty*(.10f*grain+.053f*pores))*sparse),k==Marble?.14f:.008f};
}

D V streetFinish(const Tri& tri,Paint mat,V p,V& n,V d,const Film& f,float distance,float& gloss,int lot,float response,float &repair,float &seam){
    int k=mat.mode;
    float blend=1-smooth(24.f,72.f,distance);
    if(k==Gilt&&f.weathered&&f.finish&&distance<24){
        V ordinary=mat.albedo*mat.albedo;
        return contactFinish(k,ordinary,p,n,0,distance*len(f.vertical)/f.h,gloss,n,distance);
    }
    if(!f.finish||!dressed(k)||blend<=0)return textureAt(mat,p,n,distance);
    float footprint=distance*len(f.vertical)/(f.h*sqrtf(fmaxf(.086f,fabsf(dot(n,d)))));
    V dye=mat.albedo*mat.albedo;
    Finish detail;
    if(k==Wall||k==Marble||k==Wood){
        detail=rubbed(k,dye,p,n,k==Wood?longSide(tri.e,tri.f):side(),footprint);
    }else detail=dressedBlock(k,dye,p,n,footprint,f.dusk,lot,distance,response);
    if(f.weathered&&distance<24&&footprint<.072f&&(k==Street||k==Stone||k==Brick||k==Marble||k==Wood))
        detail.paint=contactFinish(k,detail.paint,p,n,detail.seam,footprint,detail.shine,detail.normal,distance,f.garden);
    if(market::enabled&&k==Street&&n.y>.82f&&f.upkeep&&f.weathered&&distance<13&&footprint<.015f)
        detail.paint=market::paving(detail.paint,p,detail.seam,footprint,distance,detail.normal,detail.shine);
    repair=detail.repair*blend;
    seam=detail.seam*blend;
    gloss=detail.shine*blend;
    if(blend>=1){n=detail.normal;return detail.paint;}
    V plain=textureAt(mat,p,n,distance);
    n=unit(mix(n,detail.normal,blend));
    return mix(plain,detail.paint,blend);
}

// Only the sheen on nearby damp paving checks actual visibility of the sky.
// The secondary ray reads a coarse colour and stops at the first surface.
__device__ __noinline__ V wetPaving(const Geo& g,const Film& f,V p,V n,V d,float gloss,float t,float response){
    V ray=reflected(d,n);
    // A shallow water film softens the ripples of the rough stone underneath.
    if(response>0)ray=reflected(d,unit(mix(n,up(),response*.24f*smooth(.35f,.87f,gloss))));
    float grazing=1-sat(dot(-d,n));
    float fall=(1-smooth(7.f,18.f,t))*smooth(.012f,.25f,ray.y);
    float coverage=(.018f+.29f*grazing*grazing)*gloss*fall;
    // A low, broken wash of reflected sky on wet faces. Very dry stones
    // and the deep mortar are below the glint threshold.
    float film=smooth(.23f,.85f,gloss);
    coverage+=response*fall*film*(.053f+.21f*grazing*grazing);
    if(coverage<=.0005f)return V();
    float late=evening(f.dusk);
    V skyWash=mix(V(.46f,.69f,.95f),V(.168f,.17f,.398f),late);
    V hint=skyWash*.228f;
    if(!f.live&&gloss>.245f){
        float distance=39;
        int id=trace(g,p+up(.0042f),ray,distance,false);
        V patch;
        if(id<0)patch=skyAt(ray,f,p)*.89f;
        else{
            Paint h=g.tris[id].mat;
            if(response>0||baseMode(h.mode)==Glass)h.mode=baseMode(h.mode);
            patch=skyWash*(.16f+.13f*smooth(5.f,31.f,distance));
            if(h.mode==Bulb)patch=V(.82f,.34f,.067f)*lampsOn(f.dusk);
            else if(h.mode==Glass)patch+=V(.57f,.236f,.042f)*((1-.24f*response)*lampsOn(f.dusk)*smooth(.31f,.97f,h.albedo.x));
            else if(h.mode<Card&&h.mode>=0)patch+=h.albedo*h.albedo*(.27f-.19f*late);
        }
        hint=mix(hint,patch,smooth(.245f,.54f,gloss));
    }
    return hint*coverage;
}
