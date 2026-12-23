#pragma once
// Static, removable deposits. Local lodge coordinates in metres. The aged
// timber, soot, hard water and oxidised metal all live below this layer.
namespace housekeeping {
__device__ __forceinline__ float reach(float along,float depth,float radius,float fp){
    // The leading edge of a cloth describes a shallow arc. Two softer
    // ridges of displaced powder stay just beyond the sweep.
    float edge=depth+.77f*along*along-radius;
    float fray=noise(67.f*along,13.f*depth);
    edge+=.011f*(fray-.5f);
    float rim=ignisAge::band(edge-.009f,.0031f,fp+.002f)*(.43f+.57f*fray);
    float second=ignisAge::band(edge-.019f,.0017f,fp+.001f);
    return smooth(-.014f,.021f,edge)+.49f*rim+.21f*second;
}
__device__ __noinline__ float wheel(V p,float up,float fp){
    using namespace loom::dining;
    float x=p.x-centre,z=p.z-wheelStart;
    z-=wheelStep*roundf(z/wheelStep);
    float r=sqrtf(x*x+z*z);
    if(r<1.33f||r>1.83f)return 0.f;
    float h=p.y-wheelY;
    int socket=int(roundf(atan2f(z,x)*(8.f/pi)));
    V a=disk(socket*pi/8.f);
    float u=x*a.x+z*a.z-wheelR,v=z*a.x-x*a.z;
    float tuft=smooth(.092f,.015f,fabsf(v));
    // The candle cups have to be handled when the candles are changed.
    // A clearer crescent in front of the wax contrasts with the iron hoop.
    if(fabsf(p.y-cupY)<.001f&&up>.95f){
        float dx=u-cupReach,rad=sqrtf(dx*dx+v*v);
        float collar=smooth(.076f,.047f,rad);
        return .09f+.42f*smooth(.037f,-.058f,dx+.018f*noise(v*91,3))+.16f*collar;
    }
    float upper=ignisAge::band(h-.0405f,.005f,fp);
    float lower=ignisAge::band(h+.1355f,.004f,fp);
    float lip=(upper+lower)*(.19f+.15f*tuft);
    float load=.36f+.235f*tuft;
    if(h>.065f)load*=.72f;
    // A supporting strap hides more of the ledge from the duster.
    if((socket&3)==0)load+=.18f*tuft;
    float rubbed=reach(v,.156f-u,.165f,fp);
    if(u>-.07f&&h>-.06f)load*=.33f+.67f*sat(rubbed);
    if(fabsf(h-.0405f)<.001f){
        // Cloth caught the outer edge of the ring at the last relighting.
        float front=u+fabsf(v)*.198912f;
        float swipe=smooth(.174f,.071f,fabsf(v+.04f))*smooth(-.019f,.021f,front+.014f*noise(v*39,4));
        load*=1-.87f*swipe;
    }
    return fmaxf(up*load,lip);
}
__device__ __noinline__ float sill(V p,float fp){
    using namespace loom::dining;
    float depth=p.x-39.44f;
    float dust=.096f*smooth(.19f,.34f,depth);
    // The cloth passes in front of each planter. Thin crescents collect
    // at the foot and in the alley between the pot and the leaded pane.
    for(int i=0;i<planterCount;i++){
        auto pot=planter(i);
        float along=p.z-(firstWindow+pot.bay*bayStep+pot.z);
        if(fabsf(along)>.32f)continue;
        float x=p.x-pot.x,r=sqrtf(x*x+along*along)/pot.size;
        float shelter=smooth(.189f,.066f,fabsf(along)/pot.size)*smooth(-.103f,.074f,x);
        float foot=smooth(.181f,.114f,r)*smooth(.092f,.123f,r);
        float wipe=reach(along,depth,.111f+1.87f*along*along,fp);
        dust=fmaxf(dust,(.38f*shelter+.27f*foot)*wipe);
    }
    return dust;
}
__device__ __noinline__ float bedroom(V p,float h,float fp){
    float x=p.x-58.07f,z=p.z-(p.z>44.8f?46.6f:43.f);
    if(fabsf(h-2.0675f)<.001f&&fabsf(x)<.717f&&fabsf(z+1.342f)<.371f){
        // Wardrobe crown. From the aisle a student can reach the front
        // half, except for a row of books which blocks the middle stroke.
        float depth=-.9725f-z;
        float left=reach(x+.381f,depth,.298f,fp);
        float right=reach(x-.342f,depth,.419f,fp);
        float between=smooth(.118f,.087f,fabsf(x))*smooth(.148f,.254f,depth);
        float corner=smooth(.605f,.72f,fabsf(x))*smooth(.192f,.614f,depth);
        float veil=fminf(left,right);
        if(p.z<44.8f){
            veil=fmaxf(veil,between);
            // A volume recently lifted and pulled forward. Its rectangular
            // footprint stays clear, two corners dragged through the pile.
            float u=x+.281f+.083f*(depth-.36f),v=depth-.438f-.083f*(x+.281f);
            float edge=fmaxf(fabsf(u)-.036f,fabsf(v)-.143f);
            float trace=ignisAge::band(fabsf(u)-.035f,.003f,fp+.001f)*smooth(.07f,-.088f,v);
            veil*=1-.97f*smooth(.003f+fp,-.002f-fp,edge);
            veil*=1-.78f*trace;
            veil+=.26f*ignisAge::band(edge-.005f,.002f,fp+.002f);
        }
        return .014f+.55f*veil+.128f*corner;
    }
    if(fabsf(h-1.8665f)<.001f&&p.z<44.8f&&fabsf(p.x-59.972f)<.466f){
        float t=p.x-59.648f;
        float back=smooth(1.311f,1.399f,z);
        float line=smooth(.358f,.305f,fabsf(t-.294f));
        float opening=smooth(.030f,.009f,fabsf(t-.084f*roundf(t/.084f)));
        return back*(.22f+.35f*line*(1-.62f*opening));
    }
    return .4f*smooth(1.69f,2.35f,h);
}
// The neck of the six-sided bronze hood shelters the lint. A quick pass
// from below can catch the outside lip but cannot get around the stem.
__device__ __forceinline__ float hood(float u,float v,float y,float radius,float up,float fp){
    float r=sqrtf(u*u+v*v)/radius;
    if(r>1.28f||y<-.001f||y>.63f*radius+.001f)return 0.f;
    float fibre=noise(86.f*u,97.f*v),bank=noise(25.f*u,23.f*v);
    float neck=smooth(.74f,.21f,r+.19f*(bank-.5f));
    float lip=y/radius+.065f*(bank-.5f)+.021f*(fibre-.5f);
    float fur=ignisAge::band((lip-.128f)*radius,.0023f,fp+.0012f);
    float reach=smooth(.46f,-.51f,u/radius);
    float rim=smooth(.16f,.033f,lip)*reach;
    return up*(.493f+.274f*neck+.184f*(bank-.5f)+.203f*(fibre-.5f)
              +.166f*fur*reach-.312f*rim);
}
__device__ __noinline__ float coverage(V p,float ny,int zone,int k,float fp){
    using namespace loom::dining;
    bool metal=k==Metal||k==Gilt;
    float base=zone==2?24.4f:20.8f;
    if(zone==3)base+=loom::waterworks::stairRise(p.z);
    if(zone==12)base=loom::waterworks::floorAtHeight(p.y);
    float h=p.y-base;
    float up=smooth(.29f,.96f,ny);
    if(zone==12){
        // Dry ledge behind the pull-chain cistern and the top of the cubbies.
        // Faces touched at the basin or carried under a wet towel stay clear.
        if(p.y>26.57f&&p.y<26.64f&&p.z<18.13f&&p.x<59.09f)
            return up*.46f*smooth(18.126f,17.874f,p.z);
        if(p.y>22.99f&&p.y<23.05f&&p.z<18.31f&&k==Wood)
            return up*.49f*smooth(18.295f,17.958f,p.z);
        if(p.y<20.51f&&metal)return up*.19f*smooth(2.16f,2.78f,h);
        return 0;
    }
    // Behind the letter slots and behind the clock cornice. Keep the front
    // edge clear where the case is opened and the weights are wound.
    if(zone==4&&k==Wood){
        if(fabsf(p.y-22.0045f)<.002f&&p.x< -3.45f&&p.z>15.26f&&p.z<20.74f)
            return up*.24f*reach(p.z-18.02f,-p.x-3.45f,1.04f,fp)*smooth(4.17f,4.61f,-p.x);
        if(fabsf(p.y-25.3395f)<.002f&&fabsf(p.x)<1.13f&&p.z>22.86f)
            return up*(.11f+.41f*smooth(22.94f,23.25f,p.z));
    }
    if(zone==1&&metal){
        if(p.y>wheelY-.235f&&p.y<cupY+.002f&&fabsf(p.x-centre)<1.84f)return wheel(p,up,fp);
        float u=fabsf(p.x-centre)-8.264f,v=p.z+22.f;
        v-=bayStep*roundf(v/bayStep);
        float layer=hood(u,v,p.y-wallLightY-wallLightR,wallLightR,up,fp);
        if(layer>0.f)return layer;
    }
    if(zone==6&&metal){
        float u=fabsf(p.x+31.f)-4.8f,v=p.z+2.5f;
        v-=5.5f*roundf(v/5.5f);
        float layer=hood(u,v,p.y-27.486f-.235f,.235f,up,fp);
        if(layer>0.f)return layer;
    }
    if(up<.001f)return 0.f;
    if(zone==1&&fabsf(p.y-ledgeY)<.0005f&&p.x>39.43f&&p.x<39.846f)return up*sill(p,fp);
    // Food, working benches, handles, seating and traffic lanes stay clear.
    // The effect is restricted to exposed ledges, never to their underside.
    if(h<.024f&&(zone==1||zone==6)){
        float d=zone==1?fminf(p.x-22.32f,39.785f-p.x):8.51f-fabsf(p.x+31);
        float strip=smooth(.131f,.019f,d+.041f*(noise(p.z*14.f,7)-.5f));
        if(zone==1&&p.x>38.f&&fabsf(p.z-fireZ)<1.6f)return 0;
        return up*.24f*strip;
    }
    if(zone==6&&k==Wood&&fabsf(p.x+31)>7.74f){
        float back=fabsf(p.x+31)-8.02f;
        float z=p.z+2.5f;
        z-=5.5f*roundf(z/5.5f);
        if(fabsf(z)<1.111f&&fabsf(back)<.194f&&
           (fabsf(p.y-22.171f)<.001f||fabsf(p.y-21.104f)<.001f)){
            float gap=fabsf(z-.27f*roundf(z/.27f));
            return up*(.46f*smooth(-.041f,.123f,back)+.09f)*smooth(.025f,.088f,gap);
        }
    }
    if(h<1.66f)return 0.f;
    if(zone==2&&k==Wood)return up*bedroom(p,h,fp);
    if(zone==11&&h<2.5f)return 0.f;
    if(zone==1&&fabsf(h-2.955f)<.001f&&p.x>39.33f&&fabsf(p.z-fireZ)<1.77f){
        // The seasonal arrangements are reached from the front of the mantel.
        float z=fabsf(p.z-fireZ);
        return up*(.42f-.34f*smooth(.442f,.176f,fabsf(z-1.387f))*smooth(39.79f,39.51f,p.x));
    }
    return up*(metal?.34f:.345f)*smooth(1.66f,2.53f,h);
}
// Diffuse, warm-grey lint scatters light at grazing angles and covers a
// fraction of the reflected image. Do not add light when the room is dark.
__device__ __noinline__ V settle(V p,V n,V ray,int k,float fp,float dist,V lit,V light){
    int zone=lodgeZone(p);
    if(!zone)return lit;
    if(zone==3||zone==12)p=loom::waterworks::drawing(p,loom::waterworks::nearestWing(p.x));
    float mask=coverage(p,n.y,zone,k,fp);
    if(mask<=0.f)return lit;
    // A horizontal projection follows gravity even on sloping shades.
    float x=p.x,z=p.z;
    float fall=noise(5.8f*x,6.3f*z),clump=noise(26.f*x,37.f*z);
    float fine=smooth(.005f,.0009f,fp);
    float lint=fine*(noise(x*391.f,z*407.f)-.5f);
    float strand=ignisAge::nicks(3.1f*x+1.9f*z,3.7f*z-1.4f*x,fp*4.f,fall);
    float fleck=smooth(.34f,.54f,lint+.21f*(clump-.5f))+.78f*strand;
    float grazing=1.f-sat(fabsf(dot(n,ray)));
    float density=mask*(.671f+.341f*fall+.268f*clump+.358f*lint+.28f*fleck);
    float amount=sat(density)*smooth(.032f,.009f,fp)*smooth(16.f,6.f,dist);
    bool metal=k==Metal||k==Gilt;
    V pigment=metal?V(.239f,.221f,.213f):V(.351f,.32f,.302f);
    if(k==Metal&&n.y>.64f&&n.y<.93f) pigment=V(.308f,.285f,.268f);
    float ambient=dot(light,V(.265f,.626f,.109f));
    V bounce=mix(light,V(ambient),metal?.39f:.26f);
    V coat=bounce*pigment*(.885f+.148f*clump+.21f*fleck+.31f*grazing*grazing);
    return mix(lit,coat,amount);
}
} // namespace housekeeping
