// Included in WestWorks before switching from weir to basin coordinates.
// Positions are bank-relative survey stations. The lower hull is also used
// by the fish tests, so a pebble can never seed a new patch in mid-water.
void submergedGarden(){
    if(!riverbed::enabled)return;
    uint32_t seed=872139;
    auto random=[&](){return rnd(seed);};
    auto grounded=[](V& p){return riverbed::level(p,p.y);};
    // Worn footing of the stair. Keep the underside of the treads out of view.
    for(int j=0;j<13;j++){
        V p(4.49f+j*.516f,0,13.791f);
        if(!grounded(p))continue;
        float height=.18f-p.y;
        box(p+up(height*.5f-.09f),.519f,height+.18f,.742f,wet*(.79f+.19f*random()));
    }
    // A few large enough to cast shadows and break the silhouette, then small
    // splats take over. Keep the gravel crest clear for the six bottom feeders.
    auto shingle=[&](float a,float b,float radius,float size,int pieces){
        for(int j=0;j<pieces;j++){
            float theta=6.28f*random(),r=radius*sqrtf(random());
            V p(a+cosf(theta)*r,0,b+.53f*sinf(theta)*r);
            if(!grounded(p))continue;
            if(p.x>11.35f&&p.x<13.23f&&p.z>9.964f&&p.z<10.953f)continue;
            float scale=size*(.18f+.91f*powf(random(),2.53f));
            const unsigned colours[]={0x84705a,0xb4aa88,0x706656,0x736353,0xb8ab8b,0x4d5041,0x947645};
            V axis=disk(6.28f*random()),wing=rightOf(axis);
            float thin=.46f+.48f*random(),rise=.34f+.47f*random();
            Paint paint(colours[scramble(seed)%7],RiverRock);
            float forward,backward,lateral,reverse;
            V normal=up();
            if(riverbed::level(p+side(.057f),forward)&&riverbed::level(p-side(.057f),backward)&&
               riverbed::level(p+along(.057f),lateral)&&riverbed::level(p-along(.057f),reverse))
                normal=unit(intake::D*(backward-forward)+intake::L*(reverse-lateral)+up(.114f));
            axis=unit(axis-normal*dot(axis,normal));wing=cross(axis,normal);
            V centre=w(p)-normal*(scale*rise*(.19f+.20f*(1-normal.y)));
            int count=scale>.082f?8:5;
            V cap=centre+normal*(scale*rise)+axis*(scale*.16f);
            V first,firstTop,prev,prevTop;
            for(int k=0;k<=count;k++){
                float angle=tau*k/count;
                V rim=(axis*cosf(angle)+wing*(thin*sinf(angle)))*(scale*(.79f+.39f*random()));
                V lo=centre+rim-normal*(scale*.18f);
                V hi=centre+rim*(.56f+.34f*random())+normal*(scale*rise*(.38f+.41f*random()));
                if(!k){first=lo;firstTop=hi;}
                if(k==count){lo=first;hi=firstTop;}
                if(k){
                    m.quad(prev,prevTop,hi,lo,paint);
                    m.triangle(prevTop,cap,hi,paint);
                    m.triangle(prev,lo,centre-normal*(scale*.68f),paint);
                }
                prev=lo;prevTop=hi;
            }
        }
    };
    for(V p:{V(7.9f,.27f,12.79f),V(10.69f,.172f,11.63f),V(11.42f,.116f,10.07f),
             V(12.81f,.121f,11.086f),V(13.44f,.164f,10.18f),V(14.58f,.193f,11.35f),V(15.4f,.21f,11.67f)})
        shingle(p.x,p.z,.77f,p.y,48);
    shingle(12.21f,10.514f,.94f,.049f,158);
    for(int j=0;j<12;j++)shingle(6.19f+j*.94f,9.45f+.284f*sinf(j*1.193f),1.03f,.213f,39);
    // Grooves facing the scow were swept recently. Broken stones, fine
    // ribbons and a snag survive on either side of the open strip.
    for(V p:{V(86,.27f,-7.16f),V(88.7f,.44f,-6.04f),V(91,.38f,-8.68f),
             V(225,.28f,-9.71f),V(227,.32f,-6.77f),V(265,.19f,47.62f),V(269.71f,.24f,47.58f),
             V(271.2f,.204f,56.48f),V(274.1f,.208f,56.88f)})
        shingle(p.x,p.z,1.27f,p.y,64);
    // Exposed ends of a repaired stone apron and a line of displaced blocks.
    // The lowest course disappears into the gravel at the end of the bend.
    for(int i=0;i<12;i++)for(int j=0;j<3;j++){
        V p(85.32f+.686f*i+.343f*(j%2),0,-5.84f-.382f*j);
        if(!grounded(p))continue;
        V v=w(p);
        float along,across;
        if(!riverbed::level(p+side(.34f),along)||!riverbed::level(p+V(0,0,.192f),across))continue;
        float covered=.041f+.124f*(.5f+.5f*sinf(i*.92f-j*.511f));
        m.box(v-up(covered),x*.338f+up(along-p.y),up(.129f),z*.186f+up(across-p.y),Paint(i%3?0x928568:0xab9271,RiverRock));
    }
    // Revetment rubble filling the broad cavities beneath the stair.
    for(int i=0;i<19;i++){
        float u=6.18f+i*.242f;
        V p(u,0,13.175f+.055f*sinf(u*8.71f));
        if(grounded(p))m.globe(w(p),V(.226f,.166f+.116f*random(),.232f),Paint(0x776849,RiverRock),7,4);
    }
    // Measured at the root rather than sea level. Flexible ribbon geometry
    // thins to points; each whole clump shares one animated pivot.
    auto shoots=[&](float x0,float z0,float reach,int n,bool pioneer=false){
        for(int i=0;i<n;i++){
            V p(x0+(random()-.5f)*reach*2.5f,0,z0+(random()-.5f)*reach);
            if(!grounded(p))continue;
            float off=riverLife::dredgeOffset(p.x,p.z);
            bool inCut=riverLife::dredged(p.x,off)>.42f;
            if(inCut!=pioneer)continue;
            float height=(.056f+.26f*random())*(x0<20?.72f:1.56f);
            if(pioneer)height*=.76f+.68f*random();
            if(p.x>11.35f&&p.x<13.18f&&p.z>10.14f&&p.z<10.94f)continue;
            size_t first=m.tris.size();
            for(int j=0;j<10;j++){
                V spread=disk(j*2.4f+.41f*i);
                V normal=rightOf(spread)*(.004f+.009f*random());
                V origin=p+spread*(.023f*random())-up(.013f);
                grounded(origin);origin.y-=.014f;
                float h=height*(.47f+.88f*random());
                V oldPoint=origin,prev=normal*.53f;
                unsigned leaf=i%3==0?0x568048:i%3==1?0x85a445:0x69a857;
                Paint green(pioneer?(j%3?leaf:0xb5c85c):(j%3?0x75953f:0x9ca948),Leaf);
                int sections=pioneer?7:4;
                for(int k=1;k<=sections;k++){
                    float t=float(k)/sections;
                    float flow=mills::bare?0:mills::opening*riverLife::outfall(p.x,p.z);
                    V trail=mix(side(.76f),along(.91f),flow);
                    V q=origin+up(h*t*(1.13f-.29f*t))+(trail+spread*.73f)*(h*t*t);
                    if(pioneer){
                        float wave=sinf(i*4.81f+j*1.34f+t*4.6f);
                        q+=along(.142f*wave*h*t)+up(.13f*h*t*t*cosf(j*2.37f+i*.87f));
                    }
                    V e=(normal*cosf(t*1.45f)+spread*(.007f*sinf(4*t)))*(k==sections?0.f:.35f+.67f*sinf(t*pi));
                    m.quad(w(oldPoint-prev),w(oldPoint+prev),w(q+e),w(q-e),green*(.46f+.61f*t));
                    oldPoint=q;prev=e;
                }
            }
            riverBind(first,w(p),backwater::ribbon,6*random(),.164f,.187f);
            if(!m.staticExport&&p.x>30){
                auto& hand=m.hands.back();
                riverbed::Lead lead;
                if(!riverbed::survey(riverbed::local(hand.hub),lead))throw std::runtime_error("Missing colony datum");
                float resistance=pioneer?.036f+.46f*random()+.43f*smooth(4.f,.6f,fabsf(off)):-1.f;
                hand.colony=int(riverbed::colonies.size());
                hand.travel=pioneer?1.23f:.59f;
                riverbed::colonies.push_back({p,lead,resistance});
            }
        }
    };
    shoots(9.09f,12.52f,1.09f,16);shoots(10.885f,11.38f,.67f,9);
    shoots(12.094f,11.177f,.48f,8);shoots(13.36f,10.26f,.46f,8);
    shoots(14.12f,11,.92f,14);shoots(11.49f,9.54f,.72f,11);
    shoots(88.93f,-6.64f,1.52f,18);shoots(225.28f,-9.33f,1.08f,11);
    shoots(269.41f,47.494f,1.35f,10);shoots(273.42f,56.47f,1.63f,12);
    // Reserve the same roots at every age. Rhizomes spread from the old
    // shoulders first. Never reshuffle the branch, stones or surviving tufts.
    if(!m.staticExport){
        uint32_t oldSeed=seed;seed=446289;
        for(V patch:{V(270.45f,.58f,48.93f),V(271.71f,.82f,49.3f),
             V(272.47f,.74f,48.66f),V(272.62f,.66f,50.37f),V(274.7f,1.12f,51.25f),
             V(268.24f,.77f,54.43f),V(273.6f,.88f,55.63f),V(265.12f,1.07f,49.76f)})
            shoots(patch.x,patch.z,patch.y,19,true);
        seed=oldSeed;
    }
    // Coarse material on either side of the mill return. These use a separate
    // seed so adding the new bank never moves a leaf on an old sounding.
    if(!mills::bare){
        auto save=seed;seed=311294;
        shingle(327.75f,-17.39f,1.63f,.085f,115);
        shingle(327.05f,-18.95f,.83f,.32f,38);
        shingle(327.5f,-16.74f,.74f,.24f,28);
        shoots(327.18f,-18.97f,.61f,13);
        shoots(327.32f,-16.59f,.49f,10);
        shoots(326.09f,-17.44f,.42f,6);
        seed=save;
    }
    // A broken bough lodged behind the coarse gravel, with sunken autumn leaves.
    for(V site:{V(9.34f,0,12.34f),V(13.78f,0,11.19f),V(88.2f,0,-6.77f),
                V(225.81f,0,-9.26f),V(270.38f,0,47.43f)}){
        if(!grounded(site))continue;
        float s=site.x<20?.41f:1.06f;
        V reach=disk(site.x<50?.12f:site.x<120?-.65f:1.25f);
        V a=site-reach*(s*.69f),b=site+reach*(.41f*s)+along(.21f*s);
        if(!grounded(a)||!grounded(b))continue;
        V fork=mix(a,b,.54f)+up(s*.17f);
        pin(a,fork,s*.098f,tar,8,s*.071f);
        pin(fork,b,s*.079f,wood*.74f,8,s*.043f);
        pin(fork,fork+V(.38f,.21f,-.17f)*s,.041f*s,wood*.72f,6,.018f*s);
        for(int j=1;j<=4;j++){
            V u=mix(fork,a,j*.19f),v=u+V(.121f,.082f+random()*.21f,.26f*(j%2?1:-1))*s;
            pin(u,v,.019f*s,tar,5,.009f*s);
            pin(v,v+V(.08f,.156f,-.09f)*s,.009f*s,wood,4,.002f*s);
        }
        for(int k=0;k<36;k++){
            V p=site+V(random()*1.97f-.62f,0,random()*.94f-.48f)*s;
            if(!grounded(p))continue;
            V u=p+up(.004f),d=disk(random()*6.28f)*(.021f+.038f*random()),r=rightOf(d)*.45f;
            Paint c(k%4?0x945022:0xc69431,Leaf);
            m.quad(w(u-d),w(u+r),w(u+d+up(.009f)),w(u-r),c);
        }
    }
}
