#pragma once
__constant__ const Plant *gardenPlants;
__constant__ const LeafFace *gardenFaces;
__constant__ const Pose *branchPoses;
__constant__ const Pose *tipJoints;
__constant__ const FlexFace *tipRest;
D bool useModel(const Geo& g,const Plant& plant){
    V delta=g.eye-plant.frame.a;
    float scale=plant.rig>=0?g.crownScale:g.gardenScale;
    return dot(delta,delta)<scale*plant.diameter*plant.diameter;
}
// Compute shallow fissures on the stationary bole, in metres. The vertical
// coordinate starts at the foot of each tree, including uphill streets.
__device__ __noinline__ V barkTint(const Tri& tri,V p,V& n,float range,float pixel){
    float h=p.y-tri.a.y;
    V axis=unit(cross(up(),n));
    float x=dot(axis,p);
    float ripple=noise(x*2.6f,h*1.65f)-.5f;
    float g=x*13.f+1.22f*ripple+.37f*noise(x*7,h*3.5f);
    float detail=1-smooth(.005f,.025f,pixel);
    float grain=noise(g*3.5f,h*5.f);
    float v=noise(g*.78f,h*1.15f);
    float split=1-smooth(.035f,.15f+.08f*(1-detail),fabsf(fract(g+grain*.24f)-.5f));
    float age=fbm(x*3.5f,h*2.8f);
    float damp=1-smooth(.02f,.925f,h+.66f*(age-.64f));
    V bark=mix(V(.23f,.164f,.145f),V(.474f,.349f,.232f),v);
    bark=bark*(.93f+.26f*grain-.31f*split);
    float lichen=smooth(.64f,.75f,age+.21f*damp+.09f*grain);
    bark=mix(bark,V(.39f,.448f,.25f)*(.72f+.41f*grain),lichen*(.36f+.44f*damp));
    float fade=1-smooth(10,26,range);
    n=unit(n+axis*((noise(g-.25f,h)-noise(g+.25f,h))*.46f*fade*detail));
    if(sw::active&&range<10){
        float w=sw::fade(range,pixel);
        int id=tri.mat.albedo.x>.41f?sw::plane_bark:tri.mat.albedo.x<.28f?sw::alder_bark:sw::bark;
        // Project in both axes. Blend by the geometric normal rather
        // than sampling independently in the facets of a trunk.
        float a=smooth(.18f,.82f,fabsf(axis.x));
        V a1=sw::paint(id,bark,p.x*1.35f,-p.y*1.35f,pixel*1.35f,.54f*w);
        V a2=sw::paint(id,bark,p.z*1.35f,-p.y*1.35f,pixel*1.35f,.54f*w);
        bark=mix(a2,a1,a);
    }
    return mix(tri.mat.albedo,bark*(1.f-.24f*damp),fade);
}
// A card texel always has two non-zero normal nibbles in the top byte.
// A detailed hit carries a one-based index into the model's triangle array.
__device__ __noinline__ void plantColour(const Geo& g,Tri& tri,unsigned face,V p,V d,V& n,float range){
    const Plant &plant=gardenPlants[plantIndex(tri.mat.mode)];
    const Tri &frame=plant.frame;
    const Tri &t=catalog[frame.mat.mode-Panel].tri[face-1];
    const LeafFace &a=gardenFaces[t.mat.mode];
    if(plant.rig>=0)p=branchPoses[plant.rig].unpose(p);
    V offset=toLocal(frame,p-frame.a)-t.a;
    V normal=cross(t.e,t.f);
    float det=fmaxf(dot(normal,normal),1.e-20f);
    float u=sat(dot(cross(offset,t.f),normal)/det);
    float v=sat(dot(cross(t.e,offset),normal)/det);
    // A rigid flower head or a folded leaf uses a single local orientation.
    // Smooth between adjacent rings on the stems and long blades.
    auto& bind=tipRest[t.mat.mode];
    V q;
    if(bind.root==bind.u&&bind.root==bind.v)q=tipJoints[bind.root].vector(a.n+a.nu*u+a.nv*v);
    else q=tipJoints[bind.root].vector(a.n)*(1-u-v)+tipJoints[bind.u].vector(a.n+a.nu)*u+
           tipJoints[bind.v].vector(a.n+a.nv)*v;
    q=q*frame.mat.albedo;
    n=unit(panelX(frame)*q.x+up(q.y)+facing(frame)*q.z);
    if(plant.rig>=0)n=branchPoses[plant.rig].vector(n);
    bool back=dot(d,n)>0;
    if(back)n=-n;
    V uv=a.uv+a.du*u+a.dv*v;
    float x=uv.x,y=sat(uv.y),s=fabsf(x);
    float close=1-smooth(.002f,.011f,range/(g.lens*plant.diameter));
    int part=int(uv.z);
    V col=t.mat.albedo;
    if(part>=5&&part<=8){
        // Veins are painted on the folded lamina. Broad lobes are part of
        // its actual boundary, including when the sun sees it edge-on.
        int kind=part-5;
        float detail=1-smooth(.00048f,.0034f,range/(g.lens*plant.diameter));
        float w=.006f+.021f*(1-detail);
        float rib=1-smooth(.002f,w+.006f,s);
        float stain=noise(x*13.f,y*10.f)-.5f;
        float wave=y*(kind==Willow?13.f:6.4f)-s*(kind==Willow?12.f:4.6f)+1.6f*s*s;
        float veins=1-smooth(.006f,.066f+w,fabsf(fract(wave)-.5f));
        if(kind==Maple||kind==Linden){
            float a=fabsf(.77f*s-.63f*(y-.08f));
            float b=fabsf(.26f*s-.966f*(y-.08f));
            rib=fmaxf(rib,.8f*(1-smooth(.002f,w+.006f,fminf(a,b)))*(1-smooth(.39f,.78f,y)));
        }
        float edge=kind==Willow?s*6.7f:kind==Oak?s*3.34f:s*1.92f;
        float warm=sat(.72f*y+.31f*edge+.16f*stain);
        col=col*plant.tint*mix(V(.79f,.87f,.92f),V(1.18f,1.10f,.88f),warm);
        col=col*(1.f+.11f*stain);
        col+=V(.22f,.19f,.066f)*detail*(rib*(1.f-.63f*y)+.28f*veins);
        if(sw::active&&detail>.01f&&kind!=Willow){
            // Keep the curved silhouette, shadows and flex of the living leaf.
            int id=kind==Linden?sw::linden:kind==Oak?sw::oakleaf:sw::plane;
            float u=.25f+x*(kind==Oak?.54f:.385f),v=.422f-y*.354f;
            col=sw::paint(id,col,u,v,range/(g.lens*plant.diameter),.39f*detail);
        }
        if(back)col=col*V(1.085f,1.07f,.93f);
    }else if(part==9){
        tri.mat=Paint(col,Wood);
        return;
    }else if(part==1){
        // A pale rib, arcing secondary veins and a thin translucent margin.
        float w=.021f+.064f*(1-close);
        float mid=1-smooth(.009f,.027f+w,s);
        float wave=y*6.1f-1.43f*s+.45f*s*s;
        float vein=1-smooth(.013f,.088f+w,fabsf(fract(wave)-.5f));
        float edge=smooth(.83f,.99f,s);
        float stain=noise(3.5f*x+1.8f*y,8.7f*y)-.5f;
        col=col*mix(V(.72f,.79f,.85f),V(1.14f,1.06f,.81f),y);
        col=col*(.88f+stain*.31f+.055f*edge+.10f*s);
        col+=V(.182f,.153f,.044f)*(close*(mid+.29f*vein*(1-s))+.27f*edge);
        if(sw::active&&close>.01f){
            int id=plant.tint.y>.55f?sw::ivy:sw::alder;
            col=sw::paint(id,col,.25f+x*.17f,.422f-y*.35f,range/(g.lens*plant.diameter),.37f*close);
        }
        if(back)col=col*V(1.07f,1.045f,.96f);
    }else if(part==2||part==3){
        V tint=part==3?V(.995f,.922f,.762f):plant.tint;
        // Pigment pools deep in the throat. The fine radial striations fade
        // before they can shimmer. The unlit side retains some transmitted red.
        float ribs=cosf(17.f*x+2.4f*y+.73f*sinf(x*5));
        float throat=1-smooth(.11f,.61f,y+.058f*ribs);
        float lip=smooth(.74f,1.f,y+.085f*s);
        float veins=smooth(.66f,1.f,ribs)*close;
        V petal=mix(tint,tint*V(.74f,.405f,.57f)+V(.122f,.039f,.01f),throat);
        petal=mix(petal,V(1,.931f,.872f),.23f*lip+.11f*s*s);
        if(sw::active&&close>.01f){
            int id=tint.x>.81f?(tint.y>.68f?sw::daisy:sw::poppy):sw::violet;
            // Detail from the upper petals only; the flower centre is a
            // separate curved mesh, and the silhouette stays botanical.
            float4 dab=sw::fetch(id,.75f+.072f*x,.181f-.073f*y,range/(g.lens*plant.diameter));
            float tone=dot(sw::rgbAt(dab),V(.4f,.5f,.1f));
            petal=petal*(1.f+.31f*close*(tone-.52f*dab.w));
        }
        col=col*petal*((.818f+.106f*y-.187f*veins*(1-y)+.044f*lip+.056f*s*s)*(back?.92f:1.f));
    }else if(part==4){
        V rest=toWorld(frame,bind.a+bind.e*u+bind.f*v);
        col=col*(.72f+.30f*y+noise(rest.x*370.f+rest.y*238.f,rest.z*370.f)*.15f);
    }
    tri.mat=Paint(col,Botanical);
}
