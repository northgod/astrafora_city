// The bath is still water behind a stone lip, independent of the outside
// river surface. Keep the additional work local to the three small rooms.
namespace cistern {
using namespace loom::waterworks;
__device__ V vector(V d,float sign){
    return {sign*(d.x*lodgeFrame.z+d.z*lodgeFrame.w),d.y,d.z*lodgeFrame.z-d.x*lodgeFrame.w};
}
__device__ float running(){return flow(nocturne::clockFace.sky.hour);}
__device__ float strength(V ray,V n){
    return (.21f+.79f*sat(dot(n,unit(ray))+.12f))/(.63f+dot(ray,ray));
}
__device__ __noinline__ V light(V p,V norm,float night,float vis,int wing,V sun){
    V n=vector(norm,hand(wing));
    int floor=level(p.y);
    if(!floor){
        V a(56.986f,works+1.899f,23.942f),b(61.365f,a.y,a.z);
        V core(59.2f,works+1.84f,25.59f);
        float pool=strength(core-p,n)*1.36f;
        float wall=(strength(a-p,n)+strength(b-p,n))*1.19f+strength(V(60.42f,works+2.61f,19.45f)-p,n)*1.32f;
        return (V(.078f,.102f,.161f)+V(1,.435f,.144f)*wall+V(.13f,.915f,1.18f)*pool)*(.47f+.53f*vis);
    }
    bool upper=floor==2;
    float h=p.y-(upper?basins:bath);
    float w=62.f-p.x,z=p.z-(upper?18.533f:23.531f);
    V beam=vector(sun,hand(wing));
    float facing=smooth(-.15f,.58f,beam.x);
    float slant=h+w*(.38f+.36f*sat(beam.y)),project=z-w*beam.z*.54f;
    float bar=fabsf(project-1.224f*fminf(2,fmaxf(0,roundf(project/1.224f))));
    float streak=smooth(.595f,.33f,bar)*smooth(.016f,.104f,bar)*smooth(1.47f,1.876f,slant)*smooth(3.25f,2.85f,slant);
    float cool=.11f+smooth(5.49f,.5f,w)*smooth(4.37f,.76f,fabsf(z-1.221f));
    // Sum the actual lamps. Selecting the nearest one cut the lion in two.
    V here(p.x,h,p.z);
    float warm=(strength(V(59.15f,2.582f,19.67f)-here,n)+
                strength(V(57.607f,2.635f,24.108f)-here,n)+
                strength(V(60.69f,2.635f,24.108f)-here,n))*2.69f;
    if(!upper){
        warm+=(strength(V(57.791f,bath+1.642f,26.189f)-p,n)+
               strength(V(60.609f,bath+1.642f,26.189f)-p,n))*1.7f;
        warm+=smooth(20.49f,20.87f,p.z)*.12f*running();
    }
    float duty=(.6f+.44f*night)*(.19f+.81f*(upper?1.f:running()));
    V blue=V(.61f,.857f,1.173f)*((.235f+.765f*(1-night))*(.094f+cool));
    blue+=V(1.f,.864f,.62f)*((1-night)*facing*streak*sat(n.y-n.x)*1.09f);
    return (V(1,.562f,.284f)*((.146f+warm)*duty)+blue+V(.069f,.082f,.096f))*(.41f+.59f*vis);
}
__device__ V glass(V p,float night){
    float h=p.y,z=p.z;
    float lead=fminf(grid(h*2.56f+z*2.07f),grid(h*2.56f-z*2.07f));
    float dye=.79f+.212f*noise(z*9,h*11);
    V c=mix(V(1.864f,2.29f,2.511f),V(.078f,.259f,.538f),night);
    if(fract(z*2.07f+h*2.56f)<.22f)c=c*V(.55f,1.f,.95f);
    return c*dye*(.09f+.91f*smooth(.006f,.033f,lead));
}
__device__ float glint(V toLamp,V v,V n,bool tile){
    float a=sat(dot(unit(unit(toLamp)-v),n));
    return ((tile?.22f:.652f)*powf(a,46.f)+.091f*powf(a,9.f))/(1.f+.072f*dot(toLamp,toLamp));
}
__device__ __noinline__ V surface(V p,V normal,V ray,int mat,V result,float seconds,float night,int wing){
    V n=vector(normal,hand(wing)),v=vector(ray,hand(wing));
    int floor=level(p.y);
    bool cellar=floor==0;
    float ground=floorAtHeight(p.y),h=p.y-ground;
    if(mat==Plain&&cellar&&p.z>25.41f&&p.z<26.02f&&h>1.f)
        return result+V(.119f,1.522f,1.963f)*(.96f+.04f*sinf(seconds*.81f));
    if(mat==Plain&&n.y>.95f&&((floor==1&&fabsf(p.y-water)<.002f)||(cellar&&fabsf(h-.0985f)<.002f))){
        float x=p.x-(cellar?dropX:spoutX),z=p.z-(cellar?dropZ:spoutZ);
        float r=sqrtf(x*x+z*z);
        float active=cellar?1.f:running();
        float age=fract(seconds*.487f)*2.053f;
        float pulse=cellar?smooth(.164f,.01f,fabsf(r-age*.764f))*(1-age*.416f):expf(-1.59f*r);
        // Small disturbances on the return wave break the spout's symmetry.
        float wobble=noise(x*3.9f+seconds*.53f,z*3.4f-seconds*.71f)-.5f;
        float ring=active*pulse*(cellar?sinf(46*r-35.14f*seconds):
            .52f*sinf(29*r-9.3f*seconds+3.9f*wobble)+.18f*sinf(46*r-13.8f*seconds+z*6));
        float ripple=.14f*sinf(13*z+x*4+seconds*1.13f)+.085f*sinf(27*z-5*x-seconds*1.44f)+.31f*ring;
        float glass=smooth(.55f,.027f,fabsf(x-1.378f+.38f*z+.4f*ripple));
        float amber=smooth(.47f,.03f,fabsf(fabsf(x)-1.398f+.27f*ripple));
        float lustre=smooth(.48f,.06f,fabsf(x+.277f*ripple));
        float spark=powf(sat(.525f+.49f*sinf(34*z+8*x+6*ripple)),5);
        float edge=fminf(2.f-fabsf(p.x-59.2f),1.175f-fabsf(p.z-25.2f));
        V body=cellar?V(.007f,.028f,.036f):mix(V(.016f,.106f,.114f),V(.065f,.285f,.255f),.52f+.38f*ripple);
        V reflection=V(1,.51f,.158f)*amber*(.205f+1.66f*spark)+
            (cellar?V(.073f,.764f,.814f)*lustre:V(.513f,.892f,1.061f)*glass*(1-.76f*night))*(.182f+.815f*spark);
        if(!cellar){
            V n=unit(V(.106f*wobble+.054f*ring,1,.068f*ripple+.044f*ring));
            V ray=v-n*(2*dot(n,v));
            // Intersect the three high lights and the pair of wall lamps
            // in reflected lodge space, without a secondary scene trace.
            V sideWall=p+ray*((61.81f-p.x)/fmaxf(.061f,ray.x));
            float offset=sideWall.z-23.531f;
            float pane=fabsf(offset-1.232f*fminf(2.f,fmaxf(0.f,roundf(offset/1.232f))));
            float window=smooth(.6f,.357f,pane)*smooth(1.036f,.46f,fabsf(sideWall.y-bath-2.369f));
            V rear=p+ray*((26.2f-p.z)/fmaxf(.061f,ray.z));
            float lx=fabsf(rear.x-59.2f)-1.409f,ly=rear.y-bath-1.642f;
            float lantern=1/(1+23*lx*lx+8*ly*ly);
            float heat=.146f+.854f*active;
            reflection=reflection*.34f*heat+V(1,.46f,.113f)*(2.42f*heat*lantern)+
                V(.573f,.957f,1.f)*((1-night*.83f)*window*(.65f+.35f*ripple));
            body=body*(.43f+.57f*heat)*(.63f+.37f*(1-night));
        }
        return (body+reflection*(.38f+.53f*sat(1+v.y))+V(.196f,.335f,.377f)*sat(ring))*
            (.65f+.35f*smooth(-.018f,.215f,edge))+.189f*result;
    }
    if(cellar&&(mat==Stone||mat==Metal||mat==Marble)){
        float waterline=smooth(.71f,.079f,h+.24f*noise(4*p.x,5*p.z));
        float scale=noise(17*p.x+9*h,13*p.z-3*h);
        result=result*mix(V(1),V(.36f,.547f,.489f),waterline*(.4f+.67f*scale));
        if(mat==Stone&&p.z>25.79f){
            float stain=noise(p.x*4.77f,p.y*.955f+p.z);
            result=result*(.64f+.331f*stain+.206f*scale);
        }
    }
    if(mat==Marble){
        bool slab=h<.019f&&n.y>.91f;
        bool wall=fabsf(n.y)<.12f&&h<2.448f;
        if(slab||wall){
            float pitch=slab?.337f:.148f;
            float a=(slab||fabsf(n.z)>.75f?p.x:p.z)/pitch;
            float b=(slab?p.z:h)/pitch;
            float mortar=fminf(grid(a),grid(b));
            float tone=hash(int(floorf(a)),int(floorf(b)));
            float damp=slab&&floor==1?smooth(20.37f,22.47f,p.z):0;
            result=result*(.89f+.15f*tone)*(1-.212f*damp);
            result=mix(result*.44f+V(.014f,.018f,.011f),result,smooth(.006f,.033f,mortar));
            if(slab&&floor==1){
                float r=p.z-23.156f;
                float tide=smooth(.51f,.053f,fabsf(r)+.131f*noise(5*p.x,8*p.z));
                result=result*(1-.198f*tide)+V(1,.64f,.329f)*tide*.24f*smooth(.52f,.12f,fabsf(fabsf(p.x-59.2f)-1.49f));
            }
            // Runoff darkens the grout inside each alcove, leaving a pale seam
            // under the mixer. The centre aisle gets scrubbed more frequently.
            if(floor==1&&p.z>firstPier&&p.z<firstPier+span*2&&fabsf(p.x-centre)>1.28f){
                float dz=fminf(fabsf(p.z-roseZ(0)),fabsf(p.z-roseZ(1)));
                float salt=noise(p.z*43.f,h*6.4f);
                float trace=smooth(.177f,.023f,dz+.097f*salt)*smooth(1.086f,.94f,h)*smooth(.04f,.87f,h);
                if(wall&&fabsf(n.x)>.85f)
                    result=mix(result,V(.398f,.428f,.293f)*(.38f+.62f*salt),trace*.36f);
                float stain=smooth(.281f,.024f,h+.098f*salt)*smooth(.058f,.005f,mortar);
                result=result*(1.f-.29f*stain);
                if(slab)result+=V(.115f,.20f,.21f)*smooth(.57f,.11f,dz)*(.47f+.53f*noise(p.x*35,p.z*38));
            }
        }
    }
    if(mat==Marble||mat==Metal||mat==Gilt){
        V here(p.x,h,p.z);
        bool tile=mat==Marble;
        float highlights=cellar?
            glint(V(56.986f,1.899f,23.942f)-here,v,n,tile)+glint(V(61.365f,1.899f,23.942f)-here,v,n,tile):
            glint(V(57.607f,2.635f,24.108f)-here,v,n,tile)+glint(V(60.69f,2.635f,24.108f)-here,v,n,tile);
        highlights+=glint((cellar?V(60.42f,2.61f,19.45f):V(59.15f,2.582f,19.67f))-here,v,n,tile);
        result+=V(1,.638f,.284f)*(highlights*(floor==1?.144f+.856f*running():.89f));
    }
    return result;
}
// Each open rose, evaluated only in the wet room. Distance to diverging
// streams in lodge space, clipped by the actual masonry and stone drains.
__device__ __noinline__ V spray(V eye,V d,float hit,V rgb,int index,float t){
    V p(roseX(index),bath+roseHeight,roseZ(index)),a=eye-p;
    float q=sat(-(a.x*d.x+a.z*d.z)/(fmaxf(.0001f,d.x*d.x+d.z*d.z)*fmaxf(.01f,hit)))*hit;
    float x=a.x+d.x*q,z=a.z+d.z*q;
    if(x*x+z*z>.245f)return rgb;
    float veil=0;
    for(int i=0;i<19;i++){
        float r=i<12?.103f:.057f,s,c;
        sincosf(i<12?i*.523599f:.23f+(i-12)*.897598f,&s,&c);
        V radial(c,0,s),v=radial*(r*(.93f+.335f*hash(i,8)))-up(),o=a-radial*r;
        float dv=dot(d,v),vv=dot(v,v),od=dot(o,d);
        float h=(dot(o,v)-od*dv)/fmaxf(.0001f,vv-dv*dv),k=dv*h-od;
        if(k<=0||k>hit||h<0||h>roseHeight-.018f||h>t*(1.7f+4.91f*t))continue;
        V gap=o+d*k-v*h;
        float r2=dot(gap,gap);
        if(r2>.000169f)continue;
        float speed=sqrtf(2.89f+19.62f*h);
        float transit=speed/9.81f-t;
        float bead=noise(i*6.714f,119.f*transit);
        float breakup=smooth(.18f,1.72f,h);
        float density=smooth(.256f,.735f,bead+.13f*noise(i*4.72f,32.f*transit));
        float thin=.0025f+.0013f*breakup+.0011f*bead;
        veil+=smooth(thin*thin,.0000001f,r2)*(.164f+.339f*density)*(1.f-breakup*(1.f-density));
        veil+=smooth(.000169f,0.f,r2)*.077f*breakup*density;
    }
    float floorT=(.028f-roseHeight-a.y)/fminf(-.0001f,d.y);
    if(d.y<0&&floorT>0&&floorT<hit+.03f&&t>.505f){
        V foot=a+d*floorT;
        float l=sqrtf(foot.x*foot.x+foot.z*foot.z);
        veil+=smooth(.458f,.099f,l)*(.24f+.14f*cosf(l*85.f-20*t))*noise(foot.x*44.f+t*11,foot.z*76.f);
    }
    return mix(rgb,V(.92f,1.128f,1.197f),sat(veil)*.77f);
}
__device__ __noinline__ V air(V eye,V d,float hit,V rgb,float t){
    bool cellar=eye.y<20.64f;
    float power=cellar?1.f:running();
    if(power<=.001f)return rgb;
    float x=cellar?dropX:spoutX,z=cellar?dropZ:spoutZ;
    float q=((x-eye.x)*d.x+(z-eye.z)*d.z)/fmaxf(.0001f,d.x*d.x+d.z*d.z);
    if(q>.03f&&q<hit){
        V a=eye+d*q;
        float h=cellar?works+.0985f:water;
        float width=cellar?.019f:.041f+.006f*cosf(a.y*48+17*t);
        float off=sqrtf((x-a.x)*(x-a.x)+(z-a.z)*(z-a.z));
        float phase=fract(t*.487f);
        float falling=smooth(.665f,1.f,phase);
        float mask=cellar?smooth(.044f,.011f,fabsf(a.y-h-2.323f*(1-falling*falling))):
            .742f+.215f*noise(a.y*26.f+12*t,a.x*8);
        if(a.y>h&&a.y<h+(cellar?2.346f:.456f))rgb+=V(.48f,.76f,.839f)*
            (power*mask*smooth(width,.002f,off)*(.66f+.247f*cosf(a.y*87+26*t)));
    }
    if(cellar)return rgb;
    // Clip a small volume of steam to the visible ray above the pool.
    float fog=0,run=fminf(9.f,hit);
    for(int i=0;i<9;i++){
        V a=eye+d*(run*(i+.5f)/9);
        float h=a.y-water;
        if(h<=0||h>1.67f||a.z<23.51f||a.z>26.71f||fabsf(a.x-59.2f)>2.21f)continue;
        float k=noise(a.x*2.4f+h*.63f+t*.081f,a.z*2.11f-h*.42f+t*.117f);
        float edge=smooth(23.51f,24.59f,a.z)*smooth(2.21f,1.21f,fabsf(a.x-59.2f));
        fog+=edge*smooth(1.52f,.042f,h)*smooth(.1f,.94f,k);
    }
    return mix(rgb,V(.88f,.796f,.683f),power*sat(fog*run*.024f));
}
}
