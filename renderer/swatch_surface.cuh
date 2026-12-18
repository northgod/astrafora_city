#pragma once
namespace sw {
// Coordinates are in the lodge's metre frame. Keep the original UVs on
// individual plates, loaves and chopping boards even when a bench moves.
__device__ __noinline__ V cook(V p,V n,V color,int mat,int sheet,float fp,float w){
    float x=p.x,y=p.y-20.8f,z=p.z;
    bool top=fabsf(n.y)>.7f;
    float u=top||fabsf(n.z)>.7f?x:z,v=top?z:-y;
    if(mat==Stone&&y<.03f&&top){
        color=grain(scullery,color,x/.84f,z/.84f,fp/.84f,.85f*w);
        return enamel(scullery,color,x/.84f,z/.84f,fp/.84f,.24f*w);
    }
    if(mat==Metal&&y<.02f&&loom::toGully(z)<.125f)
        return grain(drain,color,u*5,v*5,5*fp,w);
    if(mat==Brick&&z< -31.f)
        return grain(quarry,color,u/1.05f,v/1.05f,fp,.52f*w);
    if(mat==Wood&&sheet!=loom::Pantry){
        bool bench=(fabsf(x-lodgeTables.x)<=2.141f&&fabsf(z-lodgeTables.y)<=.681f)||
                   (fabsf(x-lodgeTables.z)<=2.141f&&fabsf(z-lodgeTables.w)<=.681f);
        bool bakery=fabsf(x-35.68f)<.993f&&fabsf(z+27.89f)<1.128f;
        if((bench||bakery)&&y>.905f&&y<.939f){
            bool cut=!top&&fabsf(n.x)>.9f;
            int id=cut?endgrain:beech;
            float s=cut?1.8f:.7353f;
            float a=cut?z:x-(bakery?35.68f:(fabsf(z-lodgeTables.y)<.681f&&fabsf(x-lodgeTables.x)<2.141f?lodgeTables.x:lodgeTables.z));
            float b=top?z:-y;
            return enamel(id,color,a*s+.52f,b*s+.22f,fp*s,(top?.68f:.49f)*w);
        }
        if(x<27.6f&&z< -32.45f&&y<2.41f)return grain(crate,color,u*1.8f,v*1.8f,fp*1.8f,.72f*w);
    }
    if(z< -32.16f&&x>29.78f&&x<32.6f&&y>.508f&&y<1.285f&&mat==Metal){
        float a=x-(x<31.19f?30.32f:32.06f),b=z-loom::hearthZ;
        float rad=sqrtf(a*a+b*b);
        if(rad<.429f||rad>.48f)return color;
        float t=atan2f(b,a)*(4.f/tau);
        if(rad<.442f&&!top)return enamel(tin,color,t,-y*1.4f,fp*1.6f,.68f*w);
        if(sheet==loom::Pantry)return enamel(iron,color,t,-y*1.45f,fp*1.55f,w*(.42f+.48f*smooth(.97f,.52f,y)));
    }
    if(mat==Plain&&top&&fabsf(x-36.37f)<.094f&&fabsf(z+28.16f)<.094f&&fabsf(y-1.152f)<.003f)
        return enamel(preserve,color,(x-36.37f)*5+.5f,(z+28.16f)*5+.5f,fp*5,w);
    if(mat==Marble){
        if(x<23.3f&&y>1&&y<1.16f)
            return enamel(basin,color,u/.72f,v/.72f,fp/.72f,.5f*w);
        return grain(crock,color,u*3.8f,v*3.8f,fp*3.8f,.95f*w);
    }
    if(mat==Fabric&&y<1.32f&&y>.47f)
        return grain(x>34?cloth:huck,color,u*2.35f,v*2.35f,fp*2.35f,w*.92f);
    if(x>27.68f&&x<28.9f&&z< -33.04f&&z> -33.5f&&y>.42f&&y<3){
        int col=int(roundf((x-27.866f)/.424f)),row=int((y-.433f)/.647f);
        float height=.189f+.059f*((col+2*row)%4),base=.433f+.647f*row;
        float cx=27.866f+col*.424f;
        int mark=(row*3+col)&3;
        if(top&&mat==Wood&&fabsf(y-base-height-.046f)<.002f){
            float r=.104f+.016f*((col*13+row)%4);
            return grain(cork,color,(x-cx)/r,(z+33.265f)/r,fp/r,w);
        }
        if(mat==Fabric){
            float a=(x-cx)/.076f+.5f,b=1-(y-base-height*.55f)/.071f;
            if(a>=0&&a<=1&&b>=0&&b<=1)
                return enamel(lidmarks,color,(a+(mark&1))*.5f,(b+(mark>>1))*.5f,fp*7,.92f*w);
        }
    }
    return color;
}
__device__ __noinline__ V district(int lot,int k,V pos,V n,V color,float fp,float w){
    auto& h=houseData[lot];
    V a=localHouse(h,pos);
    float u=fabsf(dot(n,h.f))>.6f?a.x:a.z,v=-a.y;
    if(k==Wall){
        int id=h.care<.39f?daub:h.lot<.5f?rose:ochre;
        return grain(id,color,u*.73f,v*.73f,fp*.73f,.93f*w);
    }
    if(k==Wood){
        bool door=a.y<2.9f&&a.z>0;
        int id=h.quay>=0?dockwood:door?woad:halftimber;
        return grain(id,color,(door?u:v)*1.53f,(door?v:u)*1.53f,fp*1.53f,.58f*w);
    }
    if(k==Shingle&&h.quay<0&&h.care<.48f)
        return grain(shingle,color,a.x*.65f,-a.y*.78f,fp*.78f,.57f*w);
    if(k==Metal)return grain(h.trade==2?scaleiron:lead,color,u*3,v*3,fp*3,.66f*w);
    if(k==Stone&&h.quay>=0&&a.y<.34f&&fabsf(n.y)<.5f){
        auto q=fetch(flood,sat(fract(u*.54f)),.5f-(a.y+.17f)*1.8f,fp*1.8f);
        return color*mix(V(1),rgbAt(q),w*.75f*q.w);
    }
    return color;
}
__device__ __noinline__ V detail(const Tri& tri,V pos,V n,V color,int k,int original,int sheet,int lot,float fp,float t){
    float w=fade(t,fp);if(w<=0)return color;
    if(lot>=0&&houseData[lot].trade>=-1)
        return district(lot,k,pos,n,color,fp,w);
    if(pos.y<20.7f||pos.y>36.4f)return color;
    V p=lodgePoint(pos);
    float x=p.x,y=p.y-20.8f,z=p.z;
    V normal(n.x*lodgeFrame.z+n.z*lodgeFrame.w,n.y,n.z*lodgeFrame.z-n.x*lodgeFrame.w);
    if(z< -20.5f&&z> -34.15f&&x>21.92f&&x<39.08f&&y<5.8f)
        return cook(p,normal,color,k,sheet,fp,w);
    // Upright volumes use one of the eight individual bindings. Infer the
    // rectangle from either half of Lodge::books, including the two end
    // shelves where the long axes differ from those of the writing desk.
    if(k==Fabric&&fabsf(normal.x)>.999f&&
       (fabsf(x+22.007f)<.1f||fabsf(x+4.085f)<.1f||x>57.9f)){
        V a=lodgePoint(tri.a),b=lodgePoint(tri.a+tri.e),c=lodgePoint(tri.a+tri.f);
        V low=lo(a,lo(b,c)),high=hi(a,hi(b,c)),e=high-low;
        if(fabsf(e.z-.051f)<.0001f&&e.y>.195f&&e.y<.285f){
            int i=scramble(int(floorf(low.z*1000))+int(low.y*100))&7;
            float u=(z-low.z)/e.z;
            if(normal.x<0)u=1-u;
            return enamel(spines,color,(i+.025f+.95f*u)*.125f,(high.y-p.y)/e.y,
                          fminf(.014f,fp/e.y),.9f*w*smooth(.014f,.004f,fp));
        }
    }
    if(x>57.5f&&x<62&&p.y>25.205f&&p.y<25.27f&&normal.y>.9f){
        if(fabsf(p.y-25.231f)<.001f)return grain(baize,color,x*1.5f,z*1.5f,fp*1.5f,.8f*w);
        if(fabsf(p.y-25.242f)<.001f)return grain(vellum,color,x*2,z*2,fp*2,w);
    }
    if(x< -6.1f&&x> -22.9f&&z>16.08f&&z<23.84f&&fabsf(y)<.04f&&sheet==loom::Boards)
        return enamel(parquet,color,x*.52f,z*.52f,fp*.52f,.36f*w);
    if(x>=59.13f&&x<61.34f&&z>=41.27f&&z<52.f&&p.y>24.82f&&p.y<25.29f&&k==Fabric){
        float a=fract((z-41.947f)/3.6f+.5f)-.5f;
        if(fabsf(a)<.18f){
            if(sheet==loom::Damask)return grain(coverlet,color,x*1.8f,z*1.8f,fp*1.8f,.94f*w);
            if(x>60.7f||p.y<24.98f)return enamel(ticking,color,x*1.52f,z*1.52f,fp*1.52f,w*.53f);
            return enamel(sewing,color,x*1.26f,z*1.26f,fp*1.26f,.44f*w);
        }
    }
    if(original==RushMat)return grain(rush,color,x*1.7f,z*1.7f,fp*1.7f,.75f*w);
    if(original==RegisterPage){
        color=grain(vellum,color,x*2,z*2,fp*2,.96f*w);
        return grain(ledger,color,fabsf(x-10.38f)*3.57f,(z-17.385f)*2.74f+.5f,fp*3.57f,.47f*w);
    }
    if(x>7.8f&&x<11.95f&&z>16.9f&&z<18.1f&&y>0&&y<2.3f){
        if(fabsf(y-.833f)<.001f&&normal.y>.99f&&k==Fabric){
            float a=(x-9.954f)*.9759f-(z-17.24f)*.21823f;
            float b=(x-9.954f)*.21823f+(z-17.24f)*.9759f;
            if(fabsf(a)<.108f&&fabsf(b)<.065f)
                return enamel(post,color,.25f+a*2.12f,.25f+b*2.12f,fp*2.12f,.56f*w);
        }
        if(k==Marble&&fabsf(x-10.98f)<.197f&&fabsf(z-17.44f)<.197f&&y>1.15f&&y<1.329f)
            return enamel(lamp,color,atan2f(z-17.44f,x-10.98f)*.64f,-y*3.2f,fp*4,.69f*w);
        if(k==Metal)return grain(lockplate,color,x*4,-y*4,fp*4,.77f*w);
        if(fabsf(y-.823f)<.001f&&normal.y>.9f)
            return grain(blotter,color,x*2.6f,z*2.6f,fp*2.6f,.94f*w);
        if(k==Wood&&y<=.987f&&z>17.78f)
            return grain(wainscot,color,x*.73f,.97f-y*.63f,fp*.73f,.92f*w);
    }
    return color;
}
}
