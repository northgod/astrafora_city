#pragma once
#include "survey.hpp"
#include "cut_flow.hpp"
#include "wear.hpp"
namespace city {
namespace S=survey;
const Paint oak(0x583629,Wood), dark(0x382832,Wood), plank(0x986343,Wood), cream(0xffedc0,Wall),
    stone(0xb7a593,Stone), pale(0xe5d1af,Marble),trim(0xcab896,Marble),iron(0x29303c,Metal),
    gold(0xf3ba5e,Gilt),teal(0x32656a,Metal),indigo(0x273f66,Fabric),slate(0x435574,Shingle),
    lampGlass(0xffbc59,Bulb),water(0x195966,Stream),foam(0x98dcf9,Foam);
V flat(V v){return {v.x,0,v.z};}
V rightOf(V f){return {-f.z,0,f.x};}
float bank(float x,float sign){
    float r=S::radius-sign*S::waterWidth/2;
    float dx=x-S::clock.x;
    return S::clock.z-sqrtf(fmaxf(0,r*r-dx*dx));
}
#include "field.hpp"
#include "relay_plan.hpp"
#include "sail_plan.hpp"
#include "slip_plan.hpp"
#include "ports_plan.hpp"
#include "east_plan.hpp"
#include "haven_plan.hpp"
#include "northfair_plan.hpp"
#include "wholesale_plan.hpp"
#include "northgate_plan.hpp"
#include "ostler_plan.hpp"
#include "letters_plan.hpp"
#include "print_plan.hpp"
#include "bookcourt_plan.hpp"
#include "care_plan.hpp"
#include "welfare_plan.hpp"
#include "housing_plan.hpp"
#include "quarter_plan.hpp"
#include "riverbed.hpp"
#include "cut_plan.hpp"
#include "angling.hpp"
#include "errand_plan.hpp"
#include "backwater.hpp"
#include "ignis.hpp"
#include "azurite.hpp"
#include "chronos.hpp"
#include "meridian.hpp"
#include "flora.hpp"
#include "carving.hpp"
#include "signs.hpp"
#include "book_plan.hpp"
#include "owners.hpp"
inline V heroFlag;
inline V moored[2],quayLamp[2],bowLine[2],cafePane,cafeFace,treeTop,treeBase;
inline V infirmaryLamp; // centre of the single duty room lancet in the existing west facade
inline bake::Site honeyShop{};
inline float treeDistance=1e8f;
static_assert(int(SignBase)==FirstBlade&&int(Trades)==BladeCount);
inline std::vector<Contact> streetContacts,quarterWalks;
struct Block:Mesh {
    std::vector<housing::Recipe> dwellings;
    // Group triangles by placement function, not by the grass material used on the terrain.
    enum Group{Sprays,Climbers,StreetTrees,Orchards,GroupCount};
    size_t amounts[GroupCount]{},instances[GroupCount]{},lastPlain=0;
    uint64_t fixedHash=14695981039346656037ULL;
    int nesting=0;
    void hashPlain(){
        for(;lastPlain<tris.size();++lastPlain){
            auto raw=reinterpret_cast<const unsigned char*>(&tris[lastPlain]);
            for(size_t j=0;j<sizeof(Tri);j++)fixedHash=(fixedHash^raw[j])*1099511628211ULL;
        }
    }
    struct Scope{
        Block& b;Group group;size_t first;
        Scope(Block& b,Group g):b(b),group(g),first(b.triangleCount()){
            if(!b.nesting++)b.hashPlain();
        }
        ~Scope(){
            if(--b.nesting==0){
                b.lastPlain=b.tris.size();
                b.amounts[group]+=b.triangleCount()-first;
                if(b.triangleCount()>first)++b.instances[group];
            }
        }
    };
    void budget(){
        printf("CANVAS %d standards %d pennants %d awnings, %zu vertices %zu faces, %zu GPU bytes incl motion buffers, %zu ink bytes incl mips\n",
            banners,bunting,roofs,threads.size(),seams.size(),
            threads.size()*(sizeof(Thread)+sizeof(V)*2)+seams.size()*sizeof(Stitch)+sizeof(winds),inks.size()*sizeof(unsigned short));
        printf("MARKET %d shopfronts, %d named studios\n",frontCount,int(Trades));
        size_t counts[MaxForms]{},expanded=0,masters=0,atlasBytes=0;
        for(const Tri &t:tris)if(t.mat.mode>=Panel)++counts[t.mat.mode-Panel];
        for(int j=0;j<formCount;j++){
            const Form &form=forms[j];
            masters+=form.tris.size();expanded+=counts[j]*form.tris.size();
            atlasBytes+=4*(form.samples.size()+form.index.size());
            printf("USE %s: %zu copies of %zu triangles\n",form.name.c_str(),counts[j],form.tris.size());
        }
        printf("DETAIL %zu instances, %zu unique tris, %zu expanded tris, %zu map bytes\n",placements,masters,expanded,atlasBytes);
        size_t sum=0;
        const char* labels[]={"beds","vines","street","otherTrees"};
        for(int j=0;j<GroupCount;j++){
            printf("PLANTS %s %zu batches %zu tris\n",labels[j],instances[j],amounts[j]);sum+=amounts[j];
        }
        printf("PLANTS all %zu tris; REST %zu tris hash %016llx\n",sum,triangleCount()-sum,(unsigned long long)fixedHash);
        printf("Mesh %zu bytes; acceleration %zu bytes; lights %zu bytes; atlas %zu bytes\n",tris.size()*sizeof(Tri),tree.size()*sizeof(Node),lamps.size()*sizeof(Lamp),atlas.size()*sizeof(unsigned));
    }
    uint32_t seed=120814;
    float R(float a=0,float b=1){return a+(b-a)*rnd(seed);}
    int pick(int n){return std::min(int(R()*n),n-1);}
    V random(){return {R(-1,1),R(-1,1),R(-1,1)};}
    // Advance the old layout stream exactly, so changing foliage cannot move a single house.
    void advance(int n){
        uint32_t a=1664525u,b=1013904223u;
        for(;n;n>>=1){
            if(n&1)seed=seed*a+b;
            b*=(1u+a);a*=a;
        }
    }
    void oldSpray(int amount,int flourish){
        advance(amount*11+(flourish?7*((amount+flourish-1)/flourish):0));
    }
    void leaves(V p,V extent,int amount,int flourish=0){
        Scope batch(*this,Sprays);
        int base=pick(7);
        oldSpray(amount,flourish);
        if(!amount)return;
        uint32_t s=scramble(seed);
        int tile=flourish?(base==6?8:8+base):14;
        float x=extent.x,z=extent.z,y=extent.y+.095f;
        int nx=std::max(1,int(ceilf(x/.55f))),nz=std::max(1,int(ceilf(z/.54f)));
        for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){
            V a=p+side(((2*i+1.f)/nx-1)*x)+along(((2*j+1.f)/nz-1)*z);
            float r=.17f+rnd(s)*.7f;
            for(int k=0;k<4;k++){
                float angle=r+pi*k*.25f;
                V u=disk(angle)*V(x/nx+.073f,0,z/nz+.064f);
                V v=disk(angle+pi*.5f)*V(x/nx,0,z/nz);
                // Crossed sprays lean away from the centre. An inclined top closes the view from above.
                V center=a+v*(k%2?.29f:-.24f)+up(.02f+rnd(s)*.061f);
                spray(center,u*1.22f,up(y*(.92f+.24f*rnd(s)))+v*(k%2?-.47f:.48f),k==2?14:tile,V(.86f+.14f*rnd(s)));
            }
            spray(a+up(y*.29f),side((x/nx+.017f)*.99f)+up(.43f*y),along((z/nz+.02f)*1.05f)+up(.37f*y),tile);
            float spread=amount==134?2.73f:2.37f;
            bed(5,a,V((x/nx+.041f)*spread,y*2.32f,(z/nz+.042f)*spread),
                r*7.97f,tile,s);
        }
    }
    void vines(V a,float span,int strands){
        Scope batch(*this,Climbers);
        for(int i=0;i<strands;i++){
            V root=a+V(R(-.22f,.22f),0,R(-.18f,.18f));
            float t=R(.3f,1.3f)*span;
            for(float y=0;y<t;y+=.17f){advance(1);oldSpray(9,i%2?6:0);}
            int n=std::max(1,int(ceilf(t/1.27f)));
            uint32_t s=scramble(seed);
            for(int j=0;j<n;j++){
                float half=t/(2*n),stretch=1.f-.38f*j/n;
                V center=root-up(half*(2*j+1)-.06f);
                float angle=rnd(s)*pi;
                for(int k=0;k<2;k++)
                    spray(center,disk(angle+pi*k*.5f)*(.245f*stretch),up(half*1.19f+.047f),i%2?7:6,V(.79f+.21f*rnd(s)));
            }
        }
    }
    void crown(V p,V e,uint32_t &s,int layers,V hue){
        float phase=rnd(s)*pi;
        for(int j=0;j<layers;j++){
            float t=phase+pi*j/layers;
            V u=disk(t)*e,v=disk(t+pi*.5f)*e;
            float tilt=(j%2?1.f:-1.f)*(.27f+.51f*rnd(s));
            V a=p+v*((rnd(s)-.5f)*.72f)+up((rnd(s)-.55f)*e.y*.51f);
            spray(a,u*1.19f+up(e.y*.11f*(rnd(s)-.5f)),up(e.y*1.06f)+v*tilt,int(4*rnd(s)),hue*(.88f+.12f*rnd(s)));
        }
        // Oblique patches keep the crown dense from balconies and aerial cameras.
        for(int k:{1,-1}){
            float a=phase+k*.86f;
            spray(p+up(e.y*.32f*k),disk(a)*e*1.01f,disk(a+pi*.5f)*e+up(e.y*.3f*k),int(4*rnd(s)),hue);
        }
    }
    // Species are fixed by the site. Keep the original tree layout stream.
    int treeKind(V p,bool narrow)const{
        if(fabsf(p.z-bank(p.x,p.z>=bank(p.x,0)?1.f:-1.f))<13.f)return Willow;
        if(narrow||p.z>158.f)return Oak;
        if(p.z>=76&&p.z<150&&fabsf(p.x)<22)return Linden;
        if(p.z>27&&p.z<44)return p.x>0?Maple:Willow;
        if(p.z>=44&&p.z<76&&p.x<-18)return Oak;
        if(p.z>=44&&p.z<76)return Maple;
        return (int(floorf((p.x+540.f)*.033f))&1)?Oak:Linden;
    }
    void bough(V centre,V radius,V tint,float heading,int species){
        V span=radius*2.19f;
        // A drooping spray extends further down than a spreading bough.
        if(species==Willow)span.y*=1.14f;
        Tri frame{centre,disk(heading),span,
            Paint(V(1/span.x,1/span.y,1/span.z),Panel+MaxForms+FlowerForms+species)};
        float diameter=fmaxf(span.x,span.y*.63f);
        plants.push_back({frame,tint,diameter,int(tris.size())-6,6,int(rigs.size())});
    }
    // The exported model keeps its one-piece rods. Only the moving street
    // needs the inner rings. No internal caps or extra random numbers.
    bool staticExport=false;
    void limb(V start,V tip){
        V axis=unit(tip-start),x=tangent(axis),z=cross(axis,x);
        auto ring=[&](int j,int k){
            float s=j/float(LimbSteps),t=tau*(k%5)/5;
            return mix(start,tip,s)+(x*cosf(t)+z*sinf(t))*(.11f-.075f*s);
        };
        for(int j=0;j<LimbSteps;j++){
            size_t first=tris.size();
            for(int k=0;k<5;k++){
                V a=ring(j,k),b=ring(j,k+1),c=ring(j+1,k+1),d=ring(j+1,k);
                quad(a,b,c,d,oak);
                if(!j)triangle(start,b,a,oak);
                if(j+1==LimbSteps)triangle(tip,d,c,oak);
            }
            animateFrom(first,{Limb,mix(start,tip,j/float(LimbSteps)),axis,0,1});
        }
    }
    void treeAt(V p,float h,bool spire=false){
        if(nearest(p)<2.8f)return;
        Scope batch(*this,StreetTrees);
        size_t base=tris.size();
        rod(p,p+up(h*.82f),h*.036f,oak,8,.07f);
        if(!previousTown)trunks.push_back({base,tris.size(),0});
        V fork=p+up(h*.33f);
        int species=treeKind(p,spire);
        for(int i=0;i<9;i++){
            float level=R(.45f,.9f);
            V a=p+up(h*level)+disk(i*2.4f)*(h*(spire?.057f:.185f));
            if(previousTown||staticExport)rod(fork,a,.11f,oak,5,.035f);
            else limb(fork,a);
            size_t crownStart=tris.size();
            float size=h*R(.142f,.245f)*(spire?.35f:1.f);
            V e(size,h*(spire?.19f:.163f),size);
            V tint=pick(2)?V(.91f,.98f,.84f):V(.99f,.95f,.77f);
            uint32_t s=scramble(seed);
            advance(22*11);
            crown(a,e,s,4,tint);
            if(!previousTown&&!staticExport){
                bough(a,e,tint,i*2.4f+rnd(s)*.98f,species);
                Rig b{Branches,a,unit(V(.57f,0,-.81f)),breeze(p),spire?.55f:1.f};
                b.start=fork;b.tree=int(trunks.size())-1;
                constexpr float give[]={1.f,.95f,.73f,1.29f};
                b.compliance=give[species]*(.63f+.85f*len(a-fork)/h);
                b.lag=.11f+.16f*len(a-fork)/h+.035f*sinf(i*1.75f);
                animateFrom(crownStart,b);
            }
        }
        float close=len(flat(p-V(-38,0,17)));
        if(close<treeDistance){treeDistance=close;treeBase=p;treeTop=p+up(h*.79f);}
    }
    void lantern(V p,float h=3.4f,bool cast=true){
        rod(p,p+up(.27f),.215f,iron,8,.19f);rod(p+up(.25f),p+up(.7f),.13f,iron,8,.086f);
        rod(p+up(.66f),p+up(h),.073f,iron,8,.044f);
        for(float y:{.32f,.69f,h-.46f,h-.37f})rod(p+up(y),p+up(y+.05f),.103f,gold,10);
        V q=p+up(h);rod(q-up(.35f),q-up(.22f),.08f,iron,6,.194f);
        rod(q-up(.22f),q+up(.25f),.151f,lampGlass,6,.245f);
        for(int j=0;j<6;j++){V d=disk(tau*j/6);rod(q+d*.171f-up(.225f),q+d*.26f+up(.26f),.014f,iron,5);}
        rod(q+up(.24f),q+up(.295f),.296f,iron,6);
        rod(q+up(.292f),q+up(.52f),.292f,iron,6,.052f);globe(q+up(.57f),V(.064f,.12f,.064f),gold);
        if(cast&&!previousTown&&h>2.37f)for(int j=0;j<6;j++){
            V n=disk(tau*(j+.5f)/6);
            place(LanternFrame,q-up(.014f)+n*.218f,n,V(.234f,.496f,.038f));
        }
        if(cast)lamps.push_back({q,.92f});
    }
    void emblem(V p,V x,V n,float r){
        for(int j=0;j<16;j++){
            auto at=[&](int i,float radius){return p+(x*cosf(i*pi/8)+up(sinf(i*pi/8)))*r*radius;};
            triangle(p+n*.025f,at(j,j%2?.28f:1),at(j+1,j%2?1:.28f),gold);
            beam(at(j,.74f),at(j+1,.74f),.033f,.013f,gold,n);
        }
    }
    #include "cloth.hpp"
    void flag(V p,V out,float length,Paint cloth,float arm=.77f){
        V f=rightOf(out),q=p+out*arm;
        beam(p,q+out*.72f,.065f,.07f,iron,f);globe(q+out*.72f,V(.083f),gold);
        standard(q-up(.024f),out,f,.98f,length,.32f,cloth,false);
    }
    unsigned paneColour(){return pick(3)?(pick(2)?0xfb9843:0xac5629):0x33415e;}
    void window(V p,V f,float width,float h,bool fancy,bool rich,bool drape=false){
        V x=rightOf(f);auto panel=[&](float a,float b,float c,float w,float ht,float d,Paint m){
            box(p+x*a+up(b)+f*c,x*(w/2),up(ht/2),f*(d/2),m);
        };
        panel(0,0,.039f,width+.19f,h+.19f,.16f,dark);
        unsigned pane=paneColour();
        panel(0,0,.128f,width,h,.031f,Paint(pane,Glass));
        if(legacyScene){
            panel(0,0,.156f,.063f,h,.05f,oak);
            panel(0,.12f*h,.156f,width,.058f,.052f,oak);
            if(!rich)return;
            for(int j:{-1,1}){
                panel(width*j*.25f,0,.158f,.025f,h,.027f,oak);
                panel(0,j*h*.304f,.155f,width,.03f,.03f,oak);
            }
        }else{
            place(rich?Fanlight:Mullion,p+f*.17f,f,V(width,h,.056f));
            if(drape)curtains(p,f,width,h);
            if(!rich)return;
            if(!fancy&&h>1.6f&&width<1.5f&&p.y>8){
                float base=-h*.5f;
                panel(0,base-.058f,.268f,width+.29f,.126f,.453f,trim);
                place(Grille,p+up(base+.246f)+f*.454f,f,V(width+.20f,.52f,.047f));
                panel(0,base+.504f,.453f,width+.27f,.049f,.071f,iron);
                for(int sign:{-1,1})panel(sign*(width+.16f)*.5f,base+.504f,.288f,.038f,.039f,.31f,iron);
            }
        }
        panel(0,h*.5f+.13f,.12f,width+.37f,.115f,.36f,oak);
        panel(0,-h*.5f-.144f,.14f,width+.44f,.14f,.465f,trim);
        if(fancy){
            panel(0,-h*.5f-.02f,.37f,width+.16f,.24f,.36f,plank);
            Scope batch(*this,Sprays);
            uint32_t s=scramble(seed);
            advance(42*(2+4*11+2*7));
            for(int k=0;k<3;k++){
                V a=p-up(h*.5f-.17f)+x*((k-1)*width*.307f)+f*.46f;
                int tint=8+int(rnd(s)*6);
                spray(a,x*(width*.246f),up(.235f)+f*.102f,tint);
                spray(a+up(.07f),x*(width*.21f),f*.245f+up(.046f),k==1?15:tint);
                bed(2,a,V(width*.536f,.543f,.427f),atan2f(x.z,x.x),tint,s);
            }
        }
    }
    void shade(V p,V f,float w,Paint color){
        V x=rightOf(f);
        ++roofs;
        for(int j=0;j<12;j++){
            Paint m=j%2?color:Paint(0xf7dfb0,Fabric);
            canvasStrip(p,x,f*1.94f-up(.72f),f,w*(j/12.f-.5f),w*((j+1)/12.f-.5f),m,2,0,.18f,.12f,2,true,w);
        }
        for(int i:{-1,1})rod(p+x*(w*.49f*i)-up(1.55f),p+x*(w*.49f*i)+f*1.94f-up(.72f),.031f,iron);
    }
    void bakeryGoods(V p,V f){
        V x=rightOf(f);
        box(p+up(.445f),x*1.68f,up(.44f),f*.415f,plank);
        for(int j=0;j<7;j++)box(p+up(.09f+j*.121f),x*1.72f,up(.053f),f*.448f,oak);
        box(p+up(.91f),x*1.8f,up(.07f),f*.49f,plank);
        for(int j=0;j<4;j++){
            V a=p+up(1.015f)+x*(j*.85f-1.28f);
            box(a,x*.391f,up(.089f),f*.4f,Paint(0xb2763a,Wood));
            for(int i=-1;i<=1;i++)for(int k=-1;k<=1;k++){
                V o=a+x*(i*.24f)+f*(k*.23f)+up(R(.124f,.19f));
                const int id=9*j+3*(i+1)+k+1;
                honeyShop.buns[id]=bake::point(o);
                size_t start=tris.size();
                globe(o,V(.129f,.096f,.119f),Paint(pick(2)?0xd68938:0xe9ab53),8,5);
                goods.push_back({start,tris.size(),id});
                start=tris.size();
                for(float dx:{-.04f,.01f,.06f})beam(o+x*dx+up(.077f)-f*.044f,o+x*(dx-.05f)+up(.088f)+f*.05f,.017f,.014f,cream,up());
                goods.push_back({start,tris.size(),bake::oldCuts});
            }
        }
        if(!previousTown)return;
        V q=p+up(2.76f)-x*3.73f+f*1.14f;
        rod(q-f*2.62f+up(.75f),q+f*.34f+up(.75f),.047f,iron);
        for(float t:{-.27f,.27f})rod(q+f*t+up(.24f),q+f*t+up(.76f),.018f,gold);
        rod(q-x*.088f,q+x*.088f,.59f,oak,24);
        for(int i:{-1,1}){
            rod(q+x*(.089f*i),q+x*(.11f*i),.54f,gold,24);
            rod(q+x*(.11f*i),q+x*(.125f*i),.496f,indigo,24);
            V mid=q+x*(.134f*i);globe(mid,V(.068f,.163f,.347f),Paint(0xf0b955),16,9);
            for(float j:{-.125f,0.f,.125f})beam(mid+x*(.075f*i)+f*j-up(.057f),mid+x*(.077f*i)+f*(j-.056f)+up(.071f),.034f,.049f,cream,x);
        }
    }

