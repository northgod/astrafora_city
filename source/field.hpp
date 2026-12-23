#pragma once
// East/north metres relative to the central tower. Rendering is in the original bridge frame.
const V E(S::cs,0,S::sn),N(-S::sn,0,S::cs);
V world(float east,float north,float h=0){return flat(S::clock)+E*east+N*north+up(h);}
V radial(float a){return E*sinf(a)-N*cosf(a);}
float radiusOf(V p){return len(flat(p-S::clock));}
float sq(V p){return p.x*p.x+p.z*p.z;}
float factor(V p,V a,V b){V d=flat(b-a);return sat(dot(p-a,d)/fmaxf(sq(d),.0001f));}
float nearLine(V p,V a,V b){return sqrtf(sq(mix(a,b,factor(p,a,b))-p));}
const V campusPath[]={S::gate,S::terrace,S::quad,world(-160,-189,54)};
const V axisPath[]={S::south,S::approach2,S::carriageS,S::carriageN,S::radial,S::radialMid,S::carriage3,S::carriage4,world(0,-310,46),world(0,-151,57),world(0,-42,71)};
struct Route{
    const wchar_t* title;std::vector<V> path;float length=0;
    template<size_t n>Route(const wchar_t* label,const V(&a)[n]):title(label),path(a,a+n){
        for(int i=1;i<int(n);i++)length+=len(path[i]-path[i-1]);
    }
    float boatRadius=0,level=0;
    bool afloat=false;
    Route(const wchar_t* label,float r,float water):title(label),boatRadius(r),level(water){
        length=tau*r;
        for(int i=0;i<=360;i++)path.push_back(flat(S::clock)+radial(tau*i/360.f-.32f)*r+up(level));
    }
    V point(float t)const{
        if(boatRadius>0)return flat(S::clock)+radial(t/boatRadius-.32f)*boatRadius+up(level);
        if(t<0)return path.front()+unit(path[1]-path.front())*t;
        for(size_t j=1;j<path.size();j++){
            V a=path[j-1],b=path[j];float l=len(b-a);
            if(t<=l||j==path.size()-1)return mix(a,b,t/l);
            t-=l;
        }
        return path.back();
    }
};
// Legacy-only radial endpoints. Current routes come from the island at setup.
const V eastWay[]={world(1680,0,5),world(945,0,5),world(403,0,43),world(42,0,72)};
const V northWay[]={world(0,1680,5),world(0,945,5),world(0,403,43),world(0,42,72)};
const V westWay[]={world(-1680,0,5),world(-945,0,5),world(-403,0,43),world(-42,0,72)};
const V country[]={S::fair,world(-212,-1936,5),world(-427,-1964,5),world(-864,-1990,5),
    world(-1236,-2108,5),world(-1648,-2080,12),world(-1832,-2033,58),
    world(-1948,-1974,88),world(-2054,-1935,97),world(-2090,-1885,97)};
