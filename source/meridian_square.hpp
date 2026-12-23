    // The original survey mark predates the bearing piers. A gilded line
    // threads the four public passages; the face of the clock repeats it.
    void crossing(){
        pillar(up(-.97f),1.034f,12.25f,12.25f,ash,96);
        pillar(up(.063f),.009f,8.45f,8.45f,Paint(0x1b3756,CivicLapis),96);
        auto circle=[&](float r,float w,Paint c){
            for(int i=0;i<96;i++){
                V a=disk(tau*i/96),b=disk(tau*(i+1)/96),q=up(.078f);
                face(q+a*r,q+b*r,q+b*(r+w),q+a*(r+w),c);
            }
        };
        circle(8.31f,.23f,bronze);circle(8.65f,.127f,gilt);circle(7.2f,.082f,gilt);
        circle(11.81f,.187f,grey);
        for(int i=0;i<48;i++){
            V d=disk(tau*i/48),w=rightOf(d)*(i%4?.048f:.124f);
            V a=d*(i%4?7.93f:7.5f)+up(.082f),b=d*8.23f+up(.082f);
            face(a-w,b-w,b+w,a+w,i%4?milk:gilt);
        }
        star(up(.087f),side(),along(),7.f,leaf,bronze);
        pillar(up(.086f),.016f,.562f,.562f,patina,24);
        pillar(up(.101f),.009f,.331f,.331f,gilt,24);
        for(V f:faces){
            V x=rightOf(f);
            for(float s:{-1.f,1.f}){
                V a=x*(s*.26f);
                auto at=[&](float t){V b=a+f*t;return b+up(paving(b)+.021f);};
                for(int i=0;i<62;i++){
                    V p=at(8.78f+.5f*i),q=at(9.28f+.5f*i),w=x*.054f;
                    face(p-w,p+w,q+w,q-w,i%8==0?bronze:gilt);
                }
            }
            V center=(f+x)*10.1f;
            box(center+up(7.04f),9,16.19f,9,ash);
            box(center+up(.24f),9.86f,1.21f,9.86f,grey);
            box(center+up(.93f),9.74f,.23f,9.74f,white);
            V o=f*14.6f,spring=o+up(7.27f);
            point(spring+f*.401f,f,gate,6.64f,.718f,.401f,white,7.94f,9);
            point(spring+f*.653f,f,gate+.563f,7.319f,.231f,.663f,milk);
            point(spring+f*.487f,f,gate+.897f,7.596f,.148f,.502f,bronze);
            for(float z:{1.2f,4.58f,8.f,9.06f})
                point(spring-f*z,f,gate-.11f,6.59f,.43f,.38f,milk);
            for(float s:{-1.f,1.f}){
                V a=o+x*(10.67f*s);
                slab(a+up(1.83f)+f*1.2f,f,5.72f,4.57f,3.96f,ash);
                for(float y:{.24f,1.15f,3.94f,4.274f})
                    slab(a+up(y)+f*1.29f,f,6.13f,.244f,4.38f,white);
                slab(a+up(9.43f)+f*.684f,f,5.19f,10.41f,3.403f,ash);
                window(a+up(5.24f)+f*2.4f,f,1.704f,7.82f,false,true);
                for(int k=0;k<3;k++){
                    V b=o+x*(s*(5.6f+.625f*k))+f*(.37f*k);
                    pillar(b+up(.88f),6.37f,.352f,.352f,k==1?milk:white,10);
                    for(float y:{1.15f,6.91f,7.18f})pillar(b+up(y),.162f,.445f,.487f,ledge,10);
                }
                V p=o+x*(s*14.29f)+f*.342f;
                slab(p+up(6.12f),f,2.168f,13.63f,3.07f,ash);
                pillar(p+f*1.54f,12.5f,.694f,.467f,white);
                pinnacle(p+up(12.43f)+f*.734f,1.35f,13.79f);
                for(float z:{1.57f,4.98f,8.34f})
                    pillar(o+x*(s*5.65f)-f*z,7.43f,.314f,.269f,milk);
            }
            // The diagonal ribs meet in a single boss above the crossing.
            auto at=[&](float k){return (x+f)*(5.68f*(1-k*k))+up(7.16f+7.29f*k);};
            for(int i=0;i<12;i++)rail(at(i/12.f),at((i+1)/12.f),.485f,white);
            V a=(x+f)*5.57f;
            pillar(a,7.38f,.427f,.344f,milk);
            for(float y:{.93f,7.19f})pillar(a+up(y),.24f,.565f,.59f,ledge);
            V h=f*9.73f+up(10.96f);
            pillar(h+up(.435f),2.89f,.046f,.046f,iron);
            pillar(h-up(.364f),.783f,.239f,.432f,lampGlass,6);
            pillar(h+up(.419f),.242f,.513f,.107f,bronze,6);
            pillar(h-up(.56f),.208f,.063f,.324f,bronze,6);
            m.lamps.push_back({world(h),1.82f});
        }
        box(up(15.27f),28.84f,.801f,28.84f,ash);
        pillar(up(14.13f),.807f,1.04f,1.82f,white,16);
        pillar(up(13.92f),.368f,.913f,1.06f,bronze,16);
        star(up(13.91f),side(),along(),.88f,gilt,leaf);
    }
    void gableRoof(V o,V f,float w,float d,float h){
        V u=rightOf(f)*w*.5f,v=f*(d*.5f);
        for(float s:{-1.f,1.f}){
            V a=o+v*s,b=o+u*s;
            tri(a-u,a+u,a+up(h),ash);
            face(b+v,b-v,o-v+up(h),o+v+up(h),roof);
            for(float t:{-1.f,1.f})rail(a+u*t,a+up(h),.45f,white);
            rail(b+v,b-v,.46f,ridge);
        }
        rail(o+v+up(h),o-v+up(h),.388f,patina);
    }
    void civicDoor(V o,V f){
        V u=rightOf(f);
        const float rise=1.64f;
        for(int i=0;i<10;i++){
            float t=(i+.5f)/10.f;
            V p=o+f*(6.6f-.396f*(i+.5f));
            float h=grade(p)*(1-t)+rise*t;
            slab(p+up(h-1.41f),f,10.9f,2.82f,.396f,Paint(0xdbcdb9,CivicStep));
            slab(p+up(h-.068f)+f*.18f,f,10.91f,.097f,.091f,Paint(0xf2e8d5,CivicStep));
        }
        slab(o+f*.997f+up(.113f),f,10.9f,3.054f,3.292f,ash);
        for(float s:{-1.f,1.f}){
            V b=o+u*(s*6.08f);
            slab(b+f*4.06f+up(.631f),f,1.29f,3.077f,5.29f,grey);
            bar(b+f*6.69f+up(2.21f),b+f*1.38f+up(3.09f),u, .331f,1.412f,white);
            m.lantern(world(b+f*6.19f+up(2.39f)),2.61f);
        }
        slab(o+up(18.06f)-f*7.21f,f,17.64f,39.06f,17.04f,ash);
        V front=o+f*1.32f;
        gableRoof(o+up(37.55f)-f*7.21f,f,18.54f,17.81f,11.78f);
        window(front+up(16.91f),f,5.65f,18.752f,false,true);
        V p=front+up(9.873f);
        for(int i=0;i<4;i++){
            float r=3.84f+.68f*i;
            V a=p+f*(1.075f-.272f*i);
            point(a,f,r,4.18f+.724f*i,.57f,i? .306f:1.031f,i==2?ledge:white,0,0,i?nullptr:&lapis);
            for(float s:{-1.f,1.f})pillar(flat(a)+u*(r*s)+up(1.64f),8.36f,.356f,.306f,i==2?ledge:white);
        }
        ring(p+up(1.882f)+f*.153f,f,1.79f,.16f,.143f,gilt);
        star(p+up(1.882f)+f*.186f,u,up(),1.606f,gilt,leaf);
        for(int i=0;i<20;i++)slab(front+u*(.384f*(i-9.5f))+up(5.758f)+f*.124f,
                                   f,.379f,8.231f,.167f,i%3?door:honey);
        for(float s:{-1.f,1.f}){
            for(float y:{2.58f,4.14f,7.74f,9.04f}){
                V a=front+u*(1.94f*s)+up(y)+f*.256f;
                slab(a,f,3.72f,.193f,.134f,iron);
                for(int j=-3;j<4;j++)ball(a+u*(j*.524f)+f*.083f,.052f,gilt,6);
            }
            ring(front+up(3.51f)+u*(s*.344f)+f*.323f,f,.193f,.066f,.102f,gilt,16);
            V t=front+u*(s*7.72f);
            slab(t+up(19.253f),f,1.884f,38.62f,2.069f,white);
            pinnacle(t+up(38.42f),1.481f,13.42f);
            rail(t+up(12.731f),t+f*1.54f+up(12.731f),.137f,bronze);
            m.pennant(world(t+f*1.43f+up(12.731f)),vec(f),2.286f,6.82f,indigo);
        }
        V rose=front+up(41.808f)+f*.518f;
        disc(rose,f,3.81f,.235f,enamel(34,0x356a87));
        ring(rose+f*.23f,f,3.74f,.466f,.328f,white);
        flower(rose+f*.315f,f,3.12f,.273f,.343f,white);
        star(rose+f*.382f,u,up(),1.493f,leaf,gilt);
    }
    void hall(){
        V o=hallSite(),f=-along(),u=side(),a=o-u*9.f;
        // The lightless window. The last bay of the public gallery and
        // the first of the archive share a mason's template on both sides
        // of the porch. No glass, glow or implied view into the archives.
        box(a+up(12.83f)+along(19.5f),78,44.74f,39,ash);
        gableRoof(a+up(35.15f)+along(19.5f),u,40.46f,79.13f,14.36f);
        for(float y:{1.16f,8.551f,10.664f,30.724f,34.67f}){
            box(a+up(y)+along(19.52f),79.04f,.718f,40.42f,white);
            box(a+up(y-.473f)+along(19.5f),78.83f,.224f,40.18f,ledge);
        }
        for(float s:{-1.f,1.f}){
            V k=a+u*(s*38.72f)+along(19.5f);
            for(int i=-1;i<2;i++)window(k+u*(.312f*s)+along(10.04f*i)+up(12.56f),u*s,3.4f,16.19f,s>0,false);
            for(int i=-3;i<=3;i++)window(a+u*(10.f*i)+along(39.031f)+up(12.61f),along(),3.538f,16.16f,i>1,false);
            for(float z:{0.f,38.63f}){
                V t=a+u*(s*38.18f)+along(z);
                pillar(t-up(9),45.16f,3.33f,2.428f,white);
                for(float y:{1.16f,8.54f,30.77f,34.68f})pillar(t+up(y),.78f,3.39f,3.397f,ash);
                pinnacle(t+up(35.96f),3.11f,22.88f);
            }
        }
        for(int i:{-4,-3,-2,-1,1,2}){
            bool blind=i>0;
            V b=o+u*((i<0?-.5f:.5f)+i)*9.99f;
            window(b+up(12.37f),f,3.55f,16.812f,blind,true);
            window(b+up(2.37f),f,2.418f,5.412f,blind,false);
            for(float s:{-1.f,1.f})flower(b+u*(s*1.793f)+up(32.78f)+f*.173f,f,1.168f,.189f,.223f,white);
            V j=b+side(i<0?-4.996f:4.996f)+f*.536f;
            box(j+up(14.52f),1.51f,40.74f,2.29f,white);
            for(float y:{1.58f,9.43f,28.56f,33.73f})box(j+up(y),2.181f,.689f,3.246f,ash);
            pinnacle(j+up(34.693f),1.027f,10.94f);
            // Dormers break up the long ridge over the council tables.
            V roofBase=b+along(4.72f)+up(38.29f);
            box(roofBase+along(2.87f),4.48f,6.76f,5.81f,white);
            gableRoof(roofBase+along(2.87f)+up(3.36f),f,5.062f,6.32f,3.008f);
            window(roofBase+f*.065f-up(.42f),f,1.29f,3.33f,blind,false);
        }
        civicDoor(o,f);
    }
    // Two concentric bands of laid setts. Follow the same triangulated
    // ground as the walking camera even where the south road climbs.
    void stonework(){
        for(float r:{21.46f,45.44f,56.47f}){
            auto at=[&](int i,float d){
                V p=disk(tau*i/384)*d;
                return p+up(grade(p)+.027f);
            };
            for(int i=0;i<384;i++){
                V p=disk(tau*(i+.5f)/384)*r;
                if((p.x< -44&&fabsf(p.z)<31)||(fabsf(p.x)<.435f||fabsf(p.z)<.435f))continue;
                auto mark=[&](float a,float b,Paint c){
                    face(at(i,r+a),at(i+1,r+a),at(i+1,r+b),at(i,r+b),c);
                };
                mark(-.58f,-.39f,ash);
                mark(-.39f,.39f,i%24==0?ledge:Paint(i%3?0x74838c:0x788995,Stone));
                mark(.39f,.58f,ash);
            }
        }
        // Run the lighter setts along the main routes, with darker
        // edging stones replacing the ones most easily broken by wheels.
        for(V f:faces){
            V x=rightOf(f);
            int end=f.x<0?42:94;
            for(float s:{-1.f,1.f})for(int i=19;i<end;i++){
                auto at=[&](float r,float d){
                    V p=f*r+x*(s*d);
                    return p+up(grade(p)+.044f);
                };
                auto strip=[&](float a,float b,Paint paint){
                    float d=float(i);
                    face(at(d,a),at(d+1,a),at(d+1,b),at(d,b),paint);
                };
                strip(6.74f,7.24f,ash);
                strip(7.24f,7.58f,i%15?grey:ledge);
            }
        }
    }
    void parterres(){
        // Beyond the circle let the gardens separate the processional
        // way from side paths, retaining a clear view of the civic steps.
        for(V f:faces)for(float s:{-1.f,1.f}){
            V x=rightOf(f)*s;
            if(f.x>0&&x.z>0)continue;
            auto at=[&](float d,float w){
                V a=f*d+x*(24.9f+w);
                return a+up(grade(a));
            };
            for(int i=0;i<10;i++){
                float d=61.03f+2.97f*i;
                V a=at(d,-4.1f),b=at(d,4.1f),c=at(d+2.97f,4.1f),e=at(d+2.97f,-4.1f);
                face(a+up(.31f),b+up(.31f),c+up(.31f),e+up(.31f),m.grass);
                auto curb=[&](V p,V q){
                    face(p-up(.257f),p+up(.42f),q+up(.42f),q-up(.257f),ash);
                    rail(p+up(.42f),q+up(.42f),.342f,white);
                };
                curb(a,e);curb(b,c);
                if(!i)curb(a,b);
                if(i==9)curb(c,e);
                for(float w:{-3.56f,3.56f})m.leaves(world(at(d+1.48f,w)+up(.622f)),V(.592f,.454f,.59f),18,i%3==0?2:0);
            }
            for(float d:{65.26f,74.35f,86.54f}){
                V p=at(d,0)+up(.289f);
                if(f.z!=0)m.treeAt(world(p),d<68?11.28f:13.674f,d==74.35f);
                else m.copse(world(p),13.73f,true);
            }
        }
    }
    void garden(){
        stonework();parterres();
        for(V a:lamps)m.lantern(world(foot(a.x,a.z)),4.18f);
        for(V a:seats){
            V f=fabsf(a.x)>30?side(a.x>0?-1.f:1.f):along(a.z>0?-1.f:1.f);
            V u=rightOf(f),b=foot(a.x,a.z);
            for(int i=-1;i<=1;i++){
                slab(b+up(.502f)+f*(i*.22f),f,4.9f,.123f,.21f,i?door:honey);
                slab(b+up(.934f+.165f*i)-f*.32f,f,4.9f,.154f,.114f,door);
                slab(b+u*(i*2.063f)+up(.133f),f,.321f,.683f,.603f,ash);
                slab(b+u*(i*2.063f)+up(.77f)-f*.37f,f,.089f,.897f,.12f,iron);
            }
            V t=flat(b)-f*5.738f;
            V p=foot(t.x,t.z);
            pillar(p-up(.65f),1.17f,4.11f,4.11f,ash,16);
            pillar(p+up(.448f),.198f,4.27f,4.24f,white,16);
            pillar(p+up(.633f),.032f,3.85f,3.85f,m.grass2,16);
            m.treeAt(world(p+up(.6f)),a.x>0?10.941f:12.43f);
            for(int i=0;i<12;i++)m.leaves(world(p+disk(i*pi/6)*3.057f+up(.816f)),V(.926f,.418f,.928f),56,i%2?3:1);
        }
    }
    void colonnade(){
        // West shelter: a public loggia for the wait before the bell.
        V f=side(),o=-side(45.4f);
        box(o-side(5)+up(11.07f),11.54f,2.07f,60.41f,white);
        // Keep the surveyed route from the west gate continuous through
        // the centre bay. The other six bays shelter benches from rain.
        for(float s:{-1.f,1.f}){
            V edge=o-side(9.35f);
            box(edge+along(s*16.796f)+up(4.13f),1.518f,12.22f,26.358f,ash);
            pillar(edge-side(.766f)+along(s*3.658f)-up(1),6.18f,.241f,.239f,white);
        }
        point(o-side(10.438f)+up(5.189f),-f,3.617f,4.66f,.437f,.329f,white,5.12f,1.518f);
        gableRoof(o-side(5)+up(12.056f),along(),11.933f,60.371f,5.336f);
        for(int i=-3;i<=3;i++){
            V b=o+along(8.25f*i);
            point(b+f*.72f+up(5.189f),f,3.617f,4.66f,.437f,.336f,white,5.12f,1.207f);
            flower(b+f*.919f+up(11.069f),f,.868f,.157f,.187f,gilt);
            if(!i)continue;
            window(b-side(8.56f)+up(1.92f),f,1.785f,6.1f,false,false);
            window(b-side(10.126f)+up(1.92f),-f,1.785f,6.1f,false,false);
            V seat=b-side(7.96f);
            seat.y=grade(seat);
            for(int n=-1;n<=1;n++){
                slab(seat+up(.493f)+side(.214f*n),f,5.481f,.109f,.203f,honey);
                slab(seat+up(.94f+n*.194f)-side(.283f),f,5.472f,.171f,.175f,door);
                slab(seat+up(.059f)+along(n*2.39f),f,.32f,.8f,.52f,ash);
                slab(seat+up(.78f)-side(.406f)+along(n*2.39f),f,.115f,.946f,.148f,iron);
            }
        }
        for(int i=0;i<8;i++){
            V b=o+along(8.25f*(i-3.5f));
            slab(b-side(10.19f)+up(4.66f),f,.877f,13.11f,.983f,white);
            pillar(b-up(2.41f),7.64f,.624f,.439f,white);
            for(float y:{.13f,.563f,4.724f,5.041f})
                pillar(b+up(y),.272f,.777f,.781f,ash);
            pillar(b+up(5.23f),5.16f,.638f,.668f,ash);
            pinnacle(b+up(11.84f),.997f,i==0||i==7?11.8f:5.72f);
        }
    }
