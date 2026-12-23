// The old apple market keeps its street scale. Eight river bays, two
// service yards and a covered weighing exchange feed the trunk road.
struct Wholesale : NorthFair {
    Wholesale(Block& city):NorthFair(city){}
    const Paint ear{0xb36031,Wall}, deep{0x274958,Wood}, seaGreen{0x297871,Wood},
                tile{0x973d32,Shingle}, dust{0xd6b282,Wall}, brickRed{0xad5034,Wall};
    Paint color(int i){return i==0?seaGreen:i==1?auburn:i==2?honey:deep;}
    void resetQuay(){at({-28,0,0});}
    V road(float u,float z){return {-u,wholesale::surface(u,z),z};}
    template<class Draw>void timed(int part,Draw draw){
        if(m.staticExport){if(wholesale::shown(part,7.2f))draw();return;}
        show(part,draw,wholesale::signal);
    }
    void stonework(){
        resetQuay();
        // Inside the quay terrace the crossfall only changes at ramps.
        // Sample the irregular hill more closely at the old road.
        for(int z=0;z<149;z++){
            float l=float(z);
            for(int i=0;i<212;){
                int j=std::min(212,i+(i<10||z>=117?2:8));
                quad(road(float(i),l),road(float(i),l+1),road(float(j),l+1),road(float(j),l),
                     slab*(.942f+.016f*((z+i/8)%5)));
                i=j;
            }
            if(z<67){
                V f=road(0,l)-up(.018f),g=road(0,l+1)-up(.018f);
                quad(f+side(.4f),f-side(.4f),g-side(.4f),g+side(.4f),stone);
            }
            for(float u:{0.f,212.f}){
                if(u==0&&z<67)continue;
                V c=road(u,l),d=road(u,l+1);
                quad(c,d,d-up(5),c-up(5),stone);
            }
        }
        for(int i=0;i<212;i+=2){
            float x=-1.f-i;
            box({x,-2.671f,.309f},2,5.34f,.734f,a.wet);
            box({x,-.674f,.156f},1.998f,1.325f,.544f,a.old);
            box({x,-.109f,.228f},1.994f,.24f,.847f,limestone);
            box({x,deck-.137f,-1.517f},1.995f,.268f,2.49f,plank*.83f);
            if(i%4==0){
                pin({x,deck-4.6f,-2.675f},{x,deck+.37f,-2.675f},.18f,tar,6);
                pin({x,deck+.23f,-2.675f},{x,deck+.32f,-2.675f},.208f,iron,6);
                box({x,-1.45f,-.215f},.32f,3.19f,.32f,oak);
            }
            auto bed=[&](float u,float z){return V(u,ports::bed(k,u-103,z),z);};
            for(float z=-46;z<0;z+=2)
                quad(bed(x+1,z),bed(x-1,z),bed(x-1,z+2),bed(x+1,z+2),Paint(0x776552,RiverRock));
        }
        // Parallel lines of polished paving show the two directions of travel.
        for(float s:{-1.f,1.f})for(float track:{-.8f,.8f}){
            float sh=2.13f*s+track;
            auto wear=[&](V p,V q,V d){
                p.y+=.019f;q.y+=.019f;
                quad(p+d,p-d,q-d,q+d,scree*.825f);
            };
            for(float u:{53.f,185.f}){
                float x=u+sh;
                for(float j=7;j<149;j++)wear(road(x,j),road(x,j+1),side(.112f));
            }
            for(float z:{8.f,48.f,113.f}){
                for(float u=3;u<209;u+=2)wear(road(u,z+sh),road(u+2,z+sh),along(.102f));
            }
        }
        // The two spurs stop on the surveyed street at different distances.
        for(float u:{53.f,185.f}){
            int stop=u<100?154:161;
            for(int dz=149;dz<stop;dz++)for(float dx=-6;dx<6;dx++){
                float i=u+dx,z=float(dz);
                quad(road(i,z),road(i+1,z),road(i+1,z+1),road(i,z+1),slab*.92f);
            }
        }
    }
    // A fruit, an ear of grain, the cut ends of three logs and a shuttle.
    void emblem(V p,int kind,float r){
        pin(p,p-along(.14f),r,color(kind),16);
        p=p-along(.174f);
        ring(p,.942f*r,.064f*r,gold,16);
        auto pt=[&](float x,float y){return p+V(r*x,r*y,-.089f);};
        if(kind==0){
            pin(pt(0,-.088f),pt(0,-.088f)-along(.07f),r*.477f,ochre,10);
            tri(pt(-.5f,.61f),pt(0,.57f),pt(-.024f,.33f),sail);
            tri(pt(.48f,.59f),pt(.13f,.641f),pt(.027f,.331f),sail);
        }else if(kind==1){
            beam(pt(0,-.65f),pt(0,.59f),r*.054f,gold);
            for(int i=0;i<3;i++)for(float s:{-1.f,1.f}){
                float y=-.38f+.299f*i;
                quad(pt(0,y),pt(.361f*s,y+.122f),pt(.44f*s,y+.347f),pt(.14f*s,y+.274f),sail);
            }
        }else if(kind==2){
            for(float dx:{-.326f,0.f,.326f}){
                V q=pt(dx,dx==0?.317f:-.24f);
                pin(q,q-along(.036f),r*.29f,linen,9);
                ring(q-along(.05f),r*.165f,r*.043f,oak,9);
            }
        }else{
            quad(pt(-.76f,0),pt(0,.356f),pt(.76f,0),pt(0,-.356f),sail);
            box(pt(0,0)-along(.06f),.597f*r,.121f*r,.08f,gold);
            for(float t:{-.55f,.55f})beam(pt(-.308f,t),pt(.308f,t),.058f*r,gold);
        }
    }
    void delivery(V p,int kind){
        if(kind==0){
            for(float s:{-1.f,1.f})crate(p+side(s*.62f),true,s<0);
        }else if(kind==1){
            for(float s:{-1.f,1.f})grain(p+side(s*.59f),.519f,true);
        }else if(kind==2){
            for(int i=0;i<4;i++)boom(p+V(0,i<3?.229f:.63f,i<3?(i-1)*.45f:0),3.57f,.214f,plank);
        }else{bale(p,1);bale(p+up(.756f),2);}
    }
    void landing(int i){
        float u=wholesale::berth(i),x=-u;
        int kind=i/2;
        // Use the river coordinate frame so that each mooring line meets
        // a post, including the last berth before the bend.
        a.o=b.o;
        lift(-103-u,-5.37f,i%2?7.74f:8.37f,false);
        timed(i,[&]{
            hull(-103-u,-5.37f,10.446f,2.126f,color(kind),false);
            V p(-103-u,w+.49f,-5.37f);
            box(p-up(.052f),14.67f,.109f,3.273f,husk);
            for(float s:{-1.f,1.f}){
                V c=p+side(s*4.366f);
                box(c+up(.364f),4.716f,.729f,2.922f,kind==3?indigo:kind==1?straw:kind==0?canopy:plank);
                for(float d:{-1.6f,0.f,1.6f})box(c+V(d,.369f,0),.083f,.755f,2.964f,rope);
            }
        });
        resetQuay();
        for(int j=0;j<9;j++){
            V f(x+8.18f-.348f*j,deck*(j+1)/9.f,-1.48f);
            box(f-up(.085f),.352f,.17f,1.689f,oak);
        }
        if(i%2==0){
            V f=road(u+9.015f,2.03f);
            box(f+up(.416f),.719f,.831f,.72f,limestone);
            pin(f+up(.701f),f+up(6.114f),.145f,deep);
            beam(f+up(5.762f),f+V(0,5.762f,-1.718f),.154f,husk);
            lampAt(f+V(0,4.99f,-1.589f),.786f);
        }
        // Keep a clear spine through the covered hall. Side stacks are
        // outgoing lots; the shuttered high space holds reserve stock.
        V base(-u,1.59f,31.5f);
        float high=6.774f+(i%2?.6f:0);
        roof(base+up(high),10.47f,20.21f,5.082f,kind==0?jade:kind==1?tile:kind==2?blueSlate:redRoof);
        for(float s:{-1.f,1.f}){
            for(int j=-2;j<=2;j++){
                V f=base+V(8.327f*s,0,4.661f*j);
                box(f+up(high*.5f-.31f),.418f,high+.62f,.426f,husk);
                box(f+up(.324f),.901f,1.439f,.934f,brick);
                box(f+up(.992f),1.033f,.215f,1.053f,limestone);
                beam(f+up(high-2.39f),f+V(-2.043f*s,high-.154f,0),.272f,oak);
                if(j<2)beam(f+up(high-.33f),f+V(0,high-.33f,4.68f),.369f,color(kind));
            }
            V e=base+V(0,high,9.422f*s);
            beam(e-side(10.113f),e+side(10.113f),.36f,color(kind));
            tri(e-side(10.06f),e+side(10.06f),e+up(5.01f),kind%2?dust:chalkWall);
            for(int j=-3;j<=3;j++){
                V v=e+V(2.352f*j,0,s*.067f);
                beam(v,v+up(4.93f-1.142f*abs(j)),.192f,husk);
            }
            for(float t:{-1.f,1.f})beam(e+side(t*9.95f),e+up(4.992f),.331f,husk);
            for(float dz:{-4.f,3.f}){
                V q=base+V(s*5.739f,.111f,dz);
                box(q,5.394f,.222f,6.057f,oak);
                for(float offs:{-2.f,2.f})box(q+along(offs),5.426f,.263f,.078f,iron);
            }
        }
        emblem(base+V(0,high+1.947f,-9.729f),kind,1.641f);
        awning(base+V(0,high-.418f,-9.39f),17.726f,kind%2?madder:canopy,2.452f);
        for(float s:{-1.f,1.f}){
            V q=base+V(s*8.33f,high-1.556f,-9.533f);
            box(q,1.237f,1.867f,.29f,color(kind));
            for(int n=0;n<=i%2;n++)box(q+V(.284f*(n-i%2*.5f),0,-.16f),.151f,.901f,.088f,salt);
        }
        for(float s:{-1.f,1.f}){
            V highPost=base+V(s*8.348f,4.512f,-9.11f);
            beam(highPost,highPost-along(2.919f),.146f,oak);
            beam(highPost-up(.856f),highPost-along(1.891f),.14f,oak);
            m.festival(a.w(highPost-along(.545f)),a.w(highPost-along(2.697f)),
                       a.w(highPost+V(.326f*s,-2.477f,-1.61f)),kind%2?madder:canopy);
        }
        if(i%2==0)timed(22+kind,[&]{
            for(float sideX:{-5.739f,5.739f})for(float dz:{-5.f,-3.f,2.f,4.f})
                delivery(base+V(sideX,.229f,dz),kind);
            for(float sx:{-1.f,1.f}){
                V pile=base+V(6.31f*sx,0,-12.449f);
                box(pile+up(.143f),3.791f,.62f,3.76f,oak);
                for(int j=-1;j<=1;j++){
                    V lift=pile+V(0,.457f,1.137f*j);
                    if(kind==1){grain(lift-side(.94f),.455f,true);grain(lift,.462f,true);grain(lift+side(.93f),.431f,true);}
                    else if(kind==2){for(int h=0;h<3;h++)box(lift+up(.226f+.445f*h),3.24f,.419f,.89f,h%2?husk:honey);}
                    else if(kind==0){crate(lift-side(1.1f),false,true);crate(lift,true);crate(lift+side(1.1f),true,true);}
                    else{bale(lift-side(.85f));bale(lift+side(.85f),2);}
                }
            }
        });
    }
    void depot(float u,float width,int kind){
        V p(-u,wholesale::top,86.09f);
        float h=kind==1?14.898f:kind==3?11.30f:9.336f;
        float half=width*.5f;
        box(p+up(h*.5f),width,h,18.224f,kind==1?brickRed:kind==2?dust:kind==0?chalkWall:ear);
        box(p+up(.625f),width+.36f,1.25f,18.467f,a.old);
        int ridges=width>31?3:2;
        float bay=width/ridges;
        for(int j=0;j<ridges;j++){
            V c=p+side((j+.5f)*bay-half);
            roof(c+up(h),.5f*bay+.176f,19.628f,4.56f,kind==0||kind==2?redRoof:blueSlate);
            for(float s:{-1.f,1.f}){
                V e=c+V(0,h,s*9.152f),toe=c+along(s*9.327f);
                tri(e-side(bay*.5f),e+side(bay*.5f),e+up(4.554f),chalkWall);
                beam(e-side(bay*.5f),e+side(bay*.5f),.297f,husk);
                for(float t:{-1.f,1.f}){
                    beam(e+side(t*bay*.5f),e+up(4.523f),.24f,husk);
                    beam(e+side(1.7f*t),e+V(1.7f*t,3.225f,0),.198f,husk);
                    box(toe+V(t*2.34f,2.422f,0),.284f,4.845f,.441f,husk);
                    box(toe+V(t*1.105f,2.273f,0),2.162f,4.546f,.223f,color(kind));
                    beam(toe+V(.133f*t,.398f,s*.193f),toe+V(2.055f*t,4.117f,s*.193f),.192f,oak);
                    for(int k0=0;k0<(h>11?2:1);k0++){
                        V win=toe+V(t*2.729f,6.689f+3.28f*k0,0);
                        box(win,2.529f,2.479f,.168f,cream);
                        box(win+along(.109f*s),2.215f,2.227f,.112f,deep);
                        box(win+along(.188f*s),2.215f,.104f,.105f,honey);
                        box(win+along(.188f*s),.127f,2.227f,.093f,honey);
                    }
                }
                beam(e,e+up(4.485f),.211f,husk);
                box(toe+up(4.838f),5.6f,.295f,.94f,oak);
                if(s<0)emblem(e-along(.282f)+up(1.674f),kind,1.191f);
                V hoist=toe+up(h-.273f);
                beam(hoist,hoist+along(2.182f*s),.182f,husk);
                pin(hoist+along(1.921f*s),hoist+V(0,-1.353f,1.921f*s),.047f,rope);
                ring(hoist+V(0,-1.498f,1.921f*s),.158f,.054f,iron,8);
            }
        }
        for(float s:{-1.f,1.f})for(int j=-2;j<=2;j++){
            V upright=p+V(half*s,h*.5f,4.53f*j);
            box(upright,.424f,h+.28f,.291f,brick);
        }
    }
    void exchange(){
        V p(-106,wholesale::top,86);
        // A weighing hall over an open crossing. Neither a gate nor a shrine.
        for(float s:{-1.f,1.f}){
            V q=p+side(9.025f*s);
            box(q+up(6.604f),7.713f,13.208f,20.017f,claret);
            box(q+up(1.058f),7.93f,2.117f,20.495f,brick);
            roof(q+up(13.236f),4.317f,21.257f,4.724f,jade);
            for(float t:{-1.f,1.f}){
                V g=q+along(10.093f*t);
                tri(g+V(-3.938f,13.184f,0),g+V(3.938f,13.184f,0),g+up(17.944f),chalkWall);
                for(int j=-1;j<=1;j++){
                    V f=g+side(j*2.407f);
                    beam(f,f+up(13.147f),.259f,oak);
                    for(int k0=0;k0<3;k0++){
                        V win=f+V(0,3.256f+k0*3.814f,t*.145f);
                        box(win,1.761f,2.658f,.206f,trim);
                        box(win+along(.14f*t),1.499f,2.402f,.151f,deep);
                        box(win+along(.233f*t),.113f,2.418f,.119f,honey);
                        box(win+along(.233f*t),1.517f,.131f,.109f,honey);
                    }
                }
                for(float v:{1.928f,5.197f,9.019f,13.129f})box(g+up(v),8.078f,.256f,.445f,limestone);
                box(g+up(15.172f),.23f,4.014f,.237f,oak);
            }
        }
        V h=p+up(8.67f);
        box(h+up(3.543f),11.71f,7.089f,16.443f,dust);
        roof(h+up(7.053f),6.412f,17.548f,5.194f,blueSlate);
        for(float s:{-1.f,1.f}){
            V e=h+along(s*8.266f);
            arch(e-up(4.367f),5.106f,4.24f,oak);
            box(e,11.844f,.423f,.953f,oak);
            V tip=e+up(12.071f);
            tri(e+V(-5.948f,7,0),e+V(5.948f,7,0),tip,brickRed);
            for(int j=-2;j<=2;j++){
                V q=e+side(j*1.981f);
                beam(q,q+up(11.983f-1.68f*abs(j)),.27f,husk);
            }
            box(e+up(7.055f),12.236f,.338f,.501f,oak);
        }
        seal(h+V(0,4.367f,-8.734f),3.002f);
        // Visible across the river bend, a copper lantern with a wind pennant.
        V t=p+up(20.274f);
        pin(t-up(3.188f),t+up(2.024f),3.144f,brick,8);
        pin(t+up(1.826f),t+up(2.366f),3.494f,limestone,8);
        for(int i=0;i<8;i++){
            V v=t+V(2.518f*cosf(tau*i/8),2.24f,2.518f*sinf(tau*i/8));
            pin(v,v+up(4.114f),.178f,deep);
        }
        pin(t+up(6.176f),t+up(6.653f),3.28f,honey,8);
        pin(t+up(6.611f),t+up(14),3.644f,jade,8,.216f);
        pin(t+up(13.947f),t+up(16.71f),.114f,brass);
        m.festival(a.w(t+up(16.708f)),a.w(t+up(14.611f)),a.w(t+V(5.033f,15.143f,.61f)),madder);
        lampAt(t+up(3.962f),2.274f,1.1f);
        for(float s:{-1.f,1.f})lampAt(h+V(0,-1.074f,6*s),1.082f);
        for(float s:{-1.f,1.f}){
            V f=p+V(3.947f*s,0,0);
            box(f+up(.626f),1.323f,1.255f,12.811f,color(s>0?0:3));
            box(f+up(1.307f),1.492f,.169f,13.211f,oak);
            for(int j=-2;j<=2;j++){
                V slip=f+V(0,1.423f,j*2.29f);
                box(slip,.788f,.066f,1.182f,linen);
                for(int l=-3;l<=3;l++)box(slip+V(.069f*l,.038f,.131f),.019f,.013f,.721f,ink);
            }
        }
    }
    void yard(){
        for(int i=0;i<14;i++){
            float u=wholesale::pad[i];int kind=u<53?0:u<106?1:u<150?2:3;
            V p(-u,wholesale::top,103);
            for(float s:{-1.f,1.f}){
                box(p+V(s*1.932f,.019f,0),.139f,.044f,8.214f,limestone);
                box(p+V(s*1.241f,.217f,-3.499f),.668f,.441f,.588f,tar);
            }
            timed(8+i,[&]{
                box(p+up(.769f),1.915f,.171f,4.594f,oak);
                for(float s:{-1.f,1.f}){
                    for(float t:{-1.f,1.f}){
                        V hub=p+V(1.107f*s,.554f,1.392f*t);
                        pin(hub-side(.15f),hub+side(.15f),.144f,honey);
                        halo(hub,up(),along(),.494f,.119f,oak,12);
                        halo(hub,up(),along(),.546f,.05f,iron,12);
                        for(int g=0;g<4;g++){
                            V spoke=V(0,.49f*sinf(g*pi/4),.49f*cosf(g*pi/4));
                            beam(hub-spoke,hub+spoke,.077f,plank);
                        }
                    }
                    box(p+V(.914f*s,1.064f,0),.134f,.495f,4.572f,color(kind));
                    beam(p+V(.737f*s,.72f,1),p+V(.737f*s,.876f,4.032f),.116f,husk);
                }
                for(int j=-1;j<=1;j++){
                    V q=p+V(0,.863f,j*1.379f);
                    if(kind==0)crate(q,true,j!=0);
                    else if(kind==1)grain(q,.537f,true);
                    else if(kind==2)box(q+up(.298f),1.589f,.596f,1.28f,honey);
                    else bale(q,2);
                }
            });
        }
        for(float u:{53.f,185.f}){
            V p(-u,wholesale::top,119);
            for(float s:{-1.f,1.f}){
                V q=p+side(s*6.286f);
                box(q+up(.653f),1.162f,1.859f,1.208f,stone);
                box(q+up(4.993f),.56f,8.459f,.546f,deep);
                beam(q+up(4.447f),q+V(-2.413f*s,7.153f,0),.272f,oak);
                lampAt(q+V(-.611f*s,4.819f,0),1.508f);
            }
            box(p+up(7.331f),13.698f,.431f,.735f,husk);
            for(int i=-1;i<=1;i++){
                V q=p+V(4.639f*i,7.541f,0);
                m.festival(a.w(q-side(2.163f)),a.w(q+side(2.163f)),a.w(q+V(.463f,-1.357f,.467f)),u<100?canopy:madder);
            }
            // The gate paddles point opposite ways: loaded and returning.
            for(float s:{-1.f,1.f}){
                V q=p+V(2.177f*s,6.864f,-.368f);
                box(q,2.257f,1.226f,.124f,deep);
                q=q-along(.116f);
                for(float f:{0.f,.982f}){
                    V face=q+along(f);
                    if(f>0)box(face-along(.134f),2.245f,1.22f,.12f,deep);
                    beam(face-up(.42f),face+up(.42f),.091f,cream);
                    for(float t:{-1.f,1.f})beam(face+up(.422f*s),face+V(.365f*t,.099f*s,0),.099f,gold);
                }
            }
        }
    }
    void workers(){
        if(m.staticExport)return;
        namespace n=meridian::noon;
        meridian::Close<Block> model{m};
        auto actor=[&](float u,float z,float dx,float dz,int type,n::Activity act,int part){
            V origin=wholesale::point(wholesale::foot(u,z));
            V f=unit(b.x*dx+b.z*dz);
            n::Resident person{meridian::local(origin),{dot(f,E),0,dot(f,N)},1.614f+.037f*(type%5),type,act,-1};
            show(part,[&]{model.person(person,true);},wholesale::porter);
            m.hands.back().hub=origin;
        };
        for(int i=0;i<8;i++){
            float u=wholesale::berth(i);
            actor(u-1.814f,2.77f,-1,.16f,7+i,n::Chat,i);
            if(i%2)continue;
            actor(u-3.088f,24.917f,1,.4f,11+i,n::Read,22+i/2);
            actor(u-3.08f,26.898f,.68f,-1,14+i,n::Serve,22+i/2);
        }
        for(int j:{0,1,2,7,8,9}){
            actor(wholesale::pad[j]+1.732f,102.55f,1,.46f,19+j,n::Read,8+j);
        }
        actor(2.92f+106,83,-1,.4f,17,n::Notice,22);
    }
    void build(){
        size_t count=m.triangleCount();
        auto original=m.seed;m.seed=832015;
        stonework();
        for(int i=0;i<8;i++)landing(i);
        depot(24,38,0);depot(75,26,1);depot(134,24,2);depot(163,25,3);
        exchange();yard();workers();
        m.seed=original;
        printf("WHOLESALE 212 m port, eight river berths, fourteen pads, %zu triangles\n",m.triangleCount()-count);
    }
};
