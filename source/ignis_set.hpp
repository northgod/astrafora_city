#pragma once
// Local metres. Keep decorative construction deterministic and isolated from the city RNG.
struct Lodge {
    Mesh& m;
    bool exporting=false;
    const Paint ash{0xad7047,Wood},walnut{0x663025,Wood},panel{0x8b4731,Wood},
        plaster{0xffe2b2,Wall},ivory{0xffefcc,Fabric},wine{0x9e2632,Fabric},
        piping{0xe7aa56,Fabric},blue{0x25466a,Glass},linen{0xe0bd94,Fabric},
        green{0x316358,Fabric},tile{0x9a3930,Shingle},bronze{0x92532c,Metal},
        clay{0xb05534,Brick},ceramic{0xeedcbd,Marble};
    void box(float u,float y,float v,float w,float h,float d,Paint p){
        m.box(world({u,y,v}),across*(w*.5f),up(h*.5f),axis*(d*.5f),p);
    }
    void beam(V a,V b,float w,Paint p){m.beam(world(a),world(b),w,w,p);}
    void cone(V a,float h,float r,float top,Paint p,int n=8){
        m.rod(world(a),world(a)+up(h),r,p,n,top);
    }
    // Keep anisotropic objects such as mirrors and pillows in the room frame.
    void orb(V a,V r,Paint p){
        size_t first=m.tris.size();
        m.globe({},r,p,9,5);
        auto vec=[](V d){return across*d.x+up(d.y)+axis*d.z;};
        for(size_t i=first;i<m.tris.size();++i){
            auto &t=m.tris[i];t.a=world(a+t.a);t.e=vec(t.e);t.f=vec(t.f);
        }
    }
    // The four values are texture corners in winding order. Reuse the
    // existing triangle pair even on moving doors and on a borrowed book.
    void printPair(size_t i,int id,float a,float b,float c,float d){
        m.tris.at(i).mat=loom::encode(id,{a,b,c});
        m.tris.at(i+1).mat=loom::encode(id,{a,c,d});
    }
    void onTop(int id,bool turnedPage=false){
        // Mesh::box emits bottom, top, -Z, +X, +Z, -X in that order.
        using loom::pack;
        size_t first=m.tris.size()-10;
        if(fabsf(unit(cross(m.tris[first].e,m.tris[first].f)).y)<.999f)
            throw std::runtime_error("Expected a book or carpet top");
        if(turnedPage)printPair(first,id,pack(0,1),pack(0,0),pack(1,0),pack(1,1));
        else printPair(first,id,pack(0,0),pack(1,0),pack(1,1),pack(0,1));
    }
    void onFront(int id,float sign,int sheet=-1){
        using loom::pack;
        float w=sheet<0?1.f:.46f;
        float u=sheet<0?0:.02f+.5f*(sheet%2),v=sheet<0?0:.02f+.5f*(sheet/2);
        printPair(m.tris.size()-(sign>0?4:8),id,pack(u,v+w),pack(u,v),pack(u+w,v),pack(u+w,v+w));
    }
    // Keep existing per-piece dye, the scribed joints and the old stair
    // treads. Skip moving frames to avoid sliding world-space grain.
    void bindSurfaces(size_t first,size_t oldHands){
        using namespace loom;
        size_t next=oldHands;
        int mappedCount[Count]{};
        for(size_t i=first;i<m.tris.size();i++){
            while(next<m.hands.size()&&i>=m.hands[next].end)next++;
            Paint& p=m.tris[i].mat;
            if(p.mode==IgnisSilk){
                int layer=loom::index(p.albedo);
                if(layer<Count)mappedCount[layer]++;
                else if(!scales(layer))throw std::runtime_error("Unknown mapped surface");
                continue;
            }
            if(next<m.hands.size()&&i>=m.hands[next].first)continue;
            const Tri& t=m.tris[i];
            float area=len(cross(t.e,t.f));
            if(area<.0075f)continue; // tiny buttons, piping, paper edges
            int id=-1;
            V c=p.albedo;
            if(p.mode==Wood)id=c.x<.47f?Walnut:loom::Oak;
            if(p.mode==Wall)id=Lime;
            if(p.mode==Stone)id=Limestone;
            if(p.mode==Brick&&area>.25f)id=Brickwork;
            if(p.mode==Shingle)id=TileRoof;
            if(p.mode==Fabric)id=c.x>.46f&&c.y<.24f?Damask:c.x<.26f&&c.y<.24f?Hide:Wool;
            if(id>=0){
                p=encode(id,c);
                mappedCount[id]++;
            }
        }
        int total=0;
        for(int i=0;i<loom::Azurite;i++){
            if(!mappedCount[i])throw std::runtime_error("Unused Ignis material "+std::to_string(i));
            total+=mappedCount[i];
        }
        printf("IGNIS MATERIALS %d swatches on %d faces, %d standard faces, %d crimson faces\n",
            int(loom::Azurite),total,mappedCount[loom::Standard],mappedCount[Mantel]);
    }
    void banner(float x,float y,float z,float w,float h,float normal){
        // The crest is sewn into the blue field. The hanging rod and
        // the eight gentle folds still have volume and real silhouettes.
        using loom::pack;
        auto at=[&](int j,float v){
            return world({x-normal*w*(j*.125f-.5f),y+h*(.5f-v),
                z+normal*(.029f+.021f*(1-cosf(j*2.46f)))});
        };
        for(int j=0;j<8;j++){
            float a=j*.125f,b=a+.125f;
            int which=h<w*1.32f?loom::Balcony:loom::Standard;
            m.quad(at(j,0),at(j+1,0),at(j+1,1),at(j,1),wine);
            printPair(m.tris.size()-2,which,pack(a,0),pack(b,0),pack(b,1),pack(a,1));
        }
        box(x,y+h*.5f,z+normal*.052f,w+.25f,.09f,.09f,bronze);
    }
    void lamp(float x,float y,float z,float chain,float r=.14f){
        cone({x,y+r,z},chain,.017f,.017f,iron,5);
        cone({x,y-r,z},2*r,r*.66f,r,lampGlass,6);
        cone({x,y+r,z},.63f*r,1.27f*r,.24f*r,bronze,6);
        cone({x,y-r*1.6f,z},r*.66f,r*.17f,r*.94f,iron,6);
        for(int i=0;i<3;i++){
            V d=disk(i*tau/3)*r;
            beam(V(x,y-r,z)+d*.68f,V(x,y+r,z)+d,.019f,bronze);
        }
    }
    void carpet(float x,float y,float z,float w,float d,Paint c){
        box(x,y+.012f,z,w,.023f,d,c);
        if(fabsf(x-tableX)<.001f&&fabsf(z-tableZ)<.001f){onTop(loom::TealRug);return;}
        if(fabsf(x+20.16f)<.001f&&fabsf(z-21.25f)<.001f){onTop(loom::RoseRug);return;}
        for(int s:{-1,1}){
            for(float a:{.064f,.131f}){
                box(x+s*(w*.5f-a),y+.026f,z,.028f,.007f,d-.09f,piping);
                box(x,y+.027f,z+s*(d*.5f-a),w-.09f,.006f,.027f,piping);
            }
        }
    }
    void gable(float x,float y,float z,float w,float d,float h){
        for(float s:{-1.f,1.f}){
            V a(x+s*(w*.5f+.28f),y-.13f,z),b(x,y+h,z),e=along(d*.5f+.27f);
            m.quad(world(a-e),world(a+e),world(b+e),world(b-e),tile);
            box(a.x,y-.14f,z,.22f,.32f,d+.62f,walnut);
            float c=z+s*d*.5f;
            m.triangle(world({x-w*.5f,y,c}),world({x+w*.5f,y,c}),world({x,y+h,c}),plaster);
            box(x,y+h*.46f,c,.23f,h*.98f,.23f,walnut);
            for(float f:{-1.f,1.f})
                beam({x+w*.5f*f,y,c},{x,y+h,c},.34f,walnut);
        }
        box(x,y+h,z,.29f,.29f,d+.5f,clay);
    }
    void seat(float x,float y,float z,float sign){
        for(float u:{-.18f,.18f})for(float v:{-.18f,.18f})
            box(x+u,y+.231f,z+v,.054f,.462f,.054f,walnut);
        box(x,y+.47f,z,.49f,.082f,.49f,ash);
        for(float s:{-1.f,1.f})box(x+sign*.206f,y+.777f,z+s*.18f,.055f,.61f,.056f,walnut);
        box(x+sign*.206f,y+.947f,z,.07f,.175f,.45f,panel);
    }
    void books(float x,float y,float z,int n){
        for(int i=0;i<n;i++){
            float h=.196f+.022f*((i*7)%5),a=z+i*.057f;
            box(x,y+h/2,a,.178f,h,.051f,i%3==2?indigo:i%3?wine:green);
            for(float b:{.13f,.8f})box(x,y+h*b,a,.183f,.011f,.052f,piping);
        }
    }
    void pot(float x,float y,float z){
        cone({x,y,z},.39f,.144f,.234f,clay,10);
        cone({x,y+.35f,z},.08f,.251f,.248f,bronze,10);
        for(int i=0;i<18;i++){
            V p(x,y+.41f,z),r=disk(2.39996f*i),n(-r.z,0,r.x);
            V b=p+r*(.14f+.068f*(i%4))+up(.42f+i%5*.054f);
            V t=b+r*.13f-up(.21f),v=b-n*.086f,w=b+n*.086f;
            m.quad(world(p),world(v),world(t),world(w),Paint(i%2?0x57834c:0x91a558,Leaf));
            if(i%4==1)orb(b,.059f,ivory);
        }
    }
    void leaf(float x,float y,float z,int id=-1){
        for(int s:{-1,1})box(x,y+1.15f,z+.55f*s,.226f,2.3f,.128f,walnut);
        box(x,y+2.32f,z,.26f,.15f,1.27f,ash);
        box(x,y+2.425f,z,.285f,.063f,1.39f,walnut);
        size_t start=m.tris.size();
        box(x,y+1.12f,z,.085f,2.235f,.985f,panel);
        for(int s:{-1,1}){
            for(float g:{.61f,1.627f}){
                box(x+.046f*s,y+g,z,.025f,.837f,.718f,walnut);
                box(x+.059f*s,y+g,z,.029f,.763f,.641f,panel);
            }
            box(x+.055f*s,y+1.045f,z+.386f,.036f,.235f,.083f,bronze);
            orb({x+.103f*s,y+1.072f,z+.386f},.043f,gold);
        }
        if(id>=0)m.hands.push_back({start,m.tris.size(),world({x,y,z-.5f}),unit(cross(axis,-across)),0,1,0,id});
    }
    void flowers(V a,bool roses){
        cone(a,.136f,.071f,.091f,ceramic);
        cone(a+up(.13f),.068f,.093f,.046f,ceramic);
        for(int i=0;i<9;i++){
            V r=disk(i*2.39f),p=a+up(.19f),b=p+r*(.06f+i%3*.034f)+up(.076f+.035f*(i%4));
            beam(p,b,.008f,green);
            V e(-r.z,0,r.x);
            V mid=mix(p,b,.57f)+r*.032f;
            m.quad(world(p),world(mid+e*.036f),world(b+r*.041f),world(mid-e*.036f),Paint(0x477341,Leaf));
            if(i%3)orb(b,.034f,roses?wine:ivory);
        }
    }
    void roomDetails(int id,float c){
        float y=roomY;
        flowers({56.819f,y+.753f,c+1.409f},id==1);
        V desk=loom::writing::centre(id==1);
        float x=desk.x,z=desk.z;
        flowers(loom::writing::flowers(id==1),id==1);
        // Left unfinished at the dining bell.
        for(int i=-3;i<=3;i++){
            float d=.173f+.013f*(i%3);
            box(x+.013f,y+.845f,z+i*.024f,d,.004f,.004f,walnut);
        }
        beam({x-.124f,y+.853f,z+.087f},{x+.166f,y+.853f,z+.129f},.013f,bronze);
        if(!id){
            for(float h:{.23f,.538f}){
                box(60.735f,y+h,c+.214f,.043f,.268f,.978f,panel);
                orb({60.681f,y+h,c+.214f},.033f,gold);
            }
            for(int i=0;i<3;i++)
                for(int j=0;j<5;j++)box(59.66f+.293f*i,y+1.463f-i*.076f-j*.028f,c+1.628f,.132f+j%3*.021f,.005f,.007f,ash);
        }else{
            for(float x0:{58.03f,58.084f})
                beam({x0,y+.888f,c+.667f},{x0,y+.888f,c+1.313f},.008f,piping);
            for(int i=0;i<4;i++){
                float v=c+.856f+.081f*i;
                orb({58.056f,y+.899f,v},.014f,gold);
            }
            for(float s:{-1.f,1.f}){
                beam({58.056f,y+.901f,c+1.177f},{58.056f+s*.112f,y+.907f,c+1.301f},.027f,piping);
                beam({58.056f+s*.112f,y+.907f,c+1.301f},{58.056f+s*.049f,y+.962f,c+1.318f},.032f,wine);
            }
            for(int j=0;j<3;j++){
                for(int i=0;i<5;i++){
                    float u=59.046f+.226f*i;
                    box(u,y+.577f+j*.631f,c+1.082f,.199f,.027f,.023f,piping);
                }
            }
        }
    }
    void touches(int id,float c){
        float y=roomY;
        // Both are dorm beds. The clothes and the things left by the bed belong to the occupant.
        box(59.89f,y+.653f,c-1.053f,1.394f,.05f,1.164f,ivory);
        box(59.599f,y+.681f,c-1.053f,.541f,.038f,1.19f,wine);
        for(float s:{-.221f,.221f})box(59.599f+s,y+.708f,c-1.053f,.027f,.023f,1.201f,piping);
        orb({60.747f,y+.747f,c-1.06f},{.168f,.119f,.279f},wine);
        for(float x:{58.412f,59.558f,60.686f,61.786f})
            for(float s:{-1.f,1.f})box(x,y+2.108f,c+1.666f*s,.097f,2.384f,.096f,walnut);
        for(float s:{-1.f,1.f}){
            box(59.297f,y+3.178f,c+s*1.611f,5.429f,.101f,.166f,walnut);
            box(59.297f,y+3.093f,c+s*1.625f,5.429f,.062f,.105f,ash);
        }
        banner(58.924f,y+2.102f,c+1.61f,.773f,1.633f,-1);
        // Table cloth, brass key and tassel at the shoe rack.
        box(56.846f,y+.72f,c+.917f,.487f,.019f,.446f,wine);
        box(57.108f,y+.588f,c+.917f,.019f,.282f,.446f,wine);
        for(float v:{.731f,1.113f})box(57.124f,y+.588f,c+v,.029f,.282f,.018f,piping);
        beam({56.805f,y+.741f,c+.791f},{56.996f,y+.741f,c+.957f},.019f,gold);
        cone({56.984f,y+.731f,c+.954f},.022f,.046f,.043f,gold);
        box(56.818f,y+.745f,c+.831f,.056f,.022f,.019f,gold);
        box(57.055f,y+.742f,c+1.008f,.084f,.021f,.044f,wine);
        if(id==0){
            // A reading shelf, notes and her green travelling satchel.
            box(59.972f,y+1.828f,c+1.46f,.931f,.077f,.362f,ash);
            for(int i=0;i<8;i++)box(59.648f+.084f*i,y+2.033f,c+1.437f,.065f,.301f+i%3*.031f,.187f,i%3?panel:green);
            for(int j=0;j<3;j++){
                box(59.662f+.293f*j,y+1.43f-j*.076f,c+1.65f,.234f,.334f,.037f,ivory);
                orb({59.639f+.293f*j,y+1.564f-j*.076f,c+1.612f},.018f,bronze);
            }
            orb({59.01f,y+.251f,c-1.073f},{.193f,.26f,.353f},green);
            for(float v:{c-1.232f,c-.895f}){
                beam({58.864f,y+.397f,v},{59.104f,y+.513f,v},.059f,panel);
                box(58.823f,y+.247f,v,.043f,.336f,.076f,walnut);
                box(58.785f,y+.28f,v,.034f,.069f,.078f,bronze);
            }
        }else{
            // A removable tester over a single bed; same footprint, same opening.
            box(60.364f,y+2.787f,c-1.059f,2.246f,.121f,1.256f,walnut);
            for(int i=0;i<9;i++){
                float x=59.291f+i*.255f;
                box(x,y+2.653f-.128f*fabsf(sinf(i*pi/4)),c-.46f,.267f,.388f,.088f,wine);
                box(x,y+2.458f-.128f*fabsf(sinf(i*pi/4)),c-.46f,.269f,.048f,.115f,piping);
            }
            for(float x:{59.374f,61.232f}){
                for(int i=-1;i<=1;i++){
                    beam({x+i*.128f,y+2.77f,c-.487f},{x+i*.05f,y+1.371f,c-.492f},.147f,wine*(1+i*.061f));
                    beam({x+i*.05f,y+1.371f,c-.492f},{x+i*.126f,y+.282f,c-.503f},.158f,wine);
                }
                box(x,y+1.381f,c-.46f,.295f,.114f,.193f,piping);
            }
            orb({58.044f,y+2.632f,c-1.437f},{.394f,.529f,.052f},bronze);
            orb({58.044f,y+2.632f,c-1.397f},{.344f,.473f,.051f},Paint(0x8a8682,Metal));
            for(float s:{-1.f,1.f}){
                box(58.056f,y+.563f,c+.995f+s*.469f,.733f,.041f,.061f,bronze);
                box(58.056f+s*.14f,y+.896f,c+.998f,.025f,.04f,.669f,piping);
            }
            box(60.549f,y+.551f,c+.539f,.472f,.101f,.49f,wine);
        }
    }
    void privateRoom(int id){
        bool silk=id==1;
        float y=roomY,c=bedroom(id);
        Paint cloth=silk?wine:linen;
        touches(id,c);roomDetails(id,c);
        // Both rooms share the exact same partitions, joinery and fittings.
        box(59.2f,y+1.76f,c-1.8f,5.6f,3.52f,.14f,plaster);
        if(silk)box(59.2f,y+1.76f,c+1.8f,5.6f,3.52f,.14f,plaster);
        for(int s:{-1,1}){
            box(59.2f,y+.44f,c+s*1.706f,5.6f,.88f,.061f,panel);
            box(59.2f,y+.872f,c+s*1.677f,5.6f,.092f,.096f,walnut);
            for(int j=0;j<11;j++)box(56.63f+j*.5f,y+.447f,c+s*1.66f,.058f,.779f,.06f,walnut);
            box(62,y+1.765f,c+s*1.35f,.34f,3.53f,.9f,plaster);
            box(61.84f,y+1.756f,c+s*.907f,.26f,2.31f,.105f,walnut);
            box(62,y+1.827f,c+s*.712f,.126f,1.99f,.045f,ash);
            for(int k=0;k<6;k++){
                float v=(.71f+.078f*k)*s;
                beam({61.59f,y+3,c+v*.95f},{61.52f,y+1.24f,c+v+.253f*s},.145f,wine*(.82f+.065f*(k%3)));
                beam({61.52f,y+1.24f,c+v+.253f*s},{61.54f,y+.18f,c+v*1.19f},.148f,wine);
            }
            box(61.51f,y+1.24f,c+s*1.171f,.2f,.103f,.577f,piping);
            box(56.4f,y+1.761f,c+(s<0?-1.25f:1.05f),.168f,3.522f,s<0?1.1f:1.5f,plaster);
        }
        box(56.4f,y+2.863f,c-.2f,.161f,1.326f,1.02f,plaster);
        leaf(56.4f,y,c-.2f,id);
        box(62,y+.391f,c,.336f,.782f,1.84f,plaster);
        box(61.9f,y+.789f,c,.59f,.108f,2.17f,ash);
        box(62,y+3.166f,c,.34f,.755f,1.81f,plaster);
        box(62,y+2.499f,c,.13f,.053f,1.8f,walnut);
        box(61.592f,y+2.964f,c,.086f,.084f,3.105f,bronze);
        for(int j=0;j<4;j++)box(56.8f+j*1.56f,y+3.39f,c,.179f,.26f,3.56f,walnut);
        lamp(59.12f,y+2.64f,c,.715f);
        carpet(58.89f,y,c,2.56f,1.48f,cloth);
        // Bed, turned posts, folded blanket and linen.
        float a=c-1.053f;
        for(float dx:{59.25f,61.268f})for(float s:{-.51f,.51f}){
            float h=dx>60?1.17f:.73f;
            cone({dx,y,a+s},h,.064f,.052f,walnut);
            orb({dx,y+h,a+s},.075f,ash);
        }
        box(61.268f,y+.765f,a,.094f,.632f,1.07f,ash);
        box(60.259f,y+.343f,a,2.109f,.212f,1.161f,walnut);
        box(60.259f,y+.515f,a,2.05f,.17f,1.089f,ivory);
        orb({60.98f,y+.643f,a},{.291f,.13f,.48f},ivory);
        box(59.91f,y+.549f,a,1.392f,.191f,1.143f,cloth);
        box(60.51f,y+.647f,a,.207f,.054f,1.142f,linen);
        for(float dx:{59.36f,59.42f})box(dx,y+.647f,a,.025f,.01f,1.15f,piping);
        // Desk, bound books, blotter and taper.
        V desk=loom::writing::centre(silk);
        float x=desk.x,z=desk.z;
        box(x,y+.768f,z,silk?.634f:1.51f,.094f,silk?1.46f:.643f,ash);
        for(float u:{-1.f,1.f})for(float v:{-1.f,1.f})
            box(x+u*(silk?.242f:.67f),y+.37f,z+v*(silk?.65f:.255f),.081f,.741f,.081f,walnut);
        if(silk)seat(60.54f,y,z,-1);else{
            box(x,y+.45f,z-.46f,.479f,.104f,.447f,walnut);
            for(float u:{-.19f,.19f})for(float v:{-.17f,.17f})box(x+u,y+.21f,z-.46f+v,.061f,.42f,.06f,panel);
        }
        box(x,y+.823f,z,.414f,.016f,.294f,green);
        box(x,y+.837f,z,.316f,.01f,.234f,ivory);
        books(x+(silk?0:-.55f),y+.82f,z+(silk?.29f:-.16f),6);
        V candle=loom::writing::candle(silk);
        cone(candle,.053f,.08f,.045f,bronze);cone(candle+up(.05f),.205f,.036f,.033f,ivory);
        cone(candle+up(.25f),.076f,.026f,0,lampGlass);
        box(58.07f,y+.992f,c-1.342f,1.296f,1.984f,.656f,walnut);
        box(58.07f,y+2.004f,c-1.342f,1.431f,.127f,.739f,ash);
        for(int j=0;j<4;j++){
            box(58.07f,y+.226f+j*.476f,c-.99f,1.166f,.394f,.078f,panel);
            if(!silk&&j==0)books(58.07f,y+2.074f,c-1.571f,7);
            orb({58.07f,y+.236f+j*.476f,c-.914f},.033f,gold);
        }
        box(56.827f,y+.354f,c+1.12f,.492f,.711f,1.036f,ash);
        for(int j=0;j<2;j++){
            box(57.088f,y+.208f+.309f*j,c+1.12f,.055f,.252f,.911f,dark);
            for(int s:{-1,1})orb({57.099f,y+.143f+j*.31f,c+1.12f+s*.133f},{.176f,.078f,.094f},walnut);
        }

        if(!silk){
            box(61.012f,y+.362f,c+.202f,.537f,.726f,1.062f,ash);
            orb({61.238f,y+1.222f,c+.202f},{.057f,.48f,.367f},bronze);
            orb({61.206f,y+1.222f,c+.202f},{.05f,.424f,.318f},Paint(0xabc3ca,Metal));
            for(int j=0;j<3;j++)cone({60.87f,y+.726f,c+.484f+j*.09f},.091f+j*.033f,.036f,.027f,j?teal:gold);
        }else{
            for(int j=0;j<3;j++){
                box(59.517f,y+.42f+j*.631f,c+1.303f,1.458f,.091f,.612f,ash);
                for(int i=0;i<5;i++)box(59.046f+.226f*i,y+.69f+j*.631f,c+1.256f,.197f,.45f,.334f,i%2?indigo:green);
            }
            for(int s:{-1,1})box(59.52f+s*.765f,y+1.206f,c+1.31f,.074f,2.412f,.62f,walnut);
            // A travelling trunk leaves space to unfold her court dress.
            box(58.056f,y+.307f,c+.993f,.713f,.61f,.94f,dark);
            box(58.056f,y+.643f,c+.993f,.727f,.09f,.97f,walnut);
            for(float s:{-.31f,.31f})box(58.056f,y+.35f,c+.993f+s,.752f,.709f,.051f,bronze);
            box(58.056f,y+.586f,c+.504f,.155f,.171f,.045f,gold);
            box(58.085f,y+.742f,c+.998f,.55f,.101f,.734f,ivory);
            box(58.085f,y+.834f,c+.998f,.481f,.099f,.654f,wine);
        }
    }
    void residence(int i){
        float x=wings[i].x,v=wings[i].z;
        for(int k=0;k<2;k++){
            bool live=i==4&&k;
            float a=v+(k?32.6f:0),b=v+(k?64:32.6f),z=(a+b)*.5f;
            float y=(i==0||i==4||k)?13.6f:17.2f,top=y+14.4f;
            if(i==4){
                // Hollow space over the third floor for landing, staircase and rooms.
                // The east half of the landing has a service level below
                // the baths. Leave all thirteen actual room bays intact.
                float lo=k?26.8f:a,hi=k?b:17.6f;
                box(x,12.26f,(lo+hi)*.5f,14,16.56f,hi-lo,plaster);
                if(!k){
                    box(52.18f,12.26f,22.2f,8.36f,16.56f,9.2f,plaster);
                    constexpr float ceiling=loom::waterworks::works+3.47f;
                    box(59.18f,(ceiling+20.54f)*.5f,22.2f,5.64f,20.54f-ceiling,9.2f,plaster);
                    box(59.18f,6.57f,22.2f,5.64f,4.58f,9.2f,stone);
                }
                box(x,20.66f,z,14,.28f,b-a,ash);
                box(x,27.935f,z,14,.166f,b-a,plaster);
                if(!k){
                    box(x,24.345f,z-2.37f,14,7.09f,b-a-4.74f,plaster);
                    box(x-4.215f,26.11f,b-2.37f,5.57f,3.575f,4.74f,plaster);
                }else{
                    box(x-4.21f,24.345f,z,5.58f,7.09f,b-a,plaster);
                    box(x+4.206f,22.48f,(26.8f+b)*.5f,5.59f,3.36f,b-26.8f,plaster);
                    for(float j:{0.f,1.f}){
                        float s=j?48.4f:26.8f,t=j?b:41.2f;
                        box(x+4.21f,26.138f,(s+t)*.5f,5.58f,3.499f,t-s,plaster);
                    }
                    box(x,24.26f,(26.8f+b)*.5f,14,.28f,b-26.8f,ash);
                    box(x,24.26f,(baths::landing+26.8f)*.5f,2.8f,.28f,26.8f-baths::landing,ash);
                    box(x,22.45f,(baths::landing+b)*.5f,2.8f,3.32f,b-baths::landing,plaster);
                }
            }else if(!k)wingShell(i);
            gable(x,top,z,14,b-a,5.38f);
            for(int sideSign:{-1,1}){
                float e=x+7*sideSign;
                for(int f=0;f<4;f++){
                    float h=y+3.6f*f;
                    if(!((i==4&&sideSign<0||i==0&&sideSign>0)&&!k&&f==2))
                        box(e,h+.078f,z,.42f,.304f,b-a,trim);
                    for(int r=0;r<(k?7:6);r++){
                        float c=v+(k?37.2f:6.4f)+3.6f*(r+.5f);
                        if(live&&f==3&&sideSign==1&&(r==4||r==5))continue;
                        box(e,h+1.789f,c,.213f,2.01f,1.81f,blue);
                        box(e,h+.756f,c,.412f,.145f,2.01f,trim);
                        box(e,h+1.779f,c,.273f,2.03f,.083f,pale);
                        box(e,h+2.391f,c,.278f,.077f,1.82f,pale);
                        if(i==4&&!k&&sideSign<0&&r<4&&f>=1){
                            // The first four bays across the narrow court are
                            // close enough to see sill drips and timber tracery.
                            for(float side:{-1.f,1.f}){
                                box(e-.14f,h+1.801f,c+.93f*side,.122f,2.165f,.091f,walnut);
                                box(e-.143f,h+1.588f,c+.442f*side,.053f,1.56f,.031f,ash);
                                beam({e-.144f,h+2.421f,c+.845f*side},{e-.144f,h+2.77f,c+.526f*side},.038f,ash);
                                box(e-.184f,h+.563f,c+.678f*side,.25f,.252f,.142f,trim);
                            }
                            box(e-.144f,h+2.85f,c,.24f,.156f,2.105f,trim);
                            box(e-.146f,h+1.613f,c,.073f,.044f,1.77f,walnut);
                        }
                    }
                }
                for(int j=0;j<=6;j++){
                    float c=v+(k?37.2f:6.4f)+j*3.6f;
                    box(e,y+7.2f,c,.49f,14.4f,.252f,walnut);
                }
                for(int j=0;j<3;j++){
                    float c=a+6.57f+j*9.68f;
                    box(x+sideSign*3.56f,top+2.94f,c,1.15f,6.28f,1.45f,clay);
                    box(x+sideSign*3.56f,top+6.08f,c,1.39f,.35f,1.67f,trim);
                }
            }
            if(!k){
                for(int j=-2;j<=2;j++){
                    float u=x+2.57f*j;
                    bool passage=i>0&&i<4&&j==(i==2?-1:0);
                    if(passage){
                        box(u,y+1.79f,a,.212f,3.58f,.473f,walnut);
                        box(u,y+10.46f,a,.212f,6.52f,.473f,walnut);
                    }else box(u,y+6.86f,a,.212f,13.72f,.473f,walnut);
                    for(int f=0;f<4;f++)if((j||f)&&!(passage&&f==1))box(u,y+1.59f+3.6f*f,a,1.523f,2,.213f,blue);
                }
                box(x,y+1.74f,a,2.46f,3.51f,.273f,panel);
                banner(x,top-2.31f,a-.31f,2.19f,4.96f,-1);
            }
        }
    }
    void upper(bool furnished=true){
        if(furnished)for(int i=0;i<2;i++)privateRoom(i);
        float y=roomY;
        for(int j=0;j<7;j++){
            float c=firstBay+bay*(j+.5f);
            for(int s:{-1,1}){
                float x=55+s*1.397f;
                if(!furnished||s<0||(j!=4&&j!=5)){
                    // Leave the other twelve closed; no nameplates.
                    float door=c+(s>0?-.2f:1.05f);
                    leaf(x-s*.069f,y,door);
                    for(float a:{-.98f,1.001f}){
                        if(s<0&&a>0)continue;
                        float v=s<0?c-.64f:door+a+.161f;
                        float d=s<0?2.28f:1.23f;
                        box(x-s*.054f,y+.514f,v,.116f,1.021f,d,panel);
                        box(x-s*.085f,y+1.018f,v,.145f,.101f,d,walnut);
                    }
                }
                box(x-s*.068f,y+1.68f,c-1.8f,.19f,3.36f,.154f,walnut);
                beam({x-s*.078f,y+2.675f,c-1.8f},{55+s*.681f,y+3.28f,c-1.8f},.129f,ash);
            }
            box(55,y+3.299f,c-1.8f,2.89f,.241f,.193f,walnut);
            if(j%2==0)lamp(55,y+2.72f,c,.663f,.154f);
        }
        carpet(55,y,39.83f,1.456f,25.548f,wine);
        // The shared blue window, at the end of the corridor.
        box(55,y+1.736f,53.547f,2.925f,3.58f,.176f,panel);
        for(int j=-2;j<=2;j++){
            float h=1.986f-.107f*j*j;
            box(55+j*.417f,y+1.071f+h/2,53.397f,.36f,h,.169f,Paint(j%2?0x5282cd:0x84bce3,Plain));
            for(int s=0;s<3;s++)box(55+j*.417f,y+1.325f+s*.451f,53.296f,.357f,.044f,.079f,bronze);
        }
        box(55,y+.501f,53,1.861f,.128f,.552f,walnut);
        for(int sign:{-1,1})box(55+sign*.751f,y+.24f,53,.13f,.481f,.464f,panel);
        pot(56,y,52.91f);
        for(int j=0;j<20;j++){
            float z=baths::stairFoot+(j+.5f)*baths::tread,h=.18f*(j+1);
            box(55,hallY+h*.5f,z,2.761f,h,baths::tread,walnut);
            box(55,hallY+h-.029f,z-.018f,2.821f,.058f,baths::tread+.02f,ash);
            box(55,hallY+h+.006f,z,1.424f,.012f,baths::tread+.001f,wine);
            box(55,hallY+h-.083f,z-.184f+.02f,1.427f,.173f,.022f,wine);
            if(j%2==0)for(float u:{53.829f,56.17f})
                cone({u,hallY+h,z},.914f,.054f,.041f,walnut);
        }
        for(float u:{53.829f,56.17f}){
            beam({u,21.747f,baths::stairFoot},{u,25.347f,baths::landing},.121f,ash);
            cone({u,20.8f,20.09f},1.11f,.103f,.087f,walnut);
            orb({u,21.93f,20.09f},.123f,gold);
        }
        if(furnished||waterWing==0){
            box(55,24.314f,17.589f,3.258f,7.159f,.163f,plaster);
            banner(55,24.232f,17.755f,2.22f,4.51f,1);
        }else{
            box(55,25.761f,17.589f,3.258f,4.262f,.163f,plaster);
            banner(55,25.677f,17.755f,1.732f,3.298f,1);
        }
        lamp(55,25.624f,22.57f,2.31f,.249f);
    }
    // Reception is between two galleries. Their only connection is the hall.
    void gallery(bool rear){
        float y=hallY,a=6,b=rear?53.6f:40,z=rear?19.5f:13.75f;
        float d=rear?3.f:3.5f,x=(a+b)*.5f,w=b-a;
        box(x,y-.202f,z,w,.404f,d,ash);
        box(x,y+3.695f,z,w,.25f,d,plaster);
        carpet(x,y,z,1.f*w-.31f,1.755f,rear?green:wine);
        int spans=rear?13:9;
        for(int j=0;j<spans;j++){
            float step=w/spans,u=a+(j+.5f)*step,l=z-d*.5f,r=z+d*.5f;
            box(u,y+3.42f,z,.202f,.33f,d+.24f,walnut);
            for(float v:{l,r}){
                if(rear&&j==6&&v==r)continue; // D is framed by the two bridge jambs.
                if(!rear&&v==l&&fabsf(u-31)<2)continue;
                box(u,y+1.776f,v,.236f,3.552f,.385f,walnut);
                beam({u,y+2.623f,v},{u,y+3.333f,z+(v-z)*.451f},.137f,panel);
            }
            if(j%2==0)lamp(u,y+2.677f,z,.66f);
            if(rear&&j==6){
                // Bay six is aligned with D. Keep both lintels, open the sill.
                box(u,y+3.142f,r,step,.963f,.27f,plaster);
                for(float sign:{-1.f,1.f}){
                    float w=step*.5f-1.164f;
                    box(u+sign*(1.164f+w*.5f),y+1.34f,r,w,2.68f,.264f,panel);
                }
                box(u+step*.5f,y+1.8f,r,.321f,2.186f,.324f,walnut);
            }else if(rear){
                box(u,y+.445f,r,step,.89f,.28f,panel);
                box(u,y+.89f,r,step,.092f,.41f,ash);
                box(u,y+3.2f,r,step,.83f,.27f,plaster);
                // First three bays contain the night window and the staff exit.
                if(j>=3)officePartition(u-step*.5f,u+step*.5f);
                box(u+step*.5f,y+1.8f,r,.321f,2.186f,.324f,walnut);
                box(u+step*.25f,y+1.8f,r,.064f,2.186f,.097f,ash);
                box(u,y+2.47f,r,step,.085f,.149f,walnut);
                if(j%3==0)banner(u+.87f,y+2.154f,l+.143f,.878f,1.916f,1);
            }else{
                box(u,y+1.79f,r,step,3.579f,.21f,plaster);
                box(u,y+.53f,r,step,1.06f,.321f,walnut);
                if(j%2)banner(u+.83f,y+2.24f,r-.216f,1.203f,2.153f,-1);
            }
        }
        if(!rear)box(40,y+1.811f,z,.281f,3.629f,d,plaster);
    }
    #include "arrival_set.hpp"
    #include "wash_set.hpp"
    #include "wing_set.hpp"
    void reception(){
        float y=hallY;
        gallery(true);gallery(false);
        box(0,13.39f,18,46,14.82f,12,stone);
        box(0,y+7.619f,18,46,.71f,12,plaster);
        // Retain the upper floor of the reserved bay.
        box(-14.5f,y+6.21f,19.93f,17,2.59f,8.14f,plaster);
        box(-14.5f,y+5.705f,13.93f,17,3.6f,3.86f,plaster);
        box(-14.04f,y+1.909f,12,16.04f,3.818f,.303f,plaster);
        // A narrow return to C passes to the left of the portrait and clock.
        box(-4.75f,y+3.75f,23.985f,2.5f,7.5f,.342f,plaster);
        box(2.25f,y+3.75f,23.985f,7.5f,7.5f,.342f,plaster);
        box(-2.5f,y+5.094f,23.985f,2.f,4.812f,.342f,plaster);
        box(27.745f,y+2,16.75f,24.48f,4,2.41f,plaster);
        box(6,y+5.403f,18,.204f,3.65f,12,plaster);
        box(6,y+1.847f,22.5f,.23f,3.695f,3,plaster);
        box(14.53f,y+5.52f,18,17.07f,3.857f,11.97f,plaster);
        box(14.53f,y+1.857f,22.53f,17.07f,3.717f,2.98f,plaster);
        box(14.04f,y+1.909f,12,16.04f,3.818f,.303f,plaster);
        for(float u:{-14.04f,14.04f}){
            for(int i=-2;i<=2;i++){
                float x=u+3*i;
                box(x,y+3.83f,11.743f,.328f,7.66f,.483f,trim);
                for(float h:{1.915f,5.732f}){
                    box(x+1.174f,y+h,11.82f,1.52f,2.266f,.256f,blue);
                    box(x+1.174f,y+h,11.62f,.081f,2.38f,.201f,trim);
                    box(x+1.174f,y+h+.451f,11.615f,1.71f,.105f,.208f,trim);
                }
            }
        }
        for(int s:{-1,1}){
            box(s*3.958f,y+3.65f,12,4.11f,7.3f,.361f,plaster);
            banner(s*3.976f,y+4.346f,12.322f,2.068f,5.442f,1);
            banner(s*3.976f,y+4.346f,11.51f,2.068f,5.442f,-1);
            for(float v:{12.48f,15.48f,18.054f,21.227f,23.421f}){
                float u=s*5.91f;
                box(u,y+3.71f,v,.563f,7.42f,.62f,walnut);
                box(u,y+.42f,v,.809f,.846f,.847f,trim);
                beam({u,y+4.08f,v},{s*1.52f,y+7.14f,v},.245f,ash);
                box(0,y+7.117f,v,12,.31f,.44f,walnut);
            }
            // Hang the rod from the tie beam, in front of its diagonal brace.
            banner(s*3.583f,y+4.746f,23.071f,2.286f,3.693f,-1);
            for(float off:{-1.158f,1.158f}){
                float x=s*3.583f+off;
                beam({x,y+6.5925f,23.02f},{x,y+6.991f,23.367f},.041f,bronze);
            }
        }
        box(0,y+5.6f,12,4,3.77f,.298f,plaster);
        box(0,y+5.462f,11.794f,3.65f,2.653f,.394f,blue);
        for(int i=-2;i<=2;i++)box(i*.701f,y+5.464f,11.557f,.12f,2.83f,.31f,trim);
        for(int j=0;j<7;j++)box(0,20.74f-j*.116f,11.46f-j*.44f,7.81f,.112f,.444f,trim);
        carpet(0,y,18,3.96f,11.43f,wine);
        // Desk and pendulum clock stand clear of the returning students.
        box(-4.077f,y+.542f,18,1.075f,1.083f,5.333f,panel);
        box(-4.077f,y+1.127f,18,1.252f,.155f,5.451f,ash);
        books(-4.085f,y+1.215f,17,13);
        box(-3.794f,y+1.231f,18.63f,.396f,.044f,.592f,ivory);
        onTop(loom::Folio);
        pot(-4.295f,y,22.275f);pot(-4.653f,y,12.89f);
        box(0,y+2.22f,23.35f,1.959f,4.44f,.753f,walnut);
        for(int s:{-1,1})box(.723f*s,y+1.861f,22.914f,.151f,3.722f,.192f,ash);
        box(0,y+4.45f,23.35f,2.24f,.179f,.94f,ash);
        arrivalHall();
        V p=arrival::dial;
        m.rod(world(p),world(p-along(.092f)),.868f,bronze,24);
        m.rod(world(p-along(.092f)),world(p-along(.122f)),.748f,ceramic,24);
        clockRing();
        for(int hand=0;hand<2;hand++){
            size_t start=m.tris.size();
            V h=p-along(.178f+hand*.041f);
            beam(h-up(.103f),h+up(hand?.573f:.386f),hand?.021f:.043f,iron);
            float l=hand?.468f:.321f;
            for(float s:{-1.f,1.f}){
                V tip=h+up(l)+side(s*(hand?.032f:.048f));
                beam(tip,h+up(l-.07f),.018f,iron);beam(tip,h+up(l+.084f),.018f,iron);
            }
            if(!exporting)m.hands.push_back({start,m.tris.size(),world(p),-axis,0,hand?1.f:12.f,0});
        }
        for(float u:{-3.77f,3.77f})for(float v:{14.f,20.f})lamp(u,y+4.11f,v,3.18f,.274f);
        gable(0,y+7.975f,18,46,12,4.92f);
    }
#include "refectory_details.hpp"
#include "refectory_set.hpp"
    void feast(){
        float y=hallY;
        box(31,13.402f,-5,18,14.796f,34,stone);
        box(31,y+11.3f,-5,18,.33f,34,plaster);
        // The inner ends of the courtyard buttresses reach 22.2545 m.
        // Carry the plaster across them, leaving the exterior face fixed.
        constexpr float lining=22.27f,outer=21.818f;
        box((outer+lining)*.5f,y+5.57f,-5,lining-outer,11.14f,34,plaster);
        serviceWall();
        box(31,y+7.237f,12,18,7.89f,.362f,plaster);
        for(float s:{-1.f,1.f})box(31+5.233f*s,y+1.692f,12,7.52f,3.384f,.33f,plaster);
        box(31,y+3.413f,12,3.723f,.249f,.661f,ash);
        for(float s:{-1.f,1.f})box(31+1.492f*s,y+1.674f,12,.24f,3.348f,.617f,walnut);
        for(float x:columns)for(float v:rows)table(x,v);
        // Shadow line under the iron chandeliers; crossbars hold the pointed roof together.
        for(float u:{24.77f,27.69f,31.f,34.31f,37.23f})
            box(u,y+10.915f,-5,.266f,.44f,34,walnut);
        for(int j=0;j<8;j++){
            float c=dining::firstWindow+j*dining::bayStep;
            for(float s:{-1.f,1.f}){
                float x=31+s*8.798f;
                box(x,y+5.641f,c-2.125f,.697f,11.28f,.704f,walnut);
                box(x,y+.432f,c-2.125f,.902f,.862f,.892f,trim);
                beam({x,y+5.431f,c-2.125f},{31+s*4.54f,y+9.172f,c-2.125f},.497f,ash);
                beam({x,y+7.39f,c-2.125f},{31+s*2.378f,y+10.771f,c-2.125f},.287f,walnut);
                box(31+s*4.511f,y+9.904f,c-2.125f,.232f,2.217f,.211f,panel);
                if(s<0){
                    box(22.21f,y+1.235f,c,.22f,2.466f,4.25f,panel);
                    box(22.32f,y+2.461f,c,.36f,.209f,4.29f,walnut);
                    if(j==0||j==7){
                        box(22.23f,y+5.058f,c,.202f,4.49f,2.499f,wine);
                        using loom::pack;
                        printPair(m.tris.size()-6,loom::Mantel,pack(0,1),pack(0,0),pack(1,0),pack(1,1));
                        box(22.344f,y+7.296f,c,.089f,.088f,2.766f,bronze);
                    }
                }
            }
            box(31,y+9.266f,c-2.125f,18,.28f,.403f,walnut);
            // Leaded windows with stone mullions and a pointed head. One full-height opening.
            if(j!=dining::fireBay){
                bool balcony=j==dining::terraceBay;
                box(40,y+9.495f,c,.404f,3.295f,dining::bayStep,plaster);
                if(!balcony)box(40,y+.543f,c,.42f,1.086f,dining::bayStep,plaster);
                for(float s:{-1.f,1.f}){
                    box(40,y+4,c+s*1.906f,.432f,8,.445f,trim);
                    beam({40,y+6.123f,c+s*1.631f},{40,y+7.931f,c},.243f,trim);
                    if(!balcony)box(40,y+3.741f,c+s*.614f,.175f,5.616f,.111f,walnut);
                }
                if(!balcony)box(40,y+3.938f,c,.27f,.091f,3.514f,ash);
                box(40,y+6.128f,c,.245f,.154f,3.713f,walnut);
                roseWindow(c,balcony);
                studentSill(j,c);
            }
            if(j%2==1)pendant(c-2.125f);
            for(float s:{-1.f,1.f}){
                float x=31+8.264f*s;
                // On the picture wall keep the lamp arm within the pier's
                // profile. A broad shelf hides the mill from across the hall.
                if(s<0&&j>0)box(x-.078f,y+4.55f,c-2.125f,.347f,.144f,.344f,walnut);
                else box(x,y+4.55f,c-2.125f,.43f,.187f,.8f,ash);
                if(j>0)lamp(x,dining::wallLightY,c-2.125f,.514f,dining::wallLightR);
                if(welcome){
                    if(j%2==0)garland({x,y+(s<0?7.67f:6.618f),c-2.125f},{31,y+5.86f,c},1.47f,18,false);
                    // Hang the paper flowers above the portraits, clear of faces.
                    float rail=s<0?7.67f:4.72f;
                    garland({x,y+rail,c-2.125f},{x,y+rail,c+2.125f},s<0?.47f:1.16f,21,true);
                }
                if(s<0){
                    for(int k=-1;k<=1;k++){
                        float v=c+k*1.069f;
                        for(float d:{-.467f,.467f})box(22.34f,y+1.31f,v+d,.111f,1.98f,.059f,ash);
                        for(float h:{.32f,2.302f})box(22.34f,y+h,v,.111f,.058f,.989f,ash);
                    }
                }
            }
        }
        for(int i=0;i<int(std::size(hallPictures));i++){
            const auto& p=hallPictures[i];
            framedCanvas({lining,y+p.height,p.z()},i,p.width,p.rail,p.trim);
        }
        gallery();
        diningHearth();
        // Open terrace at the end of the window aisle.
        box(41.5f,y-.214f,.5f,3,.332f,9,stone);
        // Narrow drainage joints, staggered courses, one replacement slab.
        for(int i=0;i<6;i++)for(int j=0;j<10+(i&1);j++){
            float a=std::max(-4.f,-4.f+.9f*(j-.5f*(i&1)));
            float b=std::min(5.f,-4.f+.9f*(j+1-.5f*(i&1)));
            box(40.25f+.5f*i,y-.025f,(a+b)*.5f,.495f,.05f,b-a-.005f,
                stone*((i==2&&j==6)?1.12f:.94f+.024f*((3*i+7*j)%5)));
        }
        box(43,y+.993f,.5f,.218f,.075f,9.18f,trim);
        for(float z:{-4.f,5.f})box(41.5f,y+1.051f,z,3,.175f,.211f,trim);
        for(int j=0;j<=30;j++){
            cone({43,y,-4.f+j*.3f},1,.082f,.058f,trim);
            if(j<=10)for(float z:{-4.f,5.f})cone({40+j*.3f,y,z},1,.074f,.049f,trim);
        }
        // Keep a cat-width ledge. The greenery hangs outside the walking line.
        for(float z:{-3.2f,-1.8f,-.4f,3.3f,4.5f}){
            box(43.259f,y+.794f,z,.397f,.41f,1.118f,clay);
            balconyBlooms(z);
        }
        for(int j=0;j<2;j++){
            float x=j?37.02f:25.31f;
            box(x,y+3.26f,11.711f,4.28f,2.133f,.121f,walnut);
            // Long-lived teaching prints are high enough to read from the tables.
            box(x,y+3.26f,11.646f,4.046f,1.916f,.023f,panel);
            auto pin=[&](float u,float h,float w,int id,int page=-1){
                float a=x+u,b=y+h,d=w*1.365f;
                box(a,b,11.624f,w,d,.023f,linen);
                onFront(id,-1,page);
                for(float s:{-.396f,.396f}){
                    V p=world({a+w*s,b+d*.429f,11.619f});
                    m.rod(p,p-axis*.033f,.026f,brass,7);
                }
            };
            float s=j?1.f:-1.f;
            pin(-1.383f*s,3.217f,1.031f,j?loom::Sketch:loom::Folio);
            pin(-.08f*s,3.387f,.769f,loom::Notice,j?1:2);
            pin(1.298f*s,3.197f,.903f,loom::Notice,j?3:0);
            banner(x,y+7.421f,11.634f,2.391f,4.99f,-1);
        }
        diningPortal();
        studentNotices();
        gable(31,y+11.448f,-5,18,34,5.78f);
    }
    void arch(float x,float y,float z,float r,float w,Paint p){
        for(int j=0;j<12;j++){
            auto v=[&](float a){return V(x+r*cosf(a),y+r*sinf(a),z);};
            beam(v(pi*j/12),v(pi*(j+1)/12),w,p);
        }
    }
    void turret(float x,float z,float y,float r){
        cone({x,19,z},y-19,r,r,stone,8);
        for(float h:{21.f,25.19f,y-3.18f,y-.59f,y-.136f})
            cone({x,h,z},.19f,r*1.06f,r*1.09f,trim);
        for(int i=0;i<8;i++){
            V f=disk((i+.5f)*pi/4),a=V(x,y-1.893f,z)+f*(.925f*r);
            V v=V(-f.z,0,f.x);
            m.box(world(a),world(v*.208f)-datum,up(.679f),world(f*.044f)-datum,blue);
            beam(a+up(.69f)-v*.228f,a+up(1.017f),.099f,ash);
            beam(a+up(1.017f),a+up(.69f)+v*.228f,.099f,ash);
        }
        cone({x,y,z},r*3.04f,1.244f*r,.049f,tile,8);
        cone({x,y+r*3,z},1.24f,.118f,.005f,bronze);
        orb({x,y+r*3.27f,z},.143f,gold);
    }
    void lion(){
        // Riveted enamel field and a projecting moulded shield panel.
        float z=10.146f;
        box(0,29.74f,z+.28f,3.61f,6.45f,.14f,wine);
        for(float s:{-1.f,1.f}){
            box(s*1.676f,29.75f,z+.177f,.065f,6.481f,.046f,piping);
            beam({0,26.664f,z},{1.71f*s,26.839f,z},.071f,gold);
            for(float h:{27.01f,27.68f,31.26f,31.97f})
                orb({1.676f*s,h,z+.113f},.065f,gold);
        }
        box(0,29.397f,z+.116f,3.25f,3.25f,.211f,bronze);
        box(0,29.397f,z,3.189f,3.189f,.091f,gold);
        box(0,29.397f,z-.057f,3.127f,3.127f,.042f,wine);
        onFront(loom::Relief,-1);
        box(0,33.07f,10.342f,4.039f,.159f,.182f,bronze);
    }
    void facade(){
        box(0,31.653f,16.747f,10.97f,6.193f,11.84f,plaster);
        box(0,26.556f,11.303f,10.875f,3.997f,1.127f,stone);
        gable(0,34.749f,16.747f,11,11.98f,6.939f);
        for(float h:{25.06f,32.267f,34.56f})
            box(0,h,10.53f,11.48f,.341f,.956f,h>30?walnut:trim);
        arch(0,23.138f,10.991f,1.984f,.56f,trim);
        arch(0,23.138f,10.71f,2.204f,.158f,stone);
        lion();
        for(float s:{-1.f,1.f}){
            box(s*3.792f,22.81f,11.27f,3.786f,4.312f,1.184f,stone);
            box(s*2,21.963f,10.96f,.521f,2.572f,.757f,trim);
            box(s*2,23.102f,10.92f,.766f,.217f,.853f,pale);
            box(s*2,20.928f,10.92f,.741f,.428f,.899f,stone);
            lamp(2.729f*s,23.873f,10.317f,1.14f,.317f);
            turret(s*5.48f,11.64f,35.53f,1.236f);
            turret(s*21.98f,10.71f,32.64f,1.18f);
            box(3.28f*s,28.416f,10.597f,1.436f,4.2f,.192f,blue);
            for(float a:{-.749f,0.f,.749f})box(3.28f*s+a,28.416f,10.429f,.088f,4.4f,.199f,trim);
            for(float h:{26.31f,28.721f,30.538f})box(3.28f*s,h,10.414f,1.77f,.135f,.223f,trim);
            arch(3.28f*s,30.571f,10.426f,.776f,.195f,trim);
            for(int j=0;j<4;j++){
                float x=s*(8.2f+j*3.953f);
                box(x,25.086f,11.416f,4.159f,.416f,1.53f,walnut);
                box(x,26.163f,10.888f,4.153f,.146f,.157f,ash);
                for(int k=0;k<10;k++)box(x-1.81f+k*.401f,25.71f,10.887f,.081f,.973f,.082f,walnut);
                box(x+1.815f*s,26.964f,10.875f,.203f,3.6f,.219f,walnut);
                beam({x+1.81f*s,27.209f,10.875f},{x+.483f*s,28.78f,10.875f},.13f,ash);
                box(x,28.765f,11.315f,4.11f,.269f,1.721f,panel);
                if(j%2==0)banner(x,25.38f,10.469f,1.67f,1.703f,-1);
            }
            // Inner face of both halls. Tall lancets and long galleries border the court.
            for(int j=0;j<7;j++){
                float a=-16.6875f+j*4.25f;
                box(s*21.74f,25.624f,a,1.029f,12.27f,.54f,stone);
                box(s*21.685f,25.043f,a,.884f,.213f,4.272f,trim);
                for(float h:{22.952f,27.37f}){
                    box(s*21.781f,h,a-2.11f,.151f,2.713f,2.113f,blue);
                    box(s*21.627f,h,a-2.11f,.169f,2.752f,.132f,trim);
                    box(s*21.629f,h+.623f,a-2.11f,.173f,.124f,2.284f,trim);
                }
                box(s*21.716f,30.824f,a,1.067f,.323f,4.28f,walnut);
            }
        }
        for(int j=-3;j<=3;j++){
            float x=j*.451f;
            box(x,35.34f,10.651f,.364f,1.438f,.117f,blue);
        }
        for(float s:{-1.f,1.f})
            beam({s*5.22f,34.73f,10.461f},{0,36.74f,10.461f},.206f,walnut);
        box(0,36.78f,10.452f,3.38f,.22f,.379f,walnut);
    }
#include "court_garden.hpp"
#include "court_bench.hpp"
#include "ignis_court.hpp"
#include "practice_set.hpp"
#include "common_set.hpp"
#include "office_set.hpp"
#include "kitchen_set.hpp"
    #include "terrace_set.hpp"
    void build(){
        size_t first=m.tris.size(),oldHands=m.hands.size();
        for(int i=0;i<5;i++)residence(i);
        upper();reception();feast();facade();threshold();court();
        practice();commonRoom();office();
        kitchen();terraceJoinery();cloisters();sharedWater();
        wingLinks();
        for(int i=0;i<loom::waterworks::east;i++)wingInterior(i);
        bindSurfaces(first,oldHands);
    }
};
