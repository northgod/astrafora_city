#pragma once
__constant__ const Plant *gardenPlants;
__constant__ const LeafFace *gardenFaces;
D bool useModel(const Geo& g,const Plant& plant){
    V delta=g.eye-plant.frame.a;
    return dot(delta,delta)<g.gardenScale*plant.diameter*plant.diameter;
}
// A card texel always has two non-zero normal nibbles in the top byte.
// A detailed hit carries a one-based index into the model's triangle array.
__device__ __noinline__ void plantColour(const Geo& g,Tri& tri,unsigned face,V p,V d,V& n,float range){
    const Plant &plant=gardenPlants[plantIndex(tri.mat.mode)];
    const Tri &frame=plant.frame;
    const Tri &t=catalog[frame.mat.mode-Panel].tri[face-1];
    const LeafFace &a=gardenFaces[t.mat.mode];
    V offset=toLocal(frame,p-frame.a)-t.a;
    V normal=cross(t.e,t.f);
    float det=fmaxf(dot(normal,normal),1.e-20f);
    float u=sat(dot(cross(offset,t.f),normal)/det);
    float v=sat(dot(cross(t.e,offset),normal)/det);
    V q=(a.n+a.nu*u+a.nv*v)*frame.mat.albedo;
    n=unit(panelX(frame)*q.x+up(q.y)+facing(frame)*q.z);
    bool back=dot(d,n)>0;
    if(back)n=-n;
    V uv=a.uv+a.du*u+a.dv*v;
    float x=uv.x,y=sat(uv.y),s=fabsf(x);
    float close=1-smooth(.002f,.011f,range/(g.lens*plant.diameter));
    int part=int(uv.z);
    V col=t.mat.albedo;
    if(part==1){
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
        col=col*petal*((.818f+.106f*y-.187f*veins*(1-y)+.044f*lip+.056f*s*s)*(back?.92f:1.f));
    }else if(part==4){
        col=col*(.72f+.30f*y+noise(p.x*370.f+p.y*238.f,p.z*370.f)*.15f);
    }
    tri.mat=Paint(col,Botanical);
}
