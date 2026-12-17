// Cloth attached to a fixed top edge. The sheet owns UVs, independent of pose.
    int banners=0,bunting=0,roofs=0;
    struct Sample{ V p; float x,travel; };
    template<typename Shape>
    void clothGrid(Drape kind,int cols,int rows,V axis,int tile,V tint,float phase,Shape sample){
        if(cols>125||cols<1||rows<1)throw std::runtime_error("Invalid cloth grid");
        int first=int(threads.size()),stride=cols+1;
        for(int j=0;j<=rows;++j)for(int i=0;i<=cols;++i){
            float u=i/float(cols),v=j/float(rows);
            Sample s=sample(u,v);
            threads.push_back({s.p,axis,u,v,s.travel,phase,s.x,int(kind),
                int8_t(-(i>0)),int8_t(i<cols),int8_t(-stride*(j>0)),int8_t(stride*(j<rows))});
        }
        for(int j=0;j<rows;++j)for(int i=0;i<cols;++i){
            int a=first+j*stride+i,b=a+1,c=a+stride,d=c+1;
            stitch(a,b,c,tile,tint);stitch(c,b,d,tile,tint);
        }
    }
    float breeze(V p){return p.x*.141f+p.z*.083f+.079f*sinf(p.x*.42f-p.z*.54f);}
    void standard(V p,V x,V n,float w,float h,float point,Paint m,bool wall,int house=-1){
        ++banners;
        int tile=m.albedo.x>m.albedo.z?Madder:m.albedo.y>m.albedo.z?Verdigris:RoyalBlue;
        if(house>=0)tile=IgnisCourt+house;
        // A wall banner is kept near the masonry. The tips of street flags can lift freely.
        float phase=breeze(p);
        float scale=wall?fminf(.41f,h*.2f):fminf(1.24f,h/1.85f);
        bool close=len(flat(p))<115;
        clothGrid(Standard,close?10:6,close?7:4,n,tile,1,phase,[&](float u,float v){
            float s=(u-.5f)*w;
            float y=v*(h-point*fabsf(2*u-1));
            V attached=p+x*s-up(y)+n*(.052f*scale*(.29f+.71f*v)*sinf(4*pi*u));
            if(wall)attached+=n*(.043f+scale*.23f*v);
            return Sample{attached,u,v==0?0:scale};
        });
    }
    void festival(V a,V b,V tip,Paint col){
        ++bunting;
        V n=unit(cross(b-a,up()));
        clothGrid(Bunting,3,4,n,Streamer,col.albedo,breeze(a),[&](float u,float v){
            V c=mix(a,b,u),p=mix(c,tip,v);
            return Sample{p,v==1?.5f:u,v==0?0:1.f};
        });
    }
    // Two anchored seams in the roof. A continuous free skirt on the front bar.
    void canvasStrip(V p,V x,V drop,V n,float begin,float end,Paint paint,int cuts,
                     float curve,float skirt,float wave,int steps,bool pointed,float total){
        float phase=breeze(p);
        V axis=unit(up()*fabsf(dot(n,drop))-n*drop.y);
        clothGrid(Canopy,1,cuts,axis,Duck,paint.albedo,phase,[&](float u,float v){
            float s=u==0?begin:end;
            float k=v==0||v==1?0:4*v*(1-v);
            return Sample{p+x*s+drop*v+up(k*(curve*.25f-.023f)),.5f+s/total,k==0?0:.85f};
        });
        clothGrid(Fringe,steps,steps>1?3:1,n,Valance,paint.albedo,phase,[&](float u,float v){
            float s=u==0?begin:u==1?end:begin+(end-begin)*u;
            float hem=pointed?1-fabsf(2*u-1):fmaxf(0.f,sinf(pi*u));
            float y=v*(skirt+wave*hem);
            return Sample{p+x*s+drop-up(y),.5f+s/total,v==0?0:y/(.266f*v)};
        });
    }
    // A pair of pleated linen panels. The rod is outside the glass. The
    // reduced swing keeps the hem clear of the planter beneath the sill.
    int casements=0;
    void curtains(V p,V f,float w,float h){
        ++casements;
        V x=rightOf(f),top=p+up(h*.495f)+f*.269f;
        rod(top-x*(w*.55f),top+x*(w*.55f),.021f,iron,6);
        for(float s:{-1.f,1.f}){
            V end=top+x*(s*w*.55f);
            globe(end,V(.043f),gold,6,3);
            rod(end,end-f*.16f,.018f,iron,5);
            for(int i=0;i<4;i++){
                V a=top+x*(s*w*(.082f+i*.134f));
                rod(a-up(.049f),a+up(.027f),.025f,gold,5);
            }
            V tint=V(1.f,.942f,.845f);
            clothGrid(Standard,12,8,f,White,tint,breeze(p)+s*.16f,[&](float u,float v){
                float billow=sinf(pi*v);
                float breadth=w*(.446f-.21f*billow*billow-.051f*v);
                float pleat=.035f*cosf(6*pi*u+.39f*v)*(.8f+.32f*billow);
                V q=top+x*(s*(w*.49f-breadth*u))-up(.018f+v*h*.938f+.019f*v*cosf(tau*u*3))
                    +f*(pleat+.029f*billow);
                return Sample{q,.10f+.80f*u,v==0?0.f:.145f};
            });
        }
    }
