#pragma once
// Only the shop on the school route has an open ground floor. Do not put
// its lamps into the global loop over all the lamps in the city.
namespace bookseller {
__constant__ float4 bounds;
static float4 reach{};
extern "C" void bindBookseller(V centre,bool enabled){
    reach=make_float4(centre.x,centre.y,centre.z,enabled?1.f:0.f);
    check(cudaMemcpyToSymbol(bounds,&reach,sizeof(reach)));
}
static float range(V eye){
    if(!reach.w)return 1.e8f;
    return fmaxf(0.f,len(eye-V(reach.x,reach.y,reach.z))-6.5f);
}
D bool nearShop(V p){
    return bounds.w&&fabsf(p.x-bounds.x)<7.4f&&fabsf(p.z-bounds.z)<7.4f&&
           fabsf(p.y-bounds.y)<1.57f&&guild::bookshop>=0;
}
D V point(V p){return localHouse(houseData[guild::bookshop],p)-up(rise);}
D bool inside(V p){
    if(!nearShop(p))return false;
    V q=point(p);
    return q.z<-.012f&&q.z>-rear+.047f&&fabsf(q.x)<4.732f&&q.y>=-.018f&&q.y<2.953f;
}
D bool lit(){
    const auto& sky=nocturne::clockFace.sky;
    return !sky.enabled||open(sky.hour);
}
// The same pair of triangles always starts at the bottom left of a spine.
// Recover the slant of a leaning volume before looking up the eight dyes.
__device__ __noinline__ V binding(const Tri& tri,V p,V base,float fp,float distance){
    V u=tri.e.y<.001f?tri.e:tri.e-tri.f;
    V v=tri.e.y<.001f?tri.f-tri.e:tri.f;
    float w2=dot(u,u);
    if(v.y<.20f||v.y>.322f||w2<.0017f||w2>.0074f||fabsf(u.y)>.0001f)return base;
    V a=p-tri.a;
    float y=a.y/v.y,x=dot(a-v*y,u)/w2;
    int i=scramble(int(floorf(tri.a.x*477))+int(floorf(tri.a.z*913))+int(tri.a.y*100))&7;
    return sw::enamel(sw::spines,base,(i+.036f+.928f*x)*.125f,1-y,
                      fminf(.024f,fp/v.y),.75f*sw::fade(distance,fp)*smooth(.015f,.005f,fp));
}
// Three covers already used at this address, now upright on the outer ledge.
// Test just the printed plane. A card in front of a book must stay unprinted.
__device__ __noinline__ V display(V p,V base,float fp,float dist,float& gloss){
    V a=point(p);
    if(a.z<.838f||a.z>1.015f||a.y<.866f||a.y>1.286f)return base;
    int i=int(roundf((a.x-cover(0).x)/.329f));
    if(abs(i)>1)return base;
    V r=a-cover(i);
    float x=.5f+r.x/.276f,y=.5f-(r.y*lift-r.z*tilt)/.4f;
    if(x<0||x>1||y<0||y>1||fabsf(r.y*tilt+r.z*lift-.027f)>.00038f)return base;
    int id=loom::Herbal+i+1;
    if(!loom::library[id].handle)return base;
    V dye=guild::pigment(id,x,y,fp*3.1f);
    float foil=smooth(.45f,.78f,dye.x)*smooth(.24f,.64f,dye.y);
    // A reader can still distinguish the colour plates from across the
    // road. Let the mip filter merge the fine lines before losing the art.
    float w=smooth(18.f,11.f,dist)*smooth(.053f,.022f,fp);
    gloss=gloss*(1-w)+w*(.14f+.68f*foil);
    return mix(base,dye*dye*1.22f+V(.13f,.058f,.013f)*foil,w);
}
// Three small pools of amber, a cool wash from the open bays and one
// short contact ray towards the strongest light on a nearby surface.
__device__ __noinline__ V light(const Geo& g,V p,V origin,V n,float night,V old,V sun,float ao,float dist,bool close){
    if(!lit())return old*.36f;
    V q=point(p),axis=houseData[guild::bookshop].f;
    V normal(dot(n,V(-axis.z,0,axis.x)),n.y,dot(n,axis));
    float sum=0,best=0,second=0;V key{};
    for(int i=0;i<3;i++){
        V d=pendant(i)-q;
        float d2=dot(d,d),facing=sat(dot(normal,d)*rsqrtf(.025f+d2));
        float intensity=(.16f+.84f*facing)*smooth(-.53f,.31f,d.y)/(.86f+d2);
        sum+=intensity;
        if(intensity>best){second=best;best=intensity;key=d;}
        else second=fmaxf(second,intensity);
    }
    if(close&&best>.059f&&q.y<2.13f){
        V ray=axis*key.z+V(-axis.z,0,axis.x)*key.x+up(key.y);
        // End outside the brass rim. Blend out at equal influence so a
        // change of the nearest emitter cannot draw a line across the floor.
        float stop=len(ray)-.315f;
        if(stop>.024f&&trace(g,origin,unit(ray),stop,true)>=0)
            sum-=.73f*best*smooth(10,6,dist)*smooth(.059f,.141f,best-second);
    }
    float daylight=(1-.96f*night)*smooth(-7.9f,.12f,q.z)*(.28f+.72f*sat(.45f+normal.z));
    float local=.24f+.76f*ao;
    return sun+.58f*(old-sun)+local*(V(.54f,.73f,1.02f)*daylight*.568f+
           V(1,.56f,.24f)*(sum*(2.39f+1.85f*night)+.117f));
}
// Dry, feathered wear in the walking line. The exterior rain streaks
// belong on the outer boards, never on the type, sewing frame or drawers.
D V wear(V base,V p,float& gloss){
    V a=point(p);
    if(fabsf(a.y)>.01f)return base;
    float grain=noise(a.x*8.1f,a.z*1.7f);
    float x=a.x+3.26f+.14f*sinf(a.z*1.9f)+.128f*grain;
    float aisle=smooth(.86f,.04f,fabsf(x))*smooth(-7.2f,-2.2f,a.z);
    float chair=fabsf(fabsf(a.x-2.938f)-.552f);
    float arc=smooth(.055f,.007f,fabsf(sqrtf(chair*chair+(a.z+1.835f)*(a.z+1.835f))-.219f+.016f*grain));
    gloss+=.22f*aisle;
    return base*mix(V(1),V(1.24f,1.29f,1.31f),aisle)*(.92f+.12f*grain-.26f*arc);
}
}
