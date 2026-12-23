#pragma once
// Bounded pools of light, evaluated only in these interiors. No additional
// entries in the city's per-ray light list, and no glow through party walls.
namespace booklight {
struct Room {float4 sill,axes,size;};
__constant__ Room frames[6];
extern "C" void bindCourt(int i,V p,V x,V z,float halfWidth,float depth,float opens,float closes,bool enabled){
    Room data{make_float4(p.x,p.y,p.z,enabled?1.f:0.f),make_float4(x.x,x.z,z.x,z.z),
              make_float4(halfWidth,depth,opens,closes)};
    check(cudaMemcpyToSymbol(frames,&data,sizeof(data),i*sizeof(data)));
}
D V rotateToRoom(int i,V d){
    auto a=frames[i].axes;
    return {d.x*a.x+d.z*a.y,d.y,d.x*a.z+d.z*a.w};
}
D V local(int i,V p){
    auto o=frames[i].sill;
    return rotateToRoom(i,p-V(o.x,o.y,o.z));
}
D int services(V p){
    auto a=frames[3].sill,b=frames[5].sill;
    if(!a.w)return -1;
    bool hill=fabsf(p.x-a.x)<64&&fabsf(p.z-a.z)<64;
    if(!hill&&(fabsf(p.x-b.x)>23||fabsf(p.z-b.z)>23))return -1;
    for(int i=hill?3:5;i<=(hill?4:5);i++){
        V q=local(i,p);
        if(q.y<-.014f||q.y>=5.39f||q.z<.01f||q.z>frames[i].size.y-.044f||
           fabsf(q.x)>=frames[i].size.x-.05f)continue;
        return i;
    }
    return -1;
}
D int room(V p){
    auto o=frames[0].sill;
    if(!o.w||fabsf(p.x-o.x)>42||fabsf(p.z-o.z)>42)return services(p);
    for(int i=0;i<3;i++){
        V q=local(i,p);
        if(q.y<-.012f||q.y>(i==2?13.41f:9.76f)||q.z<.01f||q.z>frames[i].size.y-.034f||
           fabsf(q.x)>frames[i].size.x-.03f)continue;
        float top=i<2?9.75f-.606f*fabsf(q.x):fabsf(q.x)<4.33f?13.4f-.818f*fabsf(q.x):9.93f-.449f*fabsf(q.x);
        if(q.y<top)return i;
    }
    return -1;
}
D bool lit(int i){
    const auto& sky=nocturne::clockFace.sky;
    return !sky.enabled||(sky.hour>=frames[i].size.z&&sky.hour<frames[i].size.w);
}
D bool lampOn(int i,V p){
    if(i<3||lit(i))return true;
    V q=local(i,p);
    if(i==3)return q.z<3.f&&q.x<0;
    if(i==4)return (q.x<0&&q.z<6.f)||(q.x>0&&q.z>7.f);
    return q.x<0||q.z<2;
}
D float pool(V delta,V normal,float radius){
    float d2=dot(delta,delta);
    return (.19f+.81f*sat(dot(normal,delta)*rsqrtf(.017f+d2)))/(radius+d2);
}
__device__ __noinline__ V illuminate(int i,V p,V normal,float night,float ao,V old,V sun){
    V q=local(i,p),n=rotateToRoom(i,normal);
    if(i>=3){
        bool day=lit(i);
        float edge=smooth(6.f,0.f,frames[i].size.x-fabsf(q.x));
        float sky=(.14f+.35f*edge+.185f*smooth(6,0,q.z))*(1-.97f*night);
        V fill=V(.71f,.81f,1.f)*sky*(.74f+.26f*n.y);
        float lamps=0;
        for(int k=0;k<4;k++){
            float x=k%2?5.4f:-5.4f,z=k<2?3.33f:8.38f;
            bool duty=i==3?k==0:i==4?(k==0||k==3):k==0;
            if(day||duty)lamps+=pool(V(x,3.51f,z)-q,n,1.21f)*(day?2.28f:i==3?.37f:3.84f);
        }
        if(i==4)lamps+=pool(V(-3.29f,1.565f,3.48f)-q,n,.59f)*.862f;
        if(i==4&&day)fill+=V(.19f,.86f,.87f)*(.622f*pool(V(.01f,2.19f,6.948f)-q,n,.86f));
        return sun+(old-sun)*(day?.71f:.42f)+(fill+V(1,.582f,.278f)*(lamps+(day?.083f:.013f)))*(.24f+.76f*ao);
    }
    float side=fabsf(q.x),nearWindow=smooth(5.1f,0.f,frames[i].size.x-side);
    float sky=.16f+.27f*nearWindow+.19f*smooth(7,0,q.z);
    V bounce=V(.74f,.83f,1.f)*(sky*(1.f-.962f*night)*(.68f+.32f*n.y));
    float poolLight=0;
    if(lit(i)){
        for(int t=-1;t<=1;t+=2){
            if(i==2){
                poolLight+=3.65f*pool(V(0,4.04f,5.9f+t*1.967f)-q,n,2);
                poolLight+=.544f*pool(V(t*1.374f,1.331f,6.111f)-q,n,.49f);
                poolLight+=2.71f*pool(V(t*7.382f,2.846f,q.z<6.793f?5.213f:8.373f)-q,n,1);
            }else poolLight+=3.77f*pool(V(2.507f*t,3.482f,3.45f)-q,n,1.52f);
        }
        if(i==1)bounce+=V(1,.283f,.054f)*(3.52f*pool(V(-2.56f,1.52f,7.623f)-q,n,.865f));
        bounce+=V(1,.562f,.247f)*(.069f+poolLight*(.737f+.726f*night));
    }
    return sun+(old-sun)*(lit(i)?.61f:.39f)+bounce*(.23f+.77f*ao);
}
}
