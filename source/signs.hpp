#pragma once
// Each shop is addressed by its trade, independently of its street number.
// Drawings are in a 100 x 100 field. The print is identical when approached from either direction.
enum Trade { Bakery, MilkCafe, Smith, Guild, Kitchen, Bindery, Remedies, Flowers, Orrery, Trades };
enum Fitting { SignBase=PatternCount, Bracket=SignBase+Trades, Crown, Garland, LanternFrame, TotalForms };
static_assert(TotalForms<=MaxForms);
struct Livery {
    const char* name;
    unsigned enamel,paint,canvas,light;
};
constexpr Livery livery[Trades]={
    {"Honey and wheat", 0x842632,0x85352a,0xc63f34,0xffdd9e},
    {"Miru - white cat",0x174e55,0x357369,0x32958b,0xf9e1b2},
    {"Hearth and anvil",0x262739,0x3d3843,0x913724,0xd69356},
    {"Merchants balance",0x1c326a,0x223d62,0x2c508a,0xe2bb71},
    {"Supper bowl",0x78301a,0x445740,0xaf4a20,0xf7c574},
    {"Park bindery",0x473051,0x63334d,0x825476,0xffdaa0},
    {"Mortar and vial",0x153e36,0x2e5742,0x749535,0xf6e8b5},
    {"Petals",0x772f57,0x4b6659,0xc85c77,0xffedda},
    {"Starlight instruments",0x1b324c,0x244e6b,0x40648b,0xfee3a8}
};
struct Front {
    V origin,f; float width=0;
    V pt(float a,float b,float c)const{return origin+rightOf(f)*a+up(b)+f*c;}
    V board()const{return pt(-width*.332f,3.043f,2.09f);}
};
inline Front heroFront[Trades]{};
struct Printer:Press{
    const Paint ivory=Paint(0xfee9c6),gilt=Paint(0xe5ad52),brass=Paint(0xb57c37),
        bronze=Paint(0x3c4044),wood=Paint(0x513022);
    const Paint milk=Paint(0xffefd0),honey=Paint(0xffbf4b,Gilt),darkLine=Paint(0x2b1d27),
        jadeInk=Paint(0x68c292), vermilion=Paint(0xd9472a),coral=Paint(0xf97a74),
        glassInk=Paint(0x50cacc),clay=Paint(0xbc532e),leafInk=Paint(0x88aa46);
    void oval(float x,float y,float rx,float ry,float z,Paint color,float angle=0,int n=20){
        std::vector<V> edge;
        V u=polar(angle)*rx,v=ortho(polar(angle))*ry;
        for(int i=0;i<n;i++)edge.push_back(xy(x,y)+u*cosf(tau*i/n)+v*sinf(tau*i/n));
        die(edge,z,color);
    }
    void stroke(float x,float y,float a,float b,float width,float z,Paint col){
        V u=xy(x,y),v=xy(a,b),q=unit(ortho(v-u))*(.5f*width);
        die({u+q,u-q,v-q,v+q},z,col);
    }
    void lozenge(float x,float y,float r,float z,Paint col){
        die({xy(x-r,y),xy(x,y+r*1.36f),xy(x+r,y),xy(x,y-r*1.36f)},z,col);
    }
    void leaf(V p,V q,float width,float z,Paint col){
        V d=q-p,t=unit(ortho(d))*width;
        die({p,p+d*.39f+t,p+d*.69f+t*.77f,q,p+d*.65f-t*.77f,p+d*.31f-t},z,col);
    }
    void steam(float x,float y,float z){
        bend(xy(x,y),xy(x+4,y+5),xy(x,y+9),2.6f,0,2*z,milk);
        bend(xy(x,y+9),xy(x-4,y+13),xy(x+1,y+17),2.6f,0,2*z,milk);
    }
    void loaf(){
        oval(0,0,23,12,.28f,milk);oval(0,1,21.7f,10.3f,.32f,honey);
        for(float i:{-11.f,0.f,11.f}){
            leaf(xy(i-5,9),xy(i+3,-3),2,.38f,clay);
            leaf(xy(i-3,9),xy(i+4,-2),1,.4f,milk);
        }
        for(float s:{-1.f,1.f}){
            bend(xy(s*1,-20),xy(32*s,-17),xy(28*s,8),1.5f,0,.53f,gilt);
            for(int i=0;i<5;i++){
                float t=-1.28f+.3f*i;
                V p=xy(28*cosf(t)*s,19*sinf(t));
                leaf(p,p+xy((5-5*sinf(t))*s,-4.f+5*i/3),1.95f,.31f,honey);
            }
        }
        for(float s:{-1.f,1.f}){oval(5*s,19,5,2.9f,.31f,milk,s*.5f);oval(s*2.8f,14,2.7f,1.7f,.342f,bronze);}
        oval(0,16,3.2f,5,.33f,honey);
        block(0,16,6.2f,1.5f,0,.73f,bronze);
    }
    void cat(){
        ring(17,-11,7,3,0,.6f,honey,0,0,22);
        die({xy(-18,-4),xy(18,-4),xy(16,-15),xy(9,-22),xy(-9,-22),xy(-16,-15)},.32f,ivory);
        oval(0,-23,22,2.1f,.36f,honey);
        stroke(-17,-9,17,-9,2,.34f,vermilion);star(0,-14,6,0,.43f,brass);
        oval(0,8,17,13,.3f,milk);
        for(float s:{-1.f,1.f}){
            die({xy(s*17,9),xy(s*16,26),xy(s*5,18)},.32f,milk);
            die({xy(s*14,15),xy(s*15,23),xy(s*9,18)},.332f,coral);
            oval(7*s,8,3.7f,4,.36f,darkLine);oval(7*s,8,3.25f,3.55f,.37f,honey);
            oval(7*s,8,1.47f,3,.38f,darkLine);oval(7*s+.8f,9.5f,.86f,.86f,.395f,milk);
            for(float j:{-1.f,1.f})stroke(12*s,5+j,24*s,5+j*3,.88f,.355f,honey);
            oval(s*11,-4,4.52f,3.32f,.39f,milk);
        }
        die({xy(-2,5),xy(2,5),xy(0,2)},.37f,coral);
        for(float d:{-1.f,1.f})bend(xy(0,2.6f),xy(2*d,.2f),xy(4*d,2.4f),.99f,0,.775f,darkLine);
    }
    void anvil(){
        die({xy(-20,-1),xy(23,-1),xy(21,-9),xy(13,-10),xy(-15,-10),xy(-28,-3)},.31f,ivory);
        block(8,-1,30,3,0,.67f,honey);
        die({xy(-8,-9),xy(11,-9),xy(8,-14),xy(16,-20),xy(-14,-20),xy(-6,-14)},.299f,ivory);
        block(1,-21,33,3.2f,0,.66f,gilt);
        die({xy(-10,2),xy(-14,10),xy(-13,17),xy(-8,11),xy(0,25),xy(7,14),xy(10,18),xy(13,11),xy(10,3)},.27f,vermilion);
        die({xy(-6,2),xy(-7,10),xy(-3,8),xy(2,18),xy(7,10),xy(6,2)},.33f,honey);
        for(float d:{-1.f,1.f}){lozenge(19*d,14,2.85f,.32f,honey);lozenge(24*d,9,1.27f,.31f,ivory);}
    }
    void scales(){
        block(0,0,3.5f,42,0,.62f,honey);star(0,21,8,0,.413f,honey);
        stroke(-25,10,25,10,3,.318f,honey);block(0,-21,22,3,0,.61f,milk);
        die({xy(-8,-20),xy(0,-11),xy(8,-20)},.316f,honey);
        for(float d:{-1.f,1.f}){
            float x=17*d;
            for(float u:{-1.f,1.f})stroke(x,11,x+u*9,-6,1.52f,.27f,ivory);
            oval(x,10,2.6f,2.6f,.35f,honey);
            die({xy(x-10,-5),xy(x+10,-5),xy(x+6,-11),xy(x,-13),xy(x-6,-11)},.324f,honey);
            stroke(x-10,-5,x+10,-5,2.2f,.36f,ivory);
        }
        oval(0,10,3.42f,3.42f,.366f,milk);
        oval(0,10,2,2,.38f,vermilion);
    }
    void stew(){
        for(float x:{-10.f,0.f,10.f})steam(x,x==0?7.f:5.f,.337f);
        die({xy(-24,0),xy(24,0),xy(20,-10),xy(10,-18),xy(-10,-18),xy(-20,-10)},.31f,milk);
        oval(0,0,25,4,.33f,honey);oval(0,.7f,22,2.74f,.35f,clay);
        stroke(-12,-20,12,-20,3,.342f,honey);
        stroke(-21,-7,21,-7,3,.36f,jadeInk);
        for(float s:{-1.f,1.f})leaf(xy(16*s,2),xy(28*s,16),3,.34f,leafInk);
    }
    void folio(){
        for(float s:{-1.f,1.f}){
            die({xy(0,10),xy(25*s,16),xy(26*s,-15),xy(0,-20)},.27f,gilt);
            die({xy(0,11),xy(12*s,17),xy(22*s,18),xy(22*s,-12),xy(10*s,-13),xy(0,-18)},.3f,milk);
            for(int j=0;j<4;j++){
                float y=6.f-j*4.1f;
                stroke(s*4,y,s*18,y+3.48f,1.46f,.369f,wood);
            }
        }
        stroke(0,11,0,-19,1.21f,.34f,brass);
        block(10,-10,4,18,0,.77f,vermilion);star(0,21,7,0,.43f,honey);
    }
    void vial(){
        oval(0,-7,16,16,.278f,ivory);
        block(0,9,13,22,0,.538f,ivory);block(0,19,17,4,0,.604f,milk);
        block(0,23,11,4,0,.53f,brass);
        oval(0,-7,13.7f,13.7f,.29f,glassInk);
        die({xy(-13,-6),xy(-4,-9),xy(13,-4),xy(11,-14),xy(5,-19),xy(-6,-19),xy(-11,-14)},.331f,Paint(0x2179a8));
        for(float s:{-1.f,1.f}){
            leaf(xy(s*13,0),xy(s*22,16),3.77f,.33f,leafInk);
            leaf(xy(s*14,-6),xy(s*27,5),3.13f,.32f,jadeInk);
        }
        oval(-6,0,2.9f,2.9f,.374f,milk);star(3,-10,7,0,.46f,milk);
    }
    void petals(){
        for(float s:{-1.f,1.f})leaf(xy(0,-15),xy(24*s,-12),5.22f,.274f,jadeInk);
        block(0,-17,2.48f,13,0,.55f,honey);
        for(int j=0;j<8;j++){
            V u=polar(tau*j/8);
            oval(u.x*12,6+u.y*12,9.33f,6,.31f,j%2?coral:milk,tau*j/8,14);
        }
        oval(0,6,7.76f,7.76f,.328f,clay);
        oval(0,6,6.6f,6.6f,.366f,honey);star(0,6,6,0,.429f,milk);
    }
    void astral(){
        ring(0,0,24,2.3f,0,.6f,honey);
        for(int i=0;i<12;i++){
            V v=polar(tau*i/12);
            stroke(v.x*19,v.y*19,v.x*23,v.y*23,i%3?1.42f:3,.32f,ivory);
        }
        std::vector<V> axis;
        V v=polar(.58f);
        for(int i=0;i<36;i++)axis.push_back(v*(32*cosf(i*tau/36))+ortho(v)*(11*sinf(i*tau/36)));
        strip(axis,2.29f,0,.49f,glassInk,true);
        star(0,0,17,0,.388f,honey);oval(0,0,4,4,.426f,honey);
        oval(25,17,4,4,.389f,milk);
    }
    void paint(){
        inks.resize(inkCount());
        for(int id=0;id<Trades;id++){
            start(Paint(livery[id].enamel));
            for(float d:{-1.f,1.f}){
                float edge=id==Smith||id==Kitchen?32.f:id==Bakery?31.f:37.f;
                lozenge(0,d*(edge-3),2,.28f,gilt);
                for(float k:{-1.f,1.f}){
                    float x=(id==Guild||id==Bindery)?26.f:31.f;
                    float y=id==Bakery?12.f:id==Remedies?5.f:id==Flowers?10.f:17.f;
                    oval(x*k,y*d,1.28f,1.28f,.28f,honey,0,8);
                }
            }
            switch(id){
            case Bakery:loaf();break;
            case MilkCafe:cat();break;
            case Smith:anvil();break;
            case Guild:scales();break;
            case Kitchen:stew();break;
            case Bindery:folio();break;
            case Remedies:vial();break;
            case Flowers:petals();break;
            case Orrery:astral();break;
            }
            commit(id);
        }
        Paint cream(0xffdf8b),border(0xe4a84f);
        for(int i=RoyalBlue;i<=Verdigris;i++){
            start(Paint(i==RoyalBlue?0x274b84:i==Madder?0xa53538:0x24715b));
            for(float side:{-1.f,1.f}){
                for(float x:{48.f,44.f})block(x*side,0,x==48?3.f:1,102,0,.5f,border);
                for(float y:{48.f,45.f})block(0,y*side,100,y==48?3.f:.76f,0,.5f,border);
                for(int j=0;j<13;j++)lozenge(side*41.2f,j*6.45f-39,1.07f,.43f,cream);
                for(float y:{-38.f,38.f}){
                    stroke(31*side,y,37*side,y,1.4f,.32f,border);
                    star(37*side,y,4,0,.42f,cream);
                }
                lozenge(0,side*32,2.1f,.69f,border);
            }
            // The canvas rectangles are roughly twice as long as they are wide.
            for(int j=0;j<2;j++){
                std::vector<V> ringPath;
                for(int k=0;k<84;k++)ringPath.push_back(polar(tau*k/84)*V(31.f-j*4,16.f-j*2,1));
                strip(ringPath,j?.84f:1.69f,0,.89f,cream,true);
            }
            for(int k=0;k<16;k++){
                V tip=polar(pi*k/8),across=ortho(tip);
                float r=k%2?18.f:(k%4?32.f:38.f);
                auto mark=[&](float a,float b){return (tip*a+across*b)*V(1,.53f,1);};
                die({mark(0,0),mark(7,-3),mark(r,0),mark(7,3)},.55f,k%2?border:cream);
            }
            oval(0,0,7,3.7f,.67f,border);oval(0,0,4.7f,2.44f,.77f,cream);
            commit(i);
        }
        for(int i=Duck;i<=Streamer;i++){
            start(Paint(0xffffff));
            Paint hem(0xd4b895),stitch(0xe7d8b6);
            if(i==Duck){
                for(float s:{1.f,-1.f})block(49*s,0,1.47f,101,0,.34f,stitch);
            }else{
                block(0,-42,101,5.7f,0,.5f,hem);
                block(0,-35,101,1.8f,0,.5f,hem);
                block(0,42,101,1.8f,0,.5f,stitch);
                for(int j=-2;j<=2;j++)lozenge(j*19.f,-27,2.7f,.38f,hem);
                if(i==Streamer)star(0,8,22,0,.48f,hem);
            }
            commit(i);
        }
        // A dry stamp of the loft's two ivory gores and copper hull. Leave
        // the atlas corners pure white for unprinted canvas and GLB solids.
        start(Paint(0xffffff));
        Paint sea(0x203d54),mist(0x76aaa0);
        constexpr float size=37.f;
        oval(0,0,size,size,1,sea,0,104);
        ring(0,0,size*.91f,2.16f,2,.2f,gilt,0,0,100);
        ring(0,0,size*.825f,.53f,2,.2f,ivory,0,0,100);
        sail::emblem([&](int k,V a,V b,V c,V d){
            if(k==2)die({a*size,b*size,c*size,d*size},4,gilt);
            else die({a*size,b*size,c*size},4,k?Paint(0xf1cf91):milk);
        });
        stroke(-14.9f,-22.45f,6.2f,-22.45f,1.36f,4,mist);
        stroke(-2.4f,-25.f,13.38f,-25.f,.82f,4,ivory);
        for(float s:{-1.f,1.f})star(s*31.98f,0,2.91f,5,.2f,milk);
        commit(White);
        mipmaps();
    }
};
struct ShopArt:Workshop{
    using Workshop::Workshop;
    const Paint honey=Paint(0xffbf4b,Gilt);
    // Extruded pieces: radial fan about an interior point.
    void die(const std::vector<V>& outline,float z,Paint color){
        V c=0;for(V v:outline)c+=v;c=c/float(outline.size());
        V t=along(z);
        V u=outline.back();
        for(V v:outline){
            m.triangle(c+t,u+t,v+t,color);m.triangle(c-t,v-t,u-t,color);
            m.quad(u-t,v-t,v+t,u+t,color*.78f);u=v;
        }
    }
    void stroke(float x,float y,float a,float b,float width,float z,Paint col){
        V u=xy(x,y),v=xy(a,b),q=unit(ortho(v-u))*(.5f*width);
        die({u+q,u-q,v-q,v+q},z,col);
    }
    void leaf(V p,V q,float width,float z,Paint col){
        V d=q-p,t=unit(ortho(d))*width;
        die({p,p+d*.39f+t,p+d*.69f+t*.77f,q,p+d*.65f-t*.77f,p+d*.31f-t},z,col);
    }
    void trade(int id){
        m.mapSize=128;
        std::vector<V> contour;
        if(id==Guild||id==Bindery){
            contour={xy(-35,32),xy(-19,36),xy(0,46),xy(19,36),xy(35,32),
                    xy(35,-20),xy(23,-34),xy(0,-45),xy(-23,-34),xy(-35,-20)};
        }else if(id==Smith||id==Kitchen){
            contour={xy(-29,37),xy(29,37),xy(44,22),xy(44,-22),
                    xy(29,-37),xy(-29,-37),xy(-44,-22),xy(-44,22)};
        }else{
            int sides=id==Flowers?80:48;
            for(int i=0;i<sides;++i){
                float a=tau*i/sides;
                float r=id==Flowers?(.94f+.061f*cosf(a*8)):1.f;
                contour.push_back(polar(a)*V(id==Remedies?37.f:44.f,id==Bakery?36.f:44.f,1)*r);
            }
        }
        // Solid edge, a raised brass lip, a narrow reveal and one flat face.
        // There are no closed plates hidden inside one another.
        V a=contour.back();
        for(V b:contour){
            for(float s:{1.f,-1.f}){
                auto band=[&](float u,float z,float v,float t,Paint c){
                    m.quad(a*u+along(s*z),b*u+along(s*z),b*v+along(s*t),a*v+along(s*t),c);
                };
                band(1.052f,.19f,1,.262f,brass);
                band(1,.262f,.949f,.262f,blue);
                band(.949f,.262f,.903f,.221f,honey);
                V k=along(s*.221f);
                m.triangle(k,a*.903f+k,b*.903f+k,Paint(0xffffff,InkBase+id));
            }
            m.quad(a*1.052f+along(.19f),a*1.052f-along(.19f),b*1.052f-along(.19f),b*1.052f+along(.19f),bronze);
            a=b;
        }
        finish();
    }
    void bracket(){
        m.mapSize=256;
        // 180 x 64. A curved iron brace below the hanging rail.
        block(0,29,180,4,0,.81f,bronze);
        block(-87,0,5,64,0,.93f,bronze);
        bend(xy(-85,-27),xy(-22,23),xy(73,27),4,0,.61f,bronze);
        ring(-59,9,15,3.33f,0,.72f,bronze,0,0,30);ring(-28,16,9.3f,2.5f,0,.63f,brass);
        star(-59,9,12,0,.48f,gilt);pin(84,25,4.5f,0,.9f,honey);
        finish();
    }
    void ridge(){
        m.mapSize=256;
        block(0,-20,100,4,0,.92f,brass);
        for(float x:{-36.f,0.f,36.f}){
            block(x,-8,3,25,0,.66f,bronze);
            ring(x,-6,8,2.62f,0,.57f,bronze,4,.24f,32);
            star(x,7,9,0,.44f,brass);
            pin(x,6,2.45f,0,.9f,honey);
        }
        for(float s:{-1.f,1.f})bend(xy(0,6),xy(s*18,-37),xy(s*36,5),2.91f,0,.54f,bronze);
        finish();
    }
    void garland(){
        m.mapSize=256;
        for(float s:{1.f,-1.f}){
            bend(xy(0,0),xy(18*s,-14),xy(47*s,6),1.43f,0,.45f,brass);
            for(int j=0;j<3;j++){
                float a=11.f+j*11,b=-5.f+j*1.14f;
                leaf(xy(a*s,b),xy((a+5)*s,b+10),2.49f,.31f,honey);
                leaf(xy(a*s,b),xy((a+11)*s,b-5),2.05f,.31f,ivory);
            }
        }
        star(0,0,11,0,.44f,gilt);pin(0,0,3,0,.96f,ivory);finish();
    }
    void lantern(){
        m.mapSize=256;
        for(float s:{-1.f,1.f}){
            stroke(s*39,-44,s*39,43,5,.4f,bronze);
            stroke(-40,s*41,40,s*41,5,.44f,brass);
            bend(xy(0,s*25),xy(41,s*5),xy(35,-s*38),3,0,.54f,bronze);
            bend(xy(0,s*25),xy(-41,s*5),xy(-35,-s*38),3,0,.54f,bronze);
        }
        ring(0,0,16,3.8f,0,.6f,bronze,4,.23f,28);
        star(0,0,12,0,.45f,gilt);
        finish();
    }
};
inline void prepareShops(){
    for(int j=0;j<Trades;j++)ShopArt(SignBase+j,livery[j].name,100,100).trade(j);
    ShopArt(Bracket,"Hanging bracket",180,64).bracket();
    ShopArt(Crown,"Ridge lilies",100,44).ridge();
    ShopArt(Garland,"Laurel swags",100,28).garland();
    ShopArt(LanternFrame,"Lantern tracery",100,100).lantern();
    formCount=TotalForms;
}
