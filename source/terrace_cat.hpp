#pragma once
// The fourth-episode cat's face, eyes, whiskers and coat on a walking rig.
// All parts use the street's animated triangle pass and share its shadows.
namespace terrace {
constexpr int firstPart=-100,legs=2,tail=legs+4*4,segments=14,count=tail+segments;
inline V root(){return world(watcher(12));}
inline void buildWatcher(Mesh& m){
    V anchor=root();
    Observer cat{m,axis,across,anchor};
    size_t start=m.tris.size();
    auto bind=[&](int i){
        m.hands.push_back({start,m.tris.size(),anchor,up(),0,1,0,firstPart-i});
        start=m.tris.size();
    };
    // One continuous spine, with the belly tucked up in front of the hips.
    // Interpolate the sections so the sky reflection also follows the curve.
    struct Slice{float z,y,rx,ry;};
    constexpr Slice trunk[]={
        {-.224f,.222f,.001f,.001f},{-.202f,.216f,.053f,.061f},
        {-.155f,.214f,.073f,.088f},{-.086f,.218f,.065f,.075f},
        {-.036f,.218f,.061f,.074f},{.049f,.209f,.071f,.087f},
        {.117f,.214f,.073f,.092f},{.154f,.222f,.062f,.085f},
        {.191f,.234f,.042f,.064f},{.215f,.242f,.001f,.001f}
    };
    auto section=[](Slice a,float t){
        return V(cosf(t)*a.rx,a.y+sinf(t)*a.ry,a.z);
    };
    constexpr int end=int(std::size(trunk))-1;
    auto at=[&](int i,float t){
        V a=section(trunk[std::max(0,i-1)],t),b=section(trunk[i],t);
        V c=section(trunk[std::min(end,i+1)],t),d=section(trunk[std::min(end,i+2)],t);
        return cat.pt((b+c)*.5625f-(a+d)*.0625f);
    };
    for(int i=0;i<end;i++)for(int j=0;j<44;j++){
        float a=tau*j/44,b=tau*(j+1)/44;
        V p=at(i,a),q=at(i,b);
        m.quad(cat.pt(section(trunk[i],a)),cat.pt(section(trunk[i],b)),q,p,cat.fur);
        m.quad(p,q,cat.pt(section(trunk[i+1],b)),cat.pt(section(trunk[i+1],a)),cat.fur);
    }
    cat.ball({0,.257f,.158f},{.060f,.077f,.062f},cat.fur,24);
    // The same narrow dark collar, brass edges and bell as at the bridge.
    auto collar=[](float a,float h){return V(.062f*cosf(a),.27f-.014f*sinf(a)+h,.157f+.064f*sinf(a));};
    for(int i=0;i<36;i++){
        float a=tau*i/36,b=tau*(i+1)/36;
        m.quad(cat.pt(collar(a,-.011f)),cat.pt(collar(b,-.011f)),cat.pt(collar(b,.011f)),cat.pt(collar(a,.011f)),cat.coal);
        for(float h:{-.011f,.011f})cat.line(collar(a,h),collar(b,h),.0018f,cat.brass);
        cat.line(collar(a,i%2?.006f:-.006f),collar(b,i%2?-.006f:.006f),.0012f,cat.brass);
    }
    cat.line({0,.252f,.222f},{0,.232f,.229f},.0026f,cat.brass);
    cat.ball({0,.226f,.229f},.014f,cat.brass,16);
    cat.ball({0,.226f,.229f},{.0148f,.0018f,.0148f},cat.rim,14);
    cat.ball({0,.226f,.2429f},{.003f,.0038f,.001f},cat.ink,8);
    bind(0);
    cat.base=anchor+axis*.124f-up(.063f);
    cat.head();bind(1);cat.base=anchor;
    for(int i=0;i<4;i++){
        // Shape in the moving bone frame. Overlap the wrists and hocks even
        // when the hind foot is lifted and the joint is at its sharpest.
        auto limb=[&](int b,std::initializer_list<V> rings){
            auto point=[&](V r,int j){float a=tau*j/16;return anchor+V(r.x*cosf(a),r.y,r.z*sinf(a));};
            for(auto r=rings.begin()+1;r!=rings.end();++r)for(int j=0;j<16;j++)
                m.quad(point(r[-1],j),point(r[-1],j+1),point(*r,j+1),point(*r,j),cat.fur);
            bind(legs+i*4+b);
        };
        if(i<2)limb(0,{{.003f,-.67f,.004f},{.022f,-.42f,.035f},{.031f,.01f,.045f},
                       {.03f,.46f,.035f},{.023f,.93f,.024f},{.009f,1.08f,.01f}});
        else limb(0,{{.003f,-.88f,.003f},{.026f,-.65f,.041f},{.039f,-.26f,.065f},
                     {.041f,.16f,.061f},{.037f,.55f,.048f},{.026f,.93f,.027f},{.011f,1.1f,.012f}});
        limb(1,{{.009f,-.12f,.01f},{.023f,.07f,.025f},{.022f,.35f,.024f},
                {.016f,.82f,.017f},{.016f,.96f,.017f},{.006f,1.09f,.006f}});
        limb(2,{{.007f,-.1f,.008f},{.016f,.12f,.017f},{.016f,.53f,.018f},
                {.019f,.75f,.02f},{.013f,1.f,.016f}});
        cat.ball({0,.017f,.006f},{.022f,.017f,.026f},cat.fur,16);
        for(int j=-1;j<=1;j++)cat.ball({j*.011f,.011f,.026f-.003f*abs(j)},{.01f,.011f,.014f},cat.fur,10);
        bind(legs+i*4+3);
    }
    for(int i=0;i<segments;i++){
        float r=.021f-.011f*smooth(7,14,float(i));
        m.rod(anchor,anchor+up(),r,cat.fur,12,r*.95f);
        if(i==segments-1)cat.ball({0,1,0},{.0099f,.22f,.0099f},cat.fur,12);
        bind(tail+i);
    }
}
struct Gait {
    Pose part[count]{};
    void bone(int id,V a,V b){
        V dir=unit(b-a),u=unit(cross(dir,across)),w=unit(cross(u,dir));
        V start=a-dir*.006f;
        part[id]={root(),start-root(),w,b-a+dir*.012f,u};
    }
    explicit Gait(float t){
        if(!visible(t)){for(auto& p:part)p.hidden=true;return;}
        float walk=smooth(8,11.45f,t);
        V at=world(watcher(t)),body=at+up(.004f*sinf(walk*4*tau)+.0019f*sinf(t*3.31f));
        part[0]={root(),body-root(),side(),up(),along()};
        float glance=smooth(10.37f,11.82f,t),away=smooth(14.18f,14.93f,t);
        float yaw=.08f+.446f*glance-1.31f*away;
        V pivot=root()+up(.29f)+axis*.158f;
        V pole=unit(cross(axis,-across));
        float lift=smooth(11.55f,11.96f,t)*(1-smooth(12,12.6f,t));
        auto tilt=[&](V q){return turn(turn(q,unit(cross(axis,up())),.045f*glance+.12f*lift),pole,yaw);};
        part[1]={pivot,body-root(),tilt(side()),tilt(up()),tilt(along())};
        // A paw is planted for the support phase, including both endpoints.
        for(int i=0;i<4;i++){
            float s=i%2?1.f:-1.f,front=i<2?1.f:-1.f;
            float phase=i<2?(i?.625f:.125f):(i?.375f:.875f);
            float u=4.5f*walk-.75f-phase,land=floorf(u+.5f);
            float swing=smooth(-.233f,.233f,u-land);
            float current=phase+land;
            float stride=.94f*((1-swing)*sat((current+.25f)/4.5f)+swing*sat((current+1.25f)/4.5f));
            float rise=.041f*sinf(pi*swing)*smooth(0,.05f,walk)*smooth(1,.95f,walk);
            V hip=body+across*(s*.045f)+axis*(front*.14f)+up(.213f+.23f*rise);
            V paw=world(watcher(8))+across*(s*.043f)+axis*(front*.141f+stride)+up(rise);
            V ankle=paw+up(.055f)-axis*(front>0?.009f:.042f);
            V elbow=mix(hip,ankle,.53f)-axis*(front*((i<2?.012f:.037f)+.38f*rise));
            bone(legs+i*4,hip,elbow);
            bone(legs+i*4+1,elbow,ankle);
            bone(legs+i*4+2,ankle,paw+up(.013f));
            part[legs+i*4+3]={root(),paw-root(),side(),up(),along()};
        }
        V a=body+up(.246f)-axis*.208f;
        for(int i=0;i<segments;i++){
            float u=(i+.5f)/segments;
            float curve=.32f+1.28f*sinf(u*2.77f)-2.19f*smooth(.71f,1,u);
            float sway=.54f*sinf(3.7f*t-u*1.93f)*u;
            V b=a+unit(up(sinf(curve))-axis*cosf(curve)+across*sway)*.031f;
            bone(tail+i,a,b);a=b;
        }
    }
};
}
