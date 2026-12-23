#pragma once
// The cut is monotone along the SE diagonal. Tabulate its transverse offset
// and chainage every eight projected metres. The same projection drives the
// water shader, the bank sounds and the host-side route tests.
namespace oldChannel {
// The three actual sills, in metres on the court's tangent plane. X points
// upstream and Z inland. Survey, stone bed and CUDA finish share this plan.
namespace craft {
HD V sill(int shop){
    return shop==0?V(-1.25f,0,5.10f):shop==1?V(-5.8f,0,-2.76f):V(5.8f,0,.72f);
}
// A curved desire line between two doors. The ends are wide enough for
// people turning around with tools. Width here is a half-width in metres.
HD float track(V p,V a,V b,float bow,float width){
    V v=b-a;
    float t=sat(dot(p-a,v)/dot(v,v)),arc=4*t*(1-t);
    V d=p-(a+v*t+V(-v.z,0,v.x)*(bow*arc));
    float w=width*(1.14f-.18f*arc+.12f*sinf(t*11+bow*33));
    return 1-smooth(.07f*w*w,w*w,dot(d,d));
}
HD float traffic(float x,float z){
    V p(x,0,z),forge=sill(0),joiner=sill(1),leather=sill(2);
    float a=track(p,joiner,forge,-.119f,1.24f);
    float b=track(p,joiner,leather,.043f,1.04f);
    float c=track(p,forge,leather,-.117f,1.09f);
    float d=track(p,V(.71f,0,-7.1f),forge,.065f,1.48f);
    return sat(1-(1-a)*(1-.76f*b)*(1-.84f*c)*(1-.41f*d));
}
HD float bed(float x,float z,float age){
    // A slight fall toward the quay remains under the shallow worn hollows.
    return .012f*z-.019f*age*traffic(x,z);
}
}
struct Location {
    float s=0,z=0,reach=0;
    V down,across;
    HD float halfWidth() const {
        float a=s/92;
        return fmaxf(14.f,52*sqrtf(fmaxf(0.f,1-a*a)));
    }
    HD float opening() const {
        return smooth(34,84,s);
    }
    HD float jet() const {
        return smooth(23,4,fabsf(s-115))+smooth(26,7,fabsf(s-765.4f));
    }
    // Optical travel time: stronger current in the neck and arch openings.
    // Its derivative stays positive, even on the slack side of a pier.
    HD float phase() const {
        float head=fminf(0.f,s-90.f);
        float a=s-115.f,b=s-765.4f;
        return 1.56f*s-.012f*head*head-7*a/sqrtf(a*a+240)-8*b/sqrtf(b*b+310);
    }
};
struct Chart {
    static constexpr int count=202;
    static constexpr float step=8, offset=48;
    float x,z,dx,dz;
    struct Mark {float u,s;};
    Mark marks[count];
    float courtX,courtZ,courtDX,courtDZ,footfall;
    HD Location locate(V p) const {
        Location hit;
        float a=p.x-x,b=p.z-z;
        float east=a*dx+b*dz,north=b*dx-a*dz;
        if(dx==0||east< -27||east>1540||fabsf(north)>438)return hit;
        float u=east;
        // One correction for bank points on the outside of a curve.
        for(int pass=0;pass<2;pass++){
            float k=(u+offset)/step;
            if(k<1||k>=count-2)return hit;
            int i=int(k);
            float f=k-i;
            Mark l=marks[i],r=marks[i+1];
            float g=(r.u-l.u),m=(r.u-marks[i-1].u)*.5f,n=(marks[i+2].u-l.u)*.5f;
            float A=m+n-2*g,B=3*g-m-m-n;
            float v=l.u+f*(m+f*(B+f*A));
            float slope=(m+f*(2*B+3*f*A))/step;
            float along=east-u,across=north-v;
            if(pass==0){
                if(fabsf(across)>105)return hit;
                u+=across*slope/(1+slope*slope);
            }else{
                float co=1/sqrtf(1+slope*slope);
                hit.s=l.s+(r.s-l.s)*f+(along+across*slope)*co;
                hit.z=(across-along*slope)*co;
                hit.down=V(dx-dz*slope,0,dz+dx*slope)*co;
                hit.across=V(-hit.down.z,0,hit.down.x);
                hit.reach=smooth(-12,35,hit.s)*smooth(1628,1577,hit.s);
            }
        }
        return hit;
    }
};
}
