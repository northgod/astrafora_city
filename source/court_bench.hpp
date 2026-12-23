    // Only on the afternoon of chapter 16. Everything rests on the slats
    // or leans against the end of the bench, outside the walking strip.
    void departureBench(V p){
        using loom::pack;
        auto block=[&](float x,float h,float z,float w,float tall,float d,Paint c){
            box(p.x+x,p.y+h,p.z+z,w,tall,d,c);
        };
        const Paint leather(0x72402b,Fabric),hide(0x492e28,Fabric),canvas(0x486664,Fabric);
        // Survey map. Folded in thirds, then across the centre. The paper
        // rises a few millimetres along each old fold and curls at the corners.
        auto sheet=[&](float u,float v,float h){
            float x=(.5f-v)*.445f,z=(.5f-u)*.636f;
            return p+V(x-.012f-.075f*z,h,z+.075f*x);
        };
        auto page=[&](int j,int k){
            float h=.004f+.0018f*(k==2)+.008f*(j==2)+.004f*(j==4)
                +.013f*((j==0||j==6)&&(k==0||k==4));
            return world(sheet(j/6.f,k/4.f,h));
        };
        for(int j=0;j<6;j++)for(int k=0;k<4;k++){
            float a=j/6.f,b=(j+1)/6.f,c=k/4.f,d=(k+1)/4.f;
            m.quad(page(j,k),page(j+1,k),page(j+1,k+1),page(j,k+1),ivory);
            printPair(m.tris.size()-2,loom::FieldMap,pack(a,c),pack(b,c),pack(b,d),pack(a,d));
        }
        // Fixed loupe over the small bridge. Reuse the source UVs at
        // 1.85x on a shallow convex cap; no second bitmap or refraction pass.
        constexpr float u=.804f,v=.682f;
        V lens=sheet(u,v,.015f);
        auto lensUV=[u,v](V r){
            float dz=(r.z-.075f*r.x)/1.005625f,dx=r.x+.075f*dz;
            return loom::pack(u-dz/(.636f*1.85f),v-dx/(.445f*1.85f));
        };
        for(int i=0;i<24;i++){
            V a=disk(i*tau/24),b=disk((i+1)*tau/24);
            V x=a*.066f,z=b*.066f;
            m.triangle(world(lens+up(.013f)),world(lens+x),world(lens+z),
                       loom::encode(loom::FieldMap,{pack(u,v),lensUV(x),lensUV(z)}));
            beam(lens+a*.07f,lens+b*.07f,.012f,brass);
            if(!(i%3))beam(lens+a*.055f+up(.006f),lens+a*.07f+up(.006f),.0024f,gold);
        }
        for(int i=0;i<6;i++)
            beam(lens+disk(.17f*i+.35f)*.054f+up(.004f),
                 lens+disk(.17f*i+.52f)*.054f+up(.004f),.0019f,ceramic);
        V shaft=unit(V(.37f,0,-1));
        beam(lens+shaft*.069f,lens+shaft*.238f,.028f,walnut);
        for(float t:{.09f,.216f})beam(lens+shaft*t,lens+shaft*(t+.011f),.035f,brass);

        // A well-used shoulder bag. A soft gusset, folded flap and two
        // independent belts keep the corners distinct at grazing angles.
        constexpr float bag=.793f;
        block(.039f,.207f,bag,.301f,.398f,.546f,leather);
        for(float s:{-1.f,1.f}){
            orb(p+V(.051f,.209f,bag+s*.256f),{.145f,.201f,.073f},hide);
            block(-.127f,.114f,bag+.119f*s,.073f,.155f,.213f,leather);
            block(-.16f,.164f,bag+.119f*s,.025f,.068f,.219f,hide);
        }
        block(.022f,.412f,bag,.35f,.042f,.567f,hide);
        block(-.143f,.324f,bag,.038f,.185f,.557f,leather);
        block(-.164f,.23f,bag,.008f,.016f,.543f,bronze);
        for(float s:{-1.f,1.f}){
            float z=bag+.176f*s;
            block(-.175f,.245f,z,.018f,.327f,.04f,hide);
            block(-.187f,.207f,z,.014f,.052f,.063f,brass);
            block(-.195f,.207f,z,.004f,.035f,.044f,hide);
            block(-.20f,.209f,z,.007f,.009f,.035f,gold);
            block(.008f,.436f,z,.358f,.011f,.04f,hide);
            for(float h:{.122f,.15f,.352f})orb(p+V(-.186f,h,z),.006f,brass);
        }
        auto strap=[&](float t){return p+V(.092f-.102f*sinf(pi*t),.319f+.323f*sinf(pi*t),bag+.317f*cosf(pi*t));};
        for(int i=0;i<16;i++){
            V a=strap(i/16.f),b=strap((i+1)/16.f);
            m.quad(world(a-side(.021f)),world(b-side(.021f)),world(b+side(.021f)),world(a+side(.021f)),leather);
        }
        V badge=p+V(-.166f,.319f,bag);
        for(int j=0;j<8;j++){
            float a=j*pi/4;
            V u(0,sinf(a),cosf(a)),v(0,cosf(a),-sinf(a));
            m.triangle(world(badge-v*.011f),world(badge+u*(j%2?.028f:.052f)),world(badge+v*.011f),gold);
        }
        // A rolled sleeping blanket secured with two worn leather straps.
        V roll=p+V(.061f,.147f,-.922f);
        auto wrap=[&](float a,float b,float r,Paint paint){
            m.rod(world(roll+along(a)),world(roll+along(b)),r,paint,18);
        };
        wrap(-.376f,.376f,.146f,canvas);
        for(float s:{-1.f,1.f}){
            float z=.232f*s;
            wrap(z-.025f,z+.025f,.151f,hide);
            wrap(.336f*s-.008f,.336f*s+.008f,.147f,linen);
            block(-.086f,.164f,z-.922f,.029f,.061f,.066f,brass);
            block(-.103f,.164f,z-.922f,.011f,.044f,.047f,leather);
            for(int i=0;i<38;i++){
                auto turn=[&](int j){
                    float r=.014f+.0033f*j;
                    return roll+V(cosf(j*.395f)*r,sinf(j*.395f)*r,.377f*s);
                };
                beam(turn(i),turn(i+1),.009f,green*.67f);
            }
        }
        // A cloth-wrapped refectory parcel with a short knotted tape.
        block(-.013f,.083f,1.315f,.277f,.156f,.246f,ivory);
        block(-.013f,.154f,1.315f,.288f,.039f,.253f,linen);
        block(-.013f,.091f,1.315f,.297f,.18f,.015f,wine);
        block(-.013f,.091f,1.315f,.014f,.183f,.257f,wine);
        for(float s:{-1.f,1.f})
            orb(p+V(-.018f,.191f,1.315f+s*.027f),{.023f,.015f,.035f},wine);
        V staff=gardenPoint(5.58f,-18.86f,.009f);
        // Rest the shaft on the top arris of the last slat even when the
        // pavement at the ferrule is lower than the bench footings.
        V rest=p+V(-.181f,0,-1.583f);
        V tip=staff+(rest-staff)*(1+1.152f/(p.y-staff.y));
        auto rod=[&](float a,float b,float r,Paint c){
            m.rod(world(mix(staff,tip,a)),world(mix(staff,tip,b)),r,c,9);
        };
        rod(0,1,.022f,ash);rod(0,.046f,.026f,bronze);rod(.632f,.779f,.028f,hide);
        for(float t:{.627f,.783f,.926f,.948f,.99f})rod(t,t+.009f,.032f,brass);
        orb(tip,{.047f,.066f,.047f},walnut);
    }
