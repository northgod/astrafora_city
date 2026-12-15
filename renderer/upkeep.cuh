#pragma once
__constant__ const Upkeep *houseData;
D V localHouse(const Upkeep& h,V pos){
    V r=pos-h.p;
    return V(dot(r,V(-h.f.z,0,h.f.x)),r.y,dot(r,h.f));
}
D float inkLine(float v,float width,float aa){
    return 1-smooth(width,width+aa,fabsf(v));
}
// Replacements respect the actual tile boundaries. Roofers work in short
// runs below a leak; the old course continues around the repair.
__device__ __noinline__ V mendRoof(V base,int id,V p,V n,int row,int col,float fp,float dist){
    const Upkeep& h=houseData[id];
    V q=localHouse(h,p);
    float fade=(1-smooth(27,52,dist))*(1-smooth(.019f,.082f,fp));
    if(fade<=0||fabsf(n.y)<.15f||fabsf(n.y)>.96f)return base;
    int seed=int(h.lot*10000);
    float sideLot=hash(seed,q.x<0?41:42);
    float depth=(h.trade==-2?.5f:0.f)-q.z/h.depth;
    float slope=fabsf(q.x)*2.f/h.width;
    float dx=(depth-.1f-.62f*sideLot)*h.depth;
    float dy=(slope-.26f-.47f*hash(seed,61))*h.width*.59f;
    // The same staggered cell key is used for the repair and the base colour.
    float r=hash(row+seed,col+92),deck=hash(row-48,seed);
    float strip=fabsf(dy+.08f*(sideLot-.5f));
    float patch=fmaxf(fabsf(dx+.33f*(deck-.5f))-.69f-.31f*deck,strip-.39f);
    float mend=(1-smooth(-.137f,.062f,patch+.16f*(r-.5f)))*smooth(.1f,.62f,h.care);
    if(hash(row,col+129)>.883f)mend*=.17f;
    if(r>.994f&&h.care>.56f)mend=fmaxf(mend,.75f);
    float dust=fbm(.94f*p.x+.52f*q.y,.93f*p.z-1.1f*q.y);
    float dark=smooth(.52f,.72f,dust+.14f*(r-.5f)+.19f*(slope-.45f));
    V old=base*mix(V(1),V(.62f,.70f,.65f),h.age*dark);
    old=mix(old,V(.073f,.100f,.040f),(.64f-.51f*h.care)*h.age*dark*smooth(.47f,.85f,slope));
    V tile=base.x>base.z?V(.692f,.201f,.078f):V(.201f,.292f,.381f);
    V repair=mix(base*1.21f,tile*(.69f+.58f*hash(row,col+14)),.78f);
    return mix(base,mix(old,repair,.975f*mend),fade);
}
// The traffic pattern survives each repaint. The approach to the latch,
// the curved edge of a step and the lower jambs wear at different rates.
__device__ __noinline__ V entrance(const Upkeep& h,int k,V base,V a,V g,float fp,V& normal,float& shine,float response){
    float u=a.x+.328f*h.width,y=a.y,z=a.z,x=fabsf(u),t=h.use;
    float aa=fmaxf(.0011f,fp*1.3f);
    float seed=h.lot*23,band=fbm(u*4+seed,y*7+z*5)-.5f;
    float grain=noise(u*74+y*15+seed,z*53+y*82)-.5f;
    float micro=(noise(196*u,211*y+127*z)-.5f)*(1-smooth(.003f,.009f,fp));
    if(k==Marble&&y<.144f&&x<.966f&&z<.763f){
        float v=.755f-z;
        float centre=u-.087f+.052f*band-.09f*v;
        float trail=1-smooth(.094f,.24f+.47f*t,fabsf(centre)+.13f*band+.069f*grain);
        float feet=t*trail;
        float rounding=.013f+.062f*feet+.01f*band;
        float lip=inkLine(v,rounding,.015f+aa);
        float occlusion=smooth(.32f,.55f,z);
        V limestone=mix(base,V(.761f,.581f,.375f)*(.923f+.216f*band+.085f*grain),feet*.77f);
        V dirt=V(.129f,.086f,.052f)*(.86f+.53f*band+.36f*micro);
        float shoulder=smooth(.49f,.85f,x+.125f*band+.082f*grain);
        limestone=mix(limestone,dirt, shoulder*(.22f+.32f*h.age)*(1-.49f*occlusion));
        // A recut edge and a separate end stone fitted after the original step.
        float join=u-(h.lot<.5f?-.627f:.607f)+.017f*band+.005f*grain;
        float mend=smooth(.46f,.83f,h.care)*smooth(.5f,.89f,h.age);
        if((h.lot<.5f?join:-join)<0)limestone=mix(limestone,base*V(.80f,.925f,1.116f),mend*.74f);
        limestone=mix(limestone,dirt,mend*inkLine(join,.0032f,aa+.003f)*.83f);
        if(g.y>.7f){
            float sweep=inkLine(z-.612f+.29f*centre*centre+.031f*band,.010f,.09f);
            limestone=limestone*(.96f+.084f*grain+.22f*lip+.19f*sweep*feet);
            float facets=1-smooth(.006f,.021f+aa,fabsf(v-rounding+.013f*grain));
            float nick=inkLine(centre-.142f+band*.04f,.013f,.046f);
            limestone=limestone*(1+.17f*facets-.09f*nick*sweep+.14f*micro);
            normal=unit(mix(normal,g,.67f*feet)+h.f*(lip*(.178f+.38f*feet)));
            shine=.12f+.49f*feet+.068f*grain;
            shine+=response*(.108f*sweep*feet+.072f*grain+.068f*band-.108f*lip);
        }else if(dot(g,h.f)>.63f){
            float rim=inkLine(y-.133f,.012f+.039f*feet+.025f*band,aa+.011f);
            float rubble=grain+.27f*micro;
            limestone=mix(limestone*.73f,limestone*(1.32f+.18f*rubble),rim);
            normal=unit(normal+up(rim*.37f));
            limestone=limestone*(.74f+.26f*smooth(-.012f,.09f,y+.03f*band));
        }
        return limestone;
    }
    float lx=u-.525f,ly=y-1.13f;
    float handle=sqrtf(lx*lx+ly*ly);
    if(k==Gilt){
        float patina=.25f+.4f*band+.27f*grain+.31f*(1-h.care);
        if(handle<.098f){
            V sphere=unit(V(lx,ly,z-.372f));
            V r=V(-h.f.z,0,h.f.x);
            normal=unit(mix(g,r*sphere.x+up(sphere.y)+h.f*sphere.z,.94f));
            float ring=inkLine(sphere.z-.49f,.024f,.055f+fp*10);
            float skyBand=smooth(-.2f,.52f,sphere.y+.07f*grain);
            float highlight=powf(sat(dot(sphere,V(-.407f,.57f,.71f))),28.f);
            float bounce=powf(sat(dot(sphere,V(.46f,-.665f,.584f))),13.f);
            shine=.47f+response*(.24f+.22f*t-.18f*patina-.16f*ring);
            V metal=mix(V(.156f,.061f,.014f),base*(.83f+.2f*t),.23f+.71f*skyBand);
            metal=metal*(1-.48f*ring+.27f*bounce-.19f*patina+.048f*micro);
            float darkLine=1-smooth(.006f,.22f,fabsf(sphere.y+.13f+.071f*sphere.x));
            metal=metal*(1-response*(.34f+.42f*darkLine-.19f*skyBand));
            // Keep the dark collar and sky band. The moving reflection now
            // provides the bright spot instead of a white patch in the paint.
            return metal+(V(1.68f,1.29f,.68f)*highlight+V(.49f,.207f,.054f)*bounce)*(1-response);
        }
        float low=1-smooth(.365f,.8f,y);
        float scuff=smooth(-.18f,.18f,band+.87f*grain+.41f*micro);
        V verdigris=V(.082f,.093f,.053f);
        V metal=mix(base,verdigris,sat(.08f+patina+.18f*low*(1-t))*.82f);
        shine+=response*(.12f+.21f*scuff+.12f*t)*(1-sat(patina));
        if(x<.7f&&z>.352f&&low>.01f){
            float w=inkLine(y-.293f,.014f,.024f);
            float r=inkLine(fabsf(y-.293f)-.036f,.0018f,.003f+aa);
            metal=metal*(.95f+.3f*w-.46f*r+.29f*t*(1-x));
            metal=mix(metal,V(.135f,.067f,.021f),smooth(.26f,.50f,grain+.72f*micro)*.42f);
            metal=mix(metal,V(.965f,.57f,.159f),scuff*t*w*.33f);
            float pin=len(V(x-.642f,y-.293f,0));
            metal=mix(metal,V(.065f,.031f,.019f),inkLine(pin,.015f,aa));
            metal=mix(metal,V(.814f,.566f,.167f),inkLine(pin,.0095f,aa));
            shine+=response*t*(.16f+.25f*w)*(.76f+.39f*grain);
        }
        return metal;
    }
    if(k==Marble&&x>.73f&&y>.32f&&y<.56f){
        float stripe=inkLine(y-.436f,.016f,.012f+aa);
        return base*(.704f+.25f*stripe+.29f*band+.124f*grain);
    }
    if(k!=Wood||z>.48f)return base;
    float side=fabsf(x-.73f);
    float foot=1-smooth(.112f,.42f+.14f*t,y-.13f*band);
    float touch=1-smooth(.095f,.26f,handle+.07f*grain+.11f*band);
    float jamb=1-smooth(.019f,.072f,side+.023f*grain);
    float lick=1-smooth(.006f,.054f,fabsf(x-.643f)+.026f*grain);
    float drag=noise(13*u+5*band,99*y+7*u+seed)-.5f;
    float thin=foot*(.48f+.48f*t)+.72f*t*touch+.58f*jamb+.28f*lick;
    float edge=thin+.81f*band+.34f*grain+.32f*micro+foot*.87f*drag;
    float loss=smooth(.73f,1.01f,edge+.455f*(1-h.care));
    V primer=h.lot<.5f?V(.46f,.271f,.142f):V(.406f,.40f,.269f);
    V dark=V(.130f,.061f,.029f);
    V oak=mix(dark,V(.481f,.242f,.077f),sat(.58f+band+.33f*grain));
    V top=base*(1.f+.18f*h.care-.24f*(1-h.care)+.085f*grain);
    float stripe=noise(u*92+seed,y*1.8f);
    // The owner covered a lower panel with a more recent coat.
    float brush=1-smooth(.63f,.643f,y+.053f*(stripe-.5f)+.022f*band);
    if(x<.66f)top=top*mix(V(1),V(.66f,.83f,.89f),brush*h.care*.91f);
    V wood=mix(top,mix(primer,oak,smooth(.94f,1.25f,edge)),loss*.94f);
    wood=mix(wood,oak,touch*t*(.54f+.35f*stripe));
    // Cut through a varnished coat to the matte primer. The lower repair
    // and the area beside the latch have been buffed to different degrees.
    float varnish=(.10f+.32f*h.care+.22f*brush+.39f*(stripe-.5f))*(1-.94f*loss);
    varnish+=.32f*t*touch+.06f*grain;
    shine+=response*(sat(varnish)-shine);
    if(x<.67f){
        // Inset borders and worn bevels follow the original five planks.
        float across=fract((u+.1315f)/.263f);
        float s=inkLine(across-.103f,.005f,.015f+aa*2);
        wood=wood*(1-.22f*s+.11f*inkLine(across-.13f,.008f,.01f+aa*2));
    }
    if(z>.252f&&z<.301f&&x<.67f&&h.trade>=0){
        // Surviving fragments of the shop painter's border from the last
        // two coats. Only the frequently touched portions have worn through.
        float edgeX=.588f-x,edgeY=.782f-fabsf(y-1.202f);
        float outline=fminf(fminf(edgeX,edgeY),.707f*(edgeX+edgeY-.108f));
        float a1=inkLine(outline,.006f,.002f+aa);
        float a2=inkLine(outline-.023f,.0018f,.002f+aa);
        float corner=inkLine(fabsf(edgeX-.006f)+fabsf(edgeY-.006f),.027f,aa+.004f);
        float bead=inkLine(fabsf(edgeX-.157f)+fabsf(edgeY-.059f),.017f,.003f+aa)
                  +inkLine(fabsf(edgeY-.157f)+fabsf(edgeX-.059f),.017f,.003f+aa);
        float enamel=sat(a1+.77f*a2+corner+bead);
        float scratches=sat(.78f+.81f*grain+.33f*micro+.69f*band-.32f*touch);
        float left=sat(.13f+.99f*h.care-.43f*loss-(h.trade==2?.42f:0.f));
        V brass=mix(V(.431f,.205f,.042f),V(.963f,.756f,.283f),sat(.59f+grain));
        wood=mix(wood,brass,enamel*scratches*left);
        shine+=response*(.76f-shine)*enamel*scratches*left;
        float bevel=inkLine(outline-.007f,.0014f,.0024f+aa)*scratches*left;
        normal=unit(normal+(edgeY<edgeX?up(y<1.202f?-1.f:1.f):
                    V(-h.f.z,0,h.f.x)*(u<0?-1.f:1.f))*(.21f*bevel*response));
        // The kitchen has pale traces of the old coat at a slightly different height.
        float outline2=fminf(edgeX-.038f,edgeY-.046f);
        if(h.trade==4)wood=mix(wood,V(.408f,.319f,.114f),.29f*inkLine(outline2,.002f,aa)*scratches);

        float shield=sqrtf(lx*lx+ly*ly*.455f);
        float neck=sqrtf(lx*lx+(ly+.116f)*(ly+.116f)*.73f);
        float plate=fminf(shield-.101f,neck-.056f);
        float nuts=inkLine(fabsf(ly-.006f)-.129f,.004f,.003f+aa)*inkLine(lx,.005f,.003f+aa);
        V copper=mix(V(.12f,.059f,.023f),V(.712f,.398f,.09f),sat(.46f+band+.23f*grain-.18f*lx));
        copper=copper*(.88f+.56f*inkLine(plate+.009f,.003f,.004f+aa));
        float key=inkLine(len(V(lx,ly+.102f,0)),.011f,aa)+inkLine(lx,.005f,aa)*inkLine(ly+.119f,.013f,aa);
        copper=mix(copper,dark*.5f,sat(key+nuts));
        wood=mix(wood,dark*.55f,1-smooth(.0f,.01f+aa,plate));
        wood=mix(wood,copper,1-smooth(-.003f,aa,plate));
        float hardware=(1-smooth(-.003f,aa,plate))*(1-sat(key+nuts));
        shine+=response*(.88f-shine)*hardware;
    }
    return wood;
}

