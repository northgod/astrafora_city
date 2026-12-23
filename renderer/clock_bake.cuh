#pragma once
// One-time survey. Exclude temporary market stalls, actors, clock hands,
// wind rigs and plant cards from the long-term architectural shadows.
namespace towerMap {
__global__ void measure(Geo g,const unsigned char* moving,V origin,const V* solar,Exposure* map){
    int k=blockIdx.x*blockDim.x+threadIdx.x;
    if(k>=cells)return;
    int face=k/area,i=k%W,j=(k/W)%H;
    V f=face==0?-astro::north():face==1?astro::east():face==2?astro::north():-astro::east();
    V u=face%2?astro::north():astro::east();
    float y=(height(j)+height(j+1))*.5f;
    V start=origin+u*at(i)+up(y)+f*20.f;
    float range=9.5f;
    auto& e=map[k];
    int hit=trace<true>(g,start,-f,range,false,nullptr,moving);
    if(hit<0)return;
    V surface=start-f*(range-.017f);
    e.depth=20.f-range;
    // A vertical ray measures the exposed shelf at a setback. Three
    // slants estimate the wind-driven rain that reaches the stone below.
    for(int t=0;t<3;t++){
        float limit=200;
        V incident=unit(up()+f*(.18f+.35f*t));
        if(trace<true>(g,surface,incident,limit,true,nullptr,moving)<0)e.rain+=1.f/3;
    }
    float limit=200;
    e.ledge=trace<true>(g,surface,up(),limit,true,nullptr,moving)<0?1.f:0.f;
    for(int b=0;b<bins;b++){
        float total=0;
        for(int h=0;h<rays;h++){
            V sun=solar[b*rays+h];
            float incidence=dot(f,sun);
            if(sun.y<=0||incidence<=0)continue;
            float toSky=1600;
            if(trace<true>(g,surface,sun,toSky,true,nullptr,moving)<0)
                total+=2*incidence*smooth(0,.09f,sun.y);
        }
        e.sun[b]=total;
    }
}
Sample* atlas=nullptr;
template<class T> struct Workspace {
    T* ptr=nullptr;
    explicit Workspace(size_t n){check(cudaMalloc((void**)&ptr,n*sizeof(T)));}
    ~Workspace(){cudaFree(ptr);}
    Workspace(const Workspace&)=delete;
};
}
void clockSurvey(V origin,const V* sky,towerMap::Exposure* out){
    using namespace towerMap;
    Workspace<V> raysGPU(bins*rays);
    Workspace<Exposure> grid(cells);
    check(cudaMemcpy(raysGPU.ptr,sky,bins*rays*sizeof(V),cudaMemcpyHostToDevice));
    check(cudaMemset(grid.ptr,0,sizeof(Exposure)*cells));
    measure<<<(cells+127)/128,128>>>(gpu,rigMask,origin,raysGPU.ptr,grid.ptr);
    check(cudaGetLastError());
    check(cudaMemcpy(out,grid.ptr,sizeof(Exposure)*cells,cudaMemcpyDeviceToHost));
}
void clockLayer(int age){
    if(age<0||age>=towerMap::stored||!towerMap::atlas)throw std::runtime_error("Invalid tower weather layer");
    auto* page=towerMap::atlas+age*towerMap::cells;
    check(cudaMemcpyToSymbol(towerExposure,&page,sizeof(page)));
}
void clockUpload(const towerMap::Sample* host){
    if(towerMap::atlas)throw std::runtime_error("Tower history already uploaded");
    towerMap::atlas=device<towerMap::Sample>(towerMap::cells*towerMap::stored,host);
    clockLayer(towerMap::layers-1);
}