    #include "bookshop.hpp"
    #include "shopfront.hpp"
    // Origin is the shop threshold. Local f points out toward the street.
    void house(V p,V f,float w,int floors,bool detail,int shop=0,int tenant=-1,int wharf=-1,const V* priorFront=nullptr){
        if(wharf<0&&shop!=2&&nearest(p-f*4.6f)<8.7f)return;
        if(tenant>=0){
            heroFront[tenant]={p,f,w};
            printf("SHOP %d %s %.2f %.2f %.2f\n",tenant,livery[tenant].name,p.x,p.y,p.z);
        }
        size_t facadeBegin=tris.size();
        bool merchant=!previousTown&&(shop!=0||tenant>=0);
        V x=rightOf(f);float story=3.32f,h=floors*story+.27f,depth=w*R(.91f,1.28f);
        // Pigment belongs to a whole address. Keep the layout RNG sequence.
        const unsigned plaster[]={0xe8bc72,0x98c5c3,0xe59772,0xf7e6c6,0xb6cda1,0xd5a3a5};
        const unsigned tile[]={0x9c4936,0x95413a,0xbe6641,0x65464a,0x48566d,0x984634};
        Paint cladding(plaster[pick(6)],Wall),roof(tile[pick(6)],Shingle);
        Paint timber=pick(2)?dark:oak;
        if(tenant>=0){
            constexpr unsigned street[]={0xe99561,0x6eb4ad,0xba7664,0xe9c67d,0x8ca7c3,0xe7b44f,0x91b69a,0xdf9d9b,0x9aacc2};
            cladding=Paint(street[tenant%9],Wall);
        }
        if(shop==2)cladding=Paint(0xf4c676,Wall),roof=Paint(0xab4931,Shingle);
        if(wharf>=0){
            constexpr unsigned faces[]={0xb85c46,0xf8c35e,0x62a8a0,0xe98666,0xe6dabe,0x7897ac,0xe4aa57,0xbc7766,0x80aa9d};
            constexpr unsigned tiles[]={0x444c65,0x99412b,0x514654,0x414962,0xb35f3e,0x8d3729,0x40516a,0x834034,0x634c4d};
            cladding=Paint(faces[wharf],Wall);roof=Paint(tiles[wharf],Shingle);
            depth=7.1f;timber=Paint(wharf%3==2?0x39414b:0x563936,Wood);
        }
        auto pos=[&](float a,float b,float c){return p+x*a+up(b)+f*c;};
        auto wall=[&](float a,float b,float c,float W,float H,float D,Paint m){
            box(pos(a,b,c),x*(W/2),up(H/2),f*(D/2),m);};
        float pitch=w*R(.49f,.78f);
        int bays=w>7.7f?4:3;
        if(!previousTown&&!detail&&tenant<0&&wharf<0&&shop!=2&&azurite::reserved(p,f,w,depth)){
            // Consume the same chimney, front windows and awning choices
            // as an ordinary low-detail plot. Rear windows restore the seed.
            advance(2);
            for(int i=0;i<bays*floors-1;i++)paneColour();
            if(shop)advance(1);
            return;
        }
        if(wharf==0||wharf==4)pitch*=.82f;
        bool bookStore=tenant==Bindery&&bookshop::enabled();
        if(bookStore){
            wall(0,bookshop::rise-1.28f,-depth*.5f,w,2.50f,depth,stone);
            wall(0,1.52f,-(depth+bookshop::rear)*.5f,w,3.2f,depth-bookshop::rear,stone);
        }else{
            wall(0,.175f,-depth*.5f,w,4.2f,depth,stone);
            wall(0,2.6f,-depth*.5f,w,1.1f,depth,wharf<0?stone:cladding);
        }
        if(wharf>=0)wall(0,1.59f,.009f,w,2.915f,.027f,cladding);
        wall(0,(3.1f+h)/2,-depth*.5f+.11f,w,h-3.1f,depth+.22f,cladding);
        for(float c:{.215f,-depth})triangle(pos(-w*.5f,h,c),pos(w*.5f,h,c),pos(0,h+pitch,c),cladding);
        for(int j:{-1,1}){
            float u=j*(w*.5f+.325f);
            quad(pos(u,h-.29f,.73f),pos(0,h+pitch+.06f,.73f),pos(0,h+pitch+.06f,-depth-.48f),pos(u,h-.29f,-depth-.48f),roof);
            beam(pos(u,h-.29f,.73f),pos(0,h+pitch+.06f,.73f),.215f,.17f,timber,f);
            beam(pos(u,h-.29f,.73f),pos(u,h-.29f,-depth-.48f),.23f,.21f,timber,x);
            wall(j*(w*.5f-.114f),h/2,.164f,.216f,h,.29f,timber);
            if(detail){
                for(int k=1;k<=3;k++){
                    float a=k*w*.11f*j;
                    wall(a,h+pitch*(1-k*.22f)*.5f,.282f,.125f,pitch*(1-k*.22f),.135f,timber);
                }
                beam(pos(j*w*.35f,h+.13f,.326f),pos(0,h+pitch*.714f,.326f),.145f,.14f,timber,f);
            }
        }
        wall(0,h+pitch,-depth/2,.235f,.2f,depth+1.65f,roof*.74f);
        float chimneyX=.24f*w*(pick(2)?1:-1),chimneyZ=-depth*R(.24f,.79f);
        wall(chimneyX,h+pitch*.53f,chimneyZ,.82f,pitch*.9f,.73f,Paint(0xa2694e,Brick));
        wall(chimneyX,h+pitch,chimneyZ,1.04f,.225f,.94f,trim);
        if(shop==2){
            honeyShop.front=bake::point(f);
            honeyShop.flue=bake::point(pos(chimneyX,h+pitch+.1125f,chimneyZ));
        }
        wall(0,h,.281f,w+.38f,.246f,.376f,timber);
        wall(0,h+pitch*.45f,.276f,.206f,pitch*.92f,.131f,timber);
        if(detail){
            for(int e:{-1,1}){
                for(int j=1;j<floors;j++)beam(pos(w*.49f*e,j*story+.16f,-depth*.9f),pos(w*.49f*e,(j+1)*story,-depth*.67f),.167f,.27f,timber,x);
                wall(w*.42f*e,1.71f,.107f,.216f,3.42f,.282f,timber);
                wall(w*.46f*e,1.8f,.198f,.173f,3.6f,.25f,trim);
            }
            if(!bookStore)wall(.095f*w,.36f,.13f,.72f*w,.13f,.38f,timber);
            wall(0,2.812f,.173f,w,.191f,.34f,timber);
        }
        if(detail)window(pos(0,h+pitch*.324f,.332f),f,1,1.26f,false,true);
        float span=w/bays;
        for(int j=1;j<floors;j++){
            wall(0,story*j,.251f,w+.23f,.248f,.50f,timber);
            wall(0,story*j+.53f,.285f,w,.11f,.128f,timber);
            for(int i=0;i<bays;i++){
                float a=-w*.5f+(i+.5f)*span;
                if(i)wall(a-span*.5f,story*(j+.5f),.266f,.15f,story,.161f,timber);
                V sill=pos(a,story*(j+.51f),.23f);
                bool drape=!previousTown&&j==1&&(tenant>=0||(merchant&&detail)||(wharf>=0&&wharf%3!=0))&&(i==1||i==2);
                if(drape&&tenant==MilkCafe&&i==1){cafePane=sill;cafeFace=f;}
                window(sill,f,fminf(1.24f,span*.59f),1.68f,detail&&R()<.44f,detail,drape);
                if(detail)beam(pos(a-span*.43f,story*j+.1f,.29f),pos(a+span*.43f,story*j+.53f,.29f),.105f,.126f,timber,f);
            }
            if(detail)for(int k:{-1,1}){
                V n=x*float(k);wall(k*w/2,story*j,-depth*.5f,.198f,.18f,depth,timber);
                for(int b=0;b<3;b++)window(pos(k*w/2,story*(j+.5f),-depth*(b+.5f)/3),n,1.08f,1.63f,false,false);
            }
        }
        float door=-.328f*w;
        if(tenant>=0)streetContacts.push_back({pos(door,0,.34f),.96f,.415f,Doorstep,f});
        wall(door,.062f,.34f,1.92f,.15f,.83f,trim);
        if(bookStore){
            // Keep the same window colour draws for subsequent houses.
            for(int i=1;i<bays;i++)paneColour();
        }else{
            wall(door,1.32f,.072f,1.67f,2.7f,.21f,dark);
            wall(door,1.27f,.201f,1.38f,2.52f,.128f,plank);
            if(detail){
                for(int k=-2;k<3;k++)wall(door+k*.246f,1.24f,.277f,.026f,2.44f,.04f,oak);
                for(float h:{.28f,2.12f})wall(door,h,.313f,1.4f,.089f,.048f,iron);
                globe(pos(door+.525f,1.13f,.372f),V(.088f),gold);
            }
            for(int i=1;i<bays;i++)window(pos(-w*.5f+(i+.5f)*span,1.58f,.029f),f,span*.83f,1.99f,false,detail);
        }
        if(shop){
            Paint c(shop==2?0xb83f31:pick(2)?0x2a5776:0x288177,Fabric);
            if(previousTown)shade(pos(w*.128f,3.32f,.41f),f,w*.73f,c);
            if(shop==2){
                bakeryGoods(pos(w*.135f,0,1.48f),f);
                uint32_t keep=seed;
                for(float dx:{-1.86f,4.45f}){
                    pot(pos(dx,.035f,1),1.53f);
                    wall(dx,1.6f,.82f,.135f,3.14f,.16f,oak);
                    rod(pos(dx,2.96f,.43f),pos(dx,2.96f,1.42f),.045f,iron);
                    V a=pos(dx,2.56f,1.31f);
                    rod(a-up(.204f),a+up(.19f),.162f,lampGlass,6,.212f);
                    rod(a+up(.19f),a+up(.443f),.261f,iron,6,.033f);
                    rod(a-up(.28f),a-up(.192f),.062f,iron,6,.18f);
                    for(int i=0;i<6;i++)rod(a-up(.207f)+disk(tau*i/6)*.159f,a+up(.192f)+disk(tau*i/6)*.21f,.013f,iron,4);
                    lamps.push_back({a,1.62f});
                }
                for(int k=0;k<3;k++){
                    wall(1.19f,.75f+k*.52f,.368f,5.29f,.073f,.65f,plank);
                    for(int i=0;i<21;i++){
                        V a=pos(-1.25f+i*.246f,.873f+k*.52f,.521f);
                        size_t start=tris.size();
                        if(k!=1)globe(a,V(.138f,.091f,.094f),Paint(pick(2)?0xea9c4b:0xb85c26),7,5);
                        else{
                            rod(a-up(.076f),a+up(.14f),.092f,Paint(0xb76419,Metal),9,.08f);
                            rod(a+up(.14f),a+up(.195f),.093f,cream,8);
                            rod(a,a+up(.067f),.094f,cream,8);
                        }
                        goods.push_back({start,tris.size(),bake::lower+21*k+i});
                    }
                }
                for(int i=0;i<10;i++){
                    size_t start=tris.size();
                    globe(pos(3.31f+R(-.21f,.2f),1.112f,R(1.24f,1.52f)),V(.067f,.48f,.069f),Paint(0xf0a144),7,6);
                    goods.push_back({start,tris.size(),bake::sticks+i});
                }
                barrel(pos(3.33f,.035f,1.45f));seed=keep;
            }
            else if(detail&&!previousTown)advance(150); // 50 samples of the old fruit stand
            else if(detail){
                for(int row=0;row<6;row++)wall(w*.139f,.076f+row*.15f,1.1f,w*.602f,.131f,.962f,row%2?oak:plank);
                for(int i=0;i<6;i++)wall(w*(-.15f+i*.116f),.49f,1.606f,.065f,.97f,.09f,oak);
                wall(w*.139f,.45f,1.1f,w*.58f,.9f,.86f,plank);
                for(int i=0;i<50;i++)globe(pos(R(-.13f,.41f)*w,1.018f,R(.78f,1.4f)),V(.128f),Paint(pick(2)?0xe8a537:0xc84936),5,3);
            }
        }
        uint32_t keep=seed;
        for(int t=1;t<=floors;t++)wall(0,t*story,-depth-.047f,w+.18f,.181f,.25f,timber);
        for(int i=-1;i<=1;i++){
            wall(i*.462f*w,h*.5f,-depth-.05f,.18f,h,.21f,timber);
            for(int j=1;j<floors;j++)window(pos(i*.31f*w,story*(j+.51f),-depth),-f,1.23f,1.67f,false,false);
            if(i)beam(pos(i*w*.49f,h,-depth-.077f),pos(0,h+pitch,-depth-.074f),.195f,.19f,timber,f);
        }
        window(pos(0,h+pitch*.32f,-depth-.08f),-f,.97f,1.22f,false,false);
        for(int j:{-1,1}){
            wall(j*w*.5f,h*.5f,-depth*.93f,.195f,h,.22f,timber);
            if(detail)window(pos(w*.5f*j,1.61f,-depth*.424f),x*float(j),1.53f,1.83f,false,true);
        }
        seed=keep;
        if(detail&&R()<.69f)vines(pos(.405f*w,h-.24f,.46f),h*.39f,4);
        if(detail&&R()<.40f&&!merchant&&wharf<0)flag(pos(-w*.42f,5.48f,.34f),f,1.97f,indigo);
        if(merchant){
            uint32_t keepLayout=seed;
            shopfront({p,f,w},h,pitch,depth,tenant,detail,priorFront?*priorFront:p);
            seed=keepLayout;
        }
        int trade=merchant?addresses.back().id:-1;
        int lot=keepAddress(p,f,w,h,depth,trade,tenant,wharf);
        properties[lot].quay=static_cast<signed char>(wharf);
        properties[lot].pitchMM=static_cast<unsigned short>(pitch*1000.f+.5f);
        if(merchant)properties[lot].leaders=tenant>=0?2:(detail?1:0);
        assignLot(facadeBegin,lot);
    }
    #include "canal_houses.hpp"
    void spire(V base,float h,float r){
        for(int i=0;i<8;i++){
            V n=disk(tau*i/8),x=rightOf(n);
            V a=base+n*r;
            box(a+up(h*.58f),x*(r*.255f),up(.27f*h),n*(r*.066f),dark);
            box(a+up(h*.585f)+n*(r*.08f),x*(r*.083f),up(.253f*h),n*(r*.04f),Paint(0xc17d43,Glass));
            box(a+x*(r*.363f)+up(h*.557f),x*(r*.058f),up(h*.55f),n*(r*.14f),pale);
        }
        rod(base,base+up(h),r,stone,8);
        for(float a:{.25f,.85f,.95f,1.f})rod(base+up(h*a),base+up(h*a+r*.136f),r*1.12f,trim,8);
        rod(base+up(h),base+up(h+r*4.16f),r*1.25f,slate,8,0);
        rod(base+up(h+r*3.82f),base+up(h+r*4.91f),r*.042f,gold,6,.02f);
        globe(base+up(h+r*4.05f),V(.12f*r),gold);
    }

