// A local footbridge for the art study. The second arch leaves the
// existing F11 line (5.35 m in from the centreline) unobstructed.
void footbridge(){
    const float x=-119.625f,z=.5f*(bank(x,1)+bank(x,-1));
    auto at=[&](float u,float v,float h){return V(x+u,h,z+v);};
    auto top=[](float v){return 5.f+.89f*sat(1.f-v*v/132.25f);};
    for(int j:{-1,1}){
        auto rim=[&](float x,int k,float lip){
            float t=pi*k/26;
            return at(x,j*5.60f+(5.04f+lip)*cosf(t),.54f+(3.65f+lip)*sinf(t));
        };
        for(int k=0;k<26;k++){
            quad(rim(-1.34f,k,0),rim(1.34f,k,0),rim(1.34f,k+1,0),rim(-1.34f,k+1,0),stone*.67f);
            for(int d:{-1,1}){
                float dx=d*1.34f;
                V a=rim(dx,k,0),b=rim(dx,k+1,0);
                quad(a,b,flat(b)+up(top(b.z-z)),flat(a)+up(top(a.z-z)),stone);
                dx+=.066f*d;
                quad(rim(dx,k,0),rim(dx,k+1,0),rim(dx,k+1,.42f),rim(dx,k,.42f),k%3?trim:pale);
            }
        }
        cuboid(at(0,j*11.11f,1.96f),V(2.68f,6.f,.96f),stone);
    }
    cuboid(at(0,0,2.34f),V(2.68f,6.97f,1.13f),stone);
    for(int i=-23;i<23;i++){
        auto a=[&](int k,int side){return at(side*1.35f,k*.5f,top(k*.5f));};
        quad(a(i,-1),a(i,1),a(i+1,1),a(i+1,-1),Paint(0xd2b898,Street));
        for(int d:{-1,1}){
            V p=a(i,d),q=a(i+1,d);
            beam(p,q,.18f,.32f,trim,side());
            rod(p,p+up(1),.042f,iron,5);
            rod(p+up(.96f),q+up(.96f),.083f,iron,6);
            rod(p+up(.82f),q+up(.82f),.024f,gold,4);
            if(i%11==0)cuboid(p+up(.57f),V(.61f,1.28f,.61f),pale);
        }
    }
    for(int k=-1;k<=1;k++){
        V a=at(1.35f,k*9.5f,top(k*9.5f));
        cuboid(a+up(.68f),V(.76f,1.44f,.82f),trim);
        lantern(a+up(1.37f),k==0?2.34f:1.93f);
        if(k!=0)vines(a+side(.39f),2.82f,6);
    }
    place(Compass,at(1.42f,0,3.97f),side(),V(1.36f,1.36f,.19f));
}
// The footpath stays on the upper bank. The lower doors face the water.
// Keep the numbering of every pre-existing shop, moving part and camera.
void waterfront(){
    constexpr float frontages[]={8.28f,9.18f,7.67f,8.42f,9.58f,8.45f,8.02f,9.42f,8.59f};
    constexpr int floors[]={3,3,2,3,4,3,2,3,3};
    constexpr float apron[]={1.75f,2.13f,2.32f,1.96f,2.20f,2.43f,1.73f,1.96f,2.17f};
    float border=-27.8f;
    auto before=triangleCount();
    int nLamps=int(lamps.size());
    uint32_t saved=seed;
    for(int j=0;j<9;++j){
        seed=scramble(42094+j*513);
        float w=frontages[j],x=border-w*.5f;
        float z=bank(x,-1);
        V f=unit(V(S::clock.x-x,0,S::clock.z-z)),u=rightOf(f);
        V p=V(x,.64f+.07f*(j%3),z)+f*apron[j];
        auto pt=[&](float a,float y,float d){return p+u*a+up(y)+f*d;};
        auto slab=[&](float a,float y,float d,float b,float h,float depth,Paint paint){
            box(pt(a,y,d),u*(b*.5f),up(h*.5f),f*(depth*.5f),paint);
        };
        house(p,f,w,floors[j],true,0,-1,j);
        // Limewashed ledge, old stone footing, low wooden mooring deck.
        float reach=(j==0||j==3||j==6)?2.08f:.96f;
        slab(0,-.73f,.03f,w+.03f,1.33f,.33f,stone);
        slab(0,-.08f,.15f,w+.08f,.21f,.51f,trim);
        float a=-.26f*w;
        for(int k=0;k<10;k++)
            slab(a,-.067f,(k+.5f)*reach/10,3.37f,.126f,reach*.095f,plank);
        slab(a,-.17f,reach-.13f,3.54f,.21f,.18f,oak);
        for(float sign:{-1.f,1.f}){
            V q=pt(a+sign*1.49f,0,reach-.18f);
            rod(q-up(1.6f),q+up(.46f),.096f,oak,8);
            rod(q+up(.36f),q+up(.403f),.112f,iron,8);
        }
        if(j%3!=0){
            pot(pt(a-1.01f,0,.467f),.73f);
            if(j%2)pot(pt(a+1.11f,0,.432f),.54f);
        }
        if(reach>1.5f){
            barrel(pt(a+1.07f,0,.64f));
            pot(pt(a+1.05f,0,1.27f),.75f);
        }
        // Narrow shutters, painted iron rail and flower boxes.
        int bays=w>7.7f?4:3;
        float span=w/bays;
        for(int k=0;k<bays;k++){
            float dx=(k+.5f)*span-.5f*w;
            if((k+j)%3==1){
                for(int e:{-1,1}){
                    float cx=dx+e*.867f;
                    slab(cx,5.02f,.348f,.26f,1.66f,.08f,j%2?teal:plank);
                    for(int l:{-1,1})slab(cx,5.02f+l*.54f,.402f,.27f,.07f,.05f,iron);
                }
            }
            if((k+2*j)%4!=0){
                float y=j%2?4.098f:3.89f;
                slab(dx,y,.51f,1.59f,.236f,.438f,Paint(j%2?0x814c36:0x325d5a,Wood));
                for(int t=-1;t<=1;t++)
                    leaves(pt(dx+t*.47f,y+.218f,.51f),V(.282f,.186f,.276f),121,(j+k)%2?4:3);
                if((j+k)%3==0)vines(pt(dx-.48f,y+.13f,.779f),1.7f,3);
            }
        }
        // Shutters and flower boxes belong to this house as well.
        frontage.back().end=tris.size();
        // Light attached to a triangular bracket, far enough from the wall
        // for its reflection to remain visible above the pier's shadow.
        if(j!=2&&j!=6){
            float bx=(j==1||j==5||j==7?-.13f:-.436f)*w;
            V a=pt(bx,3.41f,.28f),b=pt(bx,3.41f,1.64f);
            rod(a,b,.047f,iron,6);rod(a-up(.66f),b-f*.35f,.034f,iron,6);
            V q=b-up(.59f);
            rod(q+up(.19f),b,.026f,iron,6);
            rod(q-up(.218f),q+up(.183f),.139f,lampGlass,6,.201f);
            rod(q+up(.179f),q+up(.354f),.245f,slate,6,.049f);
            rod(q-up(.265f),q-up(.213f),.131f,gold,6,.173f);
            for(int m=0;m<6;m++){
                V d=disk(m*tau/6);
                rod(q-up(.22f)+d*.134f,q+up(.19f)+d*.204f,.012f,iron,4);
            }
            lamps.push_back({q,1.18f});
        }
        border-=w+.32f+(j==3?1.72f:0.f);
    }
    // Pots run along the parapet above the opposite towpath. Keep the
    // navigation channel and bridge sightline clear under the trailing ivy.
    for(int i=0;i<36;i++){
        float x=-14.2f-i*2.56f;
        V q(x,5.21f,bank(x,1)-.17f);
        if(i%6==3||i%7==6)continue;
        float width=R(.48f,1.36f);
        leaves(q,V(width,.34f,.381f),146,i%3==1?3:4);
        vines(q-along(.19f),R(.83f,3.96f),4);
        if(i%3==0){
            V b=V(x,0,bank(x,1));
            rod(b-up(.87f),b+up(4.93f),.32f,stone,8,.227f);
            rod(b+up(.08f),b+up(.53f),.387f,stone,8);
            rod(b+up(4.37f),b+up(4.61f),.34f,trim,8);
        }
    }
    footbridge();
    seed=saved;
    printf("QUAY 9 houses, %d lamps, %zu triangles\n",int(lamps.size())-nLamps,triangleCount()-before);
}
