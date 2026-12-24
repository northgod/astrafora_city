int lots=0, alongRoad=0;
    const Paint grass=Paint(0x78924f,Leaf), grass2=Paint(0x496b43,Leaf),ashlar=Paint(0xe3d1b8,Stone);
    const Paint crimson=Paint(0x9d3031,Fabric),jade=Paint(0x20614d,Fabric),azure=Paint(0x274f85,Fabric);
    void rect(V p,V f,float w,float h,float d,Paint m){
        box(p,rightOf(f)*(w/2),up(h/2),f*(d/2),m);
    }
    void copse(V base,float h,bool pine=false){
        Scope batch(*this,Orchards);
        V a=on(base);
        rod(a-up(.61f),a+up(h*.6f),h*.03f,oak,5,h*.017f);
        V hue=pick(2)?V(.99f,.97f,.83f):V(.88f,.94f,.96f);
        uint32_t s=scramble(seed);
        if(pine){
            float phase=rnd(s)*pi;
            for(int i=0;i<4;i++){
                float angle=phase+pi*i*.25f;
                V u=disk(angle)*(.25f*h);
                V v=disk(angle+pi*.5f)*(.027f*h*(i%2?1:-1));
                spray(a+up(h*.644f),u,v+up(.534f*h),4+(i%2),hue);
            }
        }else{
            advance(6);
            // Three limbs, nine clusters. Local gaps and smaller clumps break up the silhouette.
            float phase=rnd(s)*tau;
            for(int k=0;k<3;k++){
                float angle=phase+k*tau/3;
                V axis=disk(angle),sideways=disk(angle+pi*.5f);
                V branch=a+up(h*.612f)+axis*(.171f*h);
                rod(a+up(h*.315f),branch,h*.018f,oak,4,h*.005f);
                for(int j=0;j<3;j++){
                    V p=branch+up(h*((j-1)*.152f+.058f*rnd(s)))+
                        sideways*(h*((j==1?.14f:-.045f)+.057f*rnd(s)))+axis*(h*(j==2?-.106f:.048f));
                    float rot=angle+rnd(s)*pi;
                    for(int c=0;c<2;c++){
                        float u=rot+c*pi*.5f;
                        V across=disk(u)*(.29f*h);
                        V rise=up(.248f*h)+disk(u+pi*.5f)*((c?1.f:-1.f)*h*(.104f+.067f*rnd(s)));
                        spray(p,across,rise,int(4*rnd(s)),hue*(.86f+j*.064f+.07f*rnd(s)));
                    }
                }
            }
            for(int k:{-1,1}){
                spray(a+up(h*(.675f+.117f*k)),disk(phase)*(.36f*h),
                      (disk(phase+pi*.5f)+up(.53f*k))*(.36f*h),int(4*rnd(s)),hue);
            }
        }
    }
    #include "quarter_shell.hpp"
    void farHome(V base,V f,float w,float d,float h,bool noble,int era=0,int* replacement=nullptr,int parcel=-1,int slot=0){
        // Only 16 triangles per massing. A real gable casts shadows on the neighbouring block.
        size_t shell=tris.size();
        ++lots;
        V x=rightOf(f)*(w*.5f),z=f*(d*.5f),a=base+up(h);
        const unsigned roofs[]={0xa35137,0x823626,0xb55c3a,0x7e3b30,0x553b3d,0x425071,0xa9563e};
        const unsigned colors[]={0xd1a367,0xeecfa4,0xb88068,0xded9c1,0x92aba1,0xbd967d};
        Paint wall(colors[pick(6)],Town),roof(roofs[pick(7)],Shingle);
        if(era==2)roof=Paint(pick(3)?0x884633:0x544440,Shingle)*R(.74f,1.26f);
        if(era==4)wall=Paint(pick(3)?0xb87c53:0x88a29b,Town);
        if(era==5)roof=Paint(pick(4)?0xa24a30:0x664636,Shingle)*R(.77f,1.23f);
        if(era==6&&pick(3)==0)roof=slate;
        if(noble){wall=Paint(0xe0d3c0,Town);roof=slate*R(.74f,1.21f);}
        V top=a+up(w*R(.38f,.64f)),y=up(h+6);
        if(!previousTown&&ignis::reserved(base,x,z)){--lots;return;}
        // Retain the four original lot addresses and the town's random sequence.
        // Their detailed sheds are assigned to these lots after the other streets.
        if(replacement){*replacement=keepAddress(base,f,w,h,d,-2,-1,-1,noble);return;}
        if(parcel>=0){
            quarterShell(parcel,slot,base,f,w,d,h,top,wall,roof);
            return;
        }
        for(float g:{-1.f,1.f}){
            V m=a+z*g;
            quad(m-x,m+x,m+x-y,m-x-y,wall);
            triangle(m-x,m+x,top+z*g,wall);
            V b=a+x*g;quad(b-z,b+z,b+z-y,b-z-y,wall);
            quad(b-z,b+z,top+z,top-z,roof);
        }
        assignLot(shell,keepAddress(base,f,w,h,d,-2,-1,-1,noble));
    }
    void riverWall(V a,V b,float level){
        quad(a,b,flat(b)+up(level-.54f),flat(a)+up(level-.54f),stone);
    }
    #include "island_blocks.hpp"
    void land(){
        if(!previousTown){islandLand();return;}
        auto &g=terrain;
        for(int i=0;i<Terrain::count;i++)for(int j=0;j<g.nr-1;j++){
            float r=(g.rings[j+1]+g.rings[j])*.5f;
            V a=g.p(i,j),b=g.p(i+1,j),c=g.p(i+1,j+1),d=g.p(i,j+1);
            V p=(a+c)*.5f;
            if(fabsf(r-S::radius)<S::waterWidth*.5f||fabsf(r-S::moat)<S::moatWidth*.5f){
                float y=r>1500?S::riverLevel:0;
                if(r>1500||armDist((d+c)*.5f)>S::armWidth*.47f)riverWall(d,c,y);
                riverWall(a,b,y);
                quad(flat(a)+up(y),flat(b)+up(y),flat(c)+up(y),flat(d)+up(y),water);
                continue;
            }
            int streets=std::max(1,int(roundf(r/52.f)));
            float col=(i+.5f)*tau/Terrain::count;
            float spokes=fabsf(sinf(8*col))*r/8;
            float road=(p.x>-560&&p.x<750&&dot(p-S::clock,N)<75)?nearest(p):1e5f;
            bool paving=road<10.7f||spokes<9.f||fabsf(r-52*streets)<5.f||fabsf(r-S::radius)<24;
            if(r>1670)paving=road<12||spokes<12;
            if(r>1900)paving=toCountry(p)<15||sq(p-S::annex)<122*122;
            if((fabsf(p.x)<154&&p.z>-165&&p.z<146)||r<103||sq(p-S::basin)<760||sq(p-S::market)<2500)paving=true;
            if(sq(p-S::quad)<140*140||sq(p-S::gate)<49*49)paving=true;
            for(V home:{S::ignis,S::azurite,S::chronos})if(sq(p-home)<31*31)paving=true;
            float shade=.86f+.12f*sinf(p.x*.045f+p.z*.048f);
            if(r>1920)shade=.74f+.12f*sinf(i/17.f+j*.3f)+.077f*cosf(i/12.f);
            Paint field=r>1920&&((int(scramble((i/6)*103+j/5))%11)==0)?Paint(0xb89c64,Leaf):grass;
            if(r>3700)field=grass2;
            quad(a,b,c,d,paving?Paint(r>1680?0xb79c7a:0xc1ad96,Street):field*shade);
        }
        for(int j=1;j<int(std::size(S::harbor));j++){
            V a=S::harbor[j-1],b=S::harbor[j],x=E*(S::armWidth*.5f+2.6f);
            if(j==1)a=mix(a,b,.115f);
            if(j==5)b+=-N*4;
            quad(a-x+up(.015f),a+x+up(.015f),b+x+up(.015f),b-x+up(.015f),water);
        }
    }
    void bridge(V a,V b,float width,float y,float depth,bool lamps=true,bool caps=true){
        V f=unit(flat(b-a)),x=rightOf(f),p=(a+b)/2;float l=len(flat(b-a));
        p=flat(p)+up(y);
        rect(p-up(.53f),f,width,1.06f,l,Paint(0xd2b898,Street));
        int spans=std::max(1,int(roundf(l/19)));
        if(!previousTown&&spans%2==0)++spans;
        for(int j=1;j<spans;j++){
            V q=p+f*(l*j/spans-l/2);
            rect(q-up(depth*.5f),f,width+.6f,depth,2.8f,stone);
        }
        for(int k:{-1,1}){
            V q=p+x*((width*.5f-.25f)*k);
            rect(q+up(.41f),f,.52f,.9f,l,stone);
            rect(q+up(.94f),f,.73f,.18f,l,pale);
            for(int j=0;j<=spans;j++){
                V c=q+f*(l*j/spans-l/2);
                rect(c+up(.74f),f,1.15f,1.54f,1.15f,trim);
                if(lamps&&j%2==0)lantern(c+up(1.42f),3.28f,false);
                if(caps&&!lamps&&j%2==0)rod(c+up(1.42f),c+up(3.8f),.76f,slate,5,.01f);
            }
        }
    }
    void parapet(V a,V b,float h,bool trimTop=true){
        V v=flat(b-a),p=(a+b)/2;
        rect(p+up(h*.5f-1.8f),rightOf(unit(v)),len(v)+.19f,h+3.6f,3.5f,stone);
        if(trimTop)rect(p+up(h-.62f),rightOf(unit(v)),len(v)+.28f,.86f,4.1f,pale);
    }
    void surroundings(){
        if(!previousTown)islandWalls();
        else{
        for(int k=0;k<16;k++){
            V v=radial(tau*k/16);
            auto r=[&](float n){return flat(S::clock)+v*n;};
            if(k!=0)bridge(r(S::radius+19),r(S::radius-19),k%4?10.f:18.f,5,6,false);
            if(k%2==0)bridge(r(S::moat+80),r(S::moat-80),k%4?11.f:19.f,5,12,k%4==0);
        }
        bridge(S::carriageS,S::carriageN,S::carriageWidth,5,6);
        for(int k=0;k<512;k++){
            float a=tau*k/512;
            V v=radial(a),p=flat(S::clock)+v*S::outer+up(5);
            if(k%64!=0&&k%64!=63){
                parapet(p,flat(S::clock)+radial(a+tau/512)*S::outer+up(5),14.5f);
                V x=rightOf(v);
                for(int i=0;i<5;i++)rect(p+x*(i*4.11f)+up(14.95f),v,2.1f,1.4f,3.67f,stone);
            }
            if(k%5==0&&k%64>2&&k%64<62){
                rod(p-up(3),p+up(18),6.4f,stone,8);rod(p+up(17),p+up(19),7.1f,trim,8);
                rod(p+up(19),p+up(34),7.8f,slate,8,.12f);
            }
            if(k%64==0)portal(p,v,19,22,k%128==0?azure:jade,false);
        }
        for(int ring=0;ring<3;ring++){
            float r=ring==0?122.f: (ring==1?410.f:691.f);
            for(int i=0;i<320;i++){
                float t=tau*i/320;V a=on(flat(S::clock)+radial(t)*r),b=on(flat(S::clock)+radial(t+tau/320)*r);
                if(i%20==0||i%20==19||nearest((a+b)/2)<22||sq(a-S::quad)<210*210)continue;
                if(!ring&&!previousTown&&meridian::hallLot((a+b)*.5f))continue;
                parapet(a,b,ring?5.4f:7.5f);
                if(i%10==0){rod(a-up(4),a+up(10),4.2f,stone,8);rod(a+up(10),a+up(23),4.9f,slate,8,.03f);}
            }
        }
        }
        for(int j=0;j<193;j++){
            float a=tau*j/193;
            float dist=previousTown?R(3860,5820):R(4640,6270)+360*sinf(a*5);
            V p=flat(S::clock)+radial(a)*dist;
            float z=R(134,506);Paint rock(pick(2)?0x557172:0x617677);
            // Break up the perfectly conical silhouette at the low horizon.
            float radius=R(550,1260);
            V peak=p+up(z*.86f);
            auto ridge=[&](int i,int level){
                float u=(i%15)*tau/15;
                float n=(scramble((i%15)*3701u+j*7193u+level*281u)&0xffff)/65535.f;
                if(level==0)return p-up(256)+disk(u)*radius;
                float d=level==1?.46f:.137f;
                return p+disk(u)*(radius*d*(.83f+n*.34f))+up(z*((level==1?.14f:.58f)+n*.29f));
            };
            for(int k=0;k<15;k++){
                for(int h=0;h<2;h++)quad(ridge(k,h),ridge(k+1,h),ridge(k+1,h+1),ridge(k,h+1),rock);
                triangle(ridge(k,2),ridge(k+1,2),peak,rock);
            }
        }
        if(previousTown)rod(flat(S::annex)-up(40),S::annex-up(1),184,stone,24,142);
        church(S::annex,-N,68,58);
        for(int i=-2;i<=2;i++)if(i){V a=S::annex+E*(i*54.f);spire(a,50+R(0,20),10);rect(a+up(16),-N,46,36,74,ashlar);}
    }
    bool reserved(V p,float r){
        if(sq(p-S::quad)<184*184||sq(p-S::gate)<93*93||r<147||fabsf(r-410)<13||fabsf(r-691)<13)return true;
        if(fabsf(p.x)<162&&p.z>-161&&p.z<155)return true;
        if(sq(p-S::market)<63*63||sq(p-S::station)<42*42||sq(p-S::council)<75*75||sq(p-S::sanctuary)<82*82)return true;
        if(armDist(p)<30)return true;
        for(V q:{S::ignis,S::azurite,S::chronos,S::workshop,S::books,S::park,S::arena})if(sq(p-q)<57*57)return true;
        return nearest(p)<30;
    }
    void town(){
        if(!previousTown){islandTown();return;}
        for(float r=164;r<1650;r+=26){
            if(fabsf(r-S::radius)<30)continue;
            int n=int(tau*r/17);float phase=R(0,1);
            for(int j=0;j<n;j++){
                float a=tau*(j+phase)/n;
                if(fabsf(sinf(8*a))*r/8<22)continue;
                V v=radial(a),p=flat(S::clock)+v*(r+R(-2.7f,2.7f));
                if(reserved(p,r))continue;
                bool noble=r<470;
                if(r<810&&pick(8)<(noble?4:3)){
                    if(pick(4)==0)copse(p,R(8,18),true);
                    continue;
                }
                if(pick(14)==0)continue;
                V base=on(p);float h=noble?R(16,32):R(6.5f,16);
                farHome(base,v*(pick(2)?1.f:-1.f),R(10,15.8f),R(12,19.1f),h,noble);
                if(pick(noble?7:85)==0){
                    rod(base+up(h-3),base+up(h+12),3.35f,ashlar,6);
                    rod(base+up(h+12),base+up(h+33),3.99f,slate,6,.03f);
                }
            }
        }
        for(int k=0;k<85;k++){
            V q=flat(S::clock)+radial(R(0,tau))*R(2050,3220);
            if(sq(q-S::annex)<380*380)continue;
            for(int j=0;j<20;j++){
                V a=q+E*(22.f*(j%5))+N*(29.f*(j/5));if(radiusOf(a)<1890||toCountry(a)<25)continue;
                if(pick(3))farHome(on(a),-N,13,14,R(5,11),false);
                else copse(a,13,true);
            }
        }
    }
