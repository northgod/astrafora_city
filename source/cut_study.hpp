#pragma once
namespace city::cut {
// The West reel and its sound mixer share five edit points at 24 fps.
constexpr double hours[]={8.58,9.32,10.42,16.01,17.48};
inline Camera lens(int i,float t){
    float u=smooth(angling::cuts[i]-.85f,angling::cuts[i+1]+.85f,t);
    switch(i){
    case 0:return {at(25+22*u,12.6f-5.4f*u,-13+7*u),at(116+6*u,4.11f,1),43};
    case 1:return {at(100+7.5f*u,1.64f-.58f*u,-2.52f),at(111+3*u,1.12f,-6.34f+2*u),54};
    case 2:return {at(361+12*u,2.22f,-.6f),at(391+4*u,3.87f,-14.9f),45};
    case 3:{
        float s=743+43*u;
        return {at(s,1.68f,0),at(s+18,2.35f,0),59};
    }
    default:return {at(1081+14*u,2.48f,-.25f),at(1110+9*u,4.1f,13),43};
    }
}
inline void preview(int width,int samples,const std::wstring& pipeId){
    int last=-1;auto a=bakery::town(3,astro::fullDate,hours[0]);
    intake::renderToPipe(width,samples,pipeId,angling::seconds,[&](float t){
        int i=angling::shot(t);
        if(i!=last){
            a=bakery::town(3,astro::fullDate,hours[i]);last=i;
            daybook::prepare(a);rain::skyClock=a.observation;
        }
        a.camera=lens(i,t);a.time=39+t;return a;
    });
}
inline void check(const Mesh& mesh,const wchar_t* record){
    float dz=0,ds=0,high=0,low=0,worst=0,dist=0,last=0;
    int probes=0;
    for(int i=0;i<=1606;i++){
        float s=fminf(1605.7f,float(i));
        float level=0;
        if(island.surface(axis(s),level)<256)throw std::runtime_error("Cut ran aground");
        if(i==0)high=level;
        if(i)worst=fmaxf(worst,level-last);
        low=last=level;
        for(float offset:{-11.f,0.f,11.f}){
            V here=at(s,0,offset);auto p=chart.locate(here);
            if(!island.waterAt(here)||p.reach<=0||!std::isfinite(p.phase())){
                printf("CUT shore probe %.3f z %.2f station %.4f fade %.4f\n",s,offset,p.s,p.reach);
                throw std::runtime_error("Cut projection outside water");
            }
            ds=fmaxf(ds,fabsf(p.s-s));dz=fmaxf(dz,fabsf(p.z-offset));probes++;
        }
        if(i)for(float z:{-1.75f,0.f,1.75f})for(float h:{.29f,2.15f}){
            float previous=float(i-1);
            V a=at(previous,axis(previous).y+h,z),b=at(s,axis(s).y+h,z);
            if(!mesh.clear(a,b,dist)){
                printf("CUT obstruction at %.3f z %.2f elevation %.3f\n",previous+dist,z,b.y);
                throw std::runtime_error("Cut obstructed at "+std::to_string(s));
            }
        }
    }
    printf("CUT %d wet probes, surface %.4f..%.4f, max rise/m %.5f, chart residual %.4f m along / %.4f m across\n",probes,high,low,worst,ds,dz);
    if(fabsf(high-.21f)>.012f||fabsf(low-.04f)>.012f||worst>.001f||ds>.35f||dz>.14f)
        throw std::runtime_error("Check the old-course datum");
    for(int i=0;i<angling::seconds*24;i++){
        float t=i/24.f;auto camera=lens(angling::shot(t),t);
        if(!mesh.clear(camera.eye,camera.eye+unit(camera.look-camera.eye)*.85f,dist))
            throw std::runtime_error("Course lens obstructed");
    }
    for(auto& e:points)if(!island.waterAt(at(e.s,0,e.z)))throw std::runtime_error("Bank sound off water");
    double rms[5]{};angling::stereo(record,lens,hours,39,rms);
    printf("CUT stereo RMS %.5f %.5f %.5f %.5f %.5f\n",rms[0],rms[1],rms[2],rms[3],rms[4]);
    for(double r:rms)if(!(r>.0001&&r<.38))throw std::runtime_error("Course sound");
    printf("CUT navigation, bridge openings and 576 camera samples PASS\n");
}
}
