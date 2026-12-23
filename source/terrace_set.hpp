// In Lodge. The metal lattice and the glazing travel with the two leaves.
void balconyBlooms(float c){
    float y=hallY+1.003f;
    box(43.27f,y,c,.355f,.035f,1.061f,dark);
    for(float s:{-1.f,1.f})
        box(43.26f+s*.184f,y,c,.047f,.069f,1.134f,clay);
    for(int i=0;i<7;i++){
        V p(43.247f+.043f*sinf(i*5+c),y+.009f,c-.452f+.15f*i);
        V a=disk(2.407f*i+c),b(-a.z,0,a.x);
        V root=p+up(.061f);
        m.rod(world(p),world(root),.005f,Paint(0x47653b),5);
        for(float sign:{-1.f,1.f})
            diningLeaf(p+up(.029f),a*(.112f*sign)+up(.041f),b*.036f,Paint(0x336344),true);
        size_t first=m.tris.size();
        V tip=root+a*.056f+up(.102f+.076f*sinf(4.2f*i+c));
        m.rod(world(root),world(tip),.004f,Paint(0x6b8848),5,.0021f);
        for(int j=0;j<3;j++){
            V v=disk(2.17f*i+2.28f*j);
            diningLeaf(mix(root,tip,.267f*j),v*.102f+up(.04f),V(-v.z,0,v.x)*.024f,
                       Paint(j==1?0x417660:0x699442),true);
        }
        if(i%3!=1)corolla(tip,{-1,.6f+.2f*i,a.z},.037f+.004f*(i%3),i%2==0,i);
        if(!exporting)m.hands.push_back({first,m.tris.size(),world(root),axis,0,1,0,terrace::spray});
    }
}
void terraceJoinery(){
    using namespace terrace;
    const float y=hallY;
    Paint lead(0x51434a,Metal),grip(0xeab460,Gilt);
    box(x,y-.003f,z,.445f,.018f,2.35f,trim);
    for(float s:{-1.f,1.f}){
        float mid=z+s*width*.5f;
        size_t start=m.tris.size();
        for(float e:{-1.f,1.f}){
            box(x,y+1.49f,mid+e*.521f,.088f,2.96f,.118f,walnut);
            box(x,y+1.824f,mid+e*.461f,.103f,1.911f,.032f,ash);
        }
        box(x,y+.115f,mid,.089f,.21f,.94f,walnut);
        box(x,y+.537f,mid,.062f,.638f,.935f,panel);
        box(x,y+.86f,mid,.099f,.119f,.943f,walnut);
        box(x,y+2.864f,mid,.098f,.208f,.934f,walnut);
        for(float f:{-1.f,1.f}){
            for(float e:{-1.f,1.f}){
                box(x+.038f*f,y+.513f,mid+e*.405f,.035f,.511f,.046f,ash);
                box(x+.038f*f,y+.513f+e*.245f,mid,.035f,.04f,.827f,ash);
            }
            box(x+.05f*f,y+.124f,mid,.016f,.106f,.887f,bronze);
            box(x+.05f*f,y+.124f,mid-s*.074f,.018f,.031f,.33f,brass);
            // Dark edges on the plate, a bright thumb rest and a polished grip.
            float h=z+s*.074f;
            box(x+f*.053f,y+1.105f,h,.017f,.372f,.081f,bronze);
            for(float a:{.995f,1.219f}){
                orb({x+f*.069f,y+a,h},{.027f,.046f,.037f},brass);
                beam({x+.069f*f,y+a,h},{x+.133f*f,y+a,h},.024f,bronze);
            }
            cone({x+f*.133f,y+.977f,h},.264f,.015f,.018f,brass,10);
            cone({x+f*.133f,y+1.039f,h},.146f,.0165f,.019f,grip,10);
            for(float a:{1.008f,1.206f})cone({x+f*.133f,y+a,h},.016f,.024f,.024f,bronze);
        }
        // Only a single sheet. Its tint identifies a transmissive ray in the viewer.
        auto pane=[&](float u,float v){return world({x,y+1.84f+v,mid+u});};
        m.quad(pane(-.46f,-.93f),pane(.46f,-.93f),pane(.46f,.93f),pane(-.46f,.93f),
               Paint(0x1e86ad,LeadLight));
        for(float slope:{-2.f,2.f})for(int j=-3;j<=3;j++){
            float b=j*.46f;
            float a=std::max(-.46f,(-.923f-b)/2.f),c=std::min(.46f,(.923f-b)/2.f);
            if(c>a)m.rod(pane(a*slope*.5f,2*a+b),pane(c*slope*.5f,2*c+b),.0062f,lead,5);
        }
        for(float side:{-1.f,1.f}){
            beam({x,y+2.378f,mid+side*.457f},{x,y+2.777f,mid+side*.135f},.039f,walnut);
            beam({x,y+2.473f,mid+side*.457f},{x,y+2.777f,mid+side*.211f},.014f,brass);
        }
        for(int i=0;i<8;i++){
            auto point=[&](int j){float a=j*pi/4,r=(j%2)?.049f:.126f;return pane(.89f*r*cosf(a),.46f+r*sinf(a));};
            m.rod(point(i),point(i+1),.009f,brass,6);
        }
        orb({x,y+2.30f,mid},.031f,grip);
        for(float h:{.31f,1.59f,2.694f})cone(hingeAt(s)+up(h),.124f,.021f,.021f,bronze);
        // The astragal covers the working gap when the two doors meet.
        if(s<0){
            box(x+.057f,y+1.49f,z-.003f,.022f,2.944f,.038f,walnut);
            box(x+.069f,y+1.49f,z-.003f,.006f,2.914f,.009f,ash);
        }
        m.hands.push_back({start,m.tris.size(),world(hingeAt(s)),unit(cross(axis*(-s),across)),0,1,0,terraceDoor});
        // Short door stop; the opened leaf swings past it on the outside.
        box(x-.069f,y+1.48f,z+s*1.164f,.067f,2.96f,.061f,dark);
    }
    // Capstones and a slender moulding leave an unbroken path for the cat.
    for(int j=0;j<10;j++)
        box(43,cap-.038f,-3.55f+j*.9f,.268f,.076f,.895f,j==3?trim:stone);
    box(43,cap-.115f,.5f,.247f,.046f,9.059f,trim);
    for(float u:{-3.91f,4.91f}){
        box(43,y+.55f,u,.304f,1.10f,.305f,trim);
        box(43,y+1.129f,u,.389f,.092f,.388f,trim);
        cone({43,y+1.175f,u},.169f,.192f,.092f,trim,8);
        orb({43,y+1.393f,u},.109f,bronze);
    }
}
