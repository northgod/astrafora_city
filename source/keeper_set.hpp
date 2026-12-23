// Inside WestWorks. Keep the narrow public bridge and its winches clear.
// The private landing and the things left there belong to the red house.
const Paint pine{0xb27947,Wood},honey{0xce935c,Wood},wine{0x922e28,Fabric},
    cushion{0x246769,Fabric},paper{0xf5d9a0,Plain},blueInk{0x273844,Plain},
    celadon{0x599795,Marble},ivory{0xffecc6,Marble},earth{0x57392a,Plain},
    clay{0xac5135,Brick},herb{0x578640,Leaf},leaflet{0x9eaf4b,Leaf};
void hoop(V p,V a,V b,float r,Paint c,int steps=16){
    V prev=p+a;
    for(int i=1;i<=steps;i++){
        float angle=i*(tau/steps);
        V q=p+a*cosf(angle)+b*sinf(angle);pin(prev,q,r,c,5);prev=q;
    }
}
void lathe(V a,float h,float r,float top,Paint c,int n=16){
    m.rod(w(a),w(a+up(h)),r,c,n,top);
}
void bloom(V p,float size,bool flowers){
    float r=.217f*size,h=.352f*size;
    lathe(p,h,r*.679f,r,clay);pin(p+up(.83f*h),p+up(h),r*1.134f,clay,12);
    pin(p+up(h),p+up(h+.008f),r*.92f,earth,14);
    for(int j=0;j<13;j++){
        float a=j*2.4f;
        V d=disk(a),f=disk(a+pi*.5f);
        V base=p+up(h)+d*(r*.49f),q=base+(d*(.064f+.069f*(j%3))+up(.18f+.066f*(j%5)))*size;
        pin(base,q,.009f*size,herb,4);
        for(int k=0;k<3;k++){
            float s=k==1?-1.f:1.f;
            V u=mix(base,q,.25f+.26f*k),end=u+(d*.136f+f*(s*.104f)+up(.04f))*size,
              mid=(u+end)*.5f+up(.047f*size),wide=(d*(-.036f*s)+f*.064f)*size;
            m.quad(w(u),w(mid+wide),w(end),w(mid-wide),k==1?herb:leaflet);
        }
        if(flowers&&j%2){
            for(int l=0;l<5;l++)m.globe(w(q+disk(l*tau/5)*(.042f*size)),V(.04f,.032f,.039f)*size,
                j%3?Paint(0xc62c25):Paint(0xffbc53),5,3);
            m.globe(w(q+up(.019f*size)),V(.026f*size),gold,5,3);
        }
    }
}
// Low rush back, a patched cushion and planed armrests. Faces -z.
void easyChair(V p){
    for(float s:{-1.f,1.f}){
        for(float v:{-1.f,1.f}){
            V leg=p+V(.306f*s,0,.252f*v);
            bar(leg+V(.041f*s,0,.067f*v),leg+up(.707f),.068f,oak);
            box(leg+up(.394f),.093f,.133f,.092f,pine);
        }
        bar(p+V(.298f*s,.401f,.211f),p+V(.311f*s,1.182f,.426f),.074f,wood);
        box(p+V(.321f*s,.686f,.016f),.117f,.067f,.734f,honey);
        box(p+V(.321f*s,.724f,-.128f),.089f,.009f,.303f,pine);
        bar(p+V(.337f*s,.19f,-.291f),p+V(.337f*s,.19f,.302f),.038f,wood);
    }
    for(int k=-3;k<=3;k++){
        float top=1.201f-.013f*k*k;
        bar(p+V(k*.076f,.47f,.229f),p+V(k*.089f,top,.418f),.056f,pine);
    }
    box(p+V(0,.407f,0),.675f,.088f,.612f,oak);
    box(p+V(0,.496f,-.016f),.58f,.108f,.54f,cushion);
    box(p+V(0,1.142f,.404f),.692f,.091f,.082f,honey);
    m.beam(w(p+V(0,.612f,.222f)),w(p+V(0,1.05f,.338f)),.118f,.526f,cushion,x);
    for(float s:{-1.f,1.f}){
        for(float h:{.155f,.184f}){
            bar(p+V(s*h,.554f,-.269f),p+V(s*h,.554f,.241f),.008f,paper);
            bar(p+V(s*h,.612f,.162f),p+V(s*h,1.051f,.277f),.009f,paper);
        }
        pin(p+V(s*.29f,1.13f,.352f),p+V(s*.29f,1.13f,.369f),.017f,brass);
    }
    box(p+V(.212f,.497f,-.289f),.085f,.061f,.009f,Paint(0x62857a,Fabric));
}
void ledger(V p,float k,bool diary){
    for(float s:{-1.f,1.f}){
        V a=p+up(.029f*k),b=a+V(.216f*s,.021f,0)*k;
        m.beam(w(p),w(p+V(.229f*s,.018f,0)*k),.018f*k,.312f*k,wine,z);
        m.beam(w(a),w(b),.035f*k,.29f*k,paper,z);
        for(int i=0;i<16;i++){
            float t=diary&&i%5==0?.078f:.141f+.013f*sinf(i*5.8f+s);
            V start=a+V(.029f*s,.021f,-.115f+i*.015f)*k;
            // Break the ruled lines into ink strokes on the actual page.
            for(int j=0;j<5;j++){
                float u=j*t/5,v=u+t*(.12f+.062f*sinf(j*7.3f+i*1.13f));
                bar(start+V(s*u,.096f*u,0)*k,start+V(s*v,.096f*v,.0008f*sinf(i+j*2.f))*k,
                    k*(i%5?.0019f:.0032f),i%5?Paint(0x786955):wine);
            }
        }
        for(int i=0;i<3;i++)
            bar(b+V(0,-.014f+.009f*i,-.14f)*k,b+V(0,-.014f+.009f*i,.139f)*k,.0025f*k,Paint(0xb18c6a));
    }
    box(p+V(0,.048f,.108f)*k,.016f*k,.005f*k,.221f*k,wine);
    if(!diary){
        V stem=p+V(-.139f,.068f,-.137f)*k;
        pin(stem,stem+V(.101f,.006f,.229f)*k,.003f*k,herb);
        for(int i=0;i<6;i++){
            V a=stem+V(.013f*i,.009f,.026f*i)*k;
            m.triangle(w(a),w(a+V(i%2?-.043f:.048f,0,.027f)*k),w(a+V(.012f,0,.033f)*k),herb);
        }
    }
}
void tea(V p,bool pot){
    if(pot){
        lathe(p,.156f,.112f,.131f,celadon);lathe(p+up(.156f),.114f,.131f,.079f,celadon);
        pin(p+up(.266f),p+up(.286f),.096f,ivory,14);
        m.globe(w(p+up(.307f)),V(.035f),brass);
        m.rod(w(p+V(.09f,.112f,0)),w(p+V(.231f,.253f,0)),.052f,celadon,10,.023f);
        hoop(p+V(-.128f,.158f,0),side(.074f),up(.078f),.017f,celadon);
    }else{
        lathe(p,.018f,.075f,.122f,ivory);lathe(p+up(.019f),.112f,.061f,.083f,ivory);
        for(float h:{.048f,.111f})pin(p+up(h),p+up(h+.009f),.063f+h*.19f,celadon,15);
        pin(p+up(.13f),p+up(.135f),.073f,Paint(0x75371b),24);
        hoop(p+up(.134f),side(.079f),along(.079f),.0064f,ivory,24);
        hoop(p+V(.084f,.082f,0),side(.034f),up(.04f),.01f,ivory,10);
    }
}
void table(V p,float a,float h,float b){
    box(p+up(h-.05f),a,.099f,b,pine);box(p+up(h-.14f),a-.089f,.118f,b-.09f,wood);
    for(float s:{-1.f,1.f})for(float v:{-1.f,1.f}){
        V leg=p+V((a/2-.081f)*s,0,(b/2-.081f)*v);
        box(leg+up(h*.46f),.076f,h*.92f,.076f,oak);
        pin(leg+up(h*.13f),leg+up(h*.21f),.062f,wood);
    }
}
void tackle(){
    using namespace angling;
    auto rodPoint=[](float u){
        V a=mix(V(13.141f,1.714f,12.56f),V(12.18f,2.428f,8.34f),u);
        return a+up(.218f*4*u*(1-u));
    };
    for(int i=0;i<18;i++){
        float u=i/18.f,v=(i+1)/18.f;
        V a=rodPoint(u),b=rodPoint(v);
        m.rod(w(a),w(b),.026f-.018f*u,i<3?oak:honey,8,.026f-.018f*v);
        if(i%3==2){
            pin(mix(a,b,.81f),b,.031f-.018f*u,tar);
            pin(mix(a,b,.9f),mix(a,b,.95f),.032f-.018f*u,brass);
        }
    }
    V spool=rodPoint(.133f)-up(.094f);
    pin(spool-side(.044f),spool+side(.044f),.078f,rope,12);
    for(float s:{-1.f,1.f})pin(spool+side(s*.044f),spool+side(s*.06f),.094f,brass,12);
    pin(spool+side(.072f),spool+side(.081f),.069f,iron,12);
    pin(spool+V(.062f,.052f,0),spool+V(.126f,.052f,0),.013f,wood);
    V support=rodPoint(.302f);
    pin({support.x,deck-.07f,support.z},support-up(.099f),.038f,oak);
    for(float q:{-1.f,1.f})pin(support-up(.135f),support+V(.067f*q,.063f,0),.02f,brass);
    pin(rodPoint(0),{13.141f,deck,12.56f},.047f,wood);
    auto bind=[&](size_t start,V p,int j){
        if(!m.staticExport)m.hands.push_back({start,m.tris.size(),p,up(),float(j),1,0,angling::tackle,false,travel});
    };
    // Hand-painted cork: scarlet tip, two fine counting bands, dark keel.
    V pivot=bob();
    size_t start=m.tris.size();
    auto stripe=[&](float lo,float hi,float r1,float r2,Paint c){
        m.rod(pivot+up(lo),pivot+up(hi),r1,c,16,r2);
    };
    Paint scarlet(0xeb351e,Plain);
    stripe(-.149f,-.055f,.009f,.014f,tar);
    stripe(-.055f,.015f,.014f,.046f,wood);
    stripe(.015f,.036f,.046f,.049f,scarlet);
    stripe(.036f,.068f,.049f,.042f,ivory);
    stripe(.068f,.088f,.042f,.029f,scarlet);
    stripe(.088f,.108f,.029f,.011f,scarlet);
    stripe(.108f,.136f,.011f,.009f,iron);
    stripe(.136f,.151f,.01f,.009f,paper);
    stripe(.151f,.179f,.01f,.009f,scarlet);
    m.globe(pivot+up(.181f),V(.014f),scarlet);
    bind(start,pivot,0);
    for(int i=1;i<=sections;i++){
        V a=rest(i-1),b=rest(i);
        start=m.tris.size();m.rod(a,b,.00146f,Paint(0xd3cdaf),5);
        bind(start,a,i);
    }
}
void creel(V p){
    // Open willow basket, broad belly below the surface and narrow mouth.
    for(int i=0;i<16;i++){
        float r=.246f-.0087f*i;
        pin(p+up(i*.034f),p+up(i*.034f+.033f),r,i%3?pine:rope,17);
    }
    for(int i=0;i<15;i++){
        V d=disk(i*tau/15);
        pin(p+d*.251f,p+up(.55f)+d*.121f,.012f,oak,5);
    }
    pin(p+up(.54f),p+up(.55f),.111f,tar,14);
    hoop(p+up(.554f),side(.124f),along(.124f),.021f,rope);
    hoop(p+up(.545f),side(.115f),up(.166f),.015f,oak);
}
void net(V p){
    V c=p+V(.72f,1.91f,0);
    pin(p,c,.025f,honey);
    hoop(c,side(.294f),up(.327f),.023f,oak,20);
    for(int i=-4;i<=4;i++){
        float q=i*.21f,a=sqrtf(1-q*q);
        for(float s:{-1.f,1.f}){
            V mid=c+V(.294f*q,-.058f,.132f*a);
            pin(c+V(.294f*q,.327f*s*a,0),mid,.004f,rope,4);
            pin(c+V(.294f*s*a,.327f*q,0),c+V(0,.327f*q-.058f,.132f*a),.004f,rope,4);
        }
    }
}
// A hand-carved trout over the cot. The pale notches along the lower
// rail mark the lengths of memorable catches. The box is 1.16 m across.
void trophy(){
    V centre(-4.181f,6.545f,20.424f);
    box(centre,.106f,.692f,1.243f,oak);
    box(centre+side(.059f),.037f,.587f,1.149f,Paint(0x31474a,Wood));
    for(float j:{-1.f,1.f}){
        box(centre+V(.089f,.293f*j,0),.029f,.022f,1.17f,brass);
        box(centre+V(.089f,0,.577f*j),.029f,.608f,.019f,brass);
        pin(centre+along(.44f*j)+up(.337f),centre+up(.557f),.011f,tar);
    }
    for(float a:{-.432f,-.25f,-.083f,.036f,.145f,.218f,.366f,.418f,.465f})
        box(centre+V(.057f,-.311f,a),.021f,.058f,.009f,honey);
    auto p=[&](float u,float h,float d=.112f){return w(centre+V(d,h,u));};
    Paint olive(0x859057,Wood),scale(0xe2ac57,Wood),fin(0xc16e38,Wood);
    m.triangle(p(.235f,0),p(.52f,.15f),p(.46f,-.013f),fin);
    m.triangle(p(.235f,0),p(.46f,-.013f),p(.535f,-.113f),fin);
    m.triangle(p(-.134f,.1f),p(.029f,.211f),p(.107f,.09f),olive);
    m.triangle(p(-.215f,-.082f),p(-.048f,-.221f),p(-.086f,-.054f),fin);
    for(int j=0;j<14;j++){
        auto body=[](float i){return .032f+.102f*sinf(pi*i/14);};
        float u=-.489f+j*.061f,v=u+.061f,a=body(float(j)),b=body(j+1.f);
        m.quad(p(u,a),p(v,b),p(v,0,.165f),p(u,0,.165f),olive);
        m.quad(p(u,0,.165f),p(v,0,.165f),p(v,-b),p(u,-a),scale);
        if(j>2&&j<11)m.rod(p(u,.04f,.143f),p(u,.04f,.162f),.009f,j%3?tar:wine,6);
    }
    m.rod(p(-.38f,.024f,.149f),p(-.38f,.024f,.177f),.018f,gold,10);
    m.rod(p(-.38f,.024f,.178f),p(-.38f,.024f,.182f),.011f,tar,8);
}
void watchRoom(){
    trophy();
    constexpr float y=4.812f;
    const Paint rug(0x963f30,Fabric),rugEdge(0xd99b51,Fabric),bottle(0x284942,Metal);
    // The copy in use sits in daylight. Bundles of older water readings
    // increase in height and change colour as the bindings are replaced.
    table({.634f,y,20.917f},.842f,.802f,2.414f);
    ledger({.564f,y+.817f,20.711f},1.38f,true);
    tea({.581f,y+.804f,20.092f},false);
    pin({.851f,5.617f,20.311f},{.851f,5.746f,20.311f},.06f,bottle,10);
    pin({.851f,5.719f,20.311f},{.851f,5.766f,20.311f},.046f,brass);
    pin({.851f,5.742f,20.311f},{.673f,6.068f,20.423f},.008f,tar);
    m.rod(w({.762f,5.913f,20.369f}),w({.658f,6.134f,20.445f}),.036f,paper,6,.001f);
    // Small brass chart drum, coloured stylus on a pivot and a winding key.
    V drum(.691f,5.657f,21.603f);
    box(drum,.47f,.093f,.683f,oak);
    pin(drum-along(.331f)+up(.256f),drum+along(.331f)+up(.256f),.156f,paper,20);
    for(float s:{-1.f,1.f}){
        V centre=drum+up(.256f)+along(s*.319f);
        pin(centre-along(.014f),centre+along(.014f),.183f,brass,16);
        pin(centre,centre+along(.077f*s),.042f,patina,10);
        bar(centre+along(s*.047f),centre+V(0,-.327f,.047f*s),.053f,patina);
    }
    for(int i=0;i<10;i++){
        float h=pi*.4f+i*.241f;
        V v=drum+V(.158f*cosf(h),.256f+.158f*sinf(h),0);
        pin(v-along(.298f),v+along(.298f),.002f,Paint(0xaa9879),4);
    }
    V nib=drum+V(-.151f,.312f,-.29f);
    for(int i=1;i<=22;i++){
        float h=.026f*sinf(i*.35f)+.008f*sinf(2.161f*i);
        V b=drum+V(-.151f+h*.43f,.312f+h,-.29f+.026f*i);
        pin(nib,b,.005f,wine,4);nib=b;
    }
    pin(drum+V(-.214f,.024f,.275f),nib,.017f,brass);
    for(float s:{-1.f,1.f})for(float j:{-1.f,1.f})bar({-.341f+s*.181f,y,20.615f+j*.211f},
        {-.341f+s*.142f,y+.494f,20.615f+j*.163f},.064f,oak);
    lathe({-.341f,y+.458f,20.615f},.101f,.291f,.304f,wood);
    // Cupboard under the eaves, one shelf for spare crockery.
    V cabinet(-1.235f,y,22.563f);
    for(float s:{-1.f,1.f})box(cabinet+V(s*1.247f,1.372f,0),.104f,2.746f,.583f,oak);
    box(cabinet+V(0,1.353f,.243f),2.53f,2.66f,.059f,tar);
    for(int k=0;k<=5;k++)box(cabinet+up(k*.514f+.117f),2.678f,.081f,.596f,wood);
    box(cabinet+up(.571f),2.475f,.977f,.563f,wood);
    for(int i=-2;i<=2;i++){
        box(cabinet+V(i*.468f,.59f,-.302f),.429f,.795f,.103f,pine);
        pin(cabinet+V(i*.468f,.78f,-.326f),cabinet+V(i*.468f,.78f,-.401f),.036f,brass,8);
    }
    const Paint bindings[]={wine,oak,Paint(0x3c6555,Fabric),Paint(0x70412c),Paint(0x395169,Fabric)};
    for(int k=2;k<5;k++){
        V shelf=cabinet+up(.161f+k*.514f);
        for(int j=0;j<20;j++){
            if(k==2&&j>=10)break;
            if(k==4&&j>15)break;
            float h=.361f+.053f*sinf(j*.932f+k*2.3f);
            V p=shelf+V(-1.116f+.117f*j,h*.5f,-.062f+.019f*sinf(5.93f*j));
            box(p,.108f,h,.376f,bindings[(j/3+k)%5]);
            for(float s:{-1.f,1.f})box(p+V(0,h*s*.394f,-.194f),.104f,.018f,.019f,brass);
            box(p+V(0,h*.077f,-.197f),.074f,.088f,.011f,paper);
        }
        if(k==2)for(int i=0;i<4;i++)tea(shelf+V(.152f+i*.283f,0,-.092f),false);
    }
    // Iron range and the low bed under the second window.
    V stove(-3.491f,y,22.236f);
    box(stove+up(.061f),1.392f,.121f,1.075f,cut);
    box(stove+up(.558f),.916f,.856f,.796f,iron);
    for(float h:{.312f,.926f})box(stove+up(h),1.023f,.086f,.905f,tar);
    box(stove+V(0,.622f,-.404f),.681f,.391f,.096f,brass);
    box(stove+V(0,.622f,-.459f),.617f,.326f,.066f,iron);
    for(int i=-2;i<=2;i++)box(stove+V(i*.089f,.574f,-.498f),.042f,.093f,.019f,lampGlass);
    pin(stove+V(-.154f,.973f,.177f),stove+V(-.154f,3.496f,.177f),.148f,iron,12);
    for(float h:{1.226f,2.317f,3.228f})lathe(stove+V(-.154f,h,.177f),.081f,.181f,.181f,brass,12);
    V kettle=stove+V(.162f,.989f,-.128f);
    lathe(kettle,.239f,.217f,.153f,patina);lathe(kettle+up(.24f),.051f,.162f,.121f,brass);
    hoop(kettle+up(.215f),side(.166f),up(.195f),.019f,tar);
    m.rod(w(kettle+V(.157f,.097f,0)),w(kettle+V(.322f,.272f,0)),.061f,brass,8,.035f);
    V bunk(-3.664f,y,20.332f);
    box(bunk+up(.232f),1.054f,.464f,2.243f,oak);
    box(bunk+up(.547f),1.031f,.178f,2.216f,ivory);
    box(bunk+V(0,.628f,.258f),1.059f,.14f,1.69f,cushion);
    for(float d:{-.472f,-.412f,.798f,.862f})
        box(bunk+V(0,.705f,d),1.057f,.016f,.022f,paper);
    m.globe(w(bunk+V(0,.72f,-.815f)),V(.456f,.115f,.291f),milk,10,6);
    // The rug is clear of the range and the open door.
    V centre(-1.843f,y+.013f,20.584f);
    box(centre,2.074f,.019f,1.647f,rug);
    for(float s:{-1.f,1.f})for(float inset:{.058f,.14f}){
        box(centre+V(s*(1.034f-inset),.011f,0),.032f,.004f,1.571f,rugEdge);
        box(centre+V(0,.011f,s*(.819f-inset)),1.99f,.004f,.032f,rugEdge);
    }
    for(int i=-3;i<=3;i++){
        V a=centre+V(i*.221f,.016f,0);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
            bar(a+side(s*.096f),a+along(.247f*t),.013f,paper);
    }
    V lamp(-1.379f,7.114f,20.814f);
    pin(lamp,lamp+up(1.118f),.013f,iron);
    pin(lamp-up(.222f),lamp+up(.131f),.132f,lampGlass,8);
    for(float h:{-.247f,.132f})lathe(lamp+up(h),.072f,.195f,.126f,brass,8);
    for(int j=0;j<6;j++){
        V a=lamp+disk(tau*j/6)*.139f;
        pin(a-up(.231f),a+up(.14f),.012f,tar);
    }
    m.lamps.push_back({w(lamp),.622f});
    bloom({-3.47f,5.812f,18.732f},.701f,true);
    bloom({.675f,4.795f,18.47f},1.324f,false);
    bloom({-2.264f,4.791f,18.271f},1.169f,true);
    bloom({-2.87f,4.791f,18.45f},.85f,false);
    // Drainage, low step, a dry brush and a second pair of wellies.
    box({-.88f,4.835f,18.125f},1.357f,.049f,.635f,Paint(0x836445,Fabric));
    for(int j=0;j<11;j++)box({-1.433f+j*.107f,4.866f,18.12f},.04f,.013f,.539f,rope);
    for(float u:{-1.929f,-1.664f}){
        pin({u,4.799f,18.453f},{u,5.237f,18.453f},.097f,tar,10);
        pin({u,5.178f,18.453f},{u,5.239f,18.453f},.108f,wood,10);
        pin({u,5.236f,18.453f},{u,5.241f,18.453f},.086f,earth,10);
        m.globe(w({u,4.892f,18.35f}),V(.117f,.089f,.187f),tar);
    }
    pin({-3.978f,4.808f,18.183f},{-3.861f,6.526f,18.774f},.03f,pine);
    lathe({-3.978f,4.79f,18.183f},.348f,.171f,.056f,rope);
    for(int j=0;j<4;j++)m.barrel(w({-5.343f,4.797f,19.526f+j*.916f}));
}
// The red house: 5.68 x 4.10 m over the older masonry. The door stands
// pinned back and the downstream casements are open for the day watch.
void watchHouse(){
    constexpr float floor=4.812f;
    const Paint lime(0xe3cda3,Wall),flax(0xb88452,Fabric);
    for(int i=0;i<21;i++)
        box({-1.57f,floor-.038f,18.978f+i*.196f},5.69f,.076f,.194f,i%4?wood:pine);
    box({-4.35f,6.73f,20.94f},.16f,3.86f,4.15f,lime);
    box({-1.57f,6.73f,22.95f},5.68f,3.86f,.16f,lime);
    // Porch, opening and a broad window to watch both gauges.
    for(float v:{-2.055f,.564f})box({v,6.735f,18.948f},v<0?.837f:1.347f,3.88f,.163f,lime);
    box({-4.034f,6.735f,18.948f},.758f,3.88f,.163f,lime);
    box({-3.076f,5.271f,18.948f},1.21f,.933f,.163f,lime);
    box({-3.076f,8.066f,18.948f},1.21f,1.211f,.163f,lime);
    box({-.867f,8.013f,18.948f},1.61f,1.327f,.163f,lime);
    for(float u:{-3.688f,-2.488f,-1.61f,-.096f}){
        box({u,6.695f,18.94f},.152f,3.93f,.278f,oak);
        if(u<-2)box({u,6.58f,18.756f},.096f,1.831f,.152f,patina);
    }
    box({-3.086f,5.736f,18.91f},1.62f,.135f,.59f,wood);
    box({-3.082f,7.453f,18.89f},1.54f,.143f,.332f,oak);
    box({-3.074f,6.393f,18.979f},.049f,1.256f,.091f,pine);
    for(float h:{6.982f,7.214f})box({-3.074f,h,18.976f},1.25f,.061f,.118f,wood);
    box({-.863f,7.387f,18.945f},1.686f,.169f,.36f,oak);
    box({-.857f,4.864f,18.86f},1.678f,.113f,.47f,ash);
    for(int j=0;j<7;j++)box({-.034f,6.07f,18.768f-.194f*j},.123f,2.397f,.189f,j%2?wood:pine);
    for(float h:{5.21f,6.94f})box({-.042f,h,18.191f},.168f,.117f,1.383f,iron);
    pin({-.247f,5.848f,17.672f},{.08f,5.848f,17.672f},.039f,brass);
    m.globe(w({-.241f,5.848f,17.672f}),V(.061f),brass);
    m.beam(w({-.861f,7.787f,18.943f}),w({-.861f,7.511f,17.455f}),.157f,2.366f,patina,x);
    for(float u:{-1.932f,.221f})bar({u,7.017f,18.849f},{u,7.536f,17.638f},.119f,wood);
    for(float h:{5.277f,8.155f})box({1.206f,h,20.94f},.18f,1.038f,4.1f,lime);
    for(float v:{19.338f,22.542f})box({1.206f,6.716f,v},.18f,2.01f,.967f,lime);
    for(float h:{5.768f,7.601f})box({1.237f,h,20.94f},.325f,.151f,2.57f,oak);
    box({1.214f,5.744f,20.94f},.531f,.133f,2.67f,pine);
    for(float v:{19.763f,22.128f,20.94f}){
        box({1.245f,6.68f,v},.268f,1.939f,.132f,wood);
        if(v==20.94f)continue;
        float s=v<20?-1.f:1.f;
        for(int j=0;j<5;j++)box({1.392f,6.692f,v+s*(.139f+j*.165f)},.122f,1.73f,.16f,patina);
        for(float h:{5.993f,7.408f})box({1.469f,h,v+s*.47f},.094f,.104f,.86f,tar);
    }
    box({1.225f,7.121f,20.94f},.12f,.109f,2.41f,pine);
    for(int j=-3;j<=3;j++)box({1.225f,7.377f,20.94f+j*.285f},.11f,.437f,.046f,wood);
    for(float u:{-4.38f,1.249f}){
        V v(u,8.471f,20.94f);
        m.triangle(w(v-along(2.06f)),w(v+along(2.06f)),w(v+up(2.68f)),lime);
        for(float s:{-1.f,1.f}){
            box({u,6.748f,20.94f+s*2.014f},.221f,3.98f,.218f,tar);
            bar(v+along(1.95f*s),v+up(2.533f),.163f,wood);
            bar(v+along(1.91f*s),v+up(.955f),.124f,wood);
        }
        box(v,.24f,.226f,4.38f,tar);box(v+up(1.233f),.18f,2.54f,.176f,oak);
        for(float h:{4.991f,7.89f})box({u,h,20.94f},.211f,.166f,4.24f,wood);
    }
    for(float v:{18.922f,22.966f}){
        box({-1.57f,8.337f,v},5.832f,.194f,.24f,tar);
        box({-1.57f,7.524f,v},5.832f,.162f,.228f,wood);
        for(float u:{-3.64f,-2.46f,.363f})bar({u,7.566f,v},{u+.685f,8.331f,v},.134f,wood);
    }
    for(int i=0;i<16;i++)box({-1.57f,8.224f,19.062f+i*.248f},5.48f,.12f,.254f,pine);
    for(int i=0;i<5;i++)box({-4.154f+i*1.29f,8.104f,20.94f},.162f,.235f,4.04f,oak);
    roof({-1.57f,8.428f,20.94f},6.741f,5.162f,2.84f,rust);
    V stack(-3.543f,9.84f,22.18f);
    box(stack,.78f,4.274f,.813f,Paint(0x8c4835,Brick));
    box(stack+up(2.046f),.891f,.193f,.916f,cut);
    watchRoom();
}
void fishLanding(){
    using angling::deck;
    // Twenty-one risers and a rest between the two flights. The cap of
    // the quay is below the top landing. Bottom exit faces the chair.
    box({3.42f,4.625f,14.98f},1.73f,.32f,3.24f,stone);
    V prev;
    for(int i=0;i<=21;i++){
        float y=4.785f-i*(4.785f-deck)/21;
        float u=4.285f+i*.304f+(i>=11?.714f:0);
        if(i<21){
            float d=i==10?1.018f:.304f;
            V foot(u+d/2,0,14.421f);
            box(foot+up((y-.33f)/2),d+.004f,y-.15f,1.849f,i%7?old:cut);
            box(foot+up(y-.062f),d+.021f,.124f,1.922f,i%8?stone:ash);
            box(foot+up(.42f),d+.01f,.882f,1.88f,wet);
        }
        if(i==0||i%3==0||i==10||i==11){
            V pole(u,y,13.55f);
            pin(pole-up(.26f),pole+up(.991f),.05f,iron);
            pin(pole+up(.951f),pole+up(1.053f),.073f,brass);
            if(i)bar(prev,pole+up(.956f),.097f,wood);prev=pole+up(.956f);
        }
    }
    for(float v:{13.53f,15.29f}){
        bar({2.65f,5.741f,v},{4.285f,5.741f,v},.102f,oak);
        pin({2.65f,4.62f,v},{2.65f,5.831f,v},.071f,iron);
    }
    bar({2.65f,5.741f,13.53f},{2.65f,5.741f,15.29f},.102f,oak);
    // Repaired planking, trestles, one worn fender, freshwater stains.
    for(int i=0;i<26;i++){
        float u=10.135f+.22f*i;
        float d=u<11.35f?2.23f:4.2f;
        box({u,deck-.062f,11.24f+d*.5f},.213f,.124f,d,
            (i==7||i==14?pine:wood)*(.9f+.144f*cosf(i*3.72f)));
        for(float v:{11.45f,13.22f})pin({u,deck-.006f,v},{u,deck+.006f,v},.014f,iron);
    }
    for(float v:{11.498f,13.196f}){
        box({12.87f,deck-.242f,v},5.77f,.246f,.231f,tar);
        for(int i=0;i<4;i++){
            float u=10.31f+1.74f*i;
            float toe=-.28f;
            if(riverbed::level({u,0,v},toe))toe-=.12f;
            pin({u,toe,v},{u,deck+.01f,v},.135f,tar);
            if(i<3)bar({u,.197f,v-.14f},{u+1.46f,.81f,v-.14f},.108f,wood);
        }
    }
    for(float v:{11.42f,13.32f,15.24f})bollard({15.571f,deck,v},.931f);
    for(float v:{11.42f,13.32f})link({15.571f,deck+.717f,v},{15.571f,deck+.717f,v+1.9f},.328f,.028f,rope);
    bollard({10.31f,deck,11.42f},.598f);
    // Keep the run from the steps to the chair and the water clear.
    easyChair({12.51f,deck,12.451f});
    table({11.51f,deck,12.226f},1.07f,.71f,.764f);
    ledger({11.728f,deck+.73f,12.128f},1.14f,false);
    tea({11.192f,deck+.711f,12.358f},true);
    tea({11.35f,deck+.711f,11.999f},false);
    for(int i=0;i<4;i++){
        V v=V(12.51f+(i%2?.348f:-.348f),deck+.002f,12.451f+(i<2?-.31f:.31f));
        box(v,.063f,.006f,.495f,pine);box(v+side(.029f),.012f,.008f,.41f,oak);
    }
    net({14.56f,deck,13.25f});
    // A small fork holds the landing net on the end post.
    bar({15.571f,deck+.79f,13.32f},{14.889f,deck+.79f,13.25f},.063f,oak);
    pin({14.864f,deck+.79f,13.146f},{14.864f,deck+.79f,13.35f},.026f,brass);
    crate({14.84f,deck,12.48f},.718f);
    bloom({15.22f,deck,14.636f},1.46f,true);
    bloom({10.46f,deck,12.821f},1.13f,false);
    creel({14.36f,.135f,10.759f});
    link({14.36f,.843f,10.759f},{15.572f,1.54f,11.429f},.216f,.014f,rope);
    V bait(13.91f,deck,11.887f);
    lathe(bait,.186f,.152f,.154f,wood);
    pin(bait+up(.148f),bait+up(.18f),.159f,iron,13);
    lathe(bait+up(.186f),.031f,.161f,.163f,plank);
    pin(bait+up(.217f),bait+up(.248f),.033f,brass,8);
    tackle();
}
