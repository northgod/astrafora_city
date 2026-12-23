void pennant(V p,V f,float w,float h,Paint m,int house=-1){
        V x=rightOf(f);
        beam(p-x*w*.67f,p+x*w*.67f,.09f,.11f,gold,f);
        standard(p,x,f,w,h,h*.14f,m,true,house);
    }
    void portal(V p,V f,float width,float h,Paint m,bool college){
        V x=rightOf(f);float span=width*.5f,deep=college?1.65f:3.7f;
        for(int k:{-1,1}){
            V axis=x*float(k),a=p+axis*(span+2.75f);
            rect(a+up(.5f*h-1.6f),f,5.6f,h+3.2f,deep*2+1,ashlar);
            for(float s:{.03f,.49f,.89f,1.f})rect(a+up(h*s),f,6.3f,.63f,deep*2+1.6f,trim);
            spire(a+up(h*.78f),h*.47f,2.94f);
            V post=a+f*(deep+.67f);
            pennant(post+up(.82f*h),f,2.72f,.41f*h,college?(k<0?crimson:jade):m);
            if(college){
                for(float j:{-2.25f,2.25f}){
                    V b=post+x*j;rod(b,b+up(h+.35f),.46f,pale,8);
                    rod(b+up(h),b+up(h+4.32f),.66f,slate,8,.05f);
                }
                V fence=a+axis*23;
                rect(fence+up(.7f),f,40,3.9f,1.8f,stone);
                for(int j=0;j<9;j++){
                    V b=fence+axis*(j*5.f-20);
                    rect(b+up(2.59f),f,1.1f,6.7f,1.1f,pale);
                    rod(b+up(5.9f),b+up(7.25f),.77f,slate,5,.04f);
                    for(int n=0;n<12;n++)rod(b+axis*(n*.4f)+up(2.62f),b+axis*(n*.4f)+up(4.7f),.043f,iron,4);
                }
                lantern(a+f*5.6f,4.7f);
            }
            auto at=[&](int i,float s,float rise){
                float u=i/14.f;
                return p+axis*(span*(1-u*u))+up(h*(.48f+.432f*u)+rise)+f*s;
            };
            for(int i=0;i<14;i++){
                quad(at(i,-deep,0),at(i+1,-deep,0),at(i+1,deep,0),at(i,deep,0),trim);
                for(int face:{-1,1}){
                    V a=at(i,face*deep,0),b=at(i+1,face*deep,0);
                    auto top=[&](V q){return flat(q)+up(p.y+h+.22f*h*(1-fabsf(dot(q-p,x))/span));};
                    quad(a,b,top(b),top(a),ashlar);
                    beam(a,b,.71f,.61f,pale,f);beam(a+up(.74f),b+up(.74f),.16f,.36f,gold,f);
                    beam(top(a),top(b),.75f,.78f,trim,f);
                }
            }
            V end=p+axis*span+up(h);
            quad(end-f*deep,end+f*deep,p+up(h*1.22f)+f*deep,p+up(h*1.22f)-f*deep,slate);
        }
        V crest=p+up(h*1.037f)+f*(deep+.14f);
        rod(crest,crest+f*.31f,1.74f,indigo,24);emblem(crest+f*.35f,x,f,1.6f);
        pennant(p+up(h*.857f)+f*deep,f,2.5f,h*.29f,m);
    }
    void lancet(V p,V f,float w,float h){
        V x=rightOf(f);
        rect(p+up(h*.39f),f,w,h*.78f,.27f,dark);
        V a=p+up(h*.77f)+f*.135f;
        triangle(a-x*(w*.5f),a+x*(w*.5f),a+up(h*.23f),dark);
        rect(p+up(h*.39f)+f*.165f,f,w*.79f,h*.706f,.095f,Paint(0xca9262,Glass));
        if(legacyScene||h>7){
            rect(p+up(h*.426f)+f*.22f,f,w*.071f,.806f*h,.093f,trim);
            rect(p+up(h*.529f)+f*.22f,f,w,.12f,.11f,pale);
        }else{
            V cap=p+up(h*.743f)+f*.211f;
            triangle(cap-x*(w*.395f),cap+x*(w*.395f),cap+up(h*.21f),Paint(0xca9262,Glass));
            rect(p+up(h-.024f),f,.267f,.289f,.581f,trim);
            place(Lancet,p+up(.485f*h)+f*.278f,f,V(w*.952f,h*.944f,.153f));
        }
        for(int j:{-1,1}){
            V b=p+x*(j*.53f*w);
            rect(b+up(.387f*h),f,.195f,h*.79f,.44f,pale);
            beam(b+up(.77f*h),p+up(h),.22f,.52f,pale,f);
        }
        rect(p,f,w+.67f,.23f,.69f,trim);
    }
    // Front centre is the datum. The roof ridge runs along the facade.
    void hall(V p,V f,float width,float depth,int floors,Paint roof,Paint color,bool turrets=true){
        V x=rightOf(f);float h=5.17f*floors,peak=.49f*depth;
        rect(p+up(h*.5f-2.5f)-f*(depth/2),f,width,h+5,depth,ashlar);
        rect(p+up(h*.5f)-f*(depth+.025f),f,width,h,.1f,Paint(0xd5c6b5,Town));
        for(int sign:{1,-1}){
            V g=p+up(h)+x*(sign*width*.5f)-f*(depth*.5f);
            triangle(g-f*(depth*.5f),g+f*(depth*.5f),g+up(peak),trim);
            V a=p+up(h)-f*(depth/2)+f*(sign*(depth/2+.54f)),b=p+up(h+peak)-f*(depth/2);
            quad(a-x*(width/2+.52f),a+x*(width/2+.52f),b+x*(width/2+.52f),b-x*(width/2+.52f),roof);
            if(turrets){
                V base=p+x*(sign*width*.482f)-f*2;
                float rad=fminf(3.85f,width*.113f);
                spire(base-up(2),h+6,rad);
                rod(base+up(h+4.27f),base+up(h+rad*4.21f+4),rad*1.29f,roof,8,.035f);
            }
        }
        for(int i=0;i<=floors;i++)rect(p+up(i*5.17f+.16f)-f*(depth/2),f,width+.86f,.47f,depth+1.27f,trim);
        int count=int(width/10);float span=width/(2*count+1);
        for(int j=-count;j<=count;j++){
            V a=p+x*(j*span);
            for(int i=0;i<floors;i++){
                if(j==0&&i==0){
                    rect(a+up(2.3f)+f*.19f,f,3.4f,4.6f,.39f,dark);
                    rect(a+up(2.08f)+f*.39f,f,2.9f,4.15f,.14f,plank);
                    for(int k:{1,-1})globe(a+up(1.72f)+f*.54f+x*(k*.28f),V(.14f),gold,6,4);
                }else lancet(a+up(i*5.17f+.69f),f,span*.57f,3.91f);
            }
            rect(a+x*(span*.465f)+up(h*.51f),f,.5f,h*1.084f,.84f,pale);
            if(j%3==0){
                V cap=a+x*(span*.465f)+up(h*1.05f);
                rod(cap,cap+up(3.2f),.54f,roof,5,.03f);
            }
            if(abs(j)==1)pennant(a+up(h-.44f)+f*.77f,f,2.26f,5.65f,color);
        }
        for(int j=1;j<=5;j++)rect(p+up(.51f-.1f*j)+f*(.4f*j),f,4.61f+.23f*j,.174f,.5f,trim);
    }
    void residence(V door,V towards,Paint dye,Paint roof,int style){
        if((style==1||style==2)&&!previousTown){
            // The two original courts each consumed four trees and fourteen beds.
            // Keep the gardens further down the route on the old layout stream.
            for(int i=0;i<2;i++){
                advance(2*(1+9*(3+22*11)));
                for(int j=0;j<7;j++){advance(1);oldSpray(99,3);}
            }
            if(style==1)azurite::Court<Block>{*this}.build();
            else chronos::Works<Block>{*this}.build();
            return;
        }
        V f=unit(flat(towards-door)),x=rightOf(f),base=door-f*14;
        if(style||previousTown){
            hall(base,f,53,14,3,roof,dye);
            hall(base+f*2,f,12,8,4,roof,dye,false);
        }
        for(int sign:{-1,1}){
            V n=x*float(sign),a=door+n*24+f*4;
            if(style||previousTown)hall(a,-n,35,11,2,roof,dye);
            for(int i=-1;i<=2;i++){
                V c=on(door+n*8+f*(i*6.f));
                if(i==-1||i==2)lantern(c,3.9f);
                else{
                    int house=previousTown?-1:style;
                    V peak=c+up(3.63f);
                    rod(c,c+up(3.66f),.078f,iron);
                    // Step the bar out from the mast. A rod on the cloth
                    // plane pierced the crest even with the wind at rest.
                    if(house>=0){rod(peak,peak+f*.212f,.047f,iron);peak+=f*.212f;}
                    pennant(peak,f,1.29f,2.32f,dye,house);
                }
                if(i==0||i==2)treeAt(on(c+n*8),R(8,11));
            }
            for(int j=-2;j<5;j++){
                if(!style&&!previousTown){
                    // One original seed per bed. Leave sky between the islands,
                    // especially at bench height and along the diagonal walk.
                    constexpr float sites[][4]={
                        {10.68f,7.04f,1.54f,.38f},{15.36f,7.38f,1.22f,.31f},
                        {10.12f,.31f,1.36f,.35f},{14.01f,-3.75f,1.48f,.41f},
                        {10.52f,-7.07f,1.56f,.31f},{13.43f,-14.3f,1.23f,.36f},
                        {9.52f,-17.88f,1.36f,.27f}};
                    auto& a=sites[j+2];
                    V b=on(door+n*a[0]-f*a[1]);
                    leaves(b+up(a[3]+.077f),V(a[2],a[3],1.16f),99,3);
                }else{
                    V b=on(door+n*(j%2==0?11.f:12.f)+f*(j*3.5f));
                    leaves(b+up(.46f),V(1.57f,.46f,1.68f),99,3);
                }
            }
        }
        if(style==2){
            V a=on(door+x*13+f*4);
            rod(a,a+up(1.43f),1.06f,stone,10,.69f);a+=up(3.45f);
            globe(a,V(.83f),Paint(0x5acac1,Gilt),14,7);
            for(int i=0;i<3;i++)for(int j=0;j<36;j++){
                auto curve=[&](float t){return a+(disk(i*pi/3)*cosf(t)+up(sinf(t)))*(1.71f+.12f*i);};
                rod(curve(tau*j/36),curve(tau*(j+1)/36),.054f,gold,5);
            }
        }
    }
    void tower(){
        V p=S::clock;
        for(int k=0;k<4;k++){
            float w=58-k*10.f;rect(p+up(k*2.65f),N,w,4,w,ashlar);
        }
        rect(p+up(64),N,27,120,27,pale);
        for(float y:{12.f,32.f,87.f,91.f,119.f,124.f})rect(p+up(y),N,31,2.6f,31,trim);
        for(int k=0;k<4;k++){
            V f=radial(k*pi/2),x=rightOf(f),a=p+f*13.7f;
            for(int i=-2;i<=2;i++)lancet(a+x*(i*4.46f)+up(36),f,3.28f,48);
            V d=a+up(105);
            rod(d,d+f*1.44f,11.81f,gold,64);
            rod(d+f*1.45f,d+f*1.72f,11.2f,indigo,64);d+=f*1.92f;
            for(int j=0;j<60;j++){
                V g=x*sinf(tau*j/60)+up(cosf(tau*j/60));float w=j%5?.16f:.6f;
                beam(d+g*(j%5?10.14f:8.65f),d+g*10.77f,w,.28f,pale,f);
            }
            size_t first=tris.size();
            beam(d,d-x*5-up(3),1.07f,.43f,gold,f);
            hands.push_back({first,tris.size(),d,f,atan2f(-5.f,-3.f),12.f,.27f});
            first=tris.size();
            beam(d,d+x*6.94f+up(4.2f),.73f,.41f,gold,f);
            hands.push_back({first,tris.size(),d,f,atan2f(6.94f,4.2f),1.f,.76f});
            globe(d,V(1.25f),gold,12,6);
            V corner=a+x*13.7f;rect(corner+up(63),N,4,122,4,trim);spire(corner+up(119),14,3.51f);
        }
        spire(p+up(125),24,11.1f);
        rod(p+up(147),p+up(211),13.8f,slate,8,.08f);
        globe(p+up(209),V(1.19f),gold);
        rod(p+up(211),p+up(218),.31f,gold,7,.018f);
    }
    void stadium(){
        V p=S::arena;
        rect(p-up(.1f),N,42,.3f,32,Paint(0x915839));
        for(int s:{1,-1}){
            rect(p+E*(15.f*s)+up(.064f),N,.16f,.03f,20,cream);
            rect(p+N*(10.f*s)+up(.064f),N,30,.03f,.16f,cream);
            for(int j=0;j<12;j++){
                float offs=17+j*.82f;
                rect(p+N*(offs*s)+up(.29f*j),N,43+1.48f*j,.63f*j+1,1.1f,stone);
                rect(p+E*((offs+5)*s)+up(.29f*j),E,36+1.48f*j,.63f*j+1,1.1f,stone);
            }
            for(int i=-4;i<=4;i++){
                V v=p+N*(16.2f*s)+E*(i*5.f);rod(v,v+up(2.64f),.09f,iron);
            }
            for(int t:{1,-1}){
                V b=p+E*(31.f*s)+N*(25.f*t);spire(b-up(3),13,2.3f);pennant(b+up(9)+N*2.42f,N,2.4f,5,azure);
            }
            for(int j=0;j<40;j++){
                V b=p+E*(7.9f*s)+up(.08f);auto at=[&](int j){return b+disk(j*tau/40)*4;};
                beam(at(j),at(j+1),.097f,.029f,cream,up());
            }
        }
    }
    void highTown(){
        if(previousTown){tower();hall(S::civic-N*10,-N,95,42,6,slate,azure);}
        else meridian::Close<Block>{*this}.build();
        hall(S::council-N*12,-N,109,46,5,slate,crimson);
        church(S::sanctuary-N*28,-N,71,62);
        portal(S::gate,-N,17,17,azure,true);
        hall(S::registry+E*9,E,48,18,3,slate,crimson);
        hall(S::infirmary-E*8,-E,37,16,3,slate,jade);
        // hall() places seven lancets per floor. One bay from the centre on floor two.
        infirmaryLamp=S::infirmary-E*8.21f+rightOf(-E)*(37.f/7.f)+up(5.17f+.69f+3.91f*.39f);
        hall(S::office-N*9,-N,35,15,2,slate,azure);
        hall(S::lab-E*13,-E,67,26,5,slate,jade);
        hall(S::lesson+E*12,E,72,24,5,slate,azure);
        church(S::lecture-N*13,-N,37,30);
        hall(S::northWing-N*21,-N,136,38,7,slate,azure);
        church(S::northWing+E*22-N*25,-N,39,45);
        spire(S::northWing+E*22+N*5+up(55),26,7.4f);
        hall(S::library-N*10,-N,20,20,7,slate,azure);
        spire(S::library+up(35),16,6);
        V b=on(S::bench);rect(b+up(.56f),N,3.82f,.18f,.79f,plank);
        rect(b+up(1.04f)-N*.37f,N,3.8f,.91f,.13f,plank);
        for(int k:{-1,1})rect(b+E*(k*1.51f)+up(.22f),N,.21f,.53f,.72f,iron);
        stadium();
        for(int j:{-1,1})for(int i=0;i<12;i++){
            V b=on(S::terrace+N*(i*15.7f)+E*(j*24.f));
            if(i%2==0)copse(b+E*(j*4.7f),13,true);
            lantern(b,4.6f,i%3==0);flag(b+up(4.1f),E*float(-j),2.3f,azure);
            for(int t=0;t<3;t++)leaves(on(b+E*(j*6.f)+N*(t*4.5f))+up(.49f),V(1.8f,.51f,2.3f),76,4);
        }
        residence(S::ignis,S::stairTop,crimson,Paint(0xb23728,Shingle),0);
        residence(S::azurite,S::books,azure,slate,1);
        residence(S::chronos,S::workshop,jade,Paint(0x2c6950,Shingle),2);
    }
