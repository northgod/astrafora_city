// Included inside Welfare. X is across the gable and Z is inward.
// The heel of the apron meets the finished floor, even on hillside lots.
void groundHall(float w,float d,float e,Paint wall){
    float h=watch()?4.56f:home()?3.46f:3.96f;
    float opening=watch()?4.36f:1.226f,head=watch()?3.97f:3.141f;
    box({0,-2.11f,d*.5f},2*w+.13f,3.98f,d+.04f,stoneBlue);
    box({0,-.065f,d*.5f},2*w+.14f,.13f,d,watch()?scree:home()?plank:limestone);
    box({0,(h+e)*.5f,d*.5f},2*w,e-h,d,wall);
    box({0,h+.012f,d*.5f},2*w-.25f,.064f,d-.29f,plank);
    box({0,h*.5f,d-.14f},2*w,h,.28f,wall);
    box({0,.53f,d-.302f},2*w,1.06f,.12f,stain());
    box({0,1.067f,d-.354f},2*w,.088f,.137f,honey);
    box({0,(h+head)*.5f,.146f},opening*2,h-head,.292f,wall);
    if(watch())box({0,head*.5f,.146f},.34f,head,.29f,brick);
    for(float t:{-1.f,1.f}){
        float mid=t*(w+opening)*.5f;
        box({mid,h*.5f,.146f},w-opening,h,.29f,wall);
        box({mid,.31f,-.039f},w-opening,.62f,.104f,stoneBlue);
        box({mid,.65f,-.053f},w-opening,.106f,.183f,limestone);
        float x=t*(w-.14f);
        box({x,.49f,d*.5f},.28f,.98f,d,wall);
        box({x,(h+2.84f)*.5f,d*.5f},.28f,h-2.84f,d,wall);
        box({x-t*.156f,.481f,d*.5f},.072f,.962f,d,stain());
        box({x-t*.186f,.966f,d*.5f},.132f,.092f,d,honey);
        for(int j=0;j<3;j++){
            float span=d/3,win=span*.65f;
            V c(x,.98f,(j+.5f)*span);
            sash(c,along(),win,1.86f,6);
            for(float k:{-1.f,1.f})
                box(c+V(0,.93f,k*(span+win)*.25f),.28f,1.86f,(span-win)*.5f,wall);
        }
        for(int j=0;j<=3;j++){
            V p(t*(w-.314f),0,.36f+(d-.72f)*j/3);
            box(p+up(h*.5f),.27f,h,.26f,frameWood);
            beam(p+up(h-.97f),p+V(-t*.92f,h-.14f,0),.152f,honey);
            if(t>0)box({0,h-.128f,p.z},2*w-.41f,.236f,.224f,frameWood);
        }
        for(float z:{d*.333f,d*.667f})pendant({t*w*.436f,h-.924f,z},.92f);
        if(!watch()){
            box({t*1.294f,1.554f,-.06f},.153f,3.108f,.317f,stain());
            V p(t*1.76f,2.03f,-.34f);
            beam(p+up(.362f),p+V(0,.362f,.411f),.075f,iron);
            pendant(p,.404f);
            auto fold=[&](){
                V b(t*1.164f,1.542f,.668f);
                box(b,.101f,3.084f,1.21f,stain());
                for(float r:{-1.f,1.f})box(b+V(-.073f*t,r*1.034f,0),.057f,.117f,1.19f,honey);
                box(b+V(-.078f*t,-.256f,.478f),.082f,.265f,.085f,brass);
            };
            if(home())shiftAt(care::HomeOpen,fold);else fold();
        }
    }
    // Inlaid paths are flush enough for a stretcher or a pair of carts.
    for(float t:{-1.f,1.f}){
        float u=watch()?t*2.243f:t*.927f;
        for(float v:{-.86f,.86f}){
            if(!watch()&&v<0)continue;
            V p(watch()?u+v:u,.005f,d*.5f);
            box(p,.112f,.01f,d-.2f,watch()?scree*.74f:home()?honey:stoneBlue);
        }
    }
}
void foldedGate(float x){
    // The two hinged leaves fold together against the outside jamb.
    float t=x<0?-1.f:1.f;
    for(float offset:{1.769f,1.933f}){
        V p(x+t*offset,1.943f,1.02f);
        box(p,.144f,3.886f,2.011f,berry);
        for(float y:{-.97f,1.02f})box(p+V(-t*.079f,y,0),.065f,.12f,2.03f,iron);
        if(offset<1.8f)box(p+V(-t*.12f,-.591f,.804f),.067f,.378f,.077f,brass);
    }
}
void settle(V p,float width,Paint colour){
    box(p+up(.402f),width,.108f,.49f,honey);
    for(float t:{-1.f,1.f})box(p+V(t*(width*.5f-.145f),.178f,0),.145f,.356f,.421f,colour);
    box(p+up(.468f),width*.78f,.045f,.443f,colour);
}
void teaAt(V p,Paint c){
    pin(p,p+up(.019f),.136f,milk,10);
    pin(p+up(.016f),p+up(.145f),.061f,c,10,.097f);
    pin(p+up(.143f),p+up(.15f),.081f,frameWood,10);
    halo(p+V(.089f,.087f,0),up(),side(),.043f,.014f,c,8);
}
void shuttle(V p,Paint yarn){
    pin(p,p+up(.039f),.116f,honey,10);
    pin(p+up(.039f),p+up(.2f),.089f,yarn,10);
    pin(p+up(.2f),p+up(.237f),.116f,honey,10);
    pin(p+up(.235f),p+up(.24f),.032f,frameWood,8);
}
void skiff(V p,bool river){
    box(p+up(.048f),.54f,.092f,.273f,amber);
    for(float t:{-1.f,1.f}){
        V q=p+V(.418f*t,.147f,0);
        for(float v:{-1.f,1.f})
            tri(p+V(.267f*t,0,.137f*v),p+V(.267f*t,.113f,.137f*v),q,rust);
        tri(p+V(.267f*t,.104f,-.137f),p+V(.267f*t,.104f,.137f),q,honey);
    }
    if(river)shuttle(p+up(.095f),rose);
    else{
        pin(p+up(.094f),p+up(.71f),.019f,honey);
        for(float t:{-1.f,1.f})
            tri(p+V(.022f*t,.18f,0),p+V(.022f*t,t>0?.685f:.534f,0),p+V(.296f*t,.205f,0),t>0?milk:rose);
    }
}
void clothRiver(V p,bool indoors){
    box(p+up(.012f),1.94f,.024f,.389f,forget);
    for(float t:{-1.f,1.f})box(p+V(0,.028f,t*.152f),1.927f,.008f,.014f,milk);
    for(int i=0;i<5;i++){
        V q=p+V(i*.341f-.694f,.03f,-.059f);
        for(float t:{-1.f,1.f})beam(q,q+V(t*.089f,0,-.039f),.012f,milk);
    }
    skiff(p+V(-.28f,.025f,0),true);
    if(indoors){
        shuttle(p+V(.616f,.024f,0),mint);
        shuttle(p+V(.783f,0,.31f),strawGold);
        box(p+V(.966f,.016f,0),.038f,.046f,.39f,forget);
    }
}
void play(V p,int area){
    if(area==0){
        // A folding picture theatre made from discarded book boards.
        V c=p+V(0,.515f,.212f);
        box(c,1.487f,1.03f,.072f,lapis);
        pin(c+V(.239f,.137f,-.037f),c+V(.239f,.137f,-.055f),.177f,sun,18);
        for(int i=0;i<7;i++){
            V q(-.54f+.178f*i,.231f+.107f*sinf(i*2.f),-.068f);
            if(len(q-V(.239f,.137f,-.068f))>.234f)star(c+q,.047f,milk);
        }
        for(int i=-3;i<=3;i++){
            float x=i*.189f,h=.264f+.102f*cosf(i*3.f);
            V b=c+V(x,-.515f,-.091f);
            box(b+up(h*.5f),.183f,h,.05f,i%2?mint:ochreLime);
            tri(b+V(-.108f,h,-.027f),b+V(.108f,h,-.027f),b+V(0,h+.145f,-.027f),rust);
            box(b+V(.024f,h-.073f,-.028f),.046f,.074f,.01f,sun);
        }
        for(float t:{-1.f,1.f}){
            box(c+V(t*.733f,0,-.156f),.091f,1.03f,.323f,honey);
            for(int j=0;j<4;j++)box(c+V(t*(.689f-.048f*j),0,-.23f-.033f*(j%2)),.053f,1.022f,.076f,rose*(j%2?.72f:1.f));
            volume(p+V(t*.994f,0,-.032f),t>0?berry:ivy);
        }
        box(c+V(0,.526f,-.123f),1.61f,.081f,.38f,stain());
        star(c+V(0,.524f,-.321f),.121f,sun);
    }else if(area==1){
        box(p+up(.035f),1.69f,.07f,.891f,honey);
        for(int i=0;i<6;i++){
            V b=p+V((i%3-1)*.449f,.07f,i/3*.358f-.068f);
            Paint crust(0xe39944);
            pin(b,b+up(.065f),.131f,crust,12,.164f);
            pin(b+up(.065f),b+up(.128f),.164f,crust,12,.129f);
            pin(b+up(.128f),b+up(.165f),.129f,crust,12,.071f);
            for(int j=-1;j<=1;j++){
                V q=b+V(.048f*j,.17f-.006f*abs(j),0);
                for(float t:{-1.f,1.f})beam(q,q+V(.026f*t,-.024f,.066f*t),.018f,Paint(0xfadc97));
            }
        }
        for(int i=0;i<2;i++){
            V b=p+V(.48f-i*.972f,.082f,-.557f);
            pin(b-side(.377f),b+side(.377f),.028f,frameWood);
            pin(b-side(.251f),b+side(.251f),.088f,honey,10);
        }
    }else if(area==2){
        box(p+up(.013f),2.14f,.026f,.886f,forget);
        for(float t:{-1.f,1.f})skiff(p+V(t*.486f,.026f,t*.098f),false);
        coil(p+V(-.84f,.028f,-.367f),.162f,2);
    }else if(area==3){
        box(p+up(.063f),1.678f,.126f,.453f,malachite);
        for(int i=-1;i<=1;i++){
            V c=p+V(.541f*i,i?.514f:.843f,0);
            pin(p+side(.541f*i),c,.031f,honey);
            float r=i?.259f:.346f;
            for(int j=0;j<6;j++){
                float t=j*tau/6+i*.43f;
                V u(cosf(t),sinf(t),0),v(-sinf(t),cosf(t),0);
                tri(c-along(.052f),c+u*r,c+u*(r*.664f)+v*(r*.571f)-along(.078f),j%2?strawGold:i?mint:rose);
            }
            pin(c,c-along(.11f),.061f,brass,8);
        }
    }else clothRiver(p,true);
    teaAt(p+V(1.178f,0,-.329f),mint);
}
// Eight chests for eight beds. Two side passages keep sleeping places
// off the sight line from the street. The long table belongs to everyone.
void household(float w,float d,int area){
    float z=d-5.44f;
    Paint dyes[]={rose,forget,strawGold,mint};
    box({0,1.625f,z},2*w-5.54f,3.25f,.173f,vellumWall);
    box({0,1.052f,z-.09f},2*w-5.54f,2.104f,.053f,malachite);
    box({0,2.14f,z-.117f},2*w-5.43f,.126f,.161f,honey);
    for(float t:{-1.f,1.f}){
        box({t*(w-2.78f),1.664f,z},.192f,3.33f,.258f,frameWood);
        V c(t*(w-1.605f),0,z);
        for(int j=0;j<4;j++){
            V q=c+side((.913f-.08f*j)*t);
            box(q+V(0,1.396f,.056f*(j%2)),.098f,2.726f,.125f,forget*(j%2?.785f:1.f));
        }
        // The narrow, deep lot on Weavers' Island needs a longer inner
        // curtain. A child can still reach either aisle without moving it.
        int folds=area==4?8:4;
        for(int j=0;j<folds;++j){
            V pleat=c+V(t*(-1.114f+.091f*j),1.458f,-.106f-.054f*(j%2));
            box(pleat,.104f,2.618f,.089f,dyes[area%4]*(j%2?.82f:1.f));
            box(pleat-up(1.061f),.108f,.049f,.099f,strawGold);
        }
        box(c+up(2.981f),2.321f,.523f,.23f,honey);
        box(c+up(2.775f),2.37f,.086f,.275f,malachite);
        for(int i=0;i<4;i++){
            float x=.967f+(w-2.114f)*i/3;
            int j=i+(t>0?4:0);
            cot({x*t,0,d-1.655f},dyes[(j+(t>0)+area)%4],true,j);
        }
    }
    box({0,1.089f,d-1.884f},.132f,2.178f,3.158f,malachite);
    box({0,2.193f,d-1.884f},.182f,.067f,3.163f,honey);
    // A shelf at children's height, each cubby has one different binding.
    for(float y:{.172f,.73f,1.286f,1.836f})box({0,y,z-.331f},6.41f,.084f,.47f,honey);
    for(int i=-4;i<=4;i++)box({i*.787f,.998f,z-.339f},.073f,1.757f,.481f,frameWood);
    for(int i=-4;i<4;i++)for(int j=0;j<3;j++){
        V b((i+.5f)*.787f,.216f+j*.557f,z-.366f);
        if((i+area+j+4)%3==0){
            box(b+up(.136f),.566f,.272f,.388f,hemp);
            patch(b+V(0,.135f,-.203f),dyes[(i+4+j)%4],.78f);
        }else if((i+4+j)%2){
            for(int k=0;k<4;k++){
                float h=.27f+.055f*((i+j+k+4)%4);
                V q=b+side(-.207f+.116f*k);
                box(q+up(h*.5f),.109f,h,.301f,dyes[(j+k+area)%4]);
                box(q+V(0,h*.68f,-.156f),.11f,.025f,.017f,sun);
            }
        }else pin(b,b+up(.368f),.147f,dyes[(i+4)%4],7,.039f);
    }
    V cordL(-3.37f,3.104f,z-.259f),cordR(3.37f,3.104f,z-.259f);
    auto line=[&](int j){float u=j/13.f;return mix(cordL,cordR,u)-up(.39f*sinf(u*tau*.5f));};
    for(int j=0;j<13;j++){
        V l=line(j),r=line(j+1);
        beam(l,r,.026f,hemp);
        tri(mix(l,r,.08f),mix(l,r,.92f),mix(l,r,.5f)-up(.396f),dyes[(j+area)%4]);
    }
    V b(-2.189f,0,3.614f),p=b+up(.731f);
    box(b+up(.011f),4.082f,.022f,3.49f,dyes[area%4]);
    for(float t:{-1.f,1.f}){
        box(b+V(0,.025f,t*1.585f),3.88f,.007f,.039f,milk);
        settle(b+along(t*1.139f),3.174f,malachite);
    }
    tableTop(b,3.202f,1.398f,.731f);
    shiftAt(care::Lessons,[&]{play(p,area);});
    shiftAt(care::Evening,[&]{
        box(p+up(.008f),3.128f,.016f,.428f,rose);
        for(int j=0;j<8;j++){
            V q=p+V((j%4-1.5f)*.762f,0,j<4?-.436f:.436f);
            pin(q,q+up(.049f),.135f,milk,9,.178f);
            pin(q+up(.047f),q+up(.059f),.137f,strawGold,9);
        }
    });
    if(area==4)shiftAt(care::Relief,[&]{
        V bench(-w*.61f,.529f,-.968f);
        clothRiver(bench+up(.004f),false);
        teaAt(bench-side(.994f),milk);
    });
    V nook(w*.525f,0,3.65f);
    settle(nook+along(.794f),2.35f,stain());
    tableTop(nook,1.857f,.984f,.843f);
    volume(nook+V(.276f,.844f,.049f),dyes[(area+1)%4]);
    teaAt(nook+V(-.505f,.844f,-.146f),celadon);
    // Small repairs on a blanket or the apron of a visiting neighbour.
    box(nook+V(.431f,.853f,-.413f),.582f,.02f,.249f,rose);
    box(nook+V(.431f,.663f,-.503f),.582f,.394f,.03f,rose);
    patch(nook+V(.423f,.68f,-.523f),mint);
}
void records(V p,int area){
    volume(p+side(-.605f),stain());
    for(int k=0;k<3;k++){
        V q=p+V(.181f*k,.007f+.012f*k,-.043f*k);
        box(q,.414f,.012f,.489f,k%2?milk:parchment);
        box(q+V(.145f,.01f,-.14f),.087f,.011f,.106f,area%2?mint:rose);
    }
    teaAt(p+side(.93f),celadon);
}
void receiving(float w,float d,int area){
    float z=d*.515f;
    tableTop({-3.094f,0,3.072f},2.953f,1.181f,.879f);
    records({-3.094f,.879f,3.072f},area);
    settle({-3.04f,0,4.177f},1.946f,stain());
    settle({3.43f,0,2.426f},2.729f,stain());
    settle({3.43f,0,3.769f},2.729f,stain());
    litter({0,0,z},true);
    litter({-w+.994f,0,z},false);
    V c(0,2.186f,z+.554f);
    ring(c,.751f,.061f,brass,18);
    ring(c,.571f,.029f,stamped,16);
    for(int j=0;j<12;j++){
        V u(cosf(tau*j/12),sinf(tau*j/12),0);
        beam(c+u*.565f,c+u*.749f,j%3?.027f:.055f,brass);
    }
    for(float t:{-1.f,1.f}){
        V p(t*1.239f,0,c.z);
        pin(p,p+up(3.16f),.071f,bronze,7);
        pin(p,p+up(.213f),.169f,skyBlue,7);
        for(float y:{.616f,1.344f,2.812f})pin(p+up(y),p+up(y+.114f),.098f,stamped,7);
        beam(p+up(3.111f),{0,3.111f,c.z},.097f,honey);
        beam(c+side(t*.754f),p+up(2.186f),.063f,brass);
        // Two recovery alcoves. Leave the central aisle clear to the back counter.
        float x=t*(w*.573f);
        cot({x,0,d-1.821f},t>0?forget:mint,false,0);
        box({x+t*.934f,.376f,d-1.45f},.642f,.752f,.663f,skyBlue);
        box({x+t*.934f,.766f,d-1.45f},.681f,.086f,.702f,honey);
        teaAt({x+t*.934f,.811f,d-1.45f},milk);
        float v=d-3.58f;
        for(float u:{x-1.343f,x+1.343f})pin({u,0,v},{u,2.46f,v},.044f,brass);
        beam({x-1.343f,2.453f,v},{x+1.343f,2.453f,v},.058f,honey);
        for(int i=0;i<9;i++){
            V q(x+t*(1.228f-.185f*i),1.392f,v-.046f*(i%2));
            box(q,.203f,1.984f,.06f,i%2?milk:faded);
            box(q-up(.783f),.208f,.068f,.076f,mint);
        }
    }
    shiftAt(care::Relief,[&]{star(c-along(.035f),.493f,sea);});
    // Folded wraps, a bound log and coloured bottles on the same reach.
    V b(0,0,d-.668f);
    box(b+up(.453f),3.594f,.906f,.721f,skyBlue);
    for(float y:{.926f,1.675f,2.436f})box(b+up(y),3.642f,.091f,.735f,honey);
    for(float t:{-1.f,1.f})box(b+V(t*1.754f,1.687f,0),.093f,1.576f,.661f,frameWood);
    Paint jars[]={celadon,amber,berry,skyBlue,malachite};
    for(int j=0;j<7;j++){
        V q=b+V((j-3)*.43f,1.724f,0);
        float h=.264f+.098f*((j+area)%3);
        pin(q,q+up(h),.139f,jars[(j+area)%5],7,.115f);
        pin(q+up(h),q+up(h+.098f),.077f,honey,7);
        box(q+V(0,.136f,-.121f),.117f,.12f,.023f,linenWhite);
    }
    records(b+up(.976f),area);
    // Give the attendant a work surface on the open side of the frame.
    V cart(w*.58f,0,z-.484f);
    tableTop(cart,1.816f,.856f,.939f);
    volume(cart+V(-.47f,.94f,-.046f),berry);
    box(cart+V(.33f,.969f,0),.88f,.057f,.557f,skyBlue);
    for(int j=0;j<3;j++){
        V q=cart+V(.072f+.257f*j,1.102f,.015f);
        pin(q-along(.192f),q+along(.192f),.112f,linenWhite,9);
        pin(q-along(.197f),q-along(.192f),.061f,faded,8);
        pin(q-along(.038f),q+along(.038f),.115f,j==1?mint:forget,9);
    }
    // Supplies for calls away from the clinic. Walkers on the hill take
    // a satchel. Low-lying districts keep dry blankets for the landing.
    V rack(-w+1.475f,0,1.972f);
    if(w<6.7f)rack={-w+.955f,0,1.256f};
    box(rack+up(.556f),1.434f,1.112f,.472f,stain());
    box(rack+up(1.141f),1.514f,.078f,.514f,honey);
    if(area==0||area==1){
        for(float t:{-1.f,1.f}){
            V q=rack+V(t*.341f,1.179f,0);
            box(q+up(.223f),.557f,.446f,.334f,area?hemp:berry);
            box(q+V(0,.339f,-.176f),.552f,.203f,.047f,honey);
            box(q+V(0,.243f,-.213f),.08f,.136f,.038f,brass);
            beam(q+V(-.185f,.458f,0),q+V(.185f,.458f,0),.049f,frameWood);
        }
    }else{
        for(int j=0;j<4;j++){
            V q=rack+V(.02f*(j%2),1.248f+j*.138f,0);
            box(q,1.123f,.138f,.486f,j%2?milk:mint);
            box(q+V(.373f,0,-.245f),.104f,.138f,.014f,j%2?forget:strawGold);
        }
    }
}
void engineHouse(float w,float d,int area){
    wagon({-2.243f,0,4.925f},true);
    wagon({2.243f,0,4.925f},false);
    for(float t:{-1.f,1.f}){
        // Turnout hooks on both sides of the cart aisles.
        V b(t*(w-1.867f),0,6.323f);
        for(float y:{.359f,2.394f})box(b+up(y),2.294f,.142f,.595f,frameWood);
        for(float u:{-1.f,1.f})box(b+side(1.068f*u)+up(1.197f),.134f,2.394f,.623f,honey);
        for(int j=-1;j<=1;j++){
            V p=b+side(.653f*j);
            pin(p+up(2.018f),p+up(2.338f),.041f,brass);
            box(p+up(1.48f),.526f,1.175f,.344f,t<0?blue2:rose);
            box(p+up(1.082f),.544f,.09f,.367f,strawGold);
            pin(p+up(2.471f),p+up(2.563f),.283f,iron,9);
            pin(p+up(2.559f),p+up(2.808f),.221f,brass,9,.122f);
        }
        settle(b-along(.926f),2.169f,berry);
        // The river crews carry a life ring and pole. Other stations store
        // a short ladder ahead of the long one on the cart.
        V q=b+along(2.54f);
        box(q+up(1.31f),2.27f,2.62f,.164f,frameWood);
        if(area>=2){
            ring(q+V(0,1.479f,-.218f),.694f,.202f,rose,18);
            for(float r:{-1.f,1.f}){
                box(q+V(r*.692f,1.479f,-.22f),.24f,.299f,.236f,milk);
                pin(q+V(.966f*r,0,-.18f),q+V(.966f*r,3.605f,-.18f),.046f,honey);
            }
        }else{
            for(float r:{-1.f,1.f})beam(q+V(.403f*r,0,-.544f),q+V(.403f*r,3.797f,-.163f),.106f,honey);
            for(int i=1;i<=9;i++)box(q+V(0,i*.393f,-.544f+i*.039f),.841f,.083f,.096f,honey);
        }
    }
    V b(0,0,d-2.759f);
    tableTop(b,4.178f,1.58f,.994f);
    records(b+up(.994f),area);
    settle(b+along(1.309f),3.714f,stain());
    V q(0,2.453f,d-.44f);
    box(q,5.752f,2.683f,.154f,frameWood);
    box(q-along(.092f),5.492f,2.436f,.044f,lapis);
    for(int j=-2;j<=2;j++){
        beam(q+V(j-.322f,-1.107f,-.137f),q+V(j+.322f,1.107f,-.137f),.036f,milk);
        if(j%2)box(q+V(0,.529f*j,-.144f),5.362f,.041f,.029f,milk);
        V p=q+V(j+.156f,.529f,-.181f);
        pin(p,p-along(.073f),.097f,area-2==j?sun:sea,7);
    }
    beam(q+V(-2.644f,-.912f,-.186f),q+V(2.644f,.908f,-.186f),.178f,forget);
}
