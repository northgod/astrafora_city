#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/SoftBody/SoftBodyCreationSettings.h>
#include <Jolt/Physics/SoftBody/SoftBodyMotionProperties.h>
#include <Jolt/Physics/Constraints/HingeConstraint.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Core/JobSystemSingleThreaded.h>
#include <Jolt/Core/TempAllocator.h>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <stdexcept>
#include "Wind.h"

namespace {
using namespace JPH;
struct Layers final : BroadPhaseLayerInterface, ObjectLayerPairFilter, ObjectVsBroadPhaseLayerFilter {
    uint GetNumBroadPhaseLayers() const override { return 1; }
    BroadPhaseLayer GetBroadPhaseLayer(ObjectLayer) const override {return BroadPhaseLayer(0);}
    bool ShouldCollide(ObjectLayer, ObjectLayer) const override {return false;}
    bool ShouldCollide(ObjectLayer, BroadPhaseLayer) const override {return false;}
#ifdef JPH_PROFILE_ENABLED
    const char *GetBroadPhaseLayerName(BroadPhaseLayer) const override {return "Fabric";}
#endif
};
struct Runtime {
    Runtime(){RegisterDefaultAllocator();Factory::sInstance=new Factory();RegisterTypes();}
    ~Runtime(){UnregisterTypes();delete Factory::sInstance;Factory::sInstance=nullptr;}
};
constexpr int X=WindX,Y=WindY,N=X*Y;
constexpr float pi=3.14159265358979f;
// Each template has its own pin set, outline, slack and bending compliance.
void simulate(PhysicsSystem &world,int kind,WindSample *out){
    bool roof=kind==2, pennant=kind==1;
    float width[]={.98f,.50f,5.0f,4.2f},height[]={1.85f,.61f,1.78f,.266f};
    float w=width[kind],h=height[kind];
    using Shared=SoftBodySharedSettings;
    Ref<Shared> mesh=new Shared();
    Vec3 rest[N];
    bool fixed[N];
    for(int j=0;j<Y;++j)for(int i=0;i<X;++i){
        int k=j*X+i;
        float u=float(i)/(X-1),v=float(j)/(Y-1);
        float x=w*(u-.5f)*(pennant?1.f-.965f*v:1.f);
        float z=roof?-.085f*sinf(pi*v):(kind==0?.052f*(.29f+.71f*v):.014f*v)*sinf(4*pi*u);
        rest[k]=Vec3(x,-h*v,z);
        fixed[k]=j==0||(roof&&j==Y-1);
        mesh->mVertices.emplace_back(Float3(x,-h*v,z),Float3(0,0,0),fixed[k]?0.f:1.f);
        if(i&&j){
            int top=k-X-1;
            mesh->AddFace(Shared::Face(top,top+1,k-1));
            mesh->AddFace(Shared::Face(k-1,top+1,k));
        }
    }
    Shared::VertexAttributes attr(1.8e-6f,1.5e-5f,roof?.003f:.014f,Shared::ELRAType::EuclideanDistance,1.006f);
    mesh->CreateConstraints(&attr,1,Shared::EBendType::Distance);
    mesh->Optimize();
    SoftBodyCreationSettings setup(mesh, RVec3::sZero(),Quat::sIdentity(),0);
    setup.mUpdatePosition=false;setup.mAllowSleeping=false;
    setup.mNumIterations=7;setup.mLinearDamping=1.7f;setup.mMaxLinearVelocity=6.0f;
    setup.mGravityFactor=roof?.12f:1.f;
    auto &bodies=world.GetBodyInterface();
    Body *body=bodies.CreateSoftBody(setup);
    if(!body)throw std::runtime_error("Jolt soft body allocation failed");
    auto *prop=static_cast<SoftBodyMotionProperties*>(body->GetMotionProperties());
    constexpr int overlap=36,warm=72,sub=4;
    constexpr float dt=1.f/(WindHz*sub);
    constexpr int frames=WindFrames+overlap;
    std::vector<Vec3> track(frames*N);
    float drift=0,strain=0;
    for(int frame=-warm;frame<frames;++frame){
        for(int s=0;s<sub;s++){
            float t=dt*(frame*sub+s);
            for(int k=X;k<N;k++)if(!fixed[k]){
                auto &p=prop->GetVertex(k);
                float x=rest[k].GetX(),y=-rest[k].GetY();
                float gust=2.1f+2.65f*sinf(2.0944f*t-.76f*x)+1.34f*sinf(3.1416f*t+.85f*x-1.5f*y);
                float eddy=1.62f*sinf(5.236f*t-5.45f*x-2.39f*y)+1.11f*sinf(7.33f*t+4.f*x-4.7f*y);
                float force=(roof?1.45f:pennant?.76f:kind==3?.88f:.64f)*(gust+eddy);
                // Quadratic air drag limits the force on fabric moving with the gust.
                float speed=p.mVelocity.GetZ();
                float pressure=force-1.28f*speed*fabsf(speed);
                p.mVelocity+=Vec3((kind==0?.75f:.36f)*eddy,0,pressure)*dt;
            }
            prop->CustomUpdate(dt,*body,world);
        }
        for(int k=0;k<N;k++){
            Vec3 pos=prop->GetVertex(k).mPosition,delta=pos-rest[k];
            if(!std::isfinite(delta.LengthSq()))throw std::runtime_error("Non-finite cloth state");
            if(fixed[k])drift=std::max(drift,delta.Length());
            if(frame>=0)track[frame*N+k]=delta;
            if(k>=X){
                float ratio=(pos-prop->GetVertex(k-X).mPosition).Length()/(rest[k]-rest[k-X]).Length();
                strain=std::max(strain,ratio-1);
            }
        }
    }
    bodies.DestroyBody(body->GetID());
    float maxZ=0,maxY=0,maxX=0,step=0;
    for(int frame=0;frame<WindFrames;++frame)for(int k=0;k<N;k++){
        float f=std::min(1.f,frame/float(overlap));
        f=f*f*(3-2*f);
        Vec3 d=track[frame*N+k];
        if(frame<overlap)d=track[(frame+WindFrames)*N+k]*(1-f)+d*f;
        maxZ=std::max(maxZ,fabsf(d.GetZ()));maxY=std::max(maxY,fabsf(d.GetY()));maxX=std::max(maxX,fabsf(d.GetX()));
        out[frame*N+k]={d.GetX(),d.GetY(),d.GetZ()};
    }
    for(int j=0;j<WindFrames*N;++j){
        auto &p=out[j],&q=out[(j+N)%(WindFrames*N)];
        step=std::max(step,fabsf(p.z-q.z));
    }
    printf("JOLT sheet %d (%dx%d): pin drift %.7f m; peak XYZ %.4f %.4f %.4f m; step %.4f m; stretch %.3f%%\n",
        kind,X,Y,drift,maxX,maxY,maxZ,step,100*strain);
    if(drift>1e-6f||maxZ<.003f||maxZ>h||step>.25f||strain>.15f)
        throw std::runtime_error("Check soft body bounds");
}

// The street shares three driven rigid body solutions. All anchors are local
// to the mounting point, with +X through the hinge and +Z downwind.
void hardware(PhysicsSystem &world,Mechanism *out){
    auto &bodies=world.GetBodyInterface();
    TempAllocatorImpl temp(4*1024*1024);
    JobSystemSingleThreaded jobs(256);
    Body *objects[3]{};
    float mass[3]{};
    Ref<Constraint> hinges[2];
    for(int j=0;j<3;++j){
        Vec3 half=j==0?Vec3(.64f,.48f,.064f):j==1?Vec3(.18f,.25f,.18f):Vec3(3.f,.25f,.69f);
        RefConst<Shape> shape=new BoxShape(half);
        BodyCreationSettings setup(shape,RVec3(0,j==0?-1.012f:j==1?-.89f:0.f,0),Quat::sIdentity(),EMotionType::Dynamic,0);
        setup.mAllowSleeping=false;
        setup.mAngularDamping=j==0?.98f:.84f;
        setup.mLinearDamping=.68f;
        if(j==2)setup.mGravityFactor=0;
        Body *b=objects[j]=bodies.CreateBody(setup);
        if(!b)throw std::runtime_error("Rigid body allocation failed");
        bodies.AddBody(b->GetID(),EActivation::Activate);
        mass[j]=1/b->GetMotionProperties()->GetInverseMass();
        if(j<2){
            HingeConstraintSettings h;
            h.mPoint1=h.mPoint2=RVec3::sZero();
            h.mHingeAxis1=h.mHingeAxis2=Vec3::sAxisX();
            h.mNormalAxis1=h.mNormalAxis2=Vec3::sAxisY();
            hinges[j]=h.Create(Body::sFixedToWorld,*b);
            world.AddConstraint(hinges[j]);
        }
    }
    constexpr int sub=4,blend=36;
    constexpr float dt=1.f/(WindHz*sub);
    Mechanism track[WindFrames+blend];
    for(int frame=-WindFrames;frame<WindFrames+blend;frame++){
        for(int k=0;k<sub;k++){
            float t=dt*(frame*sub+k),a=t*(pi/3);
            float gust=2.1f+2.65f*sinf(2*a)+1.34f*sinf(3*a-.95f);
            for(int j=0;j<2;j++)
                bodies.AddTorque(objects[j]->GetID(),Vec3(-mass[j]*(j?.224f:.172f)*(gust+sinf(5*a-j)),0,0));
            // Four buoyancy springs react to separate wave heights. Horizontal
            // restoring force represents the net pull of the two moorings.
            auto &b=*objects[2];
            Vec3 p=Vec3(b.GetPosition()),v=b.GetLinearVelocity();
            b.AddForce(Vec3(-p.GetX()*7-3*v.GetX(),0,.145f*gust-8*p.GetZ()-3*v.GetZ())*mass[2]);
            for(float x:{-2.45f,2.45f})for(float z:{-.62f,.62f}){
                Vec3 r=b.GetRotation()*Vec3(x,0,z);
                float level=.047f*sinf(2*a-.29f*x+.86f*z)+.017f*sinf(4*a+.33f*x+1.23f*z);
                float vy=(v+b.GetAngularVelocity().Cross(r)).GetY();
                b.AddForce(Vec3(0,.25f*mass[2]*(27*(level-p.GetY()-r.GetY())-4.7f*vy),0),b.GetPosition()+r);
            }
            if(world.Update(dt,1,&temp,&jobs)!=EPhysicsUpdateError::None)throw std::runtime_error("Jolt rigid step failed");
        }
        if(frame>=0){
            auto angle=[&](int i){Vec3 d=objects[i]->GetRotation()*Vec3::sAxisY();return atan2f(d.GetZ(),d.GetY());};
            Vec3 r=objects[2]->GetRotation().GetEulerAngles(),p=Vec3(objects[2]->GetPosition());
            track[frame]={angle(0),angle(1),p.GetY(),p.GetZ(),r.GetX(),r.GetZ(),r.GetY()};
        }
    }
    for(auto &hinge:hinges){world.RemoveConstraint(hinge);hinge=nullptr;}
    for(auto b:objects){BodyID id=b->GetID();bodies.RemoveBody(id);bodies.DestroyBody(id);}
    for(int j=0;j<WindFrames;j++){
        float t=std::min(1.f,float(j)/blend);
        out[j]=j<blend?interpolate(track[j+WindFrames],track[j],t*t*(3-2*t)):track[j];
    }
}
}
void simulateWind(WindSample *out,Mechanism *hardwareTrack){
    Runtime rt;
    Layers layers;
    PhysicsSystem world;
    world.Init(32,0,64,64,layers,layers,layers);
    hardware(world,hardwareTrack);
    for(int i=0;i<WindKinds;i++)simulate(world,i,out+i*WindFrames*N);
}