// Render broken limewash in successive layers. On well kept buildings,
// only a thin mineral edge shows at the boundary of a patch.
__device__ __noinline__ V limework(const Upkeep& h,V a,V base,float fp,float sill,float corner,float panes){
    float x=a.x,y=a.y,k=h.lot*19.f;
    float broad=fbm(x*.79f+k,y*.69f)-.5f;
    float detail=noise(x*7.6f,y*7.6f+k)-.5f;
    float grain=noise(58*x,59*y)-.5f;
    float scale=1-smooth(.012f,.074f,fp);
    float rough=broad+.237f*detail+.105f*grain*scale;
    float streak=noise(13*x+1.67f*detail,y*1.63f)-.5f;
    float rain=smooth(.115f,.44f,streak+.34f*detail+.42f*broad+.18f*corner);
    float low=1-smooth(.11f,1.96f,y-1.8f*rough);
    float water=sat(sill*(.45f+.66f*rain)+.63f*low+.4f*corner+.26f*rain);
    float neglect=1-h.care;
    V lime=base*(1.f-.33f*water*h.age+.196f*broad+.087f*grain*scale);
    V old=mix(base*V(.71f,.72f,.653f),V(.455f,.327f,.208f),.47f);
    // Brush strokes along the edge of a patch below the window.
    float coat=noise(1.33f*x+k,y*11.1f)-.5f;
    float patch=fabsf(a.x-(panes*.43f))-.62f-.39f*rough-.084f*coat;
    float lowLine=fract((y-.28f)/3.32f)*3.32f-.28f;
    patch=fmaxf(patch,fabsf(lowLine)-.477f+.12f*rough+.028f*grain);
    float filled=1-smooth(-.025f,.012f+fp,patch);
    V fresh=mix(base,V(.802f,.601f,.416f),.24f)*(.98f+.12f*coat+.08f*grain);
    lime=mix(lime,fresh,filled*h.care);
    // Dripping from the sill and a larger spall on the lower windward pier.
    float wedge=fabsf(x+panes*.52f+.092f*(y-4.7f))+.37f*fabsf(y-4.29f);
    float spall=(1-smooth(.23f,.68f,wedge-.29f*rough))*.31f*neglect;
    float breakage=rough+.378f*water+.166f*corner+.061f*streak-.36f*h.care+spall;
    float aa=.019f+.82f*fp;
    float exposed=smooth(.219f-aa,.255f+aa,breakage);
    float chip=smooth(.302f-aa,.348f+aa,breakage);
    float bare=smooth(.397f-aa,.439f+aa,breakage)*smooth(.53f,.78f,neglect);
    lime=mix(lime,mix(V(.733f,.565f,.357f),old,chip)*(.93f+.25f*detail+.15f*grain),exposed*h.age);
    if(bare>.001f){
        float j=(y+.017f*detail)/.098f;
        float i=x/.236f+.5f*(int(fl(j))&1)+.07f*detail;
        float joint=1-smooth(.003f,.009f+fp,fminf(grid(i)*.236f,grid(j)*.098f));
        V brick=V(.391f,.135f,.071f)*(.73f+.47f*hash(int(fl(i)),int(fl(j)))+.29f*detail);
        lime=mix(lime,mix(brick,V(.403f,.304f,.219f),joint),bare);
    }
    // A fine crack descends from a sill corner. Fade before it can alias.
    float seam=fabsf(noise(x*2.27f+19.f,y*1.86f)+.19f*detail+.037f*grain-.55f);
    float split=inkLine(seam,.003f,.013f+1.05f*fp);
    lime=lime*(1-.61f*scale*neglect*split*sat(.34f+2*broad+sill));
    return lime;
}
__device__ __noinline__ V joinery(const Upkeep& h,V a,V base,float fp,float run,float frame){
    float seed=h.lot*53,age=h.age,care=h.care,rot=1-care;
    float x=a.x,y=a.y;
    float patch=fbm(x*5+seed,y*2.2f)-.5f;
    float speck=noise(92*x+seed,76*y)-.5f;
    bool rail=grid(y/3.32f)<.061f||fabsf(fract(y/3.32f)-.807f)<.026f;
    float fibre=(rail?noise(x*7+seed,y*88+3*patch):noise(x*88+3*patch,y*7+seed))-.5f;
    float fade=1-smooth(.006f,.043f,fp);
    float down=1-smooth(.05f,1.0f,a.y+.36f*patch);
    float wet=sat(.9f*run+down+.27f*rot);
    float flakes=1.17f*patch+.31f*fibre+.25f*speck*fade+.26f*wet+.398f*rot+.076f*frame;
    float flake=smooth(.46f,.588f,flakes)*age;
    V old=V(.205f,.091f,.041f)*(.81f+.54f*patch+.47f*fibre);
    V salt=mix(old,V(.294f,.219f,.156f),rot*.75f);
    V primer=h.lot>.58f?V(.35f,.305f,.188f):V(.134f,.248f,.179f);
    V timber=base*(1-.41f*wet+.21f*patch);
    // A painter picked out a single sash and the lower rail this season.
    int bay=int(fl((x+.5f*h.width)/(h.width/(h.width>7.7f?4.f:3.f))));
    int row=int(fl(y/3.32f));
    bool newCoat=(bay==int(fl(h.lot*3.f))&&row==1)||hash(bay+row,int(seed))>.65f;
    if(frame>.001f||y<.55f){
        V enamel=h.lot>.51f?V(.047f,.175f,.161f):V(.308f,.094f,.053f);
        if(h.trade<0)enamel=V(.041f,.227f,.242f);
        if(h.trade==0||h.trade==4)enamel=V(.258f,.04f,.024f);
        if(h.trade==1)enamel=V(.038f,.196f,.17f);
        if(h.trade==3)enamel=V(.055f,.102f,.205f);
        timber=mix(timber,enamel*(.74f+.26f*patch+.24f*fibre),frame*(newCoat?.98f:.45f)*care);
        flake*=1-.62f*care*newCoat;
    }
    timber=mix(timber,mix(primer,salt,smooth(.54f,.726f,flakes)),flake);
    return timber*(1-.21f*rot*wet);
}
__device__ __noinline__ V housePaint(int id,int k,V base,V p,V g,float fp,float dist,V& n,float& shine,float response){
    const Upkeep& h=houseData[id];V a=localHouse(h,p);
    float fade=(1-smooth(26.f,52.f,dist))*(1-smooth(.028f,.092f,fp));
    if(fade<=0)return base;
    bool back=a.z<-.5f*h.depth,front=!back&&a.z>-.13f;
    float u=a.x+.328f*h.width;
    if(h.trade==-2){
        if(k!=Town)return base;
        float age=h.age*(1-h.care);
        float tide=1-smooth(-.38f,2.11f,a.y+fbm(p.x,p.z));
        float haze=fbm(.83f*(p.x+p.z),.42f*p.y);
        V paint=mix(base,V(.401f,.285f,.184f),.28f*age*haze);
        return mix(base,paint*(1-.46f*age*tide-.29f*age*haze),fade);
    }
    if(!front&&!back&&fabsf(a.x)<h.width*.48f)return base;
    if(front&&fabsf(u)<1.19f&&a.y<2.63f&&a.y>-.055f&&a.z>.112f&&a.z<.759f
        &&(k==Wood||k==Marble||k==Gilt)){
        V oldN=n;float oldShine=shine;
        V door=entrance(h,k,base,a,g,fp,n,shine,response);
        n=unit(mix(oldN,n,fade));shine=oldShine+(shine-oldShine)*fade;
        return mix(base,door,fade);
    }
    if(a.z>.74f||a.z<-h.depth-.61f)return base;
    float spacing=h.width/(h.width>7.7f?4:3);
    float within=fract((a.x+.5f*h.width)/spacing)-.5f;
    float pier=fabsf(within)*spacing;
    float jamb=fabsf(pier-.627f);
    float course=fract(a.y/3.32f)*3.32f;
    float frame=(1-smooth(.045f,.13f,jamb))*(1-smooth(.86f,.98f,fabsf(course-1.693f)));
    frame=fmaxf(frame,(1-smooth(.064f,.17f,fabsf(fabsf(course-1.693f)-.91f)))*(1-smooth(.66f,.85f,pier)));
    // Each sash has its own lintel, outer stiles and painted shutters.
    float header=(1-smooth(.755f,.816f,pier))*(1-smooth(.048f,.068f,fabsf(course-2.663f)));
    if(k==Wood&&a.y>3.6f&&a.z>.29f)frame=fmaxf(frame,header);
    if((k==Wood||k==Metal)&&a.y>4.161f&&a.y<5.878f&&a.z>.304f&&a.z<.43f&&
       fabsf(pier-.867f)<.136f&&h.trade<0&&h.trade!=-2){
        float plank=pier-.867f;
        float uv=plank*11.54f;
        float joint=inkLine(grid(uv+.5f),.017f,.022f+fp*8.f);
        float damp=fbm(8*a.x,3*a.y)-.5f;
        float cut=noise(80*a.x,49*a.y)-.5f;
        float chip=smooth(.29f,.42f,damp+.4f*cut+.268f*(1-h.care)+.165f*joint);
        V slat=mix(base,V(.036f,.215f,.216f),.76f*h.care)*(.97f+.26f*damp+.133f*cut);
        slat=mix(slat,V(.277f,.112f,.047f),chip*h.age);
        slat=slat*(1-.59f*joint);
        if(a.z>.40f){
            float nail=len(V(fabsf(plank)-.083f,fabsf(a.y-5.02f)-.54f,0));
            slat=mix(base*.63f,V(.379f,.206f,.055f),inkLine(nail,.009f,fp+.003f));
        }
        return mix(base,slat,fade);
    }
    float spill=(1-smooth(.02f,.349f,jamb))*(1-smooth(.35f,1.06f,.91f-course))*(1-smooth(.77f,.884f,course));
    float side=1-smooth(.08f,.84f,.5f*h.width-fabsf(a.x));
    float fx=a.x;
    if(fabsf(dot(g,h.f))<.36f&&fabsf(fx)>.47f*h.width)a.x=-a.z;
    V paint=base;
    if(k==Wall)paint=limework(h,a,base,fp,spill,side,spacing);
    if(k==Wood){
        paint=joinery(h,a,base,fp,spill,frame);
        if(h.trade>=0&&a.y>3.69f&&a.z>.29f&&header>0.f){
            float u=fabsf(course-2.663f);
            float pin=inkLine(fabsf(pier-.707f)+u,.017f,.002f+fp);
            float line=inkLine(u-.036f,.0028f,.002f+fp)*(1-smooth(.61f,.681f,pier));
            float gold=sat(line+pin)*h.care*(.33f+.55f*noise(p.x*31,p.z*30));
            paint=mix(paint,V(.882f,.544f,.126f),gold);
        }
    }
    if(k==Stone||k==Marble){
        float grain=noise(46*a.x,47*a.y);
        float damp=fbm(3.3f*a.x,2.4f*a.y);
        float under=smooth(.33f,.67f,damp+.21f*(grain-.5f))*
            sat(spill+side*.49f+1-smooth(.06f,.96f,a.y));
        paint=mix(paint,V(.123f,.104f,.054f),under*(.72f-.43f*h.care));
        if(k==Marble&&a.y>3.4f){
            float line=smooth(.267f,.679f,damp+.24f*(grain-.5f));
            paint=mix(paint,V(.178f,.114f,.073f),(.62f-.44f*h.care)*line);
        }
    }
    if(h.trade==2||h.trade==4||k==Brick){
        float smoke=fbm(.83f*p.x+.54f*p.z,.56f*a.y);
        float soot=smooth(.14f,.71f,smoke)*(k==Brick?smooth(h.height,h.height+3,a.y):
            (1-smooth(.3f,2.86f,fabsf(fx-.28f)))*(1-smooth(1.46f,4.f,fabsf(a.y-2.61f))));
        paint=paint*(1-soot*(h.trade==2?.52f:.28f));
    }
    return mix(base,paint,fade);
}
