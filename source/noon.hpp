#pragma once
// Included in city::meridian. Tables face the outer edges of the four
// through routes. Local +z is always the buyer's side of a stall.
namespace noon {
enum Goods {Orchard,Herbs,Honey,Spice,Books,Cloth,Flowers,Maps};
struct Bay {
    V p,f;
    unsigned dye,edge;
    Goods goods;
    float open,close;
    V at(float u,float z)const{return p+rightOf(f)*u+f*z;}
};
inline const Bay rows[]={
    {{-13.85f,0,-29.24f},unit(V(1,0,-.26f)),0x275553,0xc79240,Herbs,8.25f,16.13f},
    {{-14.36f,0,-39.41f},unit(V(1,0,-.11f)),0x9b3936,0x702226,Orchard,7.57f,15.32f},
    {{-13.24f,0,-52.08f},unit(V(1,0,-.39f)),0x32537c,0xf6c577,Cloth,8.73f,16.62f},
    {{13.58f,0,-30.36f},unit(V(-1,0,-.35f)),0xb16d24,0x7d392a,Honey,7.32f,14.88f},
    {{14.72f,0,-40.14f},unit(V(-1,0,-.06f)),0x554074,0xe9bf70,Flowers,7.92f,15.84f},
    {{13.6f,0,-52.17f},unit(V(-1,0,-.27f)),0x973c2e,0x205465,Spice,8.47f,16.35f},
    {{52.12f,0,31.7f},unit(V(.58f,0,-1)),0x306887,0xc28749,Books,9.25f,16.96f},
    {{64.2f,0,32.9f},unit(V(-.21f,0,-1)),0x387069,0x6c4533,Maps,9.06f,17.41f}
};
inline constexpr int count=int(std::size(rows));
inline const V board(63.47f,0,48.637f);
struct Cart {V p;int bay;};
inline const Cart carts[]={{{-5.46f,0,-43.38f},1},{{7.63f,0,-31.34f},3}};
enum Activity {Serve,Cradle,Basket,Read,Chat,Notice,Bouquet,Point,Trace};
struct Resident {V p,f;float height;int dress;Activity act;int bay;};
inline const auto residents=[](){
    std::vector<Resident> a;
    for(int i=0;i<count;i++){
        auto& b=rows[i];float s=i%2?1.f:-1.f;
        a.push_back({b.at(.28f*s,-.246f),unit(b.f+rightOf(b.f)*(.18f*s)),1.61f+.063f*(i%4),i,Serve,i});
        a.push_back({b.at(.65f*s,2.007f),unit(-b.f-rightOf(b.f)*(.24f*s)),1.73f-.047f*(i%4),11+i,i>=6?Read:i%2?Basket:Cradle,i});
        if(i==0||i==1||i==3||i==5||i==6)
            a.push_back({b.at(-1.407f*s,1.86f),unit(-b.f+rightOf(b.f)*(.43f*s)),1.54f+.064f*(i%4),25+i,Basket,i});
    }
    a.insert(a.end(),{
        // The clock is a meeting point as well as the source of the hour.
        {{-3.21f,0,-25.1f},unit(V(.38f,0,1)),1.692f,32,Point,0},
        {{-2.17f,0,-25.64f},unit(V(-.85f,0,1)),1.61f,33,Bouquet,0},
        {{4.14f,0,-20.78f},unit(V(-.75f,0,-1)),1.777f,39,Read,3},
        {{3.37f,0,-21.73f},unit(V(.96f,0,1)),1.653f,41,Chat,3},
        {{3.03f,0,-33.34f},unit(V(.76f,0,-1)),1.72f,57,Basket,3},
        {{3.96f,0,-34.521f},unit(V(-1,0,.71f)),1.563f,46,Bouquet,3},
        {{7.34f,0,-29.28f},unit(V(1,0,-.67f)),1.78f,54,Cradle,3},
        {{10.38f,0,-30.67f},unit(V(1,0,.17f)),1.62f,43,Basket,3},
        {{10.67f,0,-39.88f},unit(V(.78f,0,-1)),1.695f,47,Chat,4},
        {{11.7f,0,-40.92f},unit(V(-1,0,.46f)),1.61f,38,Bouquet,4},
        {{-4.38f,0,-42.947f},unit(V(-1,0,-.21f)),1.717f,40,Basket,1},
        {{-4.131f,0,-44.143f},unit(V(-.92f,0,.71f)),1.811f,34,Read,1},
        {{-6.64f,0,-43.681f},unit(V(1,0,.21f)),1.671f,44,Serve,1},
        {{-10.34f,0,-37.384f},unit(V(-1,0,-.9f)),1.581f,36,Bouquet,1},
        {{-10.841f,0,-28.967f},unit(V(-1,0,.49f)),1.719f,17,Basket,0},
        {{-9.31f,0,-52.137f},unit(V(-1,0,.66f)),1.623f,55,Chat,2},
        {{-8.37f,0,-51.543f},unit(V(-.71f,0,.32f)),1.767f,52,Read,2},
        {{-3.48f,0,-54.59f},unit(V(.57f,0,1)),1.781f,49,Chat,2},
        {{-2.58f,0,-53.64f},unit(V(-1,0,-.68f)),1.57f,56,Bouquet,2},
        {{70.2f,0,32.17f},unit(V(.73f,0,1)),1.628f,51,Read,7},
        {{71.64f,0,32.3f},unit(V(-1,0,.66f)),1.877f,37,Point,7},
        {{74.83f,0,43.176f},unit(V(.44f,0,-1)),1.647f,35,Cradle,6},
        {{75.343f,0,42.115f},unit(V(-.63f,0,1)),1.672f,42,Read,6},
        {{-6.58f,0,-35.52f},unit(V(1,0,.51f)),1.583f,8,Chat,1},
        {{-5.31f,0,-34.92f},unit(V(-1,0,-.287f)),1.71f,23,Read,1},
        {{6.531f,0,-44.5f},unit(V(.48f,0,1)),1.83f,30,Chat,4},
        {{7.312f,0,-43.38f},unit(V(-.56f,0,-1)),1.609f,16,Basket,4},
        {{-7.235f,0,-50.82f},unit(V(-1,0,-.34f)),1.76f,22,Cradle,2},
        {{59.62f,0,25.516f},unit(V(.97f,0,.56f)),1.811f,24,Read,7},
        {{60.839f,0,26.31f},unit(V(-1,0,-.31f)),1.674f,10,Chat,7},
        {{62.459f,0,47.13f},unit(V(.18f,0,1)),1.762f,9,Notice,count},
        {{63.922f,0,46.746f},unit(V(-.16f,0,1)),1.588f,14,Read,count},
        {{65.214f,0,47.239f},unit(V(-.28f,0,1)),1.651f,27,Notice,count}
    });
    return a;
}();
inline bool people=true;
inline float hourOrNoon(float hour){return hour<0?12:hour;}
inline bool visible(int bay,float h,bool person){
    h=hourOrNoon(h);
    if(bay==count)return h>=8.27f&&h<17.72f;
    auto& b=rows[bay];
    return h>=b.open+(person?.143f:0)&&h<b.close-(person?.197f:0);
}
inline bool clear(V p,float h,bool show){
    if(fabsf(p.x-board.x)<3.07f&&fabsf(p.z-board.z)<.756f)return false;
    for(auto& cart:carts)
        if(fabsf(p.x-cart.p.x)<.944f&&fabsf(p.z-cart.p.z)<1.769f&&visible(cart.bay,h,false))return false;
    for(int i=0;i<count;i++){
        auto& b=rows[i];V d=p-b.p;
        if(fabsf(dot(d,rightOf(b.f)))<2.956f&&fabsf(dot(d,b.f)-.05f)<1.686f&&visible(i,h,false))return false;
    }
    if(show)for(auto& a:residents)if(sq(p-a.p)<.456f&&visible(a.bay,h,true))return false;
    return true;
}
// The calendar gates visibility and collision together. Only the awning
// hem follows the wind. The stand-ins keep their sculpted poses.
enum Part {Stand,Hem,Figure};
constexpr int first=-1000;
inline bool isMarket(int tag){return tag<=first&&tag>first-8*(count+1);}
inline Pose pose(const Mesh::Hand& h,float t,float hour){
    int id=first-h.door,bay=id/8,kind=id%8;
    bool person=kind==Figure;
    Pose out={h.hub,V(),side(),up(),along()};
    out.hidden=!visible(bay,hour,person)||(person&&!people);
    if(!out.hidden&&kind==Hem){
        float a=h.initial,wind=squall::current.power(h.hub,t,.082f);
        float angle=(.48f*sinf(t*3.12f+a)+.52f*sinf(t*4.92f-a))*h.depth*sat(.11f+wind);
        out.x=turn(side(),h.normal,angle);out.y=turn(up(),h.normal,angle);out.z=turn(along(),h.normal,angle);
    }
    return out;
}
}
