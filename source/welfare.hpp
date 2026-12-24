// The other neighbourhoods share the emblems but keep their rooflines.
// The upper storeys stay scenic. Ground floors follow the lot survey.
struct Welfare : Care {
    Welfare(Block& b):Care(b){}
    void lite(V p,float w,float h,bool warm){
        box(p,w+.24f,h+.24f,.153f,stain());
        box(p-along(.086f),w,h,.041f,warm?pane:RelayWorks::shade);
        box(p-along(.125f),.077f,h,.091f,frameWood);
        box(p+V(0,h*.122f,-.125f),w,.083f,.092f,frameWood);
        box(p+V(0,-h*.5f-.116f,-.088f),w+.388f,.152f,.39f,limestone);
    }
    void joinery(float width,float height){
        for(float t:{-1.f,1.f}){
            V p(t*width*.5f,height*.5f,-.126f);
            box(p,width-.023f,height,.141f,stain()*(t>0?.96f:1.f));
            for(float r:{-.33f,.33f})box(p+V(0,r*height,-.086f),width,.121f,.069f,honey);
            box(p+V(t*width*.488f,0,-.101f),.122f,height,.154f,frameWood);
            box(p+V(-t*width*.386f,-.211f,-.156f),.067f,.237f,.097f,brass);
            if(!watch())lite(p+V(0,.535f,-.103f),.562f,.751f,true);
        }
    }
    void porch(float s){
        V c(0,3.571f,-.039f);
        box(c+V(0,.057f,-.855f),s*2,.172f,1.922f,stain());
        box(c+V(0,.067f,-1.818f),s*2+.02f,.053f,.067f,brass);
        for(float t:{-1.f,1.f}){
            V b((s-.344f)*t,0,-1.503f);
            box(b+up(.114f),.287f,1.417f,.274f,slab);
            box(b+up(2.168f),.172f,2.842f,.172f,stain());
            beam(b+up(2.821f),b+V(-.66f*t,3.521f,0),.117f,honey);
            box(b+up(2.88f),.229f,.094f,.225f,brass);
        }
    }
    void tower(float w,float d,float e){
        V p(-w*.652f,e+3.02f,d*.213f);
        box(p,3.326f,6.21f,3.221f,brick);
        for(float y:{1.22f,3.f})box(p+up(y),3.619f,.223f,3.63f,slab);
        for(int j=0;j<4;j++){
            V u=disk(tau*j*.25f),v=rightOf(u);
            for(int k=0;k<4;k++){
                V b=p+u*1.692f+up(1.589f+.294f*k);
                beam(b-v*.717f,b+v*.717f,.151f,frameWood);
            }
            V c=p+u*1.958f+up(3.142f);
            tri(c+v*1.958f,c-v*1.958f,p+up(6.579f),verdigris);
            beam(c+v*1.958f,p+up(6.608f),.112f,honey);
        }
        pin(p+up(6.393f),p+up(7.531f),.068f,brass);
    }
    // A narrow stone apron fits the door. Paint the wheel lanes into the
    // paving itself so they stay attached on the hill.
    void forecourt(float w,int area,const welfare::Position& loc){
        auto groundLocal=[&](float x,float z){
            V p(x,0,z);
            return p+up(on(a.w(p)).y-a.o.y);
        };
        float hw=w-.19f;
        std::vector<float> cuts={-hw,hw};
        for(float t:{-1.f,1.f})for(float offset:{-.86f,.86f}){
            if(!watch()&&t>0)continue;
            float x=(watch()?2.241f*t:0)+offset;
            cuts.push_back(x-.105f);cuts.push_back(x+.105f);
        }
        std::sort(cuts.begin(),cuts.end());
        auto level=[&](int k,int j){
            if(welfare::outfitted){
                float z=loc.toe*j/6;
                return V(cuts[k],loc.path(cuts[k],z).y-a.o.y,z);
            }
            auto p=groundLocal(cuts[k],-.007f-j*.58f);
            p.y=.052f+p.y*(j/6.f);
            return p;
        };
        for(int i=1;i<int(cuts.size());i++)for(int j=0;j<6;j++){
            Paint stone=i%2==0?scree*.847f:slab;
            quad(level(i-1,j),level(i,j),level(i,j+1),level(i-1,j+1),stone);
        }
        for(float t:{-1.f,1.f}){
            if(welfare::outfitted){
                for(int j=0;j<6;++j){
                    int i=t<0?0:int(cuts.size())-1;
                    V b=level(i,j),c=level(i,j+1);
                    quad(b,c,c-up(2),b-up(2),stoneBlue);
                    beam(b,c,.104f,limestone);
                }
            }
            V foot(t*(w-.309f),0,-.362f);
            pin(foot-up(.12f),foot+up(6.339f),.102f,bronze,5);
            for(float y:{.687f,4.44f})pin(foot+up(y),foot+up(y+.122f),.136f,honey,6);
            V pot=groundLocal(t*(hw-.483f),-2.162f);
            if(welfare::outfitted)pot.y=loc.path(pot.x,pot.z).y-a.o.y;
            if(watch()){
                pin(pot-up(.188f),pot+up(.871f),.115f,iron,7);
                pin(pot+up(.659f),pot+up(.748f),.123f,brass,7);
            }else{
                pin(pot-up(.138f),pot+up(.678f),.317f,home()?rust:celadon,8,.49f);
                pin(pot+up(.612f),pot+up(.721f),.509f,honey,8);
                m.leaves(a.w(pot+up(.829f)),{.596f,.438f,.527f},24,5);
                for(int j=0;j<6;j++)
                    box(pot+V(.33f*sinf(j*2.23f),1.126f+.09f*cosf(j*5.f),.33f*cosf(j*2.23f)),.135f,.115f,.142f,
                        j%2?milk:area%2?rose:strawGold);
            }
        }
    }
    #include "district_rooms.hpp"
    void facade(int k,size_t& first){
        using namespace welfare;
        auto parcel=plots[k];
        auto loc=frames[k];
        a.x=loc.x;a.z=loc.z;a.o=loc.room({});
        site=parcel.kind==0?care::Clinic:parcel.kind==1?care::Watch:care::Home;
        float w=loc.half,d=loc.depth;
        float e=watch()?7.82f:home()?6.63f:7.263f;
        float top=e+w*((home()?.63f:.51f)+parcel.area*.027f);
        Paint lime[]={vellumWall,scrub,ochreLime,limeStone,wash};
        Paint wall=watch()?(parcel.area==2?russet:brick):home()?lime[(parcel.area+2)%5]:lime[parcel.area];
        Paint roof=home()?redRoof:watch()?(parcel.area%2?slate:verdigris):blueSlate;
        if(outfitted)groundHall(w,d,e,wall);
        else{
            box({0,e*.5f-2.5f,d*.5f},w*2,e+5.f,d,wall);
            box({0,-1.649f,d*.5f},w*2+.148f,4.168f,d+.152f,stoneBlue);
        }
        box({0,e-.16f,d*.5f},w*2+.43f,.277f,d+.482f,stain());
        // On double plots preserve both entries in the house register.
        // One deed covers the masonry, the other the gables and joinery.
        if(welfare::annex[k]>=0){
            m.assignLot(first,welfare::address[k]);
            first=m.tris.size();
        }
        for(float t:{-1.f,1.f}){
            float end=e-.47f*(top-e)/w;
            V r(0,top,-.56f),b(t*(w+.47f),end,-.56f);
            quad(r,b,b+along(d+1.12f),r+along(d+1.12f),roof);
            beam(r,b,.223f,stain());
            beam(r+up(.119f),b+up(.119f),.071f,honey);
            beam(b,b+along(d+1.12f),.162f,bronze);
            for(float z:{0.f,d}){
                tri({0,top,z},{t*w,e,z},{0,e,z},wall);
                box({t*(w-.081f),e*.5f,z},.248f,e,.346f,stain());
            }
            for(int j=1;j<=3;j++){
                float u=.219f*j;
                box({w*t*u,e+(top-e)*(1-u)*.5f,-.037f},.121f,(top-e)*(1-u),.157f,stain());
                V p(t*(w-.016f),e*.698f,d*.25f*j);
                box(p,.122f,1.69f,1.302f,RelayWorks::shade);
                box(p+up(.13f),.17f,.091f,1.302f,frameWood);
                box(p,.171f,1.693f,.085f,frameWood);
            }
            for(float y:{e-3.049f,e-.286f})
                box({0,y,t<0?-.053f:d+.053f},2*w,.165f,.189f,stain());
            for(float u:{.22f,.675f})lite({t*w*u,e-1.604f,-.073f},1.453f,1.491f,u<.4f);
            if(watch()){
                float x=t*2.243f;
                if(outfitted)foldedGate(x);
                else{
                box({x,2.004f,-.104f},4.162f,4.082f,.208f,stoneBlue);
                for(int j=0;j<6;j++)
                    box({x+(j-2.5f)*.642f,1.93f,-.259f},.616f,3.857f,.132f,berry*(j%2?.89f:1.f));
                for(float y:{.593f,3.078f})box({x,y,-.341f},3.975f,.137f,.084f,iron);
                for(float u:{-.184f,.184f})box({x+u,1.507f,-.379f},.091f,.36f,.131f,brass);
                }
                lite({t*(w+4.373f)*.5f,2.187f,-.054f},1.634f,1.986f,false);
                for(float u:{-1.f,1.f}){
                    box({x+u*2.118f,2.103f,-.199f},.217f,4.21f,.339f,limestone);
                    beam({x+u*2.105f,3.381f,-.385f},{x+u*1.426f,4.037f,-.385f},.159f,frameWood);
                }
                box({x,4.081f,-.273f},4.457f,.25f,.44f,limestone);
            }else{
                lite({t*(w*.61f),2.09f,-.055f},w*.414f,2.29f,true);
                V bench(t*(w*.61f),.464f,-.968f);
                box(bench,2.282f,.127f,.518f,honey);
                for(float u:{-.872f,.872f})box(bench+V(u,-.521f,0),.221f,1.f,.292f,stain());
                box(bench+V(0,.344f,.254f),2.237f,.422f,.136f,stain());
                if(home()){
                    V cloth=bench+V(0,.057f,-.15f);
                    if(outfitted)box(cloth+up(.008f),.673f,.005f,.513f,rose);
                    else box(cloth,.673f,.052f,.513f,rose);
                    box(cloth+V(0,-.155f,-.245f),.673f,.352f,.031f,rose);
                    patch(cloth+V(0,-.138f,-.267f),mint,.916f);
                }
            }
        }
        if(watch())tower(w,d,e);
        else{
            if(!outfitted)joinery(1.226f,3.141f);
            else if(home())shiftAt(care::HomeNight,[&]{joinery(1.226f,3.141f);});
            porch(home()?2.684f:2.931f);
            box({w*.483f,e+1.556f,d*.766f},.817f,4.181f,.94f,brick);
            box({w*.483f,e+3.62f,d*.766f},1.003f,.223f,1.078f,stoneBlue);
        }
        crest({0,e+(top-e)*.426f,-.417f},fminf(1.173f,w*.159f));
        forecourt(w,parcel.area,loc);
        if(outfitted){
            if(home())household(w,d,parcel.area);
            else if(watch())engineHouse(w,d,parcel.area);
            else receiving(w,d,parcel.area);
        }
    }
    void districts(){
        auto start=m.tris.size();auto saved=m.seed;
        for(int k=0;k<welfare::n;k++){
            int ref=welfare::address[k];
            if(ref<0){
                printf("SERVICE missing %d plot %d\n",k,welfare::plots[k].plot);
                continue;
            }
            auto first=m.tris.size();
            facade(k,first);
            properties.at(ref).care=.806f;properties.at(ref).use=.89f;
            if(welfare::annex[k]>=0){
                ref=welfare::annex[k];
                properties.at(ref).care=.806f;properties.at(ref).use=.89f;
            }
            m.assignLot(first,ref);welfare::built[k]++;
        }
        m.seed=saved;
        printf("SERVICE %d district parcels, %zu triangles\n",welfare::n,m.tris.size()-start);
    }
};
