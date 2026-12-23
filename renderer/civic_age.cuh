#pragma once
#include "tower_map.hpp"
__constant__ const towerMap::Sample* towerExposure;
namespace cityMap {
__constant__ State state;
// Slowly accumulating mineral deposits and grain loss, with both a
// fast wash and a deep component. No extra layer on the five-year study.
D float centuries(float wet,float flow){
    float years=fmaxf(0.f,float(state.years)-5);
    float dose=years*(.65f*wet+.77f*flow);
    return .48f*(1-expf(-.0125f*dose))+.52f*(1-expf(-.00176f*dose));
}
}
// Read the same stone on all frames. Normalized depth weights stop a
// wet sill from bleeding across a recess or into the space under the arch.
D float4 facadeHistory(float east,float north,float y,float r){
    bool ns=fabsf(north)>=fabsf(east);
    int facing=ns?(north>0?2:0):(east>0?1:3);
    float x=((ns?east:north)+18)*4-.5f,z=towerMap::row(y);
    int i=int(fl(x)),j=int(fl(z));
    float4 sum=make_float4(0,0,0,0);
    for(int b=0;b<=1;b++)for(int a=0;a<=1;a++){
        int xx=i+a,yy=j+b;
        if(xx<0||xx>=towerMap::W||yy<0||yy>=towerMap::H)continue;
        auto q=towerExposure[towerMap::index(facing,xx,yy)];
        float w=(1-fabsf(x-xx))*(1-fabsf(z-yy))*smooth(1.46f,.28f,fabsf(q.depth*.1f-r));
        sum.x+=w*q.moss;sum.y+=w*q.mark;sum.z+=w*q.damp;sum.w+=w;
    }
    float k=1.f/(255*fmaxf(.001f,sum.w));
    return make_float4(sum.x*k,sum.y*k,sum.z*k,smooth(.015f,.46f,sum.w));
}
// Surveyed metres are common to a camera on the pavement and a camera
// at the dial. Only the marked masonry of the civic group uses this pass.
__constant__ float3 towerFoot,councilDoor;
extern "C" void bindCivicStone(V p,V h){
    float3 a=make_float3(p.x,p.y,p.z),b=make_float3(h.x,h.y,h.z);
    check(cudaMemcpyToSymbol(towerFoot,&a,sizeof(a)));
    check(cudaMemcpyToSymbol(councilDoor,&b,sizeof(b)));
}
namespace limestone {
D float bell(float a,float r){return 1-smooth(r*.45f,r,fabsf(a));}
D float apron(float y,float sill,float height){
    return smooth(-.035f,.14f,sill-y)*smooth(height,0.f,sill-y);
}
}
__device__ __noinline__ V civicStone(int kind,V c,V p,V face,V &n,float &gloss,float repair,float seam,float distance,float fp){
    using namespace limestone;
    V q=p-V(towerFoot.x,towerFoot.y,towerFoot.z);
    float east=dot(q,astro::east()),north=dot(q,astro::north()),y=q.y;
    float x=fabsf(east),z=fabsf(north),r=fmaxf(x,z);
    float near=smooth(65.f,8.f,distance),fine=smooth(.039f,.0015f,fp);
    float diffuse=smooth(280.f,130.f,distance);
    float rough=noise(east*1.73f+y*1.3f,north*1.37f-y*1.3f);
    if(kind==CivicLapis){
        float radius=sqrtf(x*x+z*z);
        float ring=grid(radius*1.168f),joins=grid(atan2f(east,north)*(24/pi))*radius;
        float seam=smooth(.016f+fp*1.07f,.002f,fminf(ring,joins))*.44f;
        float polish=smooth(3.2f,.4f,fminf(x,z)+.36f*rough);
        gloss+=.37f*polish;
        float mineral=noise(east*4+rough,north*3+rough);
        return mix(c,V(.108f,.154f,.173f),polish*.46f)*(1-seam)*(.69f+.31f*rough+.29f*mineral);
    }
    const bool horizontal=fabsf(face.y)>.78f;
    const bool front=fabsf(dot(astro::north(),face))>fabsf(dot(astro::east(),face));
    float u=horizontal?east:front?east:north,v=horizontal?north:y;
    float out=horizontal?y:front?north:east;
    float brush=noise(u*.391f+out*.17f,v*.436f);
    float fleck=fine>0?noise(33*u+rough*1.62f,35*v-out):.5f;
    float sand=near>0?noise(12*u+.3f*fleck,v*8.5f+out*3):.5f;
    float powder=(sand-.5f)*near+(fleck-.5f)*fine;
    float wear=.48f*brush+.38f*rough+.14f*sand;
    if(kind==CivicStep){
        float a=fabsf(dot(p-V(councilDoor.x,councilDoor.y,councilDoor.z),astro::east()));
        float treads=bell(a-1.21f,1.33f)+bell(a,1.31f)*.36f;
        float end=smooth(3.65f,5.4f,a+.42f*wear);
        float dusty=smooth(.32f,.77f,wear)*end;
        float eroded=treads*(.48f+.46f*wear);
        c=c*(1-.29f*end-.44f*dusty+.156f*powder);
        c=mix(c,V(.64f,.532f,.411f),.56f*eroded);
        gloss+=.35f*eroded;
        if(horizontal)n=unit(mix(n,face,.49f*eroded));
        return c*V(1-.32f*dusty,1-.184f*dusty,1-.41f*dusty);
    }
    if(r<12.27f&&y<.13f&&horizontal)return c*(.91f+.158f*wear);
    // Projecting courses stop rain. Blackening in their shelter breaks
    // up where a joint leaks. At the foot, capillary damp and green growth
    // collect beside piers; hands and shoulders keep the arch jambs clear.
    float drip=0,contact=0,lee=0;
    if(r<20.2f){
        float b=fminf(x,z);
        float bands=apron(y,15.37f,3.6f)+apron(y,31.56f,3.22f)+apron(y,84.67f,5.7f)
                   +apron(y,90.51f,2.34f)+apron(y,118.36f,4.32f)+apron(y,124.12f,2.5f);
        bands+=apron(y,4.05f,2.83f)*bell(b-10.67f,3.35f)+apron(y,7.12f,2.43f)*bell(b-6.33f,1.66f);
        float channel=bell(b-8.03f,.414f)+bell(b-13.03f,.61f)+bell(b-5.91f,.32f);
        drip=channel*(apron(y,5.22f,4.92f)+apron(y,19.75f,3.91f))+.92f*bands;
        drip+=apron(y,3.873f,3.38f)*(.66f*bell(b-8.32f,.74f)+.74f*bell(b-12.74f,.81f));
        drip+=apron(y,1.028f,.91f)*.671f;
        lee=.48f*bands+apron(y,1.015f,.31f)*.39f;
        contact=bell(b-5.71f,1.28f)*bell(y-1.144f,.75f)*smooth(12.f,14.58f,r);
    }else if(east>31&&north>40){
        float d=dot(p-V(councilDoor.x,councilDoor.y,councilDoor.z),astro::east());
        float bay=fabsf(d-10.f*roundf(.1f*d));
        float bands=apron(y,1.04f,.92f)+apron(y,8.21f,2.7f)+apron(y,10.38f,2.4f)
                   +apron(y,30.36f,6.1f)+apron(y,34.32f,3.92f);
        drip=.65f*bands+bell(bay-1.57f,.55f)*apron(y,12.2f,4.f)+bell(bay-2.76f,.4f)*apron(y,2.35f,2.f);
        lee=.49f*bands;
        contact=bell(fabsf(d)-4.03f,.64f)*bell(y-2.79f,.71f);
    }else if(east< -42&&z<31){
        drip=apron(y,5.1f,4.1f)+apron(y,10.f,3.f);
        lee=.41f*drip;
        contact=bell(east+45.4f,1.61f)*bell(y-1.06f,.83f);
    }
    float rivulet=noise(5.74f*u+.273f*rough+out,.52f*y+.11f*sand);
    float streak=smooth(.452f,.743f,.49f*rivulet+.25f*brush+.26f*sand+.05f*powder);
    float wash=(.22f+.82f*streak)*drip;
    float tide=1-smooth(.08f,.67f+.91f*brush,y+.19f*(.57f-wear)+.061f*powder);
    float moss=tide*smooth(.354f,.665f,.53f*wear+.245f*rivulet+.225f*sand+.115f*powder);
    V leaf=V(.086f,.123f,.051f)*(.632f+wear);
    if(towerExposure&&r>10.5f&&r<19.f&&y>=0&&y<140){
        float4 age=facadeHistory(east,north,y,r);
        if(age.w>0){
            float intact=1-.81f*contact;
            // The simulation resolves a group of stones. Split it into
            // colonies following real mortar, with paler tips at the edges.
            float grit=0,tuft=0;
            if(near>0&&age.x>.025f){
                tuft=tooth(u+.052f*sand,v+.043f*fleck,fp,19.f);
                grit=tooth(u+.011f*fleck,v+.02f*sand,fp,73.f);
            }
            float cluster=.26f*(rough-.5f)+.30f*(rivulet-.5f)+.24f*(sand-.5f)+.13f*powder;
            float site=cluster+near*(.18f*tuft+.19f*grit)+.208f*seam;
            float edge=site+.71f*(age.x-.658f)+.17f*(age.z-.58f);
            float spread=.065f+.16f*(1-fine);
            float velvet=smooth(.054f-spread,.054f+spread,edge);
            float growth=age.x*(.096f+.96f*velvet)*intact;
            float tips=sat(1.04f-.93f*velvet+.32f*fleck+.68f*grit);
            V green=mix(V(.054f,.091f,.032f),V(.232f,.291f,.072f),tips);
            leaf=mix(leaf,green*(1.03f+.6f*tuft+.87f*grit-.49f*seam),age.w);
            float vein=smooth(.48f,.73f,rivulet+.17f*tuft);
            float rains=age.y*(.16f+1.18f*streak+.39f*vein)*(.47f+.53f*sat(drip));
            if(cityMap::state.years>5){
                float patina=cityMap::centuries(age.z,age.y)*intact*age.w;
                float pits=smooth(.45f,.78f,.5f*rough+.3f*sand+.2f*brush+.12f*grit+.28f*seam);
                c=mix(c,c*V(.67f,.59f,.52f),patina*(.41f+.56f*vein+.61f*pits));
                c=mix(c,V(.68f,.606f,.454f),patina*.48f*smooth(.51f,.83f,brush+.17f*sand)*(1-pits));
                rains+=patina*(.34f*vein+.38f*pits);
            }
            moss=moss*(1-age.w)+age.w*sat(growth);
            wash=wash*(1-age.w)+age.w*rains;
            tide=tide*(1-age.w)+age.w*age.z*(.5f+.6f*wear);
            lee*=1-age.w*.49f;
        }
    }
    if(horizontal){wash*=.21f;lee=0;contact=0;moss*=.49f;}
    float soot=sat((.321f*lee+.49f*wash+.32f*tide+.192f*(1-wear))*(1-.84f*contact));
    V old=c*(1.f-.821f*soot+.123f*powder+.16f*(rough-.5f));
    old=old*V(1+.047f*brush,1-.047f*soot,1-.14f*soot);
    old=mix(old,leaf,.845f*moss);
    // A replacement has less soot than the next stone, with the same
    // surrounding joints. Old white mortar is left visible at its edges.
    if(repair>0&&!horizontal&&kind==CivicBlock&&y<11.5f){
        V cut=mix(c,V(.687f,.593f,.437f),.195f)*(.946f+.136f*wear+.095f*powder);
        old=mix(old,cut,near*repair*.815f);
    }
    gloss=gloss*(1-.84f*soot)+.354f*contact*near;
    return mix(c,old,diffuse);
}
