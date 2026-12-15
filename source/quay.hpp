// Wrought oval chain links are hollow, alternating through the suspension.
    void oval(V p,V span,float rise,float gauge,Paint m){
        V n=unit(cross(span,up()));
        auto ring=[&](int j,int k){
            float a=j*tau/12,b=k*tau/5;
            V r=span*cosf(a)+up(rise*sinf(a));
            V t=unit(cross(n,up(rise*cosf(a))-span*sinf(a)));
            return p+r+(t*cosf(b)+n*sinf(b))*gauge;
        };
        for(int j=0;j<12;j++)for(int k=0;k<5;k++)
            quad(ring(j,k),ring(j+1,k),ring(j+1,k+1),ring(j,k+1),m);
    }
    V chainLamp(V pole,V out,float height){
        V arm=pole+up(height);
        rod(pole,arm+up(.22f),.096f,iron,8,.057f);
        rod(pole,pole+up(.21f),.161f,teal,8,.137f);
        for(float t:{.2f,height-.65f,height-.07f,height+.139f})
            rod(pole+up(t),pole+up(t+.053f),.105f,gold,8);
        globe(arm+up(.28f),V(.082f,.174f,.082f),gold);
        V hook=arm+out*1.19f;
        rod(arm,hook+out*.126f,.048f,iron,7,.036f);
        rod(arm-up(.621f),hook-out*.24f,.032f,teal,6);
        oval(arm+out*.347f-up(.164f),out*.155f,.158f,.018f,gold);
        oval(arm+out*.659f-up(.091f),out*.073f,.075f,.014f,gold);
        globe(hook+out*.155f,V(.056f),gold);
        V pivot=hook-up(.047f),center=pivot-up(.89f);
        rod(hook, pivot,.045f,gold,6);
        size_t first=tris.size();
        for(int j=0;j<6;j++)
            oval(pivot-up(.046f+j*.078f),j%2?out*.034f:rightOf(out)*.034f,.053f,.010f,j%2?iron:gold);
        auto rim=[&](float a,float b,float r,float s,Paint m){rod(center+up(a),center+up(b),r,m,8,s);};
        rim(.286f,.429f,.298f,.039f,teal);
        rim(.265f,.295f,.303f,.303f,gold);
        rim(.226f,.265f,.234f,.277f,iron);
        rim(-.2f,.228f,.161f,.217f,lampGlass);
        rim(-.24f,-.196f,.213f,.213f,gold);
        rim(-.36f,-.24f,.049f,.207f,teal);
        globe(center-up(.393f),V(.049f,.076f,.049f),gold);
        for(int j=0;j<8;j++){
            V d=disk(tau*j/8);
            V q=center+d*.171f-up(.2f),r=center+d*.223f+up(.234f);
            rod(q,r,.016f,iron,5);
            rod(center+d*.298f+up(.293f),center+d*.04f+up(.429f),.01f,gold,4);
            for(int s:{-1,1}){
                V e=disk(tau*(j+.5f*s)/8);
                rod(mix(q,r,.60f),center+e*.212f+up(.218f),.009f,iron,4);
            }
        }
        int lamp=int(lamps.size());lamps.push_back({center,1.24f});
        Rig rig{ChainLight,pivot,side(),breeze(pivot),.92f};
        rig.lamp=lamp;animateFrom(first,rig);
        return center;
    }
    void lineTo(V p,V q,int hull){
        float sag=.321f,slack=arcLength(p,q,sag);
        Paint hemp(0xce9c5c,Fabric);
        for(int j=0;j<RopeCount;++j){
            V a=ropeAt(p,q,sag,j/float(RopeCount)),b=ropeAt(p,q,sag,(j+1)/float(RopeCount));
            size_t first=tris.size();
            rod(a,b,.028f,hemp,7);
            Rig r{Hawser,a,b-a,float(j),1};
            r.parent=hull;r.start=p;r.end=q;r.slack=slack;animateFrom(first,r);
        }
    }
    void tieUp(float x,int dock){
        V lamp=chainLamp(V(x+2.03f,1.48f,bank(x+2.03f,-1)+2.13f),along(),2.75f);
        V p=V(x+2.03f,-.31f,bank(x+2.03f,-1)+3.63f);
        V cleat[2],bollard[2];
        for(int k=0;k<2;k++){
            float u=x+k*4.06f;
            V post=V(u,1.21f,bank(u,-1)+2.13f);
            rod(post+up(.11f),post+up(.255f),.165f,teal,8);
            rod(post+up(.224f),post+up(.274f),.182f,gold,8);
            for(int j=-1;j<=1;j++)
                rod(post+up(j*.05f-.022f),post+up(j*.05f+.022f),.181f,Paint(0xc69653,Fabric),10);
            for(int i=0;i<10;i++){
                V d=disk(i*tau/10)*.134f;
                rod(post+d-up(.295f),post+d-up(.11f),.022f,plank,4);
            }
            rod(post+up(.275f),post+up(.291f),.135f,oak,10);
            bollard[k]=post+along(.159f);
            cleat[k]=p+V((k?1.f:-1.f)*2.57f,1.061f,-.492f);
        }
        int hull=boat(p,cleat);
        for(int k=0;k<2;k++)lineTo(bollard[k],cleat[k],hull);
        moored[dock]=p;quayLamp[dock]=lamp;bowLine[dock]=cleat[1];
    }
