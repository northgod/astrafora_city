// Included inside WestWorks. Geometry uses the same downstream and bank
// axes as the weir, with the actual surveyed stream at the waterline.
void riverBind(size_t first,V pivot,int code,float phase,float tone,float radius){
    if(!m.staticExport&&first<m.tris.size())
        m.hands.push_back({first,m.tris.size(),pivot,up(),phase,tone,0,code,false,radius});
}
void riverFish(int id){
    namespace b=backwater;
    const auto fish=b::schools[id];V p=b::start(id);
    const float scale=fish.size;
    bool perch=fish.species==b::Perch,bed=fish.species==b::Gudgeon,roach=fish.species==b::Roach;
    const float tall=perch?1.42f:roach?1.26f:bed?.81f:1.f;
    const float thick=perch?1.14f:roach?.91f:bed?.97f:1.f;
    auto v=[&](float u,float a,float h){return p+(x*u+z*a+up(h))*scale;};
    float breadth[]={.014f,.062f,.084f,.072f,.049f,.027f,.012f};
    float profile[]={.016f,.079f,.109f,.101f,.067f,.042f,.033f};
    for(int i=0;i<=6;i++){
        float taper=smooth(.81f,.41f,b::bone[i]);
        breadth[i]*=1+(thick-1)*taper;
        profile[i]*=1+(tall-1)*taper;
    }
    if(bed){breadth[0]=.031f;breadth[1]=.077f;}
    if(perch){breadth[0]=.028f;profile[0]=.032f;profile[2]+=.016f;}
    auto point=[&](int i,float side,float high){
        return v(b::bone[i],breadth[i]*side,profile[i]*high);
    };
    uint32_t speck=91051;
    bool trout=fish.species==b::Trout;
    Paint back(trout?0x484c2e:0x326176),green(trout?0x898447:0x528789),
          glint(trout?0xf2cc7d:0xdbedcb),belly(trout?0xd4b077:0x87b8b9),
          barline(trout?0x934825:0x293e54),fin(trout?0xcb692d:0xd5a65a),edge(trout?0x754221:0x537075);
    if(perch){fin=Paint(0xd26132);edge=Paint(0x736035);green=Paint(0x859240);back=Paint(0x3f5127);}
    if(roach){fin=Paint(0xbf7347);edge=Paint(0x724d43);green=Paint(0x71939e);}
    if(bed){fin=Paint(0xab9469);edge=Paint(0x715d47);green=Paint(0xa1907a);back=Paint(0x635541);}
    // Store the three UV pairs in the existing textile payload. Each segment
    // shares UV endpoints with its neighbours even as the spine bends.
    auto uv=[&](float at,float h){
        return loom::pack(at/b::bone[6],h);
    };
    auto patch=[&](V a,V b,V c,V d,float u0,float u1,float v0,float v1,Paint fallback){
        if(m.staticExport){m.quad(a,b,c,d,fallback);return;}
        int surface=loom::fishFirst+int(fish.species);
        float i=uv(u0,v0),j=uv(u0,v1),k=uv(u1,v1),l=uv(u1,v0);
        m.triangle(a,b,c,loom::encode(surface,{i,j,k}));
        m.triangle(a,c,d,loom::encode(surface,{i,k,l}));
    };
    for(int j=0;j<b::joints;j++){
        size_t first=m.tris.size();
        if(j<6){
            for(float sign:{-1.f,1.f}){
                // Interpolate around and along the curved back. Only the
                // largest individual needs the extra cross-sections.
                auto skin=[&](float u,float theta,float out=0.f){
                    float h=profile[j]+(profile[j+1]-profile[j])*u;
                    float r=breadth[j]+(breadth[j+1]-breadth[j])*u;
                    if(!j){float bulge=.018f*4*u*(1-u);h+=bulge*.63f;r+=bulge;}
                    float at=b::bone[j]+(b::bone[j+1]-b::bone[j])*u;
                    return v(at,(r+out)*sinf(theta)*sign,(h+out)*cosf(theta));
                };
                auto stripe=[&](float a,float h,float c,float d,Paint tint){
                    patch(point(j,sign*a,h),point(j,sign*c,d),point(j+1,sign*c,d),point(j+1,sign*a,h),
                          b::bone[j],b::bone[j+1],acosf(h)/pi,acosf(d)/pi,tint);
                };
                if(id){
                    stripe(0,1,.69f,.77f,back);
                    stripe(.69f,.77f,.93f,.366f,green);
                    stripe(.93f,.366f,1,.166f,glint);
                    stripe(1,.166f,.98f,-.051f,barline);
                    stripe(.98f,-.051f,.72f,-.71f,belly);
                    stripe(.72f,-.71f,0,-1,glint);
                }else{
                    int spans=j?2:5;
                    for(int k=0;k<spans;k++)for(int side=0;side<16;side++){
                        float l=float(k)/spans,h=float(k+1)/spans;
                        float e=pi*side/16,f=pi*(side+1)/16;
                        Paint dye=side<3?back:side<6?green:side==6?glint:
                                  side==7?barline:side<11?belly:Paint(0xddd7b5);
                        if(!j&&side==8)dye=Paint(0x443022);
                        float step=b::bone[j+1]-b::bone[j];
                        patch(skin(l,e),skin(l,f),skin(h,f),skin(h,e),b::bone[j]+l*step,b::bone[j]+h*step,
                              e/pi,f/pi,dye*(.915f+.13f*rnd(speck)));
                    }
                }
                if(j==1){
                    // Shallow sockets allow the iris to read in profile without
                    // a bright sphere sticking out above the opposite cheek.
                    bool large=fish.species==b::Trout;
                    // A slightly domed iris and pupil share one ring. Keep the
                    // outline on the cheek as the spine bends, with no hidden
                    // hemispheres behind the eye or separate highlight spheres.
                    Paint ring(roach?0xd45830:bed?0xad955e:0xc89f4d);
                    float radius=large?.0165f:.019f;
                    int n=large?14:8;
                    auto lens=[&](float a,float d,float lift){
                        return skin(.194f+radius*d*cosf(a)/(b::bone[2]-b::bone[1]),
                                    (large?1.305f:1.16f)+radius*d*sinf(a)/profile[1],lift);
                    };
                    V iris=lens(0,0,.007f);
                    for(int k=0;k<n;k++){
                        float a=tau*k/n,c=tau*(k+1)/n;
                        V v0=lens(a,.65f,.0051f),v1=lens(c,.65f,.0051f);
                        m.quad(v0,v1,lens(c,1,.0021f),lens(a,1,.0021f),ring*(.92f+.13f*sinf(a)));
                        m.triangle(v0,v1,iris,Paint(0x101723));
                    }
                    m.triangle(lens(3.72f,.52f,.007f),lens(4.48f,.56f,.007f),
                               lens(4.17f,.14f,.008f),Paint(0xfff9dc));
                    if(large)for(int k=0;k<8;k++){
                        float a=.75f+k*.195f;
                        m.triangle(skin(.71f,a,.0015f),skin(.71f,a+.197f,.0015f),skin(.75f,a+.22f,.001f),barline);
                    }
                }
                if(j==0){
                    // Short mouth cleft, tucked under the snout on the gudgeon.
                    float angle=bed?1.94f:1.47f;
                    Paint lip(bed?0x544834:0x443426);
                    if(!id){
                        for(int k=0;k<5;k++){
                            float a=k*.183f,c=a+.183f;
                            m.quad(skin(a,angle+.32f*a,.001f),skin(a,angle+.32f*a+.076f,.001f),
                                   skin(c,angle+.32f*c+.076f,.001f),skin(c,angle+.32f*c,.001f),lip);
                        }
                    }else m.triangle(point(0,sign,.08f),point(0,sign,-.18f),
                                   point(1,sign,bed?-.32f:-.11f),lip);
                }
                if(bed&&j==0){
                    V root=v(.068f,.044f*sign,-.019f);
                    m.triangle(root,root+up(.011f*scale),v(.086f,.069f*sign,-.101f),Paint(0x977544));
                }
                if(j==2||j==4){
                    // A curved, ribbed fan, folded further in at the pelvis.
                    float u=b::bone[j],r=breadth[j],reach=j==2?.084f:.049f;
                    V root=v(u,r*sign*.81f,-.022f);
                    auto ray=[&](float t){
                        float curve=sinf(pi*t);
                        return v(u+.056f+.069f*t+.02f*curve,
                                 sign*(r*.91f+reach*(.87f-.93f*t+.33f*curve)),
                                 -.039f-.039f*t-.016f*curve);
                    };
                    int ribs=id?5:10;
                    for(int k=0;k<ribs;k++){
                        float t=float(k)/ribs;
                        Paint dye(mix(fin.albedo,edge.albedo,.12f+.53f*t));
                        m.triangle(root,ray(t),ray(float(k+1)/ribs),dye*(k%2?.91f:1.04f));
                    }
                }
                if(m.staticExport&&!id&&j>0&&j<6){
                    int n=j==5?4:11;
                    for(int k=0;k<n;k++){
                        float u=.09f+.82f*rnd(speck);
                        float angle=.094f+1.32f*rnd(speck);
                        float size=(.004f+.0076f*rnd(speck))*(j==5?.53f:1.f);
                        Paint tint=angle>.93f&&k%2?Paint(0xbd4828):Paint(0x222b20);
                        for(int rim=0;rim<2;rim++){
                            float r=size*(rim?1.f:1.37f),bump=rim?.0023f:.0011f;
                            auto spot=[&](int k){
                                float a=tau*k/7;
                                return skin(u+.91f*r*cosf(a)/(b::bone[j+1]-b::bone[j]),
                                            angle+r*sinf(a)/profile[j],bump);
                            };
                            for(int a=0;a<7;a++)m.triangle(skin(u,angle,bump),spot(a),spot(a+1),
                                rim?tint:Paint(0xc4bb70));
                        }
                    }
                }
            }
            if(j==0){
                m.quad(point(0,0,1),point(0,1,0),point(0,0,-1),point(0,-1,0),barline);
                if(!id)m.globe(p,V(.005f,.011f,.012f),Paint(0x785631),10,5);
            }
            if(perch&&j==2){
                // The black ocellus sits at the rear of the spiny first dorsal.
                for(int s=0;s<8;s++){
                    float u=.268f+.019f*s;
                    float h=.192f+.067f*sinf(.46f+s*.3927f);
                    V a=v(u,0,.137f),peak=v(u+.025f,0,h);
                    Paint dye(s>5?0x222820:0x8c883e);
                    V base=v(u+.019f,0,.14f);
                    m.triangle(a,peak,base,dye);
                    if(s<7)m.triangle(base,peak,v(u+.044f,0,.184f+.067f*sinf(.46f+(s+1)*.3927f)),dye*.84f);
                    m.triangle(a,peak,v(u+.015f,0,h-.012f),Paint(0x9c983f));
                }
            }
            if(j==3){
                float u=perch?.495f:.446f;
                float reach=bed?.145f:perch?.212f:.189f;
                m.quad(v(u,0,profile[3]*.86f),v(u+.031f,0,reach),v(.592f,0,reach*.68f),point(j+1,0,.93f),edge);
                m.triangle(v(u+.031f,0,reach),v(.601f,0,reach*.74f),v(.592f,0,reach*.68f),perch?edge:fin);
            }
            if(trout&&j==5)m.triangle(v(.758f,0,.034f),v(.804f,0,.067f),v(.821f,0,.028f),edge);
        }else{
            if(trout){fin=Paint(0x765232);edge=Paint(0x4b3628);}
            for(float sign:{-1.f,1.f}){
                V base=point(j,0,.96f*sign);
                // Shallow fork in the adult trout, deeper in the little roach.
                auto fan=[&](float t){
                    float notch=trout?.969f:.932f;
                    return v(notch+(.996f-notch)*t*t,
                             .009f*t*t,(.11f+.007f*sinf(pi*t))*t*sign);
                };
                int rays=id?5:10;
                for(int k=0;k<rays;k++){
                    float t=float(k)/rays;
                    m.triangle(base,fan(t),fan(float(k+1)/rays),fin*(k%2?.86f:1.f));
                }
                m.triangle(base,fan(1),v(.945f,0,.093f*sign),edge);
                for(float dir:{-1.f,1.f})
                    m.triangle(base,fan(0),point(j,.99f*dir,0),edge);
            }
        }
        float travel=fish.reach!=b::Gate?1.34f:trout?b::fishTravel:id>=b::residents?.34f:b::fryTravel;
        riverBind(first,p,b::swimmer,float(id),float(j),travel);
    }
}
void mayfly(){
    if(m.staticExport)return;
    V hub=backwater::flyHome();size_t first=m.tris.size();
    m.rod(hub-x*.019f,hub+x*.021f,.0042f,Paint(0x7b3517),6);
    m.globe(hub-x*.018f,V(.006f),Paint(0x241917),6,3);
    for(float sign:{-1.f,1.f}){
        V a=hub+z*(.014f*sign)+up(.003f);
        m.quad(hub-x*.012f,a-x*.007f,a+z*(sign*.015f)+x*.027f,hub+x*.012f,Paint(0xffe5a5));
        m.triangle(hub+x*.013f,hub+x*.021f,hub+x*.053f+z*(sign*.011f),Paint(0x926238));
    }
    riverBind(first,hub,backwater::fly,0,0,backwater::driftTravel);
}
// A floating rosette has a heart-shaped cleft, an upturned rim and veins
// radiating out of the stem. Smaller duckweed forms separate rafts.
void frogbit(V p,float size,float phase,bool flower){
    size_t first=m.tris.size();
    for(int i=0;i<5;i++){
        float a=i*2.39996f+phase;
        V dir=disk(a),wing=rightOf(dir);
        float r=size*(.76f+.22f*sinf(3.73f*i+phase));
        V stem=p+dir*(1.43f*r)+up(.0026f*i);
        V centre=stem+dir*(r*.21f);
        V rim[19];
        for(int j=0;j<=18;j++){
            float u=(j-9)*.3267f;
            float cut=j==0||j==18?.38f:1;
            rim[j]=centre+(dir*(cosf(u)*cut)+wing*(.901f*sinf(u)))*
                (r*(1+.029f*sinf(j*2.71f+phase)))+up(.132f*r*(1+.46f*cosf(2*u+phase)));
        }
        Paint c(i%3==0?0x68a345:i%3==1?0x40834b:0x95ad41,Leaf);
        for(int j=0;j<18;j++){
            m.triangle(w(stem),w(rim[j]),w(rim[j+1]),c*(.93f+.09f*cosf(.59f*j)));
            if(j%3==0){
                V q=mix(stem,rim[j],.89f)+up(.0007f);
                m.triangle(w(stem+up(.0006f)),w(q),w(mix(stem,rim[j+1],.12f)+up(.0005f)),Paint(0x97bb5c,Leaf));
            }
        }
        m.triangle(w(p),w(stem),w(stem+wing*.004f),Paint(0x658a2c,Leaf));
    }
    if(flower){
        V heart=p+up(.065f);pin(p,heart,.003f,herb,4);
        for(int i=0;i<3;i++){
            float angle=i*tau/3+phase;
            V ray=disk(angle),wing=rightOf(ray);
            V mid=heart+ray*.018f+up(.004f),end=heart+ray*.033f+up(.013f);
            m.quad(w(heart),w(mid+wing*.018f),w(end+wing*.01f),w(end),Paint(0xfffae4,Leaf));
            m.quad(w(heart),w(end),w(end-wing*.01f),w(mid-wing*.018f),Paint(0xffefd2,Leaf));
        }
        m.globe(w(heart+up(.006f)),V(.01f,.008f,.01f),Paint(0xffbb32),7,3);
    }
    riverBind(first,w(p),backwater::raft,phase,0,.081f);
}
void matOfGreen(float u,float v,float width,float across,uint32_t& r){
    float h=backwater::level(u,v),phase=10*rnd(r);
    V pad(u,h+.008f,v);
    for(int i=0;i<6;i++){
        V loc=pad+V((rnd(r)-.5f)*width*1.44f,.001f*i,(rnd(r)-.5f)*across*1.23f);
        loc.y=backwater::level(loc.x,loc.z)+.007f+.0013f*i;
        frogbit(loc,.043f+.037f*rnd(r),i*2.37f+phase,i==1||i==4);
    }
    // Tiny leaves fall away from the clumps in the downstream direction.
    for(int i=0;i<5;i++){
        V a=pad+V((rnd(r)-.5f)*width*1.58f,0,(rnd(r)-.5f)*across*1.6f);
        size_t first=m.tris.size();
        for(int j=0;j<33;j++){
            float ang=rnd(r)*tau;
            V q=a+disk(ang)*(rnd(r)*.278f);
            if(q.z>13.42f&&q.x<11.36f)continue;
            if(rnd(r)>.13f+riverLife::shelter(q.x,q.z))continue;
            q.y=backwater::level(q.x,q.z)+.0046f+.003f*rnd(r);
            float radius=.007f+.013f*rnd(r);
            Paint shade(rnd(r)<.47f?0xbacc46:0x779b35,Leaf);
            for(int k=0;k<2;k++){
                V dir=disk(ang+k*2.58f)*radius,sideways=rightOf(dir)*.71f;
                V b=q+dir,d=b+dir+up(.002f);
                V v=sideways*.83f;
                m.quad(w(q+dir*.39f+v),w(d-dir*.37f+v),w(d-dir*.37f-v),w(q+dir*.39f-v),shade);
                m.triangle(w(q),w(q+dir*.39f+v),w(q+dir*.39f-v),shade);
                m.triangle(w(d),w(d-dir*.37f+v),w(d-dir*.37f-v),shade);
            }
        }
        riverBind(first,w(a),backwater::raft,phase+i*.71f,0,.11f);
    }
}
// The root stays in the gravel. Leaf ends stream out from a tighter bend
// when they reach the current. Marginal rushes stand above the same shelf.
void tuft(float u,float v,float size,bool under,uint32_t& seed){
    float h=backwater::level(u,v),flow=1-riverLife::shelter(u,v);
    V foot(u,h-(under?.481f:.148f),v);
    float bed;
    if(riverbed::level(foot,bed))foot.y=bed-.012f;
    size_t begin=m.tris.size();
    for(int i=0;i<(under?16:19);i++){
        float angle=2.39996f*i+u,reach=(.21f+.62f*rnd(seed))*size;
        V a=disk(angle),wing=rightOf(a),base=foot+a*(.115f*rnd(seed));
        float width=(under?.031f:.022f)*(.44f+.86f*rnd(seed));
        float rise=(under?.278f+.144f*rnd(seed):(.54f+.67f*rnd(seed))*size);
        rise+=h-(under?.481f:.148f)-foot.y;
        V prev=base,edge=wing*width;
        Paint shade(under?(i%3==0?0x8aba3f:0x409659):(i%3==0?0xc2bf42:i%3==1?0x77962d:0x448245),Leaf);
        for(int j=1;j<=5;j++){
            float t=j*.2f,curve=t*t;
            V bend=under?side(.28f+flow*.49f)+a*.161f:a*reach*.68f;
            V pt=base+up(rise*(t+(under?.63f:.17f)*t*(1-t)))+bend*curve;
            V e=(wing*cosf(.97f*t)+a*sinf(.97f*t))*width*(j==5?0.f:.61f+.41f*sinf(t*pi));
            V ridge=pt+a*(.006f*(1-t));
            m.quad(w(prev-edge),w(prev),w(ridge),w(pt-e),shade*(.34f+.79f*t));
            m.quad(w(prev),w(prev+edge),w(pt+e),w(ridge),shade*(.31f+.59f*t));
            prev=ridge;edge=e;
        }
    }
    if(!under&&size>.6f)for(int k=0;k<3;k++){
        V root=foot+side((k-1)*.048f);
        V head=root+up(size*(1.04f+.36f*rnd(seed)))+disk(u+2.38f*k)*.16f;
        V dir=unit(head-root);
        pin(root,head,.006f,herb,4);
        pin(head,head+dir*.136f,.019f,Paint(0x853d1d),6);
        pin(head+dir*.136f,head+dir*.201f,.0042f,Paint(0xdba34b),4);
    }
    riverBind(begin,w(foot),backwater::ribbon,rnd(seed)*6.28f,under?.145f+.121f*flow:.041f,.195f);
}
void riverGarden(){
    uint32_t r=517269;
    // Worn blocks at the toe of the stairs trap silt. Leave the middle
    // open so the shoal can be seen from the water and from the landing.
    for(int i=0;i<34;i++){
        float u=5.94f+.113f*i;
        float v=13.385f-rnd(r)*(.25f+.183f*cosf(u*3.22f));
        float h=backwater::level(u,v);
        float s=.121f+.153f*rnd(r);
        V pos(u,h-.53f*s,v);
        m.globe(w(pos),V(s*1.44f,s,s*1.07f),i%3?wet:old,7,4);
        if(i%3!=1){
            m.globe(w(pos+up(.77f*s)),V(s*.88f,.27f*s,.75f*s),
                Paint(i%2?0x668028:0x788a34,Leaf),8,4);
        }
    }
    for(int i=0;i<66;i++){
        float u=5.07f+6.1f*rnd(r);
        float s=.043f+.103f*rnd(r);
        float h=backwater::level(u,13.38f)+.025f+.056f*rnd(r);
        if(i%4==0)h+=.042f;
        V base(u,h,13.477f);
        // Attach the edge to the wet facing and taper it to the bare stone.
        for(int j=0;j<6;j++){
            V clump=base+V((rnd(r)-.5f)*s*2,s*.28f*rnd(r),-.012f*rnd(r));
            Paint colour=Paint(j%2?0x5e7c31:0x98a743,Leaf)*(.71f+.31f*rnd(r));
            float height=.16f*s+.023f*rnd(r);
            m.globe(w(clump),V(s*.47f,height,.017f),colour,6,3);
            for(int k=0;k<3;k++){
                V root=clump-along(.019f)+side(.04f*(rnd(r)-.5f));
                m.triangle(w(root-side(.005f)),w(root+side(.005f)),
                    w(root+up(.023f*rnd(r))+side(.011f*rnd(r))-along(.012f)),colour*1.21f);
            }
        }
    }
    for(float u:{6.343f,6.711f,7.089f,8.37f,8.70f,9.71f,9.969f})
        tuft(u,13.132f,.47f+.49f*rnd(r),false,r);
    for(auto p:{V(7.39f,0,12.69f),V(8.11f,0,11.74f),V(8.275f,0,11.89f),
                V(8.62f,0,12.26f),V(9.85f,0,12.72f),V(9.816f,0,12.598f),
                V(10.51f,0,11.33f),V(10.76f,0,11.29f),V(12.78f,0,10.92f),
                V(13.17f,0,10.877f),V(14.86f,0,10.74f),V(15.11f,0,10.58f)})
        tuft(p.x,p.z,1.f,true,r);
    matOfGreen(7.18f,12.578f,1.26f,.711f,r);
    matOfGreen(8.587f,12.646f,.81f,.433f,r);
    matOfGreen(9.482f,12.864f,.734f,.376f,r);
    matOfGreen(10.47f,11.019f,.695f,.395f,r);
    matOfGreen(13.388f,10.869f,.761f,.359f,r);
    matOfGreen(15.326f,10.896f,.723f,.475f,r);
    int count=riverbed::enabled&&!m.staticExport?backwater::stock:backwater::residents;
    for(int i=0;i<count;i++)riverFish(i);
    mayfly();
}
