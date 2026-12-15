#pragma once
namespace avenue {
struct Site { V base;float height;int rig; };
inline Site tree(int species){
    V focus[]={V(-7.7f,0,78),V(8,0,35),V(-27,0,46),V(-12.56f,0,33)};
    float best=1.e9f;
    Site result{V(),0,-1};
    for(const Plant& p:street->plants){
        if(p.rig<0||p.frame.mat.mode!=Panel+MaxForms+FlowerForms+species)continue;
        V pivot=street->rigs.at(p.rig).start;
        float distance=len(city::flat(pivot-focus[species]));
        if(distance<best){
            V base=city::ground(pivot.x,pivot.z);
            result={base,(pivot.y-base.y)/.33f,p.rig};best=distance;
        }
    }
    if(result.rig<0)throw std::runtime_error("Missing avenue tree");
    return result;
}
Camera close(int species,float azimuth,float rise,float reach=1.12f,float lens=31.f){
    Site site=tree(species);
    V out=unit(disk(azimuth)+up(rise));
    V pivot=site.base+up(site.height*.6f);
    float best=-1.e6f;V edge;
    for(const Plant& p:street->plants)if(p.rig>=0&&street->rigs[p.rig].tree==street->rigs[site.rig].tree){
        V a=p.frame.a+out*p.frame.f*.365f;
        float score=dot(a-pivot,out);
        if(score>best){best=score;edge=a;}
    }
    return {edge+out*reach,edge,lens};
}
Camera trail(float t){
    // Track in from the bridge. The end position is relative to the willow,
    // so that a change of planting does not move the lens into the trunk.
    V b=tree(Willow).base;
    Camera end=close(Willow,7*pi/4,-.19f,1.74f,34.f);
    float s=1.f-smooth(0.f,1.f,t);
    float e=(expf(2.1f*s)-1)/(expf(2.1f)-1);
    V start=city::ground(-1.80f,14.42f)+up(1.74f);
    V eye=mix(end.eye,start,e)+side(1.65f*sinf(pi*e));
    V aim=mix(end.look,b+V(4.1f,3.86f,5.3f),s*s);
    return {eye,aim,34.f+17.f*s};
}
Camera stain(int s,float t,bool low){
    V b=tree(s).base;
    float h=tree(s).height;
    V sun=mix(V(.96f,.18f,-.46f),V(-1,.055f,-.26f),t)+up(.435f*sinf(pi*t));
    V p=b-city::flat(sun)*(h*.58f/sun.y);
    V target=city::ground(p.x,p.z);
    V facing=disk(s==1?2.86f:s==2?.93f:.33f);
    return {target+facing*(low?1.8f:.6f)+up(low?.92f:2.32f),target,low?39.f:48.f};
}

// One view of the leaf and one of its site. All coordinates refer to
// existing trees. The same presets drive the viewer and paired exposures.
struct Frame {Camera camera;float light;};
constexpr const wchar_t* names[]={
    L"シナノキ",L"カエデ",L"ナラ",L"ヤナギ",L"花壇の木漏れ日",L"石畳の木陰",L"河岸の梢",L"並木通り"
};
constexpr int views=int(std::size(names));
Frame portrait(int which,int variant){
    if(which<4){
        if(variant){
            V b=tree(which).base;
            if(which==Maple)return {{b+V(4.1f,2.36f,5.3f),b+up(tree(which).height*.51f),50},.30f};
            if(which==Willow)return {{b+V(2.f,1.45f,-4.f),b+up(tree(which).height*.48f),48},.35f};
            return {{b+V(3.6f,1.58f,-4.8f),b+V(.3f,2.18f,.21f),42},.35f};
        }
        if(which==Linden||which==Oak)return {close(which,pi/4,.33f,1.04f,34),.29f};
        Camera c=close(which,pi*1.25f,-.34f,1.62f,36);
        V d=city::rightOf(unit(c.eye-c.look));
        c.eye+=d*1.21f;c.look+=d*.85f;
        return {c,.54f};
    }
    if(which==4||which==5){
        int species=which==4?Maple:Oak;
        float hour=variant?.35f:.53f;
        Camera c=stain(species,hour,true);
        V off=disk((variant?(which==4?3:2):2)*pi*.5f)*1.90f;
        c.eye+=off+up(.48f);c.look+=off;c.fov=53;
        return {c,hour};
    }
    if(which==6)return {city::shots[104].camera,variant?.73f:.35f};
    return {city::shots[variant?45:23].camera,variant?.15f:.35f};
}
void output(int w,int spp,const std::filesystem::path& dir){
    if(w<320||w>3840||w%16||spp<1||spp>256||previousTown)
        throw std::runtime_error("Use the current city, width 320-3840 divisible by 16, 1-256 spp");
    if(!std::filesystem::create_directory(dir))throw std::runtime_error("Select a fresh tree study directory");
    waterSettings(2,-1);
}
void plates(int w,int spp,const std::filesystem::path& dir){
    output(w,spp,dir);
    for(int which=0;which<views;which++)for(int variant:{0,1}){
        Frame f=portrait(which,variant);
        auto key=std::to_wstring(which)+L"_"+std::to_wstring(variant);
        for(bool detail:{false,true}){
            treeDetail=detail;
            shoot(f.camera,w,w*9/16,spp,f.light,.6f,(dir/(key+(detail?L"_leaf.png":L"_card.png"))).wstring());
        }
    }
}
// Half the film approaches the willow. Hold two angles on the same breeze
// for the remaining shots so the moving leaves and their shadows can be read.
void reel(int frames,int w,int spp,const std::filesystem::path& dir){
    if(frames<2||frames>300)throw std::runtime_error("Use 2-300 frames per short shot");
    output(w,spp,dir);
    for(int i=0;i<4*frames;i++){
        Frame f=i<2*frames?Frame{trail(i/float(2*frames-1)),.31f}:i<3*frames?portrait(Maple,0):portrait(4,1);
        shoot(f.camera,w,w*9/16,spp,f.light,i/24.f,(dir/(std::to_wstring(i)+L".png")).wstring());
    }
}
// Locked-off takes use matching light and time. Names are grouped by
// shot, then by the wind model, so a player can seek both sides together.
constexpr const wchar_t* windNames[]={L"ヤナギと石畳",L"枝分かれ",L"風を受ける梢",L"花屋の鉢",L"白い花",L"木漏れ日"};
constexpr int windViews=int(std::size(windNames));
Frame inWind(int shot){
    Site willow=tree(Willow);
    V b=willow.base;
    if(shot==0)return {{b+V(3.1f,1.56f,-8.6f),b+up(willow.height*.48f),47},.35f};
    if(shot==1)return {{b+V(1.65f,1.1f,-2.4f),b+up(willow.height*.435f),48},.35f};
    if(shot==2)return portrait(Willow,0);
    if(shot==3)return {city::shots[126].camera,.33f};
    if(shot==4)return {flowerStudy(false),.33f};
    return portrait(4,1);
}
void windTakes(int frames,int w,int spp,const std::filesystem::path& dir){
    if(frames<1||frames>WindFrames)throw std::runtime_error("Use 1-144 frames");
    output(w,spp,dir);
    for(int shot=0;shot<windViews;shot++){
        Frame f=inWind(shot);
        for(bool bend:{false,true}){
            flexibleWind=bend;
            auto key=std::to_wstring(shot)+(bend?L"_flex_":L"_rigid_");
            for(int i=0;i<frames;i++){
                float time=int(i*WindFrames/frames)/float(WindHz);
                shoot(f.camera,w,w*9/16,spp,f.light,time,(dir/(key+std::to_wstring(i)+L".png")).wstring());
            }
        }
    }
}
} // namespace avenue