float toCountry(V p){
    float d=1e6f;
    if(dot(p-S::clock,N)>-1800||dot(p-S::clock,E)>0)return d;
    for(size_t i=1;i<std::size(country);i++)d=fminf(d,nearLine(p,country[i-1],country[i]));
    return d;
}
Route routes[]={
    {L"イグニス寮 → 正門",S::path_ignis},{L"アズライト寮 → 正門",S::path_azurite},
    {L"クロノス寮 → 正門",S::path_chronos},{L"南門 → 朝市 → 正門",S::path_arrival},
    {L"南門 → 門外の市",S::path_toFair},{L"正門 → 中庭 → 北棟",campusPath},
    {L"南門 → 白い時計塔",axisPath},
    {L"東門 → 白い時計塔",eastWay},{L"北門 → 白い時計塔",northWay},{L"西門 → 白い時計塔",westWay},
    {L"内環運河 一周",S::radius-5.35f,0.f},{L"外環の川 一周",S::moat-10.f,S::riverLevel},
    {L"門外の市 → 西南の実技校",country}
};
constexpr int routeCount=sizeof(routes)/sizeof(Route);
struct Link{V a,b;float width;};
std::vector<Link> network;
float nearest(V p){
    float q=1e12f;
    for(auto &s:network){V d=p-mix(s.a,s.b,factor(p,s.a,s.b));q=fminf(q,sq(d));}
    return sqrtf(q);
}
float armDist(V p){
    if(dot(p-S::clock,E)<100||dot(p-S::clock,E)>300||radiusOf(p)<923)return 1e4f;
    float d=1e4f;
    for(int i=1;i<int(std::size(S::harbor));i++)d=fminf(d,nearLine(p,S::harbor[i-1],S::harbor[i]));
    return d;
}
float envelope(float r){
    if(r<108)return 72;
    if(r<260)return 72-(r-108)*.115f;
    if(r<500)return 54.52f-(r-260)*.079f;
    if(r<910)return 35.56f-(r-500)*.07454f;
    if(r<980)return 5;
    return 5+6*smooth(974,1220,r)*(1-smooth(1300,1650,r));
}
float designHeight(V p,float r,float &offset){
    float h=envelope(r),d=1e5f;
    float g=h;
    if(r>1840){
        float a=sqrtf(sq(p-S::annex));
        h=5+1.8f*sinf(.013f*p.x)*cosf(.016f*p.z)+92*(1-smooth(155,545,a));
        if(a<164)h=97;
    }
    if(dot(p-S::clock,N)<40&&p.x>-540&&p.x<745){
        float sum=0,weight=0;
        for(auto &s:network){
            V t=mix(s.a,s.b,factor(p,s.a,s.b));
            float q=sq(p-t);if(q>19600)continue;
            float dist=sqrtf(q);d=fminf(d,dist);
            float w=1/((24+q)*(24+q));
            sum+=t.y*w;weight+=w;
        }
        if(weight>0)g=sum/weight;
        h+= (g-h)*(1-smooth(12,98,d));
        if(sq(p-S::basin)<625)h+=(8-h)*(1-smooth(15,25,sqrtf(sq(p-S::basin))));
        if(sq(p-S::stairFoot)<1300){
            float t=factor(p,S::stairTop,S::stairFoot);
            float distance=nearLine(p,S::stairTop,S::stairFoot);
            float target=17-5*t-.38f*smooth(0,.22f,t)*smooth(1,.78f,t);
            h+=(target-h)*(1-smooth(7,14,distance));
        }
        for(V spot:{S::ignis,S::azurite,S::chronos,S::gate,S::arena,S::library,S::bench,S::quad,S::market}){
            float rad=sqrtf(sq(p-spot)),a=spot.x==S::arena.x?37.f:9.f;
            h+=(spot.y-h)*(1-smooth(a,a+18,rad));
        }
    }
    if(r<1800){
        h+=(5-h)*(1-smooth(12,37,fabsf(r-S::radius)));
        h+=(5-h)*smooth(1650,1700,r);
    }
    float arm=armDist(p);
    if(arm<21&&r>953)h+=(-2-h)*(1-smooth(S::armWidth/2-2,S::armWidth/2+4,arm));
    // The roads meet a level stone apron, rather than pulling the centre
    // of the terrace down to the grade of the southern approach.
    if(!previousTown&&r<56)h=S::clock.y+(h-S::clock.y)*smooth(28,56,r);
    if(!previousTown&&r>56&&r<154){
        // The lowest civic riser lands on a level forecourt across its
        // whole width. The grade resumes to the east of the buttresses.
        V d=p-S::civic;
        float apron=smooth(35,16,fabsf(dot(d,E)))*smooth(30,16,fabsf(dot(d,N)+15));
        h+=(S::civic.y-h)*apron;
    }
    offset=d;
    return h;
}
#include "west_plan.hpp"
#include "mill_plan.hpp"
#include "island.hpp"
// Keep the annular mesh only for historical preview files.
struct Terrain{
    static constexpr int count=1152;
    std::vector<float> rings;std::vector<V> points;
    int nr=0;
    int at(int col,int row)const{return (col%count)*nr+row;}
    const V& p(int col,int row)const{return points[at(col,row)];}
    void setup(){
        for(int i=0;i<7;i++){
            auto& path=routes[i].path;
            for(int j=1;j<int(path.size());j++){
                V a=path[j-1],b=path[j];bool repeat=false;
                for(auto &x:network)if(sq(x.a-a)+sq(x.b-b)<.001f)repeat=true;
                if(!repeat)network.push_back({a,b,i==6?20.f:12.f});
            }
        }
        if(!previousTown){island.read();return;}
        for(float t=0;t<250;t+=14)rings.push_back(t);
        for(float t=250;t<800;t+=7)rings.push_back(t);
        for(float t=800;t<932;t+=4)rings.push_back(t);
        rings.push_back(S::radius-S::waterWidth/2);rings.push_back(S::radius+S::waterWidth/2);
        for(float t=960;t<1270;t+=4)rings.push_back(t);
        for(float t=1270;t<1670;t+=9)rings.push_back(t);
        for(float r:{S::outer,S::moat-S::moatWidth*.5f,S::moat+S::moatWidth*.5f,1860.f,1900.f})rings.push_back(r);
        for(float r=1920;r<3000;r+=19)rings.push_back(r);
        for(float r:{3010.f,3160.f,3340.f,3660.f,4250.f,5050.f,7400.f})rings.push_back(r);
        nr=int(rings.size());points.resize(nr*count);
        for(int c=0;c<count;c++){
            V v=radial(tau*c/count);
            for(int i=0;i<nr;i++){
                float r=rings[i],off;V b=flat(S::clock)+v*r;
                points[at(c,i)]=b+up(designHeight(b,r,off));
            }
        }
    }
    float floor(V pos)const{
        if(!previousTown){
            float y=-3;
            island.surface(pos,y);
            return y;
        }
        V d=flat(pos-S::clock);float r=len(d);if(r<.001f)return 72;
        float t=atan2f(dot(d,E),-dot(d,N));if(t<0)t+=tau;
        int c=std::min(count-1,int(t*count/tau));float u=t-c*(tau/count),span=tau/count;
        float q=r*sinf(span-u)/sinf(span),s=r*sinf(u)/sinf(span);
        r=q+s;
        int j=std::clamp(int(std::upper_bound(rings.begin(),rings.end(),r)-rings.begin())-1,0,nr-2);
        float f=sat((r-rings[j])/(rings[j+1]-rings[j]));
        V a=p(c,j),b=p(c+1,j),e=p(c+1,j+1),k=p(c,j+1);
        if(s<rings[j+1]*f||j==0)return a.y*(1-f)+e.y*(s/rings[j+1])+k.y*(f-s/rings[j+1]);
        return e.y*f+b.y*((s-rings[j+1]*f)/rings[j])+a.y*(1-f-(s-rings[j+1]*f)/rings[j]);
    }
};
Terrain terrain;
float height(float x,float z){return terrain.floor(V(x,0,z));}
V ground(float x,float z){return V(x,height(x,z),z);}
V on(V p){return ground(p.x,p.z);}
float routeFloor(V p){
    float r=radiusOf(p);
    if(previousTown&&(fabsf(r-S::radius)<11.6f||fabsf(r-S::moat)<64))return 5;
    if(!previousTown&&(nearLine(p,S::bridgeS,S::bridgeN)<S::bridgeWidth*.5f||
        nearLine(p,S::carriageS,S::carriageN)<S::carriageWidth*.5f))return 5;
    float h=terrain.floor(p);
    if(!previousTown)h=island.crossing(p,h);
    float stair=nearLine(p,S::stairTop,S::stairFoot);
    if(stair<14.f){
        float y=17-5*factor(p,S::stairTop,S::stairFoot);
        if(stair<6)h=fmaxf(h,y);
    }
    return h;
}
V eyeAt(int id,float t){
    V v=routes[id].point(t);
    if(routes[id].boatRadius>0)return v+up(1.56f);
    if(routes[id].afloat)return on(v)+up(1.56f);
    return flat(v)+up(routeFloor(v)+1.56f);
}
Camera track(int id,float t,int sign=1){
    V eye=eyeAt(id,t),a=routes[id].point(t-5.f),b=routes[id].point(t+5.f);
    V look=unit(b-a)*float(sign);
    return {eye,eye+look+up(.06f),55};
}