    void church(V base,V front,float w,float h){
        V x=rightOf(front);
        auto p=[&](float a,float b,float c){return base+x*a+up(b)+front*c;};
        auto part=[&](float a,float b,float c,float u,float v,float z,Paint mat){box(p(a,b,c),x*(u/2),up(v/2),front*(z/2),mat);};
        part(0,h*.5f,-w*.86f,w,h,w*1.72f,stone);
        float H=h+w*.63f;
        triangle(p(-w*.5f,h,0),p(w*.5f,h,0),p(0,H,0),pale);
        for(int sign:{1,-1}){
            float X=sign*w*.53f;
            quad(p(X,h,-w*1.80f),p(X,h,1),p(0,H,1),p(0,H,-w*1.80f),slate);
            beam(p(X,h,1.1f),p(0,H,1.1f),1,1,pale,front);
            spire(p(X,0,-w*.04f),h*1.37f,.135f*w);
            for(int j=1;j<=6;j++){
                float z=-w*j*.25f;
                part(X,h*.52f,z,w*.16f,h*1.12f,.96f,pale);
                rod(p(X,h,z),p(X,h+w*.263f,z),w*.081f,slate,6,.06f);
                part(X*.969f,h*.612f,z+w*.124f,.93f,h*.525f,w*.151f,dark);
                for(int i:{-1,1})part(X,h*.62f,z+w*(.124f+i*.027f),.8f,h*.495f,w*.045f,Paint(0xd9a456,Glass));
            }
            part(X,h*.91f,-w*.82f,1.55f,1.28f,w*1.71f,pale);
        }
        for(int j=-3;j<=3;j++){
            float center=j*w*.089f,ht=h*.59f-fabsf((float)j)*1.09f;
            part(center,ht/2+1,.52f,w*.081f,ht+.7f,.72f,dark);
            part(center,ht/2+1,.92f,w*.052f,ht,.18f,Paint(0xf3bf6a,Glass));
            part(center+w*.046f,h*.326f,1.08f,.27f,.61f*h,.52f,pale);
        }
        V rose=p(0,.854f*h,1.31f);
        rod(rose,rose+front*.32f,.235f*w,pale,32);
        rod(rose+front*.36f,rose+front*.46f,.212f*w,indigo,32);
        emblem(rose+front*.5f,x,front,w*.181f);
        spire(p(0,h,-w),w*.46f,w*.129f);
    }
    void pot(V p,float sz){
        streetContacts.push_back({p,.24f*sz,.24f*sz,FlowerPot,{}});
        Paint clay(0xa4533b,Brick);
        rod(p,p+up(.57f*sz),.24f*sz,clay,10,.388f*sz);
        rod(p+up(.53f*sz),p+up(.63f*sz),.422f*sz,trim,10);
        leaves(p+up(.762f*sz),V(.39f,.24f,.38f)*sz,134,3);
    }
    void planter(float x,float z,float extent){
        V p=ground(x,z);
        streetContacts.push_back({p,.62f,extent*.5f,FlowerBed,{}});
        cuboid(p+up(.19f),V(1.24f,1.17f,extent),stone);
        cuboid(p+up(.79f),V(1.37f,.18f,extent+.18f),pale);
        for(float q=-extent*.5f+.25f;q<extent*.5f;q+=.52f)
            leaves(p+up(1.048f)+along(q),V(.515f,.226f,.27f),97,3);
    }
    void barrel(V p){
        streetContacts.push_back({p,.317f,.317f,Cask,{}});
        rod(p,p+up(.54f),.317f,plank,12,.421f);
        rod(p+up(.54f),p+up(1.034f),.419f,plank,12,.316f);
        for(float y:{.079f,.406f,.67f,.95f})rod(p+up(y),p+up(y+.045f),.43f-.18f*fabsf(.52f-y),iron,12);
    }
    void dressing(){
        // Low planted edges frame the view but leave the line to the fountain open.
        for(int sign:{-1,1}){
            for(int i=0;i<4;i++){
                float z=19.7f+7.3f*i;
                float x=sign*(5.3f+i*.82f)-.83f;
                planter(x,z,5.65f);
                if(i%2==0)lantern(ground(x,z)+up(.83f),2.82f);
            }
            for(int i=0;i<6;i++){
                float z=70+i*9.5f;
                float x=(z-69)*.156f-2.5f+sign*6.25f;
                planter(x,z,5.7f);
                if(i%2==0)lantern(ground(x,z)+up(.87f),2.84f);
            }
            for(int j=0;j<7;j++){
                float t=j/7.f;
                V p=mix(S::bakery,S::bridgeS,t)+rightOf(unit(flat(S::bridgeS-S::bakery)))*(sign*4.82f);
                if(!previousTown&&j<5){
                    V d=unit(flat(S::bridgeS-S::bakery));
                    p=S::bakery+d*(j*10.4f-5.05f)+rightOf(d)*(sign*5.74f);
                }
                pot(ground(p.x,p.z),R(.91f,1.32f));
                if(j%3==1){
                    if(!previousTown&&j<5){
                        V b=p-rightOf(unit(flat(S::bridgeS-S::bakery)))*(sign*1.04f);
                        barrel(ground(b.x,b.z));
                    }else barrel(ground(p.x-.62f,p.z-.87f));
                }
            }
            for(int i=0;i<16;i++){
                float x=R(5.3f,47)*sign;
                for(int t:{-1,1}){float z=bank(x,t*1.f)+t*R(1.2f,2.08f);pot(ground(x,z),R(.8f,1.43f));}
            }
        }
        for(int i:{1,3,4,5,6}){
            float t=tau*i/8;
            V p=S::basin+disk(t)*13.2f;
            lantern(ground(p.x,p.z),3.85f);
            flag(ground(p.x,p.z)+up(3.33f),rightOf(disk(t)),1.74f,i%2?indigo:Paint(0x893d42,Fabric));
        }
        for(int i=0;i<12;i++){
            float x=R(-34,-5),z=R(37,78);
            V d=ground(x,z)-S::basin;
            if(len(d)>14&&len(d)<18)treeAt(ground(x,z),R(6,9));
        }
        for(int s:{-1,1}){
            float x=s<0?-19.45f:27.6f;
            for(int j=0;j<15;j++){
                float u=x+j*.29f,z=bank(u,-1)+1.12f;
                cuboid({u,.78f,z},{.277f,.18f,2.41f},plank);
                if(j%7==0)rod({u,-.58f,z+1.01f},{u,1.48f,z+1.01f},.154f,oak,8);
            }
            barrel({x+.52f,.87f,bank(x,-1)+.75f});barrel({x+1.25f,.87f,bank(x,-1)+.69f});
        }
        for(int i=0;i<15;i++){
            float x=R(-62,66);if(fabsf(x)<6)continue;
            int t=pick(2)?1:-1;
            vines(V(x,5.14f,bank(x,float(t))-.24f*t),R(1.46f,4.01f),6);
        }
        // Three strings of fabric pennants, with a different rhythm on each crossing.
        for(int i=0;i<3;i++){
            V a=mix(S::bakery,S::bridgeS,.128f+i*.239f)+up(5.54f);
            V x=rightOf(unit(flat(S::bridgeS-S::bakery)));
            auto cord=[&](float t){return a+x*t-up(.89f-t*t*.0138f);};
            for(int j=0;j<22;j++){
                float t=-7.7f+.7f*j;
                rod(cord(t),cord(t+.7f),.018f,iron,4);
                Paint colors[]={indigo,cream,Paint(0x993645,Fabric),Paint(0xe4a14b,Fabric)};
                festival(cord(t+.05f),cord(t+.55f),cord(t+.37f)-up(R(.47f,.69f))+along(.08f),colors[(i+j)%4]);
            }
        }
    }

