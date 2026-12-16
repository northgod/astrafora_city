#pragma once
// Interiors live in ten shared rooms. A ray enters the room through the
// visible window, never through the street shell. Metres, +z into the shop.
namespace rooms {
using namespace city;
static_assert(int(Trades)+1==RoomForms&&int(Kitchen)==SupperRoom);
struct Room : Mesh {
    int kind;
    uint32_t state;
    const Paint oak{0x825134,Wood},dark{0x422737,Wood},walnut{0x5b3328,Wood},brass{0xdba65a,Gilt},
        glass{0x397166,Metal},iron{0x352535,Metal},china{0xffeacc,Marble},honey{0xffca71,Bulb},
        paper{0xfde8c4,Fabric},wine{0x9c3736,Fabric},teal{0x317270,Fabric},gold{0xe6ad53};
    explicit Room(int trade):kind(trade),state(scramble(5185+trade*772)){}
    float jitter(){return rnd(state);}
    void block(float x,float y,float z,float w,float h,float d,Paint paint){
        cuboid(V(x,y,z),V(w,h,d),paint);
    }
    // Only the visible rims need lids. Do not tessellate every contact face.
    void diskAt(V p,float r,float height,Paint c,float r2=-1,int sides=8,bool lid=true){
        if(r2<0)r2=r;
        V top=p+up(height),u=::disk(0);
        for(int j=1;j<=sides;j++){
            V v=::disk((j%sides)*tau/sides);
            quad(p+u*r,p+v*r,top+v*r2,top+u*r2,c);
            if(lid)triangle(top,top+u*r2,top+v*r2,c);
            u=v;
        }
    }
    void oval(V p,V s,Paint c){globe(p,s,c,7,4);}
    void loop(V p,V x,V y,float w,Paint c,int n=12){
        V prev=p+x;
        for(int j=1;j<=n;j++){
            float a=tau*j/n;V next=p+x*cosf(a)+y*sinf(a);
            rod(prev,next,w,c,4);prev=next;
        }
    }
    void bottle(V p,float r,Paint c){
        diskAt(p,r,2.36f*r,c,.96f*r,6,false);
        diskAt(p+up(2.36f*r),.96f*r,.58f*r,c,.41f*r,6,false);
        diskAt(p+up(2.94f*r),.41f*r,1.02f*r,c,.33f*r,6,false);
        diskAt(p+up(3.83f*r),.45f*r,.21f*r,brass,-1,6);
        diskAt(p+up(.76f*r),1.02f*r,.91f*r,paper,-1,6,false);
    }
    // Faceted, folded petals and leaves. Two-sided shading inside the room.
    void petal(V o,V a,V b,Paint paint){
        V c=o-along(.38f*len(b));
        V ring[]={o-a,o-b*.82f-a*.51f,o-b*.82f+a*.52f,o+a,o+b*.82f+a*.52f,o+b*.82f-a*.51f};
        for(int i=0;i<6;i++)triangle(c,ring[i],ring[(i+1)%6],paint);
    }
    void flowers(V p,float s){
        diskAt(p,.078f*s,.193f*s,teal,.122f*s);
        diskAt(p+up(.185f*s),.13f*s,.028f*s,brass);
        for(int i=0;i<8;i++){
            V v=::disk(i*2.4f),q=p+v*(s*(.10f+.106f*jitter()))+up(s*(.34f+.24f*jitter()));
            rod(p+up(.15f*s),q,.009f*s,Paint(0x577738),4);
            petal(q-up(.086f*s)-v*(.05f*s),(v+up())*(s*.093f),side(.07f*s),Paint(i%2?0x729345:0x477553,Leaf));
            Paint c=i%3==0?gold:i%3==1?wine:china;
            for(int k=0;k<5;k++){
                float a=k*tau/5;
                V by(cosf(a),sinf(a),0);
                petal(q+by*(.046f*s),by*(.052f*s),V(-by.y,by.x,0)*(.043f*s),c);
            }
            petal(q-along(.026f*s),side(.038f*s),up(.038f*s),gold);
        }
    }
    void books(V p,int count,float height){
        unsigned colors[]={0x833937,0x326264,0xb27546,0x647558,0x61494d,0x314966};
        for(int i=0;i<count;i++){
            float w=.068f+.068f*jitter(),h=height*(.61f+.36f*jitter());
            V a=p+side(w*.5f)+along(.014f*jitter());
            cuboid(a+up(h*.5f),V(w*.935f,h,.19f),Paint(colors[int(jitter()*6)],Fabric));
            for(float t:{.14f,.79f}){
                V u=a+up(h*t)-along(.096f),v=side(w*.46f),b=up(.009f);
                quad(u-v-b,u+v-b,u+v+b,u-v+b,brass);
            }
            p+=side(w);
        }
    }
    void pendant(float x,float y,float z,float s){
        V p(x,y,z);
        rod(p+up(.28f*s),V(x,3.21f,z),.014f*s,dark,5);
        diskAt(p+up(.265f*s),.086f*s,.067f*s,brass);
        diskAt(p,.235f*s,.28f*s,honey,.072f*s,12);
        diskAt(p-up(.027f*s),.247f*s,.041f*s,brass,.245f*s,12);
        for(int i=0;i<8;i++){
            V v=::disk(i*tau/8);
            rod(p+v*(.237f*s),p+v*(.075f*s)+up(.28f*s),.008f*s,walnut,4);
        }
        oval(p-up(.025f*s),V(.08f,.073f,.08f)*s,honey);
    }
    void chair(float x,float z,float dir){
        block(x,.47f,z,.48f,.075f,.51f,walnut);
        for(int i:{-1,1})for(int j:{-1,1})
            block(x+i*.205f,.234f,z+j*.22f,.049f,.46f,.049f,oak);
        for(int j=-2;j<=2;j++)
            block(x+.213f*dir,.824f,z+j*.111f,.045f,.71f,j%2?.027f:.044f,oak);
        block(x+.213f*dir,1.16f,z,.074f,.11f,.55f,walnut);
    }
    void supper(float x,float z,int j){
        bool cafe=kind==MilkCafe;
        V center(x,.873f,z);
        for(int sign:{-1,1}){
            chair(x+sign*.96f,z+.076f*sign,float(sign));
            for(float d:{-.33f,.33f})block(x+sign*.63f,.41f,z+d,.104f,.82f,.108f,walnut);
        }
        block(x,.808f,z,1.68f,.122f,1.01f,oak);
        block(x,.87f,z,1.67f,.021f,1.022f,cafe?paper:Paint(0xebcfa0,Fabric));
        block(x,.886f,z,.355f,.012f,1.042f,cafe?teal:wine);
        block(x,.73f,z-.519f,.355f,.32f,.012f,cafe?teal:wine);
        for(int side:{-1,1}){
            block(x+side*.14f,.727f,z-.53f,.014f,.302f,.008f,brass);
            V a=center+V(.481f*side,.011f,.044f*side);
            diskAt(a,.154f,.039f,china,.225f,14);
            diskAt(a+up(.038f),.203f,.006f,brass);
            if(cafe){
                diskAt(a+up(.043f),.086f,.118f,china,.115f);
                loop(a+V(.12f*side,.11f,0),::side(.058f),up(.046f),.013f,china,8);
                diskAt(a+up(.162f),.094f,.005f,walnut);
            }else{
                diskAt(a+up(.046f),.094f,.104f,china,.16f,14);
                diskAt(a+up(.151f),.155f,.016f,teal,.162f,14);
                diskAt(a+up(.167f),.142f,.004f,Paint(0xeb8635));
                for(int k=0;k<6;k++)oval(a+::disk(k*1.97f)*.077f+up(.172f),V(.022f,.017f,.029f),k%2?gold:Paint(0x7e9b4f));
                rod(a+up(.16f)+::side(.10f*side),a+up(.29f)+::side(.228f*side),.012f,brass);
            }
            V glassAt=a+V(.06f,.014f,.297f);
            diskAt(glassAt,.063f,.135f,glass,.074f);
            diskAt(glassAt+up(.126f),.076f,.014f,brass);
        }
        if(cafe||j==1)flowers(center+V(.06f,.025f,.14f),.91f);
        else bottle(center+V(-.041f,.03f,.15f),.093f,glass);
        V candle=center+V(.068f,.024f,-.243f);
        diskAt(candle,.091f,.041f,brass);
        diskAt(candle+up(.04f),.037f,.202f,china);
        oval(candle+up(.286f),V(.025f,.064f,.023f),honey);
    }
    void loaf(V p,float s){
        oval(p+up(.103f*s),V(.23f,.129f,.133f)*s,Paint(0xe39944));
        for(int k=-1;k<=1;k++){
            V q=p+side(.095f*k*s)+up((.219f-.01f*abs(k))*s);
            rod(q+V(.036f,-.025f,.08f)*s,q+V(-.046f,0,-.05f)*s,.014f*s,Paint(0xfadc97),5);
        }
    }
    void stock(float x,float z,bool rear){
        const float w=rear?2.27f:1.82f;
        int tiers=rear?4:2;
        for(int j:{-1,1})block(x+j*(w*.5f-.04f),rear?1.27f:.66f,z,.078f,rear?2.54f:1.32f,.43f,walnut);
        block(x,.37f,z,w,.74f,.422f,oak);
        for(int k=0;k<tiers;k++){
            float h=.81f+.49f*k;
            block(x,h-.035f,z,w,.07f,.472f,oak);
            block(x,h-.043f,z-.241f,w,.022f,.014f,brass);
            V a(x-w*.5f+.15f,h,z);
            if(kind==Bindery||((kind==Trades||kind==Guild)&&k%2==0)){
                books(a,10,.432f);books(a+side(1.19f),rear?6:3,.44f);
            }else if(kind==Bakery&&work){
                for(int j=0;j<4;j++){
                    V p=a+side(.16f+.36f*j);
                    if((j+k)%3==1){
                        float height=.184f+jitter()*.084f;
                        diskAt(p,.134f,height,china,.117f);
                        diskAt(p+up(height),.128f,.041f,walnut);
                    }else if((j+k)%3==2){
                        for(int level=0;level<=k+1;level++)
                            diskAt(p+up(.057f*level),.094f,.061f,level%2?teal:china,.145f);
                    }else bottle(p,.076f+jitter()*.039f,j%2?wine:glass);
                }
            }else if(kind==Bakery){
                for(int i=0;i<3;i++)loaf(a+side(.155f+i*.561f),.91f+jitter()*.18f);
            }else if(kind==Orrery||kind==Guild){
                for(int i=0;i<3;i++){
                    V b=a+side(.165f+i*.575f);
                    float r=.112f+.063f*jitter();
                    diskAt(b,.107f,.057f,walnut);
                    loop(b+up(.226f),side(r),up(r),.013f,brass);
                    loop(b+up(.226f),side(r),unit(up()+along(2.2f))*r,.011f,brass);
                    oval(b+up(.226f),V(r*.49f),i==1?gold:teal);
                }
            }else if(kind==Flowers&&!rear){
                for(int i=0;i<3;i++)flowers(a+side(.19f+i*.56f),.74f);
            }else if(kind==Smith){
                for(int i=0;i<4;i++){
                    V b=a+side(.18f+i*.39f);
                    diskAt(b,.098f,.18f,i%2?iron:Paint(0xcc713d,Metal),.15f);
                    loop(b+up(.18f),side(.133f),up(.141f),.014f,brass);
                }
            }else{
                int n=rear?8:6;
                for(int j=0;j<n;j++){
                    V p=a+side(j*.25f+.065f);
                    if(kind!=Remedies&&k%2==1&&j%3!=0){
                        int m=2+int(3*jitter());
                        for(int o=0;o<m;o++)diskAt(p+up(.055f*o),.077f,.066f,o%2?china:teal,.112f,8);
                    }else bottle(p,.046f+.054f*jitter(),j%3==0?glass:j%3==1?wine:Paint(0xc88335,Metal));
                }
            }
        }
    }
    bool work=false;
    // The shop across from the dining room has a sightline from the
    // middle window to the oven. The other nine trades keep their rooms.
    void oven(){
        const float x=-1.21f,z=4.18f;
        Paint terracotta(0xa44b31,Brick),lime(0xf2bc83,Wall);
        block(x,1.46f,z+.69f,2.28f,2.92f,1.02f,terracotta);
        block(x,1.41f,z+.14f,1.49f,1.01f,.04f,Paint(0x32222b,bake::mouth));
        block(x,.46f,z,2.27f,.92f,.42f,dark);
        // Split logs tucked below the hearth, a deep stone landing and
        // darker voussoirs at the centre of the brick arch.
        for(int i=-4;i<=4;i++)for(int j=0;j<3;j++){
            V p(x+.219f*i,.18f+j*.214f,z-.26f-jitter()*.095f);
            rod(p,p+along(.23f),.103f,Paint(j%2?0xc07644:0x97512f,Wood),6);
        }
        block(x,.966f,z-.13f,2.36f,.143f,.865f,lime);
        for(int j:{-1,1})for(int i=0;i<3;i++)
            block(x+j*.91f,1.117f+i*.17f,z-.017f,.426f,.158f,.43f,terracotta);
        block(x,2.49f,z,2.31f,.95f,.43f,lime);
        block(x,2.08f,z-.212f,2.32f,.105f,.22f,terracotta);
        for(int i=0;i<13;i++){
            auto rim=[&](float k,float r){
                float a=k*pi/13;
                return V(x+.699f*r*cosf(a),1.527f+.369f*r*sinf(a),z-.263f);
            };
            V a=rim(i+.016f,1),b=rim(i+.984f,1),c=rim(i+.984f,1.54f),d=rim(i+.016f,1.54f);
            quad(a,b,c,d,i==6?lime:i%3?terracotta:Paint(0xd47442,Brick));
            quad(a,b,b+along(.393f),a+along(.393f),dark);
        }
        // Paddle leaning against the right jamb.
        rod(V(x+.82f,.1f,z-.83f),V(x+1.05f,2.38f,z-.41f),.036f,oak,7);
        oval(V(x+1.04f,2.295f,z-.423f),V(.14f,.235f,.035f),oak);
    }
    void make(bool workshop=false){
        work=workshop;
        unsigned wall[]={0xe0a16e,0xc99788,0x98746a,0xa5b8ae,0xd79061,0xb8a179,0xa1ae85,0xd59e79,0x677792,0xd5ac87};
        block(0,1.66f,5.47f,10,3.32f,.11f,Paint(wall[kind],Wall));
        block(0,.025f,2.8f,10,.05f,5.6f,oak);
        block(0,3.29f,2.8f,10,.06f,5.6f,walnut);
        for(int i:{-1,1})block(i*4.97f,1.66f,2.8f,.06f,3.32f,5.6f,Paint(wall[kind],Wall));
        for(int i=0;i<5;i++){
            float x=(i-2)*2.42f;
            block(x,1.64f,5.345f,.152f,3.26f,.132f,dark);
            block(x,3.13f,2.76f,.172f,.25f,5.42f,walnut);
        }
        for(int j=0;j<4;j++){
            float x=(j-1.5f)*2.42f;
            if(workshop&&j==1)oven();
            else stock(x,4.991f,true);
            pendant(x+.37f,2.14f+.12f*(j%2),1.18f+.38f*(j%2),.88f);
            if(kind==Kitchen||kind==MilkCafe||kind==Trades){
                supper(x,1.41f+.18f*(j%2),j);
                if(j%2==0)flowers(V(x+.257f,.053f,3.68f),1.87f);
            }else if(workshop&&j==1){
                block(x,.798f,1.736f,1.94f,.077f,.93f,oak);
                for(int i:{-1,1})block(x+.868f*i,.4f,1.736f,.11f,.8f,.81f,walnut);
                block(x-.29f,.846f,1.66f,1.17f,.021f,.82f,china);
                diskAt(V(x+.56f,.84f,1.59f),.139f,.215f,teal,.267f,12);
                rod(V(x+.54f,1.06f,1.57f),V(x+.40f,1.34f,1.53f),.022f,oak);
            }else stock(x,1.19f+.14f*(j%2),false);
        }
        // A band of wainscot, an inner lintel and warm side curtains.
        for(int i:{-1,1}){
            block(i*4.88f,.572f,2.8f,.114f,1.12f,5.6f,walnut);
            block(i*4.77f,1.16f,2.8f,.166f,.076f,5.6f,brass);
        }
        block(0,2.75f,5.30f,9.94f,.126f,.17f,walnut);
        for(int j=0;j<4;j++){
            float x=(j-1.5f)*2.42f;
            pendant(x-.21f,2.36f,3.66f,.72f);
            for(int i:{-1,1})for(int k=0;k<4;k++){
                float u=x+i*(.89f+.068f*k);
                rod(V(u,.35f,.154f),V(u,2.89f,.154f),.058f,(kind==MilkCafe||kind==Bindery)?teal:wine,7);
                diskAt(V(u,1.37f,.154f),.063f,.054f,brass);
            }
        }
        for(auto& b:tris){
            V scale(1.f/10,1.f/3.32f,1.f/5.6f);
            b.a=(b.a-V(0,1.66f,2.8f))*scale;b.e=b.e*scale;b.f=b.f*scale;
        }
        build();
        if(tris.empty()||tree.empty())throw std::runtime_error("Empty room");
        for(int i=0;i<3;i++)if(tree[0].low[i]<-.505f||tree[0].high[i]>.505f)throw std::runtime_error("Room bounds");
    }
};
#include "parlour.hpp"
inline void prepare(bool check){
    size_t count=0;
    for(int i=0;i<RoomForms;i++){
        Room model(i);model.make();
        count+=model.tris.size();
        if(!check)sendForm(RoomFirst+i,model.tris.data(),int(model.tris.size()),model.tree.data(),int(model.tree.size()),nullptr,nullptr,0,0);
    }
    printf("ROOMS %d shared interiors, %zu triangles\n",RoomForms,count);
    // A single extra room for this address. Fill its shelves with jars
    // and utensils. The goods for sale live on the actual street mesh.
    Room oven(Bakery);oven.make(true);
    printf("BAKE ROOM %zu triangles %zu bytes\n",oven.tris.size(),
        oven.tris.size()*sizeof(Tri)+oven.tree.size()*sizeof(Node));
    if(!check)sendForm(RoomFirst+BakeRoom,oven.tris.data(),int(oven.tris.size()),oven.tree.data(),int(oven.tree.size()),nullptr,nullptr,0,0);
    for(int slot:{ParlourRoom,HingeRoom}){
        Parlour model;
        if(slot==ParlourRoom)model.lounge();else model.leaf();
        printf("PARLOUR %d %zu triangles %zu bytes\n",slot,model.tris.size(),
            model.tris.size()*sizeof(Tri)+model.tree.size()*sizeof(Node));
        if(!check)sendForm(RoomFirst+slot,model.tris.data(),int(model.tris.size()),model.tree.data(),int(model.tree.size()),nullptr,nullptr,0,0);
    }
}
} // namespace rooms
