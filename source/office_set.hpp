// Inside Lodge. The hall desk is still used by students; the night register
// stays behind a different door. The upper staff quarters remain reserved.
    void officePartition(float a,float b){
        float u=(a+b)*.5f,w=b-a;
        box(u,hallY+1.78f,18,w,3.56f,.173f,plaster);
        box(u,hallY+.493f,18,w,.986f,.26f,walnut);
        box(u,hallY+.986f,18,w,.091f,.357f,ash);
    }
    void officeLeaf(int door){
        V hinge=officePivot(door),u=officeDir(door,0),v=officeDir(door,1);
        auto place=[&](float x,float h,float z,float w,float height,float depth,Paint c){
            turned(hinge+u*x+up(h)+v*z,u,w,height,depth,c);
        };
        for(float x:{-.061f,staffSpan+.061f}){
            place(x,1.19f,0,.122f,2.38f,.32f,walnut);
            place(x,.16f,0,.173f,.32f,.39f,ash);
            place(x,2.299f,0,.178f,.112f,.393f,brass);
        }
        place(.62f,2.45f,0,1.588f,.174f,.354f,panel);
        place(.62f,2.567f,0,1.66f,.065f,.42f,ash);
        place(.62f,.012f,0,1.24f,.024f,.26f,honey);
        if(door==officeEntry){
            // A small fanlight and the brass sun key show the way from the hall.
            place(.62f,2.923f,0,1.456f,.657f,.213f,blue);
            for(int i=-2;i<=2;i++)place(.62f+.292f*i,2.932f,0,.039f,.66f,.245f,bronze);
            for(int s:{-1,1}){
                V hub=hinge+u*.62f+up(2.83f)+v*(s*.135f);
                orb(hub,.075f,brass);
                for(int i=0;i<=8;i++){
                    V r=u*cosf(pi*i/8)+up(sinf(pi*i/8));
                    beam(hub+r*.074f,hub+r*(i%2?.21f:.28f),.022f,brass);
                }
            }
            place(.62f,3.275f,0,1.59f,.106f,.333f,walnut);
        }
        auto first=m.tris.size();
        place(.62f,1.187f,0,1.228f,2.33f,.082f,panel);
        for(int s:{-1,1}){
            for(float a:{.076f,1.164f})place(a,1.18f,.061f*s,.136f,2.31f,.048f,walnut);
            for(float h:{.11f,.838f,2.267f})place(.62f,h,.065f*s,1.223f,.158f,.055f,walnut);
            place(.62f,.475f,.057f*s,.835f,.478f,.041f,ash);
            place(.62f,1.554f,.055f*s,.827f,1.173f,.042f,ash);
            place(.62f,1.554f,.081f*s,.668f,1.099f,.02f,panel);
            // turned() uses u along the board and a perpendicular depth.
            onFront(loom::Door,float(door==officeEntry?-s:s));
            for(float h:{.255f,2.067f})place(.178f,h,.098f*s,.346f,.044f,.026f,bronze);
            place(1.143f,1.045f,.096f*s,.089f,.268f,.023f,bronze);
            orb(hinge+u*1.143f+up(1.116f)+v*(s*.146f),.055f,brass);
        }
        m.hands.push_back({first,m.tris.size(),world(hinge),
            door==officeEntry?unit(cross(axis,across)):unit(cross(across,axis)),0,1,0,door});
    }
    void nightWindow(){
        float y=hallY,x=10.55f;
        officePartition(6,9.76f);
        officePartition(11.34f,staffX-staffSpan*.5f);
        officePartition(staffX+staffSpan*.5f,6+3*(47.6f/13));
        box(x,y+.49f,18,1.58f,.98f,.259f,walnut);
        box(x,y+3.178f,18,1.58f,.79f,.173f,plaster);
        box(staffX,y+2.95f,18,staffSpan,1.245f,.173f,plaster);
        box(x,y+.996f,18,1.86f,.093f,.455f,ash);
        box(x,y+2.833f,18,1.94f,.132f,.359f,walnut);
        for(float s:{-1.f,1.f}){
            box(x+.79f*s,y+1.924f,18,.122f,1.864f,.288f,walnut);
            box(x+.79f*s,y+2.712f,18,.161f,.103f,.31f,honey);
            float u=x+.392f*s;
            for(float a:{-1.f,1.f}){
                beam({u+.371f*a,y+2.191f,18},{u,y+2.697f,18},.049f,walnut);
                beam({u+.371f*a,y+2.547f,18},{u,y+2.18f,18},.026f,bronze);
            }
            orb({u,y+2.466f,18},.062f,brass);
        }
        box(x,y+1.905f,18,.069f,1.767f,.169f,walnut);
        box(x,y+2.18f,18,1.58f,.069f,.189f,walnut);
        // The second set of panes is across the gallery. Follow the existing
        // mullions instead of blocking the aperture above the desk.
        box(10.44f,y+1.859f,20.959f,2.037f,1.784f,.028f,Paint(0x7498ba,LeadLight));
        for(float u:{9.42f,10.441f,11.459f}){
            box(u,y+1.87f,20.893f,.064f,1.861f,.123f,ash);
            for(float s:{-1.f,1.f})if(u+s*.514f>9.4f&&u+s*.514f<11.46f)
                beam({u,y+2.211f,20.899f},{u+s*.508f,y+2.757f,20.899f},.056f,walnut);
        }
        // A pair of tied curtains, two pleats catching the window light.
        for(float s:{-1.f,1.f})for(int j=0;j<10;j++){
            auto at=[=](int i,float h){
                float u=i*.1f;
                float spread=.35f-.21f*smooth(0,1,h)+.21f*smooth(1,1.69f,h);
                return world({x+s*(.883f-spread*u),y+2.825f-h,17.80f+.039f*cosf(i*1.85f)-.039f*u});
            };
            for(int k=0;k<6;k++){
                float a=k*.29f,b=a+.29f;
                m.quad(at(j,a),at(j+1,a),at(j+1,b),at(j,b),k==5?saffron:wine);
            }
        }
        for(float s:{-1.f,1.f})box(x+s*.796f,y+1.788f,17.711f,.207f,.052f,.092f,brass);
    }
    void staffKeys(){
        float x=8.632f,y=hallY,z=17.73f;
        box(x,y+1.504f,z,1.416f,1.104f,.167f,walnut);
        box(x,y+1.508f,z-.096f,1.303f,.958f,.027f,sea);
        for(float h:{.996f,2.034f})box(x,y+h,z-.081f,1.543f,.082f,.179f,ash);
        for(int i=-2;i<=2;i++){
            float u=x+i*.251f;
            box(u,y+1.855f,z-.126f,.148f,.073f,.016f,honey);
            for(int j=0;j<i+3;j++)box(u+.02f*(j-.5f*(i+2)),y+1.855f,z-.136f,.009f,.041f,.006f,walnut);
            rodRoom({u,y+1.71f,z-.11f},{u,y+1.726f,z-.221f},.017f,bronze);
            if(i==2)continue;
            float v=z-.176f,h=y+1.683f;
            auto at=[&](int j){float a=j*pi/6;return V(u+.037f*cosf(a),h+.043f*sinf(a),v);};
            for(int j=0;j<12;j++)rodRoom(at(j),at(j+1),.006f,brass,5);
            float a=h-.193f+.018f*(i%2);
            cone({u,a,v},h-.039f-a,.009f,.008f,brass,8);
            for(float k:{.009f,.032f})box(u+.015f,a+k,v,.039f,.012f,.014f,brass);
            for(float k:{.062f,.085f,.135f})cone({u,h-k,v},.009f,.014f,.013f,bronze,8);
            V tie(u-.084f,y+1.511f,v+.006f);
            for(float s:{-.02f,.02f})rodRoom(tie+side(s),at(8),.004f,ash,4);
            turned(tie-up(.057f),disk(.1f*i),.062f,.135f,.013f,i%2?wine:piping);
            orb(tie-along(.008f),.01f,brass);
        }
    }
    // A night register with a bookmark in the gutter. Tiny strokes are
    // printed by the shader, so they need no extra geometry or image sheet.
    void registerBook(float x,float h,float z){
        box(x,h+.012f,z,.57f,.024f,.378f,sea);
        for(int s:{-1,1}){
            box(x+.142f*s,h+.046f,z,.268f,.051f,.351f,vellum);
            for(int j=0;j<10;j++){
                auto at=[&](int i,float a){
                    float t=i*.1f;
                    return world({x+s*(.008f+.269f*t),h+.073f+.019f*sinf(t*pi),z+a});
                };
                m.quad(at(j,-.178f),at(j+1,-.178f),at(j+1,.178f),at(j,.178f),Paint(0xffedc0,RegisterPage));
            }
        }
        box(x,h+.077f,z-.037f,.014f,.011f,.416f,wine);
        cone({x,h+.08f,z-.236f},.006f,.019f,.019f,brass,10);
    }
    void deskLamp(float x,float y,float z){
        cone({x,y,z},.031f,.133f,.125f,bronze,20);
        cone({x,y+.031f,z},.052f,.121f,.043f,brass,20);
        cone({x,y+.078f,z},.212f,.022f,.021f,bronze,12);
        for(float h:{.087f,.252f,.282f})cone({x,y+h,z},.016f,.042f,.04f,brass,12);
        cone({x,y+.292f,z},.144f,.061f,.04f,Paint(0xffbf62,Bulb),16);
        // Fluted green glass shade with brass ribs, pearl finial.
        for(int j=0;j<24;j++){
            auto at=[&](int i,int ring){
                float a=tau*i/24;
                float r=ring==0?.181f:ring==1?.168f:.055f;
                float h=ring==0?.338f+.013f*(i%2):ring==1?.429f:.501f;
                return V(x,y+h,z)+disk(a)*r;
            };
            for(int k=0;k<2;k++)
                m.quad(world(at(j,k)),world(at(j+1,k)),world(at(j+1,k+1)),world(at(j,k+1)),
                    Paint(k?0x155947:0x218372,Marble));
            rodRoom(at(j,0),at(j+1,0),.006f,brass,5);
            if(j%4==0)for(int k=0;k<2;k++)rodRoom(at(j,k),at(j,k+1),.005f,bronze,4);
        }
        cone({x,y+.498f,z},.035f,.057f,.022f,brass,12);
        orb({x,y+.542f,z},.023f,ceramic);
    }
    void nightDesk(){
        float x=10.51f,y=hallY,z=17.444f,h=y+.813f;
        for(float s:{-1.f,1.f}){
            float u=x+s*.855f;
            for(float a:{-.261f,.261f}){
                cone({u,y,z+a},.186f,.054f,.076f,walnut);
                box(u,y+.474f,z+a,.131f,.634f,.13f,ash);
            }
            for(int j=0;j<3;j++){
                float k=y+.273f+.181f*j;
                box(u,k,z,.516f,.178f,.612f,walnut);
                box(u,k,z-.313f,.445f,.135f,.037f,panel);
                box(u,k,z-.34f,.115f,.042f,.018f,brass);
                orb({u,k,z-.361f},.025f,bronze);
            }
        }
        box(x,h-.057f,z,2.394f,.114f,.765f,walnut);
        box(x,h-.035f,z-.38f,2.392f,.018f,.012f,brass);
        box(x,h+.005f,z,1.362f,.01f,.584f,sea);
        registerBook(10.38f,h+.011f,17.385f);
        deskLamp(10.98f,h+.011f,17.44f);
        mug({9.816f,h+.012f,17.541f},2.56f,ceramic,true);
        cone({9.816f,h,17.541f},.012f,.106f,.112f,ceramic,20);
        journal({11.403f,h,17.41f},.243f,inkLeather);
        flowers({11.12f,y+1.046f,18},true);
        // Quill, two vanes curling away from the shaft. No invisible writer.
        V a(10.018f,h+.014f,17.61f),b=a+V(-.18f,.42f,-.035f);
        cone(a,.075f,.048f,.043f,Paint(0x20222d,Marble),10);
        cone(a+up(.074f),.023f,.036f,.038f,brass,10);
        rodRoom(a+up(.075f),b,.004f,ash,5);
        for(int s:{-1,1})for(int j=0;j<12;j++){
            auto at=[&](float t,float width){
                return mix(a+up(.075f),b,.28f+t*.72f)+V(.85f,.43f,-.23f)*
                  (s*width*.039f*sinf(t*pi)) + along(.026f*t*(t-1));
            };
            float t=j/12.f,w=(j+1)/12.f;
            auto rib=[&](float a){return at(a,1)+up(.022f*sinf(a*pi));};
            m.quad(world(at(t,0)),world(rib(t)),world(rib(w)),world(at(w,0)),s==1?ivory:linen);
            if(j&&j<11)rodRoom(at(t,0),rib(t),.00155f,ivory,4);
        }
        // Folded letter, fresh scarlet seal and a key laid beside the blotter.
        V letter(9.954f,h+.016f,17.24f);
        turned(letter,disk(-.22f),.214f,.008f,.128f,ivory);
        V dir=disk(-.22f),back=disk(pi/2-.22f);
        for(int s:{-1,1})rodRoom(letter+up(.006f)+dir*(s*.106f)+back*.059f,letter+up(.006f)-back*.013f,.002f,bronze,4);
        cone(letter+up(.006f),.009f,.021f,.019f,wine,10);
        cone(letter+up(.015f),.001f,.011f,.011f,brass,6);
        V hub(10.789f,h+.02f,17.247f);
        for(int i=0;i<12;i++)rodRoom(hub+disk(i*pi/6)*.029f,hub+disk((i+1)*pi/6)*.029f,.005f,brass,5);
        rodRoom(hub+along(.028f),hub+along(.143f),.007f,brass);
        for(float d:{.114f,.134f})box(hub.x+.015f,hub.y,hub.z+d,.03f,.012f,.01f,brass);
        // The chair is tucked almost completely under the ledger.
        for(float u:{10.308f,10.752f})for(float v:{16.695f,17.091f})
            box(u,y+.251f,v,.049f,.458f,.049f,walnut);
        box(10.53f,y+.494f,16.893f,.51f,.071f,.466f,panel);
        box(10.53f,y+.547f,16.893f,.476f,.049f,.42f,green);
        for(int i=-2;i<=2;i++)box(10.53f+.111f*i,y+.737f,16.683f,.034f,.48f,.045f,walnut);
        box(10.53f,y+.952f,16.683f,.536f,.106f,.06f,ash);
    }
    void office(){
        float y=hallY;
        box(10.75f,y+3.53f,16.75f,9.5f,.119f,2.48f,plaster);
        box(6,y+2.961f,16.75f,.184f,1.191f,2.523f,plaster);
        for(int s:{-1,1})box(6,y+1.189f,16.75f+s*.941f,.18f,2.378f,.642f,plaster);
        box(15.486f,y+1.811f,16.75f,.154f,3.622f,2.478f,walnut);
        nightWindow();officeLeaf(officeEntry);officeLeaf(officeExit);
        for(float x:{7.71f,9.523f,11.58f,14.535f}){
            box(x,y+3.329f,16.75f,.163f,.284f,2.482f,walnut);
            for(float s:{-1.f,1.f}){
                float z=16.75f+s*1.026f;
                box(x,y+1.64f,z,.132f,3.28f,.137f,walnut);
                beam({x,y+2.56f,z},{x,y+3.246f,z-.57f*s},.09f,ash);
            }
        }
        box(10.76f,y+1.066f,15.711f,9.393f,.089f,.114f,ash);
        for(int j=0;j<17;j++)box(6.3f+.542f*j,y+.51f,15.685f,.049f,1.027f,.054f,ash);
        carpet(10.314f,y,16.58f,7.71f,1.345f,wine);
        staffKeys();nightDesk();
        // Post sorted by wing. Not every compartment has mail.
        box(8.477f,y+1.39f,15.739f,1.631f,1.374f,.133f,walnut);
        for(int i=0;i<=5;i++)box(7.69f+i*.314f,y+1.39f,15.86f,.033f,1.373f,.333f,panel);
        for(int j=0;j<=6;j++){
            float h=y+.717f+.219f*j;
            box(8.475f,h,15.861f,1.616f,.042f,.357f,ash);
            if(j<6)for(int i=0;i<5;i++)if((j*7+i*3)%5<2){
                float u=7.847f+i*.314f;
                for(int k=0;k<=i%3;k++)turned({u,h+.04f+.022f*k,15.933f},disk(.17f*k-.09f),.229f,.021f,.216f,k?ivory:vellum);
                box(u,h,16.045f,.093f,.03f,.01f,brass);
            }
        }
        box(12.066f,y+.41f,15.86f,1.146f,.819f,.356f,walnut);
        box(12.066f,y+.85f,15.86f,1.205f,.073f,.411f,ash);
        for(int j=0;j<3;j++){
            box(12.25f,y+.952f+.123f*j,15.883f,.586f,.124f,.318f,j==1?wine:linen);
            box(12.46f,y+.952f+.123f*j,15.886f,.04f,.128f,.324f,piping);
        }
        for(int j=0;j<2;j++){
            box(12.022f+j*.454f,y+1.727f,15.765f,.405f,.561f,.038f,ivory);
            onFront(loom::Notice,1,j+1);
        }
        box(15.196f,y+1.405f,16.75f,.41f,2.81f,2.13f,walnut);
        for(int i=0;i<6;i++){
            float h=y+.292f+.433f*i;
            box(14.931f,h,16.75f,.292f,.048f,2.107f,ash);
            for(int j=0;j<3;j++){
                if(i!=j&&i+j!=5)books(14.918f,h+.029f,15.841f+.603f*j,5+(i*7+j*3)%5);
                else if(i!=1)for(int k=0;k<2+i%3;k++)
                    journal({14.924f,h+.025f+.058f*k,16.027f+.61f*j},1.57f+.074f*k,(k+j)%2?inkLeather:wine);
            }
        }
        banner(13.588f,y+1.976f,15.75f,1.147f,1.711f,1);
    }
