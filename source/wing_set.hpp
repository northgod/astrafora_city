// Inside Lodge. The gable and the opposite half of each pitched building
// keep the original terrain step. All four new approaches meet the hall datum.
    void wingShell(int i){
        namespace w=loom::waterworks;
        float x=w::axisX(i),a=w::gableZ(i),s=w::hand(i),l=a+28.f,r=a+37.2f,b=a+64;
        box(x,12.26f,a+32,14,16.52f,64,plaster);
        box(x,20.66f,a+32,14,.28f,64,ash);
        box(x,27.935f,a+32,14,.166f,64,plaster);
        if(i)box(x,29.81f,a+16.3f,14,3.58f,32.6f,plaster);
        // Make a continuous service landing across the change of roof level.
        float landing=l+w::landing-w::start;
        box(x,24.26f,(landing+b)*.5f,2.8f,.28f,b-landing,ash);
        box(x,22.45f,(landing+b)*.5f,2.8f,3.32f,b-landing,plaster);
        for(float side:{-1.f,1.f})
            box(x+side*4.2f,24.328f,(r+b)*.5f,5.6f,7.05f,b-r,plaster);
        // The space across the stair from the bath contains the A link.
        float dry=x-s*4.2f;
        if(!i){
            box(dry,26.047f,l+4.6f,5.6f,3.61f,9.2f,plaster);
            box(dry,22.515f,l+6.31f,5.6f,3.43f,5.78f,plaster);
            box(dry,22.515f,l+.28f,5.6f,3.43f,.56f,plaster);
            box(x,24.325f,a+14,14,7.05f,28,plaster);
            return;
        }
        box(dry,24.325f,l+4.6f,5.6f,7.05f,9.2f,plaster);
        // Keep six closed room fronts per side. Only the first 6.4 m of
        // the centre wing turn out of line to get past the reception clock.
        box(x,26.016f,a+14,14,3.67f,28,plaster);
        box(x+4.2f,22.49f,a+14,5.6f,3.38f,28,plaster);
        if(i==2){
            box(-5.34f,22.49f,a+2.1f,3.32f,3.38f,4.2f,plaster);
            box(-4.2f,22.49f,a+16.1f,5.6f,3.38f,23.8f,plaster);
            box(.04f,22.49f,a+.71f,2.72f,3.38f,1.42f,plaster);
        }else box(x-4.2f,22.49f,a+14,5.6f,3.38f,28,plaster);
        for(int j=0;j<6;j++){
            float z=a+8.2f+j*3.6f;
            for(float f:{-1.f,1.f}){
                leaf(x+f*1.33f,hallY,z-.37f);
                box(x+f*1.335f,hallY+1.53f,z-1.793f,.123f,3.06f,.146f,walnut);
                for(float dx:{-1.f,1.f}){
                    float len=dx<0?.83f:1.57f;
                    float c=z-.37f+dx*(.524f+len*.5f);
                    box(x+f*1.36f,hallY+.439f,c,.092f,.878f,len,panel);
                    box(x+f*1.34f,hallY+.89f,c,.13f,.057f,len,ash);
                }
                beam({x+f*1.32f,23.221f,z-1.793f},{x+f*.735f,24.088f,z-1.793f},.111f,ash);
            }
            box(x,24.113f,z-1.793f,2.79f,.207f,.18f,walnut);
        }
        carpet(x,hallY,a+16.06f,1.456f,24.33f,i==1?green:wine);
        for(int j=0;j<5;j++)lamp(x,23.48f,a+4.6f+5.4f*j,.59f,.142f);
    }

    void wingLinks(){
        constexpr float y=hallY;
        // West landing, then three short enclosed bridges. Glass sits above
        // the wainscot. No light wells cut through a bedroom.
        auto bridge=[&](int i,float x,float z,float length,bool alongX){
            auto span=[&](float acrossWay,float h,float alongWay,float width,float high,float depth,Paint p){
                if(alongX)box(x+alongWay,y+h,z+acrossWay,depth,high,width,p);
                else box(x+acrossWay,y+h,z+alongWay,width,high,depth,p);
            };
            span(0,-.206f,0,2.88f,.412f,length,ash);
            span(0,3.397f,0,2.88f,.26f,length,walnut);
            span(0,3.587f,0,3.128f,.139f,length+.1f,tile);
            span(0,.015f,0,1.406f,.027f,length-.088f,i==1||i==0?green:wine);
            int n=int(ceilf(length/2.79f));
            for(float s:{-1.f,1.f}){
                span(s*1.34f,.517f,0,.189f,1.034f,length,panel);
                span(s*1.325f,1.056f,0,.265f,.099f,length,ash);
                span(s*1.34f,2.087f,0,.043f,1.98f,length,opal());
                span(s*1.34f,3.14f,0,.181f,.309f,length,walnut);
                for(int k=0;k<=n;k++){
                    float t=length*(k/float(n)-.5f);
                    span(s*1.335f,1.633f,t,.256f,3.261f,.152f,walnut);
                    if(k<n){
                        span(s*1.31f,2.128f,t+length/(n*2),.089f,2.08f,.064f,ash);
                        span(s*1.301f,2.58f,t+length/(n*2),.102f,.059f,length/n,ash);
                    }
                }
            }
            // The number of brass studs repeats above the bath and the washroom.
            float front=-length*.5f;
            if(alongX)front=-front;
            for(float s:{-1.f,1.f})span(s*1.04f,1.35f,front,.134f,2.7f,.221f,walnut);
            span(0,2.644f,front,2.283f,.226f,.258f,walnut);
            for(int k=0;k<=i;k++)span((k-i*.5f)*.197f,2.642f,front+(alongX?.14f:-.14f),.076f,.086f,.051f,brass);
        };
        bridge(0,-44.9f,14,10.2f,true);
        bridge(1,-26,20,8,false);
        bridge(2,-2.5f,24.5f,1,false);
        bridge(3,30,22.5f,3,false);
        // E already had its full length gallery. Mark the existing threshold.
        for(float s:{-1.f,1.f})box(47.80f,y+1.35f,19.5f+s*1.181f,.223f,2.7f,.145f,walnut);
        box(47.8f,y+2.644f,19.5f,.258f,.226f,2.5f,walnut);
        for(int j=-2;j<=2;j++)box(47.661f,y+2.642f,19.5f+j*.197f,.051f,.086f,.076f,brass);
        for(float x:{-42.4f,-47.2f,-52.f})lamp(x,23.48f,14,.56f);
        for(float z:{18.21f,22.21f})lamp(-26,23.48f,z,.56f);
        lamp(-2.5f,23.48f,26.7f,.56f);
        lamp(30,23.48f,22.5f,.56f);
    }

    void wingInterior(int i){
        namespace w=loom::waterworks;
        // Same fittings, different batches of glazed tile and linen. All
        // fixed geometry is baked once into the city, including static GLB.
        constexpr int field[]={0x447289,0x4b795d,0x447a82,0x8e5747};
        constexpr int recess[]={0x274259,0x315346,0x2e5157,0x5d3835};
        waterWing=i;
        jade=Paint(field[i],Marble);seaTile=Paint(recess[i],Marble);
        size_t first=m.tris.size(),hands=m.hands.size();
        upper(false);sharedWater();
        if(m.hands.size()!=hands)throw std::runtime_error("Unexpected movable wing fitting");
        bool mirror=w::hand(i)<0;
        auto reflect=[](V v){return v-across*(2*dot(v,across));};
        auto flipU=[](float u){V a=loom::unpack(u);return loom::pack(1.f-a.x,a.y);};
        V offset=world(w::place({55,0,0},i))-world({55,0,0});
        V pivot=world({55,0,0});
        for(size_t j=first;j<m.tris.size();j++){
            Tri& t=m.tris[j];
            if(mirror){
                t.a=pivot+reflect(t.a-pivot);
                V edge=t.e;t.e=reflect(t.f);t.f=reflect(edge);
                if(t.mat.mode==IgnisSilk){
                    // Preserve the handedness of the lion after reversing winding.
                    V uv=loom::decode(t.mat.albedo);
                    t.mat=loom::encode(loom::index(t.mat.albedo),{flipU(uv.x),flipU(uv.z),flipU(uv.y)});
                }
            }
            t.a+=offset;
        }
    }
