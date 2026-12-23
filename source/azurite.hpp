#pragma once
// The bookbinders' lane is local -Z. The road passing behind the library
// goes to the workshops. Nothing on either route passes through a bedroom.
namespace azurite {
inline const V axis=unit(flat(S::azurite-S::books)),across=rightOf(-axis),datum=flat(S::azurite);
inline V vec(V p){return across*p.x+up(p.y)+axis*p.z;}
inline V world(V p){return datum+vec(p);}
inline V local(V p){V d=p-datum;return {dot(d,across),p.y,dot(d,axis)};}
constexpr float level=15.36f,entry=12,back=27,sideDoor=20,passage=-10.8f,deskZ=20;
// Include the eaves and the bend from the passage back to the workshop
// road. Test the whole depth of a roadside house, not just its doorstep.
inline bool reserved(V door,V normal,float w,float depth){
    if(sq(door-datum)>68*68)return false;
    V x=rightOf(normal),offset=flat(door-normal*(depth*.5f)-datum);
    auto overlap=[&](float left,float right,float start,float end){
        V d=offset-across*((left+right)*.5f)-axis*((start+end)*.5f);
        for(V n:{across,axis,x,normal}){
            float a=(right-left)*fabsf(dot(n,across))+(end-start)*fabsf(dot(n,axis));
            float b=(w+1)*fabsf(dot(n,x))+(depth+1.75f)*fabsf(dot(n,normal));
            if(fabsf(dot(d,n))*2>=a+b)return false;
        }
        return true;
    };
    return overlap(-28.9f,28.9f,-27,12.6f)||overlap(-18.6f,18.6f,12,28.1f)||
           overlap(-13.6f,4,28,39);
}
inline float grade(float x,float z){return terrain.floor(world({x,0,z}));}
// A raised dry threshold for the books, reached on either bank of the court.
inline float floorY(V p){
    float y=grade(p.x,p.z);
    float t=sat((p.z-5)/6)*sat((40-p.z)/12);
    return y+(level-y)*t;
}
inline V foot(float x,float z){return {x,floorY({x,0,z}),z};}
inline const V notices(-4.71f,0,-17.29f);
inline float lawnEdge(float sign,float t){
    return 3.62f+.84f*cosf(6.32f*t+.93f*sign)+.51f*sign+2.72f*powf(fabsf(2*t-1),12);
}
inline float walkingY(V p){
    float s=copysignf(1.f,p.x),t=(4.47f-p.z)/(s>0?25.6f:30.31f);
    float grass=0;
    if(t>=0&&t<=1)
        grass=.071f*smooth(-.16f,.16f,fabsf(p.x)-lawnEdge(s,t))*smooth(0,.018f,t)*smooth(1,.982f,t);
    return floorY(p)+grass;
}
struct Seat {float angle,distance;};
inline constexpr Seat seats[]={{-.69f,1.91f},{.85f,1.79f},{2.25f,2.04f},{3.92f,1.93f}};
inline V chairAt(Seat s){return V(0,level,deskZ)+disk(s.angle)*s.distance;}
inline bool inside(V p){
    float x=p.x,z=p.z,a=fabsf(x);
    if(z<5.6f){
        if(z< -56.4f)return false;
        if(z< -24.7f)return a<3.3f;
        if(a>10.48f)return false;
        if(sq(p-notices)<1.52f)return false;
        if(sq(p-V(5.81f,0,-18.08f))<3.14f||sq(p-V(6.82f,0,-19.14f))<2.15f)return false;
        // Cross the lawn to a friend on a bench, or take the direct
        // path from the arch. Keep clear of seat backs and flower beds.
        if(a>3.79f&&a<5.26f&&(fabsf(z+2.1f)<1.53f||fabsf(z+(x<0?14.27f:16.43f))<1.53f))return false;
        if(sq(p-V(-7,0,.2f))<.89f||sq(p-V(6.74f*copysignf(1.f,x),0,-18.83f))<.41f||
           sq(p-V(5.91f*copysignf(1.f,x),0,3.92f))<.41f)return false;
        if(a>3.9f)for(float row:{-19.33f,-16.31f,-13.19f,-3.1f,.41f,2.32f}){
            float dx=a-7.82f-2.37f*cosf(row*.513f+copysignf(1.f,x));
            if(dx*dx+(z-row)*(z-row)<2.57f)return false;
        }
        return true;
    }
    if(z<11.15f)return x>-13.f&&x<6.65f;
    if(z>27.85f)return z<44.94f&&x> -13.f&&x<3.5f;
    if(fabsf(x-passage)<1.73f)return true;
    if(z<13.04f)return a<1.27f;
    if(fabsf(z-sideDoor)<1.18f&&x< -5.8f)return x>passage;
    if(z<14.12f&&fabsf(a-1.63f)<.46f)return false;
    // The bookcase plinth projects 54 cm into the room. Reserve a further
    // 32 cm for a shoulder, including at the ends flanking the window.
    if(a>5.99f||z>26.23f)return false;
    if(a>2.8f&&a<5.73f&&z>25.84f)return false;
    if(a>2.55f&&z<16.26f)return false;
    if(a>2.53f&&z>22.58f&&z<24.84f)return false;
    if(a>4.02f&&a<5.36f&&fabsf(z-22.24f)<.74f)return false;
    if(sq(p-along(deskZ))<1.92f*1.92f)return false;
    for(auto s:seats)if(sq(p-chairAt(s))<.69f*.69f)return false;
    return true;
}
inline V glide(V eye,V delta){
    V p=local(eye),d(dot(delta,across),0,dot(delta,axis));
    int count=std::max(1,int(ceilf(len(d)/.065f)));
    d=d/float(count);
    for(int i=0;i<count;i++){
        if(inside(p+d))p+=d;
        else{
            if(inside(p+side(d.x)))p.x+=d.x;
            if(inside(p+along(d.z)))p.z+=d.z;
        }
    }
    return world(flat(p)+up(walkingY(p)+1.6f));
}
template<class Block> struct Court {
    Block& m;
    const Paint ash=loom::encode(loom::Limestone,rgb(0xe4d2b8)), plaster=loom::encode(loom::Lime,rgb(0xffedcf)),
        timber=loom::encode(loom::Walnut,rgb(0x663f30)),honey=loom::encode(loom::Oak,rgb(0xb47b4a)),
        board=loom::encode(loom::Boards,rgb(0xaf815c)),roof=loom::encode(loom::TileRoof,rgb(0x3b5278)),
        deep{0x263757,Wood},brass{0xce9242,Gilt},bronze{0x835132,Metal},blue{0x1b4080,Fabric};
    uint32_t seed=81217;
    float random(){return rnd(seed);}
    #include "college_joinery.hpp"
    // Paired reader's desks, shelving and the table for comparing a
    // drawing to the instrument. Shared between both entrances.
    #include "azurite_reading.hpp"
    // The street spur slides under the west wing. Its door into the reading
    // room is opposite the shared table, not behind the bookshelves.
    void library(){
        float middle=(entry+back)/2;
        box({0,level-.48f,middle},14.8f,.96f,15,board);
        box({7.13f,level+4.8f,middle},.54f,9.6f,15,ash);
        box({-7.13f,level+4.8f,15.15f},.54f,9.6f,6.3f,ash);
        box({-7.13f,level+4.8f,24.35f},.54f,9.6f,5.3f,ash);
        arch({-7.13f,level+2.51f,sideDoor},along(),1.7f,1.56f,7.09f,.54f,ash);
        for(float s:{-1.f,1.f}){
            box({-7.13f,level+1.27f,sideDoor+s*1.77f},.87f,2.54f,.29f,trim);
            box({s*2.25f,level+4.8f,entry},1.1f,9.6f,.54f,ash);
            box({s*6.62f,level+4.8f,entry},1.56f,9.6f,.54f,ash);
            box({s*4.32f,level+.58f,entry},3.04f,1.16f,.54f,ash);
            window(s*4.32f,entry,1.16f,5.72f,1.52f,1.98f,9.6f);
            box({s*1.8f,level+1.255f,entry},.38f,2.51f,1,trim);
            box({s*2.37f,level+5.11f,entry-.41f},.46f,10.22f,.61f,pale);
            cone({s*2.37f,level+10.22f,entry-.41f},1.85f,.355f,.012f,slate,5);
            // Doors folded against the returns, with the worn pushing plates exposed.
            box({s*1.627f,level+1.21f,12.97f},.104f,2.42f,1.65f,timber);
            for(float z:{12.34f,13.59f})box({s*1.559f,level+1.21f,z},.057f,2.37f,.124f,honey);
            for(float y:{.25f,.85f,2.19f})box({s*1.542f,level+y,12.96f},.05f,.127f,1.52f,honey);
            box({s*1.547f,level+1.23f,13.57f},.074f,.34f,.166f,brass);
            box({s*5.23f,level+4.8f,back},4.34f,9.6f,.54f,ash);
            V anchor(s*2.37f,level+7.33f,10.96f);
            line(anchor,anchor+along(.78f),.086f,bronze);
            m.pennant(world(anchor),-axis,1.38f,3.34f,blue,1);
            light({s*2.37f,level+2.79f,10.96f},4.47f,.19f);
            // Paired roof pitches and gable faces. Leave the nave open up to the ridge.
            V e(s*7.93f,level+9.5f,11.35f),peak(0,level+14.5f,11.35f);
            face(e,e+along(16.31f),peak+along(16.31f),peak,roof);
            line(e,e+along(16.31f),.23f,timber);
            for(float z:{entry,back}){
                V p(0,level+9.58f,z);
                m.triangle(world(p),world(p+side(s*7.43f)),world(p+up(4.92f)),plaster);
                line(p+side(s*7.43f),p+up(4.92f),.34f,timber);
                line(p,p+side(s*7.43f),.27f,timber);
                line(p+side(s*2.67f),p+side(s*2.67f)+up(3.16f),.168f,timber);
            }
            line(e,peak,.29f,timber);
        }
        arch({0,level+2.51f,entry},side(),1.7f,1.91f,2.46f,.54f,ash);
        window(0,entry,4.97f,7.15f,1.7f,1.92f,9.6f);
        box({0,level+.49f,back},6.12f,.98f,.54f,ash);
        window(0,back,.98f,6.08f,3.06f,3.07f,9.6f);
        m.lancet(world({0,level+10.19f,entry-.053f}),-axis,1.71f,2.8f);
        for(float z:{13.16f,16.35f,19.96f,23.57f,26.32f}){
            V a(0,level+8.39f,z);
            line(a-side(6.98f),a+side(6.98f),.236f,timber);
            for(float s:{-1.f,1.f}){
                line(a+side(s*7.22f)+up(1.31f),a+up(6.05f),.352f,timber);
                line(a+side(s*6.83f)-up(2.62f),a+side(s*3.31f),.205f,honey);
                line(a+side(3.52f*s),a+side(3.52f*s)+up(3.78f),.181f,timber);
            }
            line(a,a+up(5.87f),.213f,timber);
        }
        for(float z:{12.f,27.f}){
            line({0,level+14.1f,z},{0,level+15.77f,z},.115f,brass);
            m.globe(world({0,level+15.45f,z}),V(.189f),gold);
        }
        reading();
    }
    void vault(){
        // Two bays of evening study rooms span the public passage.
        box({-12.8f,level+8.01f,19.5f},10.8f,6.38f,15,plaster);
        box({-15.55f,level+2.43f,19.5f},5.3f,4.86f,15,ash);
        for(float z:{12.f,16.5f,23.5f,27.f}){
            arch({passage,level+2.48f,z},side(),2.1f,2.19f,2.4f,.54f,ash);
            for(float s:{-1.f,1.f}){
                box({passage+s*2.29f,level+1.25f,z},.59f,2.5f,.83f,trim);
                box({passage+s*2.29f,level+.28f,z},.77f,.56f,.95f,pale);
            }
        }
        for(float z:{14.3f,20.f,25.1f}){
            light({passage,level+3.34f,z},1.49f,.195f);
            if(z==20)m.lamps.push_back({world({passage,level+3.34f,z}),1.f});
        }
        box({-8.05f,level+2.43f,15.15f},1.3f,4.86f,6.3f,ash);
        box({-8.05f,level+2.43f,24.35f},1.3f,4.86f,5.3f,ash);
        box({-8.05f,level+4.55f,20},1.3f,.58f,3.4f,ash);
        for(float s:{-1.f,1.f}){
            float z=19.5f+s*7.5f;
            for(float x:{-10.22f,-14.99f})m.lancet(world({x,level+5.9f,z}),axis*s,2.56f,4.3f);
            box({-12.8f,level+5.24f,z},10.87f,.35f,.82f,timber);
            box({-12.8f,level+11.23f,z},11.5f,.23f,.82f,timber);
            for(float x:{-12.94f,-8.03f,-17.58f})box({x,level+8.28f,z},.19f,5.82f,.63f,timber);
            float x=-12.8f+5.9f*s;
            face({x,level+11.2f,11.22f},{x,level+11.2f,27.71f},{-12.8f,level+16.4f,27.71f},{-12.8f,level+16.4f,11.22f},roof);
            for(float end:{entry,back}){
                V p(-12.8f,level+11.2f,end);
                m.triangle(world(p),world(p+side(5.9f*s)),world(p+up(5.2f)),ash);
                line(p+side(5.9f*s),p+up(5.2f),.228f,timber);
            }
        }
        m.lancet(world({-12.8f,level+11.93f,11.92f}),-axis,1.63f,2.74f);
        for(float z:{12.86f,25.8f})m.vines(world({-8.94f,level+4.88f,z}),2.15f,5);
    }
    void tower(){
        V o(11.65f,level,13.65f);
        box({12.84f,level+3.7f,20.04f},10.88f,15.6f,13.92f,ash);
        box({12.84f,level+11.82f,20.04f},11.13f,.64f,14.5f,slate);
        // A slightly flared roof. Build regular facets in the local frame
        // so that the tracery sits on a flat, not a corner of the octagon.
        auto at=[&](int i,float r,float h){return o+disk((i-.5f)*pi/4)*r+up(h);};
        for(int i=0;i<8;i++){
            auto band=[&](float a,float b,float c,float d,Paint colour){
                face(at(i,a,b),at(i+1,a,b),at(i+1,c,d),at(i,c,d),colour);
            };
            band(4.64f,-2,4.64f,16.48f,ash);
            for(float y:{.35f,4.67f,10.1f,16.18f})band(4.78f,y,4.78f,y+.23f,pale);
            band(5.24f,16.47f,3.85f,18.19f,roof);
            band(3.85f,18.19f,.036f,27,roof);
            line(at(i,5.24f,16.47f),at(i,3.85f,18.19f),.114f,trim);
            line(at(i,3.85f,18.19f),at(i,.036f,27),.092f,trim);
            line(at(i,5.24f,16.47f),at(i+1,5.24f,16.47f),.27f,timber);
            line(at(i,4.67f,.42f),at(i,4.67f,16.4f),.18f,pale);
            if(i>=4||i==0){
                V d=disk(i*pi/4);
                for(float y:{.81f,5.44f,10.91f})
                    m.lancet(world(o+d*4.31f+up(y)),vec(d),y>10?2.63f:1.51f,y>10?4.63f:3.35f);
                m.vines(world(o+d*4.57f+up(10.73f)),2.85f,4);
            }
        }
        cone(o+up(26.45f),2.36f,.085f,.026f,brass);
        m.globe(world(o+up(27.4f)),V(.265f),brass);
        line(o+up(28)-side(.43f),o+up(28)+side(.43f),.072f,brass);
    }
    #include "azurite_yard.hpp"
    void build(){
        size_t first=m.tris.size();
        auto resume=m.seed;
        m.seed=901270;
        library();vault();tower();garden();
        m.seed=resume;
        printf("AZURITE book court %zu triangles\n",m.tris.size()-first);
    }
};
}
