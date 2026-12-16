#pragma once
// Within each instanced plant, attachments are in topological order. Their
// angles are absolute in model space. Inheriting only the parent's endpoint
// avoids adding the same bend at every joint. Bone zero is fixed in the soil.
namespace garden {
struct Joint {V root,axis;uint16_t parent;float amount,delay,phase;};
struct FrameSet {
    std::vector<Joint> joints{Joint{}};
    std::vector<FlexFace> skin;
    std::vector<Pose> pose;
    uint16_t link(uint16_t parent,V at,V axis,float amount,float lag,float phase){
        if(joints.size()>=65535||parent>=joints.size())throw std::runtime_error("Invalid plant joint");
        joints.push_back({at,axis,parent,amount,lag,phase});
        return uint16_t(joints.size()-1);
    }
    const Pose* solve(float time,bool bend,float load=1){
        pose.resize(joints.size());
        pose[0]={V(),V(),side(),up(),along()};
        float now=flex::phaseAt(time);
        for(size_t i=1;i<joints.size();++i){
            auto& j=joints[i];
            if(!bend){pose[i]=pose[0];continue;}
            float t=now-j.delay*(tau*WindHz/WindFrames);
            // The slower gust is shared. Higher harmonics and individual
            // response times break the unison of neighbouring shoots.
            float force=.53f*sinf(2*t-.73f)+.24f*sinf(3*t-j.phase*.27f)+
                        .16f*sinf(5*t+j.phase)+.07f*sinf(8*t-j.phase);
            V offset=pose[j.parent].point(j.root)-j.root;
            pose[i]=flex::rotated(j.root,offset,j.axis,j.amount*force*load);
        }
        return pose.data();
    }
    // Check the entire cycle at half-frame intervals. Report the excursion
    // in local space, where a value of one is one full placement width.
    void check(){
        float gap=0,loop=0,peak[PlantForms]={},reach=0;
        solve(0,true);auto start=pose;
        for(int frame=0;frame<=WindFrames*2;frame++){
            solve(frame/(2.f*WindHz),true);
            for(size_t i=1;i<joints.size();i++){
                auto& p=pose[i];auto& j=joints[i];
                gap=fmaxf(gap,len(p.point(j.root)-pose[j.parent].point(j.root)));
                if(frame==WindFrames*2)loop=fmaxf(loop,len(start[i].offset-p.offset)+len(start[i].y-p.y));
            }
            for(const auto& f:skin){
                auto test=[&](V a,int bone){
                    V b=pose[bone].point(a);
                    if(!std::isfinite(dot(b,b)))throw std::runtime_error("Plant bend overflow");
                    V v=hi(b,-b);
                    reach=fmaxf(reach,fmaxf(v.x,fmaxf(v.y,v.z)));
                    peak[f.form]=fmaxf(peak[f.form],len(b-a));
                    if(!bone&&len(b-a)>0)throw std::runtime_error("Plant root moved");
                };
                test(f.a,f.root);test(f.a+f.e,f.u);test(f.a+f.f,f.v);
            }
        }
        printf("SHOOTS %zu joints, gap %.7f cycle %.7f extent %.5f travel",joints.size(),gap,loop,reach);
        for(float h:peak)printf(" %.5f",h);
        printf("\n");
        for(auto& f:skin)if(peak[f.form]<.0005f)throw std::runtime_error("Frozen shoots");
        if(reach>.535f||loop>.00001f||gap>.00001f)throw std::runtime_error("Plant bend bounds");
    }
};
inline FrameSet stems;
} // namespace garden