    void landscape(){
        for(int i=-72;i<72;i++){
            float x=i*2.75f,X=x+2.75f;
            auto sidewall=[&](float t,float s,float d){return V(t,d,bank(t,s));};
            for(float s:{-1.f,1.f}){
                V a=sidewall(x,s,-1),b=sidewall(X,s,-1);
                V edgeA=a+up(6),edgeB=b+up(6),out=unit(edgeB-edgeA);
                if(fabsf((x+X)*.5f)>5&&(previousTown||i!=-44)){
                    beam(edgeA,edgeB,.21f,.57f,trim,along());
                    rod(edgeA,edgeA+up(.88f),.092f,iron,6);
                    for(float v:{.28f,.82f})rod(edgeA+up(v),edgeB+up(v),.039f,iron,5);
                    for(int j=1;j<8;j++)rod(edgeA+out*(.344f*j),edgeA+out*(.344f*j)+up(.83f),.021f,iron,4);
                    if(abs(i)%4==0){
                        cuboid(edgeA+up(.53f),{.57f,1.14f,.59f},stone);
                        cuboid(edgeA+up(1.102f),{.7f,.114f,.72f},pale);
                        if(abs(i)<22)vines(edgeA-along(s*.226f),2,4);
                    }
                }
            }
        }
        for(int s:{-1,1}){
            for(int j=-13;j<=13;j++){
                float x=11.2f*j;
                if(abs(j)<2)continue;
                float z=bank(x,(float)s)+s*R(10,14);
                V p=ground(x,z);V n=unit(V(x-S::clock.x,0,z-S::clock.z))*float(s);
                auto start=triangleCount();
                house(p,n,R(8.54f,10.62f),pick(2)+2,abs(j)<6,pick(4)==1);
                if(!previousTown&&s==-1&&j==-12&&triangleCount()>start){
                    // A roof lantern, on an existing house behind the bend.
                    V center=p-n*4.f+up(6.1f);
                    spire(center,13.2f,2.42f);
                    for(int i:{-1,1})spire(center+rightOf(n)*(i*2.98f),10.f,.92f);
                }
                if(j%3==0)treeAt(ground(x-4.6f,z-s*4),R(6,10));
                if(j%2){
                    float u=(s<0&&j<=-3&&j>=-9)?x-3.8f:x;
                    float t=bank(u,float(s))+s*(u==x?1.8f:6.1f);
                    lantern(ground(u,t),3.32f,abs(j)<5);
                }
            }
        }
        for(int s:{-1,1}){
            V dir=unit(flat(S::bridgeS-S::bakery)),f=rightOf(dir)*float(s);
            for(int i=-1;i<=3;i++){
                V a=S::bakery+dir*(10.4f*i)-f*7.34f;
                const int west[]={Bakery,MilkCafe,Flowers,Orrery};
                const int east[]={Kitchen,Bindery,Remedies,-1};
                int trade=i<0?-1:(s<0?west[i]:east[i]);
                house(ground(a.x,a.z),f,9.94f,2+pick(2),true,(s==-1&&i==0)?2:(i%2==0?1:0),trade);
            }
        }
        for(int i=0;i<7;i++){
            V q=S::shop+unit(flat(S::bakery-S::shop))*(i*11.f);
            for(int s:{1,-1}){
                V f=rightOf(unit(flat(S::bakery-S::shop)))*float(s);
                int trade=s<0&&i==4?Smith:s<0&&i==6?Guild:-1;
                V v=q-f*7.61f;house(ground(v.x,v.z),f,10.3f,2+pick(2),i>=4,1,trade);
            }
        }
        for(int i=-4;i<6;i++)if(i!=-2&&i!=-1){
            V a=ground(12.f*i,-104.f);house(a,along(),11.4f,3,false);
        }
        for(int i=0;i<=5;i++){
            for(int s:{1,-1}){
                V a=ground(s*16.f-3,31.f+i*10);
                if(s==-1&&i>=1)continue;
                if(s==1&&i>=2&&i<=3)continue;
                house(a,side(float(-s)),9.97f,2+pick(2),true,i==0||i==4);
            }
        }
        V square=flat(S::basin);
        for(int i=1;i<=8;i++){
            float t=.88f+i*.336f;
            V prior=square+disk(t)*23.5f;
            if(care::enabled())t+=care::fan[i];
            V dir=disk(t);V a=square+dir*23.5f;
            house(ground(a.x,a.z),-dir,6.64f,2+pick(2),true,pick(2),-1,-1,&prior);
        }
        for(int s:{-1,1})for(int j=0;j<6;j++){
            float z=87+10.8f*j,xc= -2+(z-64)*.144f;
            V a=ground(xc+s*11.64f,z);
            house(a,unit(V(-s*1.f,0,s*.144f)),10.27f,3,j<4,j<3);
            if(j%2==0)treeAt(ground(xc+s*6.8f,z),R(7.3f,11));
        }
        for(int i=-10;i<=10;i++){
            if(i>-4&&i<3)continue;
            for(int s:{-1,1}){
                V p=ground(12.55f*i,58.f+s*12);
                house(p,along(float(-s)),R(10.4f,12.2f),pick(2)+2,abs(i)<6,pick(2));
                if(i%2==0)treeAt(ground(p.x-2.4f,p.z-s*4.2f),R(8,13),i%4==0);
            }
        }
        for(int i=0;i<20;i++){
            float x=R(32,142)*(pick(2)?1:-1),z=R(85,137);
            treeAt(ground(x,z),R(8,21),pick(2));
        }
        for(V p:{ground(-12.56f,33),ground(8,35),ground(-27,46),ground(-27,66),ground(4,67),ground(-7.7f,78),ground(-2.1f,-38),ground(-16,-46)})treeAt(p,R(6.5f,9.5f));
        for(V a:{ground(-6,29),ground(7,24),ground(8,44),ground(-4.5f,-47),(previousTown?ground(-19,-62):ground(-16.91f,-59.33f)),ground(3,-24),ground(-21,46),ground(-24,65),ground(-3.6f,74),ground(7.2f,79)})lantern(a);
    }
    void viaduct(float loc,float z,float y,float size,bool hero){
        const float width=hero?S::bridgeWidth*.5f:3.3f;
        auto a=[&](float x,float d,float v){return V(loc+x,y+d,z+v*size);};
        for(int j:{-1,1}){
            const int count=20;
            auto arch=[&](int i,float x,float bump){
                float t=pi*i/count;
                return a(x,.46f+sinf(t)*(3.18f+bump),j*5.52f+cosf(t)*(4.865f+bump));
            };
            for(int i=0;i<count;i++){
                quad(arch(i,-width,0),arch(i,width,0),arch(i+1,width,0),arch(i+1,-width,0),stone*.84f);
                for(int sign:{-1,1}){
                    float x=width*sign;
                    V b=arch(i,x,0),c=arch(i+1,x,0);
                    quad(b,c,{c.x,y+4.96f,c.z},{b.x,y+4.96f,b.z},stone);
                    float rim=x+.108f*sign;
                    Paint m=trim*R(.86f,1.1f);
                    quad(arch(i,rim,.0f),arch(i+1,rim,0),arch(i+1,rim,.515f),arch(i,rim,.515f),m);
                    quad(arch(i,x,0),arch(i+1,x,0),arch(i+1,rim,0),arch(i,rim,0),m);
                    if(!legacyScene){
                        float g=rim+.012f*sign;
                        quad(arch(i,g,.439f),arch(i+1,g,.439f),arch(i+1,g,.485f),arch(i,g,.485f),gold);
                        quad(arch(i,g,.076f),arch(i+1,g,.076f),arch(i+1,g,.115f),arch(i,g,.115f),teal);
                    }
                    beam(arch(i,rim+.01f*sign,0),arch(i,rim+.01f*sign,.52f),.022f,.017f,stone*.5f,side());
                }
            }
            cuboid(a(0,1.91f,j*13.13f),V(width*2,6.07f,5.50f*size),stone);
            cuboid(a(0,-.22f,j*10.59f),V(2*width,1.46f,.48f*size),stone);
        }
        cuboid(a(0,-.2f,0),V(2*width,1.4f,1.37f*size),stone);
        cuboid(a(0,4.866f,0),V(2*width,.268f,31.326f*size),Paint(0xd6bda1,Street));
        for(int sign:{-1,1}){
            float x=sign*(width-.124f);
            for(float t:{4.8f,5.14f,6.f})cuboid(a(x,t,0),V(.59f,.19f,31.32f*size),trim);
            if(legacyScene)for(int i=-38;i<=38;i++){
                V b=a(x,5.2f,i*.4f);rod(b,b+up(.72f),.105f,stone,6,.078f);
                rod(b+up(.22f),b+up(.46f),.139f,trim,6,.092f);
            }
            else{
                V face=side(float(sign));
                constexpr float step=(7.31f-.79f)/4;
                for(int bay=-2;bay<2;++bay)for(int j=0;j<4;++j){
                    float pos=bay*7.31f+.395f+step*(j+.5f);
                    place(Arcade,a(x,5.57f,pos),face,V(step*size,.691f,.153f));
                }
                for(int k:{-1,1}){
                    for(float t:{5.14f,6.f}){
                        cuboid(a(x+k*.297f,t,0),V(.019f,.072f,31.31f*size),teal);
                        cuboid(a(x+k*.306f,t+.042f,0),V(.012f,.019f,31.31f*size),gold);
                    }
                    cuboid(a((width+.121f)*sign,4.407f,k*5.52f),V(.196f,.648f,.687f),stone);
                    place(Compass,a((width+.276f)*sign,4.407f,k*5.52f),face,V(.763f,.763f,.15f));
                }
                for(int i=-9;i<9;++i)place(Moulding,a(x+.322f*sign,4.808f,(i+.5f)*1.74f),face,V(1.74f*size,.241f,.085f));
                cuboid(a((width+.301f)*sign,3.53f,0),V(.719f,1.96f,1.66f),pale);
                cuboid(a((width+.301f)*sign,4.51f,0),V(.876f,.19f,1.877f),trim);
                place(Compass,a((width+.747f)*sign,3.53f,0),face,V(1.657f,1.657f,.236f));
            }
            for(int i=-2;i<=2;i++){
                V b=a(x,5,i*7.31f);
                if(!legacyScene)for(int k:{-1,1})
                    place(Compass,b+up(.597f)+side(k*.431f),side(float(k)),V(.508f,.508f,.105f));
                cuboid(b+up(.64f),V(.792f,1.28f,.79f),stone);
                cuboid(b+up(1.28f),V(.949f,.169f,.94f),pale);
                if(i%2==0){
                    lantern(b+up(1.36f),1.67f,hero);
                    if(hero&&i==0&&sign==1)heroFlag=b+up(1.764f)+side(1.07f);
                    if(i==0||i==2)flag(b+up(2.58f),side(float(sign)),1.71f,indigo,1.07f);
                }else if(hero){
                    leaves(b+up(1.5f),V(.53f,.157f,.31f),154,2);
                    vines(b+side(sign*.495f)+up(1.33f),2.03f,6);
                }
            }
            rod(a(x,-.9f,0),a(x,1.26f,0),1.09f,stone,8,.92f);
            rod(a(x,1.24f,0),a(x,4.81f,0),.94f,stone,8,.57f);
            for(int j:{-1,1})if(hero){
                V p=a(x+sign*.354f,5.2f,j*12.12f);leaves(p,V(.25f,.286f,1.67f),300,6);vines(p,3.65f,8);
            }
        }
    }
    void spring(){
        V p=S::basin;float r=S::fountainRadius;
        for(int t=0;t<3;t++)rod(p+up(-.126f+t*.15f),p+up(.045f+t*.15f),r+.78f-t*.34f,pale,64);
        rod(p+up(.34f),p+up(.838f),r,stone,64);
        rod(p+up(.806f),p+up(.984f),r+.122f,pale,64);
        rod(p+up(.987f),p+up(1),r-.28f,water,64);
        for(int j=0;j<32;j++){
            V n=disk(tau*j/32);
            if(j%4==0)globe(p+n*r+up(.57f),V(.154f),gold);
            if(j%8!=0)leaves(p+n*(r+.78f)+up(.25f),V(.572f,.24f,.558f),218,3);
        }
        for(int j=0;j<2;j++){
            V a=p+up(1+j*2.1f);float size=2.12f-j*.81f;
            rod(a,a+up(1.14f),size*.399f,trim,16,size*.221f);
            rod(a+up(1.02f),a+up(1.88f),size*.25f,pale,24,size);
            rod(a+up(1.85f),a+up(2),size*1.025f,gold,32);
            rod(a+up(2),a+up(2.1f),size,water,32);
            for(int i=0;i<18;i++){
                V d=disk(tau*i/18),b=a+d*size+up(2.09f);
                for(int k=1;k<=9;k++){
                    float t=k/9.f;V c=a+d*(size+t*.86f)+up(2.09f+.47f*t-2.6f*t*t);
                    rod(b,c,.025f+.027f*(1-t),Paint(0x93ddec,Gilt),5);
                    if(k>5)globe(c+random()*.122f,V(.027f),foam,4,2);
                    b=c;
                }
                leaves(b,V(.16f,.078f,.16f),0);
                for(int k=0;k<5;k++)globe(b+random()*.1f+up(.12f),V(.035f),foam,4,2);
            }
        }
        rod(p+up(5),p+up(6.09f),.37f,teal,12,.168f);
        V o=p+up(6.92f);
        for(int i=0;i<3;i++){
            auto ringPoint=[&](float a){return o+disk(i*2.13f)*(1.23f*cosf(a))+up(1.25f*sinf(a));};
            for(int j=0;j<40;j++)rod(ringPoint(tau*j/40),ringPoint(tau*(j+1)/40),.043f,i==0?gold:teal,6);
        }
        globe(o,V(.38f),gold,16,9);
        for(int j=0;j<8;j++)rod(o+disk(tau*j/8)*.29f,o+disk(tau*j/8)*.927f,.154f,gold,6,0);
        rod(o+up(.37f),o+up(1.85f),.128f,gold,6,.02f);
        for(int j=0;j<8;j++){
            float angle=tau*j/8;V u=disk(angle);if(j==0||j==7)continue;
            V b=ground(p.x+u.x*9,p.z+u.z*9),v=rightOf(u);
            for(int k=0;k<5;k++)box(b+up(.52f)+u*(.12f*k),v*1.21f,up(.045f),u*.052f,plank);
            for(int k:{-1,1})rod(b+v*(k*.94f)+u*.24f,b+v*(k*.94f)+up(.533f)+u*.24f,.074f,iron);
            for(int k=0;k<3;k++)box(b+up(.69f+k*.14f)+u*.5f,v*1.21f,up(.057f),u*.05f,plank);
        }
    }

