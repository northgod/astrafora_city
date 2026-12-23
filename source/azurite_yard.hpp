    void wing(float s){
        // Two full floors and an attic above a timber walk. The two
        // ranges start at different setbacks on the sloping street.
        int bays=s<0?8:7;
        float length=bays*4.8f,z0=12-length,mid=12-length*.5f;
        V out=side(-s);
        box({s*23.1f,level+4.64f,mid},10.2f,15.12f,length,ash);
        for(float y:{.14f,4.24f,8.51f,12.11f})
            box({s*23.1f,level+y,mid},10.63f,.266f,length+.33f,y<5?trim:timber);
        box({s*16.53f,level-1.51f,mid},3.23f,3.06f,length,ash);
        box({s*16.52f,level+4.25f,mid},3.37f,.21f,length,timber);
        for(float k:{-1.f,1.f}){
            V p(s*23.1f,level+12.23f,z0),peak=p+up(5.64f),e=p+side(k*5.63f);
            V a=p+side(k*5.1f);
            for(float z:{0.f,length}){
                m.triangle(world(p+along(z)),world(a+along(z)),world(peak+along(z)),plaster);
                line(e+along(z),peak+along(z),.279f,timber);
            }
            face(e-along(.51f),peak-along(.51f),peak+along(length+.52f),e+along(length+.52f),roof);
            line(e-along(.51f),e+along(length+.52f),.236f,timber);
        }
        for(float z:{z0,12.f})for(float y:{1.2f,5.32f,9.25f,13.21f})
            m.lancet(world({23.1f*s,level+y,z}),axis*(z<0?-1.f:1.f),2.28f,2.57f);
        V a(s*14.48f,level+7.74f,z0-.3f),b(s*18.13f,level+9.03f,z0-.3f);
        face(a,b,b+along(length+.55f),a+along(length+.55f),roof);
        line(a,a+along(length+.55f),.204f,timber);
        for(int i=0;i<=bays;i++){
            float z=z0+4.8f*i;
            box({s*17.89f,level+10.42f,z},.36f,3.5f,.186f,timber);
            box({s*15.16f,level+4.17f,z},.271f,7.8f,.279f,timber);
            box({s*15.16f,level+.45f,z},.621f,.9f,.62f,ash);
            for(float y:{.91f,4.09f,4.59f,7.51f})
                box({s*15.16f,level+y,z},.468f,.174f,.478f,y<1?pale:honey);
            for(float y:{4.15f,7.76f}){
                V start(s*15.16f,level+y,z);
                line(start,start-out*2.98f+up(y>6?1.19f:0),.19f,timber);
                for(float j:{-1.f,1.f})if(i+j>=0&&i+j<=bays)
                    line(start-up(.897f),start+along(j*.84f),.166f,timber);
            }
            if(i==bays)continue;
            float t=z+2.4f;
            for(float y:{1.07f,5.05f,8.93f}){
                V sill(s*17.91f,level+y,t);
                if(y<2&&i==bays-2){
                    V o(s*17.93f,level,t);
                    box(o+up(1.61f),.184f,3.22f,2.36f,timber);
                    V p=o+out*.11f;
                    panel(p-along(1.08f)+up(3.1f),p+along(1.08f)+up(3.1f),p+along(1.08f),p-along(1.08f),loom::Door);
                    for(int j=0;j<3;j++)box(o+out*(3.3f+.4f*j)-up(.76f+.165f*j),.43f,1.51f,3.3f+.39f*j,trim);
                }else m.lancet(world(sill),vec(out),y>8?1.46f:1.83f,2.59f);
                m.lancet(world({28.22f*s,level+y,t}),-vec(out),1.49f,2.53f);
            }
            for(float y:{4.59f,5.35f})box({15.11f*s,level+y,t},.121f,.117f,4.8f,honey);
            for(int j=-7;j<=7;j++)box({15.11f*s,level+4.86f,t+.294f*j},.059f,.957f,.068f,timber);
            light({s*16.44f,level+3.02f,t},1.12f,.142f);
            if((i+(s>0))%3==0){
                // Linen over the rail, in little groups rather than a repeated frieze.
                for(int j=-1;j<=1;j++){
                    V p(s*15.11f,level+5.438f,t+j*.868f);
                    Paint c=j<0?Paint(0x8fb6d5,Fabric):j>0?Paint(0xe4a394,Fabric):Paint(0xffedcb,Fabric);
                    face(p-along(.369f)-out*.29f,p+along(.369f)-out*.29f,p+along(.369f)+out*.136f,p-along(.369f)+out*.136f,c);
                    auto edge=[&](int k,float l){
                        return p+along((k-3)*.123f)+out*(.136f+.047f*l*sinf(3.f*k))-up(l*(.957f-.226f*j+.029f*cosf(k*4.f)));
                    };
                    for(int k=0;k<6;k++)face(edge(k,0),edge(k+1,0),edge(k+1,1),edge(k,1),c);
                }
            }else if(i%2==0){
                m.vines(world({14.93f*s,level+5.28f,z+.22f}),3.53f,8);
                m.vines(world({14.53f*s,level+7.76f,t}),1.74f,7);
            }else if(s>0&&i==bays-2) m.pennant(world({14.39f*s,level+7.78f,t}),vec(out),1.38f,2.46f,blue,1);
            if(i%2==0){
                box({22.81f*s,level+16.23f,t},.94f,5.63f,1.04f,ash);
                box({22.81f*s,level+19.01f,t},1.17f,.25f,1.27f,trim);
                V g(17.68f*s,level+12.16f,t);
                for(float k:{-1.f,1.f}){
                    V edge=g+along(k*1.36f);
                    V top=g+up(2.47f);
                    m.triangle(world(g),world(top),world(edge),plaster);
                    face(edge,top,top-out*2.71f,edge-out*2.71f,slate);
                    line(edge,top,.14f,timber);
                }
                m.lancet(world(g+up(.16f)),vec(out),1.01f,1.49f);
            }
        }
    }
    void seat(float x,float z){
        float s=x>0?1.f:-1.f;
        V p=foot(x,z);
        for(int i=-2;i<=2;i++)box(p+V(i*.11f,.464f,0),.101f,.061f,2.39f,honey);
        for(int i=0;i<3;i++)box(p+V(s*(.27f+i*.028f),.646f+.138f*i,0),.061f,.119f,2.39f,honey);
        for(float j:{-.921f,.921f}){
            V a=p+along(j);
            for(float k:{-.179f,.179f})line(a+side(k*1.25f)-up(.16f),a+side(k)+up(.434f),.057f,iron);
            box(a+up(.411f),.565f,.067f,.089f,iron);
            line(a+side(.25f*s)+up(.41f),a+side(.37f*s)+up(1.01f),.061f,iron);
            ring(a+up(.56f),side(.208f),up(.139f),.031f,iron,12);
        }
    }
    void grass(float s){
        // Bow the two planted edges away from one another at the benches.
        int n=s>0?33:39;
        auto point=[&](int i,int j){
            float t=j/float(n),u=i/13.f;
            float cut=2.72f*powf(fabsf(2*t-1),12);
            float x=lawnEdge(s,t);
            x+=(13.15f-cut-x)*u;
            float z=4.47f-(s>0?25.6f:30.31f)*t;
            return foot(s*x,z)+up(.071f);
        };
        auto edge=[&](V a,V b){
            V alongEdge=world(b)-world(a);
            V p=world((a+b)*.5f);
            m.box(p-up(.046f),alongEdge*.493f,up(.077f),unit(cross(up(),alongEdge))*.096f,trim*(.87f+.11f*random()));
            face(a,b,b-up(.28f),a-up(.28f),stone);
        };
        for(int j=0;j<n;j++)for(int i=0;i<13;i++){
            V a=point(i,j),b=point(i+1,j),c=point(i+1,j+1),d=point(i,j+1);
            face(a,b,c,d,loom::encode(loom::Clover,rgb(s<0?0x8eac49:0x809f50)));
            if(!i)edge(a,d);
            if(i==12)edge(b,c);
            if(!j)edge(a,b);
            if(j==n-1)edge(c,d);
        }
    }
    void garden(){
        outdoorBoard();
        flowers(5.81f,-18.08f,1.09f);
        flowers(6.82f,-19.14f,.83f);
        for(float s:{-1.f,1.f}){
            wing(s);grass(s);
            m.treeAt(world(foot(s*(s<0?7:11),s<0?.2f:-1.98f)),s<0?9.21f:7.71f);
            m.treeAt(world(foot(s*10.94f,s<0?-18.71f:-15.88f)),11.67f);
            for(float z:{-18.83f,3.92f})m.lantern(world(foot((z<0?6.74f:5.91f)*s,z)),3.42f);
            for(float z:{-19.33f,-16.31f,-13.19f,-3.1f,.41f,2.32f}){
                flowers(s*(7.82f+2.37f*cosf(z*.513f+s)),z,s>0?.94f:.88f);
                flowers(s*11.916f,z+.398f,.73f);
            }
            seat(s*4.55f,s<0?-14.27f:-16.43f);
            seat(s*4.53f,-2.1f);
        }
        // Even at the little hump where the two roads meet, skin the
        // existing ground. The rear walk slopes down to the workshop road.
        for(int j=0;j<35;j++)for(int i=-14;i<16;i++){
            float z=5.f+j;
            if(z>=11&&z<28)continue;
            if(z>=28&&i>=4)continue;
            auto point=[](float x,float z){return foot(x,z)+up(.012f);};
            V a=point(float(i),z),b=point(i+1.f,z),c=point(i+1.f,z+1),d=point(float(i),z+1);
            face(a,b,c,d,Paint(0xc6b39f,Street));
            if(i==-14)face(a,d,d-up(4),a-up(4),ash);
            if(i==(z>=28?3:15))face(b,c,c-up(4),b-up(4),ash);
        }
        box({1,level-1.55f,19.5f},30,3.08f,17,Paint(0xd6c4a5,Street));
    }
