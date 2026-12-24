#pragma once
// Baked against the post-BVH triangle order. No adjacency mesh, geometry
// duplication or per-frame visibility rays. Reverse sides stay unwritten.
namespace cityMap {
Face* survey=nullptr;
towerMap::Sample* pages=nullptr;
constexpr int seasons=4,hours=6;
D bool dryTarget(int k){
    return !(k==Town||k==Stone||k==CivicBlock||k==CivicCarving||k==CivicStep||
             k==Wall||k==Marble||k==Brick||k==Shingle||k==Wood||k==Street);
}
D bool clearSky(Geo g,const unsigned char* moving,V p,V d){
    float length=1600.f;
    return trace<true>(g,p,d,length,true,nullptr,moving)<0;
}
// Use the middle of the common diagonal for the two halves of a rectangular
// panel, independent of the triangle winding. Small bevels need no survey.
__global__ void inspect(Geo g,const unsigned char *moving,int start,int end,
                        V clock,const V* sky,Face* data){
    int i=start+blockIdx.x*blockDim.x+threadIdx.x;
    if(i>=end)return;
    data[i]={};
    if(moving[i])return;
    const Tri& tri=g.tris[i];
    int k=tri.mat.mode,lot=readHouse(k);
    if(k==IgnisSilk){
        int material=loom::index(tri.mat.albedo);
        if(material<loom::Oak||material>loom::TileRoof)return;
        k=loom::response(material);
    }
    if(dryTarget(k))return;
    V normal=cross(tri.e,tri.f);
    float area2=dot(normal,normal);
    if(area2<(k==Wood?.0036f:.000081f))return;
    normal=unit(normal);
    V span=tri.e-tri.f;
    float a=dot(tri.e,tri.e),b=dot(tri.f,tri.f),c=dot(span,span);
    V diagonal=(c>=a&&c>=b)?span:(a>b?tri.e:tri.f);
    V centre=tri.a+((c>=a&&c>=b)?tri.e+tri.f:diagonal)*.5f;
    // Always visit the same end of a shared diagonal first.
    if(fabsf(diagonal.x)>fabsf(diagonal.z)?diagonal.x<0:diagonal.z<0)diagonal=-diagonal;
    if(k==CivicBlock||k==CivicCarving){
        V q=centre-clock;
        if(fmaxf(fabsf(dot(q,astro::north())),fabsf(dot(q,astro::east())))<20.2f&&q.y<140.f)return;
    }
    bool flat=fabsf(normal.y)>.78f;
    int side=normal.y>=0?1:-1;
    if(lot>=0&&!flat){
        const auto& address=houseData[lot];
        V toFace=centre-address.p;
        if(address.trade!=-2)toFace=toFace+address.f*(address.depth*.5f);
        side=dot(normal,V(toFace.x,0,toFace.z))>=0?1:-1;
    }
    int best=0;
    V p,n;
    bool overhead=false;
    // Large panels may have a window or a chimney right on the midpoint.
    // Try two more positions before classing an entire wall as sheltered.
    int faces=flat?1:2;
    for(int attempt=0;attempt<(area2>4.f?3:1)*faces;attempt++){
        int spot=attempt/faces;
        if(spot&&best)break;
        V f=normal*float(attempt%faces?-side:side);
        V startPoint=centre+f*.012f+diagonal*(spot==0?0.f:spot==1?.293f:-.293f);
        V out=flat?astro::north():unit(V(f.x,0,f.z));
        bool open=clearSky(g,moving,startPoint,up());
        if(flat&&!open)continue;
        int rain=0;
        for(int r=0;r<slants-1;r++){
            V lean=flat?(r==0?out:r==1?astro::east():-out):out;
            V incoming=unit(up()+lean*(.21f+.34f*r));
            if(dot(f,incoming)>0&&clearSky(g,moving,startPoint,incoming))++rain;
        }
        int score=rain*2+int(open);
        if(score>best){best=score;p=startPoint;n=f;overhead=open;}
        if(best>=6)break;
    }
    if(!best){
        // The simplified outer houses have only an exterior shell. Even
        // a blind party wall has a plinth in contact with damp ground.
        // No direct sun, driven rain or roof discharge reaches that wall.
        if(lot>=0&&k==Town&&!flat){
            float foot=houseData[lot].p.y;
            data[i]={short(side*(1+key(0,0,0,0))),short(roundf(foot*32.f))};
        }
        return;
    }
    float light=0;
    for(int s=0;s<seasons*hours;s++){
        V d=sky[s];float incidence=dot(n,d);
        if(incidence>0&&d.y>0&&clearSky(g,moving,p,d))
            light+=incidence*smooth(0,.09f,d.y)*(2.5f/seasons);
    }
    int bin=int(sat(light/10.f)*(solar-1)+.5f);
    int direction=flat?8:int(floorf(atan2f(dot(n,astro::east()),-dot(n,astro::north()))*(4.f/pi)+8.5f))%8;
    float pavement=centre.y-16.f;
    int ledge=0;
    if(!flat){
        float down=32.f;
        int ground=trace<true>(g,p,-up(),down,false,nullptr,moving);
        if(ground>=0)pavement=p.y-down;
        if(lot>=0)pavement=houseData[lot].p.y;
        float above=3.5f;
        if(!overhead&&trace<true>(g,p,up(),above,false,nullptr,moving)>=0)ledge=above<1.3f?2:1;
    }
    int packed=1+key(direction,bin,best/2,ledge);
    data[i]={short(dot(n,normal)>0?packed:-packed),short(roundf(fmaxf(-1023.f,fminf(1023.f,pavement))*32.f))};
}
void releaseClimate(){
    cudaFree(survey);survey=nullptr;
    cudaFree(pages);pages=nullptr;
}
}
void cityInspect(int total,V clock,const V *sky,cityMap::Face* verify){
    using namespace cityMap;
    if(survey||total<=0)throw std::runtime_error("Invalid street weather survey");
    // Movable addresses in the detail pool must never inherit the previous
    // occupant's rain survey. Only the permanent envelope collects weather.
    if(stagePool.leaves){
        if(verify)throw std::runtime_error("Use permanent layout for full weather audit");
        total=stagePool.fixedTris;
    }
    survey=device<Face>(total+stagePool.roomTris);
    if(stagePool.roomTris)check(cudaMemset(survey+total,0,sizeof(Face)*stagePool.roomTris));
    towerMap::Workspace<V> light(seasons*hours);
    check(cudaMemcpy(light.ptr,sky,sizeof(V)*seasons*hours,cudaMemcpyHostToDevice));
    for(int i=0;i<total;i+=262144){
        int end=std::min(i+262144,total);
        inspect<<<(end-i+127)/128,128>>>(gpu,rigMask,i,end,clock,light.ptr,survey);
        check(cudaGetLastError());
    }
    if(verify)check(cudaMemcpy(verify,survey,total*sizeof(Face),cudaMemcpyDeviceToHost));
    else check(cudaDeviceSynchronize());
}
void cityUpload(const towerMap::Sample* table){
    if(cityMap::pages)throw std::runtime_error("Climate already uploaded");
    cityMap::pages=device<towerMap::Sample>(cityMap::count*towerMap::stored,table);
}
void cityLayer(int page,int years){
    if(page<0||page>=towerMap::stored||!cityMap::survey||!cityMap::pages)
        throw std::runtime_error("Invalid street weather layer");
    cityMap::State current{cityMap::survey,cityMap::pages+page*cityMap::count,years};
    check(cudaMemcpyToSymbol(cityMap::state,&current,sizeof(current)));
}