    #include "quay.hpp"
    int boat(V p,const V *cleats=nullptr){
        size_t start=tris.size();
        auto edge=[&](int i,int s,bool high){
            float a=i/8.f;return p+V(a*4,.16f+(high?.55f:0)+a*a*.38f,s*(1-a*a)*(high?.88f:.66f));
        };
        for(int i=-8;i<8;i++){
            quad(edge(i,1,false),edge(i+1,1,false),edge(i+1,-1,false),edge(i,-1,false),oak);
            for(int s:{-1,1}){
                V a=edge(i,s,true),b=edge(i+1,s,true);
                quad(a,b,edge(i+1,s,false),edge(i,s,false),teal);rod(a,b,.046f,trim,6);
                if(cleats)for(float h:{.16f,.71f}){
                    V x=mix(a,edge(i,s,false),h)+along(.008f*s),y=mix(b,edge(i+1,s,false),h)+along(.008f*s);
                    rod(x,y,h<.2f?.017f:.024f,h<.2f?gold:oak,5);
                }
            }
        }
        for(int i=-2;i<=2;i++){
            float edge=(fabsf(float(i))+.145f)/4;
            float w=1.30f*(1-edge*edge);
            cuboid(p+V(float(i),.5f,0),V(.29f,.11f,w),plank);
        }
        for(int i=0;i<3;i++){
            V v=p+V(i*.69f-1.41f,.879f,0);
            cuboid(v,V(.59f,.63f,.76f),plank);
            if(cleats)for(int s:{-1,1}){
                for(float y:{-.26f,.26f})cuboid(v+up(y)+along(.39f*s),V(.61f,.072f,.04f),oak);
                beam(v+V(-.24f,-.23f,.39f*s),v+V(.24f,.23f,.39f*s),.068f,.041f,trim);
                cuboid(v+side(.217f*s)+up(.322f),V(.069f,.021f,.78f),oak);
            }
        }
        if(cleats){
            for(int i=0;i<2;++i){
                V q=cleats[i];
                rod(q-up(.206f),q+up(.091f),.058f,iron,7);
                rod(q-side(.156f)+up(.065f),q+side(.156f)+up(.065f),.036f,gold,6);
                rod(q-up(.043f),q+up(.031f),.076f,Paint(0xcfaa63,Fabric),8);
                for(int k:{-1,1})rod(q+up(.044f*k-.008f),q+up(.044f*k+.008f),.078f,oak,8);
            }
            for(int i=0;i<2;i++){
                V b=p+side(.68f+.83f*i)+up(.56f);
                rod(b,b+up(.659f),.302f,plank,12);
                rod(b+up(.66f),b+up(.666f),.281f,plank,12);
                for(int j=-1;j<=1;j++){
                    V t=b+side(j*.122f)+up(.665f);
                    rod(t-along(.242f),t+along(.242f),.004f,oak,4);
                }
                for(float h:{.04f,.51f,.623f})rod(b+up(h),b+up(h+.042f),.312f,iron,12);
            }
            for(int j=0;j<10;j++){
                V q=p+V((j-4.5f)*.52f,.44f,0);
                float edge=(fabsf((j-4.5f)*.52f)+.253f)/4;
                cuboid(q,V(.506f,.054f,1.30f*(1-edge*edge)),plank);
            }
        }
        if(previousTown)return -1;
        return animateFrom(start,{Keel,p+up(.52f),side(),breeze(p),1});
    }
    void edges(){
        for(int s:{1,-1}){
            for(int i=0;i<11;i++){
                float x=s*R(12,68),z=R(-99,-66);
                if(s<0&&x>-35)continue;
                treeAt(ground(x,z),R(7,16));
            }
            for(int k=0;k<5;k++){
                float x=(6.f+1.81f*k)*s;
                for(int n:{-1,1}){
                    V p=ground(x,bank(x,float(n))+.72f*n);
                    streetContacts.push_back({p,.865f,.32f,FlowerBed,{}});
                    cuboid(p+up(.29f),V(1.73f,.65f,.64f),stone);
                    leaves(p+up(.806f),V(.857f,.262f,.36f),186,4);
                    vines(p+V(-.28f,.77f,-n*.88f),R(1.21f,2.84f),4);
                }
            }
        }
        for(int i=0;i<8;i++){
            float x=-24+R(-2,2),z=34.f+i*7;
            if(i<2||i>=6)treeAt(ground(x,z),R(7,11));
        }
        for(int i=0;i<5;i++){
            float x=R(3,7),z=65+R(0,7);
            if(i==0)treeAt(ground(x,z),7);
        }
        for(int i=0;i<6;i++){
            float x=i*1.126f+6.9f,z=bank(x,-1)-4.25f;
            if(i%2)pot(ground(x,z),1.29f);else barrel(ground(x,z));
        }
    }
    #include "outer.hpp"
    #include "buildings.hpp"
    #include "streets.hpp"
#include "cameras.hpp"
