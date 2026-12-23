#pragma once
namespace city::backwater {
inline void verify(const Mesh& mesh){
    int counts[loom::fishCount]{},mapped=0;
    int chain[stock]{},flyCount=0,pads=0,stems=0,seen=0;
    float high=0,worst=0,seam=0,root=0,atRise=99,depth=99,clearance=99;
    for(auto& h:mesh.hands)if(active(h.door)){
        if(h.first>=h.end||h.end>mesh.tris.size()||h.travel<=0)
            throw std::runtime_error("West water binding");
        if(h.door==swimmer){
            int id=int(h.initial);
            if(id<0||id>=stock||int(h.period)!=chain[id]++||len(h.hub-start(id))>.0004f)
                throw std::runtime_error("Fish spine binding");
            int joint=int(h.period),row=int(schools[id].species);
            int faces=0;
            for(size_t k=h.first;k<h.end;k++){
                auto& mat=mesh.tris[k].mat;
                if(mat.mode!=IgnisSilk)continue;
                if(loom::index(mat.albedo)!=loom::fishFirst+row)throw std::runtime_error("River atlas row");
                V data=loom::decode(mat.albedo);
                for(float c:{data.x,data.y,data.z}){
                    float x=loom::unpack(c).x*bone[6];
                    if(x<bone[joint]-.0003f||x>bone[joint+1]+.0003f)throw std::runtime_error("Fish UV seam");
                }
                faces++;
            }
            if(joint<6&&!faces)throw std::runtime_error("Missing river texture");
            mapped+=faces;
        }else if(h.door==ribbon)stems++;
        else if(h.door==raft)pads++;
        else flyCount++;
    }
    int bound=riverbed::enabled?stock:residents;
    for(int i=0;i<bound;i++){
        if(chain[i]!=joints)throw std::runtime_error("Missing fish segment");
        if(i>=residents)continue;
        counts[schools[i].species]++;
        if(schools[i].species==Gudgeon&&riverLife::gravel(schools[i].x,schools[i].z)<.99f)
            throw std::runtime_error("Gudgeon off gravel shelf");
        float lee=riverLife::shelter(schools[i].x,schools[i].z);
        if(i==0?lee>.22f:lee<.39f)throw std::runtime_error("Habitat outside flow zone");
    }
    printf("FISH trout %d, roach %d, perch %d, gudgeon %d. %d mapped faces\n",
           counts[Trout],counts[Roach],counts[Perch],counts[Gudgeon],mapped);
    if(counts[Trout]!=1||counts[Roach]!=10||counts[Perch]!=4||counts[Gudgeon]!=6)
        throw std::runtime_error("Gate fish counts");
    if(flyCount!=1||pads<36||stems<19)throw std::runtime_error("Missing riverbank");
    // Full feeding interval in film time, including the instant of contact.
    for(int frame=0;frame<=31*24;frame++){
        float t=frame/24.f;
        Swim s;V mouth;
        for(auto& h:mesh.hands)if(active(h.door)){
            auto p=move(h,t,s);
            if(h.door==swimmer){
                int id=int(h.initial),j=int(h.period);
                if(!j){
                    V nose=p.point(h.hub);
                    float y;
                    if(island.surface(nose,y)<256)throw std::runtime_error("Fish out of water");
                    if(id)depth=fminf(depth,y-nose.y);
                    else{mouth=nose;high=fmaxf(high,nose.y-y);}
                }else{
                    V q=h.hub+intake::D*(schools[id].size*bone[j]);
                    seam=fmaxf(seam,len(p.point(q)-s.parts[j-1].point(q)));
                }
            }else if(h.door==ribbon){
                V anchor=h.hub;
                if(h.colony>=0){
                    float y;
                    if(!riverbed::level(riverbed::local(h.hub),y))throw std::runtime_error("Missing root");
                    anchor.y=y;
                }
                root=fmaxf(root,len(p.point(h.hub)-anchor));
            }else if(h.door==fly){
                if(!p.hidden)seen++;
                if(t==10.25f&&!p.hidden)atRise=len(p.point(h.hub)-mouth);
            }
            if(p.hidden)continue;
            // A rigid or affine transform is maximal at a vertex.
            if(frame%4==0||t==10.25f)for(size_t k=h.first;k<h.end;k++){
                auto& v=mesh.tris[k];
                for(auto q:{v.a,v.a+v.e,v.a+v.f}){
                    V moved=p.point(q);
                    worst=fmaxf(worst,len(moved-q)/h.travel);
                    if(h.door==swimmer){
                        if(riverbed::enabled){
                            float y;
                            if(!riverbed::level(riverbed::local(moved),y))throw std::runtime_error("Fish off the surveyed bed");
                            clearance=fminf(clearance,moved.y-y);
                        }else if(schools[int(h.initial)].species==Gudgeon){
                            float y=h.hub.y+schools[int(h.initial)].depth-riverLife::gravelDepth;
                            clearance=fminf(clearance,moved.y-y);
                        }
                    }
                }
            }
        }
    }
    printf("BACKWATER %d fish rigs, %d rafts, %d anchored tufts. 745 frames. Bound %.4f joint %.6f m root %.6f m\n",bound,pads,stems,worst,seam,root);
    printf("FEED fly %d frames gap %.5f m, mouth %.4f m, fry depth >= %.3f m\n",seen,atRise,high,depth);
    printf("SHOAL minimum clearance %.4f m\n",clearance);
    if(clearance<=0)throw std::runtime_error("Fish intersect gravel shelf");
    if(worst>=1||seam>.0006f||root>.0001f||atRise>.012f||high<=0||high>.01f||depth<.07f||seen!=127)
        throw std::runtime_error("River life motion");
}
inline Camera eye(int i,float t){
    using intake::at;
    using angling::cuts;
    float u=smooth(cuts[i]-.46f,cuts[i+1]+.46f,t);
    switch(i){
    case 0:return {at(10.91f-.56f*u,1.756f-.37f*u,8.64f+.76f*u),at(8.396f,.478f,12.15f),46};
    case 1:return {at(8.024f+.574f*u,.827f,11.295f),at(8.371f+.212f*u,.321f,12.565f),33};
    case 2:return {at(9.944f-.38f*u,1.711f,10.895f+.23f*u),at(9.348f,.177f,11.93f),39};
    case 3:return {at(11.936f-.337f*u,1.765f,7.599f+.159f*u),at(11.694f,.132f,8.807f),36};
    default:return {at(14.773f-.86f*u,1.352f,8.272f-.12f*u),at(14.03f,.281f+.15f*u,10.57f),42};
    }
}
inline constexpr double hours[]={9.62,9.62,9.62,9.62,15.66};
constexpr float offset=25;
inline auto take(float t){
    int i=angling::shot(t);
    auto a=bakery::town(3,astro::fullDate,hours[i]);
    a.time=offset+t;a.camera=eye(i,t);return a;
}
inline void preview(int width,int samples,const std::wstring& pipe){
    int last=-1;
    intake::renderToPipe(width,samples,pipe,angling::seconds,[&](float t){
        int i=angling::shot(t);
        auto a=take(t);
        if(i!=last){daybook::prepare(a);rain::skyClock=a.observation;last=i;}
        return a;
    });
}
inline void proof(int width,int samples,const std::filesystem::path& dir){
    if(width<320||width>3840||width%16||samples<1||samples>256||!std::filesystem::create_directory(dir))
        throw std::runtime_error("Use --riverproof width spp new-folder");
    for(int frame:{41,135,251,320,367,381,390,396,406,426,522}){
        auto a=take(frame/24.f);
        daybook::prepare(a);rain::skyClock=a.observation;
        shoot(a.camera,width,width*9/16,samples,a.dusk,a.time,(dir/(std::to_wstring(frame)+L".png")).wstring());
    }
}
inline void check(const Mesh& mesh,const wchar_t* record){
    verify(mesh);
    double rms[5]{};
    angling::stereo(record,eye,hours,offset,rms);
    for(double sample:rms)if(sample<.001||sample>.38)
        throw std::runtime_error("West water sound");
    printf("BACKWATER stereo RMS %.5f, %.5f, %.5f, %.5f, %.5f\n",rms[0],rms[1],rms[2],rms[3],rms[4]);
}
}
