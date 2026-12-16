#pragma once
// Included inside rooms. Distances in metres, facing into the shop, with
// the front leaf at z=0. Decouple the large shared window stock from this lot.
struct Parlour : Room {
    Parlour():Room(MilkCafe){}
    const Paint spruce{0x21534d,Wood},jade{0x34736b,Wood},cream{0xf3ca91,Wall},
        rose{0xae5740,Fabric},velvet{0x4d3744,Fabric},indigo{0x17324a,Wall};
    void trim(float x,float h,float z,float w,float d){
        block(x,h,z,w,.081f,d,walnut);
        block(x,h+.041f,z,w+.012f,.015f,d+.009f,brass);
    }
    void inlay(V p,float r){
        for(int i=0;i<8;i++){
            float a=i*tau/8;V d(cosf(a),sinf(a),0),b(-d.y,d.x,0);
            triangle(p-b*(r*.12f),p+d*(r*(i%2?.63f:1.f)),p+b*(r*.12f),i%2?gold:brass);
        }
    }
    // A hand-laid brass orrery on the deep blue arch behind the counter.
    void heavens(float x){
        V p(x,2.024f,5.15f);
        block(x,1.68f,5.255f,2.24f,3.05f,.166f,indigo);
        for(int i:{-1,1}){
            block(x+i*1.04f,1.12f,5.11f,.093f,1.98f,.126f,oak);
            trim(x+i*1.04f,2.054f,5.11f,.165f,.181f);
        }
        for(int k=0;k<20;k++){
            float a=k*pi/20,b=(k+1)*pi/20;
            rod(p+V(cosf(a),sinf(a),-.036f)*1.04f,p+V(cosf(b),sinf(b),-.036f)*1.04f,.051f,oak,7);
        }
        for(float r:{.365f,.61f,.805f,.92f})loop(p,side(r),up(r),r>.9f?.014f:.007f,brass,48);
        for(int i=0;i<32;i++){
            float a=tau*i/32;V d(cosf(a),sinf(a),0);
            rod(p+d*.899f,p+d*(i%4?.859f:.823f),.008f,brass,4);
            if(i%8==3)oval(p+d*.61f,V(.048f),i<13?honey:brass);
        }
        inlay(p-along(.04f),.48f);
        oval(p-along(.073f),V(.137f,.137f,.071f),honey);
        for(int i=0;i<60;i++){
            V star=p+V((jitter()-.5f)*1.99f,(jitter()-.5f)*1.73f,0);
            if(len(star-p)>.42f)inlay(star,.009f+jitter()*.052f);
        }
    }
    // Circular profiles keep the highlights continuous across horizontal rings.
    void turn(V p,V radius,Paint mat,int sides=24,int rows=13){
        auto at=[&](int i,int k){
            float theta=pi*(k/float(rows)-.5f);
            return p+radius*(::disk((i%sides)*tau/sides)*cosf(theta)+up(sinf(theta)));
        };
        for(int j=0;j<rows;j++)for(int i=0;i<sides;i++)
            quad(at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),mat);
    }
    void pot(V p,Paint glaze,float scale){
        auto v=[&](float x,float y){return p+V(x,y,0)*scale;};
        turn(v(0,.143f),V(.176f,.145f,.162f)*scale,glaze,36,19);
        diskAt(v(0,.022f),.102f*scale,.012f*scale,brass,-1,24);
        for(float h:{.114f,.207f}){
            float radius=.178f*sqrtf(1-powf((h-.143f)/.145f,2.f));
            loop(v(0,h),side(radius*scale),along(radius*.92f*scale),.003f*scale,brass,30);
        }
        diskAt(v(0,.24f),.125f*scale,.033f*scale,brass,.092f*scale,16);
        turn(v(0,.287f),V(.038f,.026f,.038f)*scale,brass,15,8);
        diskAt(v(0,.264f),.079f*scale,.012f*scale,glaze,.06f*scale,24);
        V mouth=v(-.271f,.244f);
        rod(mouth,mouth+V(-.003f,.004f,0)*scale,.024f*scale,dark,12);
        loop(v(0,.154f),side(.177f*scale),along(.164f*scale),.0041f*scale,brass,36);
        rod(v(-.094f,.087f),v(-.227f,.218f),.068f*scale,glaze,9,.029f*scale);
        rod(v(-.227f,.218f),v(-.271f,.244f),.029f*scale,glaze,15,.037f*scale);
        loop(v(.17f,.16f),side(.082f*scale),up(.091f*scale),.018f*scale,walnut);
    }
    // Wheel-thrown china. The lip, concave inside and tea surface are
    // separate rings so that a low camera can see into the cup.
    void cup(V p,float scale,float sideSign){
        auto ring=[&](float y,float a,float b,float dy,Paint c,bool fill=false){
            diskAt(p+up(scale*y),a*scale,dy*scale,c,b*scale,28,fill);
        };
        ring(0,.102f,.17f,.02f,china);
        ring(.02f,.17f,.169f,.003f,brass);
        ring(.023f,.169f,.088f,-.014f,china,true);
        ring(.012f,.048f,.05f,.013f,brass);
        ring(.025f,.05f,.083f,.026f,china);
        ring(.051f,.083f,.105f,.075f,china);
        ring(.126f,.105f,.106f,.006f,Paint(0x286571,Marble));
        ring(.132f,.106f,.108f,.015f,china);
        ring(.147f,.108f,.109f,.006f,brass);
        ring(.153f,.109f,.102f,.0006f,brass);
        ring(.154f,.102f,.093f,-.034f,china);
        ring(.119f,.096f,.095f,.002f,Paint(0x6b3117,Tea));
        diskAt(p+up(.121f*scale),.096f*scale,.001f*scale,Paint(0x562314,Tea),-1,32);
        loop(p+V(.117f*sideSign,.092f,0)*scale,side(.046f*scale),up(.037f*scale),.009f*scale,china,20);
        for(int i=0;i<13;i++){
            V u=::disk(tau*i/13),a=p+(u*.096f+up(.091f))*scale;
            V l=V(-u.z,0,u.x)*(.009f*scale),v=(up()+u*.35f)*(.019f*scale);
            quad(a-l,a+v,a+l,a-v,Paint(0x336561,Marble));
        }
    }
    void bouquet(V p,float s){
        Paint celadon(0x468786,Marble);
        diskAt(p,.072f*s,.126f*s,celadon,.091f*s,20);
        diskAt(p+up(.123f*s),.091f*s,.059f*s,celadon,.048f*s,20);
        diskAt(p+up(.18f*s),.052f*s,.014f*s,brass,-1,20);
        for(int j=0;j<15;j++){
            V u=::disk(2.4f*j),a=p+up(.163f*s);
            V c=p+(u*(.054f+.133f*jitter())+up(.302f+.213f*jitter()))*s;
            rod(a,c,.0038f*s,Paint(0x516536,Leaf),4);
            V right=V(-u.z,0,u.x),f=unit(u+up(.16f+jitter()));
            V t=cross(f,right);
            V root=mix(a,c,.516f);
            petal(root+u*(.059f*s),(u+up(.4f))*(.083f*s),right*(.029f*s),Paint(j%2?0x538053:0x779047,Leaf));
            Paint dye(j%4==0?0xd06441:j%4==1?0xffc45a:j%4==2?0xf7efe3:0xcc5467,Fabric);
            for(int i=0;i<6;i++){
                float b=tau*i/6;
                V d=right*cosf(b)+t*sinf(b),r=cross(d,f);
                auto center=c+d*(.026f*s)+f*(.012f*s);
                petal(center,d*(.026f*s),r*(.017f*s),dye);
            }
            oval(c+f*(.013f*s),V(.014f*s),gold);
        }
    }
    void seating(float x,float z,int j){
        V top(x,.963f,z);
        for(int s:{-1,1}){
            size_t first=tris.size();
            chair(x+s*.968f,z+.063f*s,float(s));
            for(size_t i=first;i<tris.size();i++)tris[i].a.y+=.09f;
            block(x+s*.97f,.628f,z+.063f*s,.421f,.066f,.455f,j==2?teal:wine);
            for(float d:{-.34f,.34f})block(x+s*.643f,.532f,z+d,.091f,.78f,.095f,oak);
        }
        block(x,.898f,z,1.686f,.129f,1.01f,oak);
        block(x,.968f,z,1.68f,.012f,1.016f,paper);
        Paint runner=j==2?wine:teal;
        block(x,.98f,z,.363f,.013f,1.048f,runner);
        for(int h:{-1,1}){
            block(x,.818f,z+h*.523f,.363f,.335f,.013f,runner);
            block(x,.705f,z+h*.533f,.363f,.015f,.009f,brass);
            block(x+h*.149f,.988f,z,.008f,.004f,1.046f,brass);
            cup(top+V(h*.453f,.011f,h*.052f),1,float(h));
            V spoon=top+V(.31f*h,.02f,-.211f);
            rod(spoon,spoon+side(.25f*h),.006f,brass,6);
            globe(spoon,V(.04f,.007f,.021f),brass,12,5);
        }
        bouquet(top+V(0,.024f,.07f),j==2?.79f:1.f);
        V candle=top+V(.043f,.024f,-.263f);
        diskAt(candle,.066f,.033f,brass,.079f,18);
        diskAt(candle+up(.031f),.034f,.146f,china,-1,16);
        rod(candle+up(.169f),candle+up(.191f),.004f,dark);
        globe(candle+up(.211f),V(.013f,.034f,.014f),Paint(0xffd47d,Wick),12,5);
        if(j==3)pot(top+V(.331f,.011f,.283f),Paint(0x277076,Marble),.84f);
    }
    void bar(){
        // Recessed service rail, polished lip and a runner under the pastry stand.
        block(.48f,.566f,3.853f,6.16f,.91f,.698f,spruce);
        for(int i=0;i<7;i++){
            float x=.48f+(i-3)*.866f;
            block(x,.58f,3.487f,.763f,.58f,.056f,jade);
            block(x,.58f,3.45f,.69f,.512f,.03f,spruce);
            inlay(V(x,.58f,3.43f),.137f);
            block(x-.407f,.566f,3.461f,.047f,.885f,.082f,oak);
        }
        trim(.48f,.221f,3.806f,6.24f,.804f);
        trim(.48f,.951f,3.806f,6.22f,.859f);
        block(.48f,1.024f,3.806f,6.37f,.072f,.913f,oak);
        block(-1.47f,1.066f,3.823f,1.36f,.012f,.919f,rose);
        for(float u:{-.61f,.61f})block(-1.47f+u,1.074f,3.823f,.028f,.008f,.919f,brass);
        pot(V(-1.49f,1.073f,3.75f),Paint(0x28716b,Marble),1.27f);
        for(float x:{-1.925f,-1.09f}){
            cup(V(x,1.074f,3.73f),.88f,x<-1.5f?-1.f:1.f);
        }
        V cake(.109f,1.06f,3.73f);
        for(int i=0;i<2;i++){
            V a=cake+up(.239f*i);float r=.317f-.091f*i;
            diskAt(a,.056f,.187f,brass,.031f);
            diskAt(a+up(.187f),r*.871f,.033f,china,r,18);
            for(int j=0;j<6;j++)loaf(a+up(.221f)+::disk(j*tau/6)*(r*.67f),.53f-.14f*i);
        }
        bouquet(V(2.87f,1.06f,3.86f),1.69f);
        books(V(1.42f,1.06f,3.95f),5,.36f);
        bottle(V(2.23f,1.06f,3.77f),.099f,glass);
        // Turned brass grinder and walnut drawer.
        block(-.566f,1.174f,3.884f,.273f,.228f,.267f,walnut);
        block(-.566f,1.16f,3.744f,.223f,.132f,.023f,oak);
        oval(V(-.566f,1.166f,3.721f),V(.031f),brass);
        diskAt(V(-.566f,1.288f,3.884f),.055f,.192f,brass,.138f,20,false);
        diskAt(V(-.566f,1.436f,3.884f),.116f,.01f,walnut,-1,20);
        rod(V(-.566f,1.49f,3.884f),V(-.408f,1.56f,3.884f),.014f,brass);
        oval(V(-.408f,1.56f,3.884f),V(.039f),oak);
    }
    void front(){
        // Leave the threshold and the three window apertures open to the street.
        float last=-5;
        for(int j=0;j<4;j++){
            float x=j?(j-1.5f)*2.5f:-3.28f,w=j?1.0375f:.694f;
            float top=j?2.575f:2.529f;
            block((last+x-w)*.5f,1.66f,.033f,x-w-last,3.32f,.066f,cream);
            block(x,(3.32f+top)*.5f,.033f,w*2,3.32f-top,.066f,cream);
            block(x,top+.068f,.091f,w*2+.237f,.136f,.143f,oak);
            trim(x,top+.148f,.106f,w*2+.29f,.178f);
            last=x+w;
            for(int side:{-1,1}){
                block(x+side*(w+.049f),top*.5f,.105f,.114f,top,.16f,walnut);
                if(!j)continue;
                for(int k=0;k<5;k++){
                    float u=x+side*(w-.036f*k);
                    rod(V(u,.51f,.264f),V(u,.97f,.277f),.037f,k%2?teal:spruce,8);
                    rod(V(u,.97f,.277f),V(u-side*.042f*k,2.76f,.24f),.04f,k%2?teal:spruce,8,.061f);
                    diskAt(V(u,.947f,.277f),.044f,.053f,brass);
                }
            }
            if(j){
                block(x,.29f,.072f,2*w,.59f,.144f,spruce);
                trim(x,.574f,.161f,2*w+.21f,.32f);
                block(x,1.578f,.059f,.051f,2,.076f,walnut);
                block(x,1.81f,.059f,2*w,.061f,.08f,walnut);
                for(int i:{-1,1}){
                    block(x+i*.512f,1.578f,.047f,.024f,2,.062f,oak);
                    block(x,1.58f+i*.605f,.047f,2*w,.026f,.063f,oak);
                    for(int k:{-1,1})rod(V(x+i*.512f,2.185f,.053f),V(x+i*.512f+k*.47f,2.563f,.053f),.013f,oak);
                }
                if(j==2)bouquet(V(x+.57f,.622f,.19f),.923f);
            }
        }
        block((last+5)*.5f,1.66f,.03f,5-last,3.32f,.06f,cream);
    }
    void lounge(){
        block(0,.07f,2.8f,10,.14f,5.6f,oak);
        block(0,3.29f,2.8f,10,.06f,5.6f,walnut);
        block(0,1.66f,5.492f,10,3.32f,.109f,cream);
        for(int i:{-1,1}){
            block(i*4.97f,1.66f,2.8f,.06f,3.32f,5.6f,cream);
            block(i*4.889f,.56f,2.8f,.108f,1.124f,5.6f,spruce);
            trim(i*4.823f,1.11f,2.8f,.148f,5.57f);
            for(int k=0;k<6;k++){
                float z=.38f+.928f*k;
                block(i*4.804f,.604f,z,.048f,.83f,.079f,oak);
                block(i*4.855f,2.104f,z,.169f,2.12f,.088f,walnut);
                if(k%2){
                    V a(i*4.802f,2.055f,z-.441f);
                    loop(a,along(.321f),up(.392f),.028f,brass,28);
                    loop(a,along(.288f),up(.355f),.008f,walnut,28);
                    for(int n=0;n<8;n++){
                        float f=n*tau/8;
                        V tip=a+V(0,.291f*sinf(f),.22f*cosf(f));
                        V leaf=V(0,.039f*cosf(f),-.039f*sinf(f));
                        quad(a,mix(a,tip,.5f)+leaf,tip,mix(a,tip,.5f)-leaf,n%2==0?teal:brass);
                    }
                    turn(a,V(.037f,.052f,.052f),brass,10,6);
                }
            }
        }
        front();
        for(int k=-2;k<=2;k++){
            block(k*2.423f,1.68f,5.296f,.174f,3.24f,.186f,walnut);
            block(k*2.413f,3.118f,2.771f,.165f,.251f,5.428f,oak);
            block(k*2.413f,2.978f,2.771f,.205f,.045f,5.428f,walnut);
        }
        for(float z:{.51f,3.13f,5.05f})block(0,3.035f,z,9.91f,.185f,.157f,walnut);
        for(int j=0;j<4;j++){
            float x=(j-1.5f)*2.42f;
            if(j==1)heavens(x);
            else if(j==2){
                for(int s:{-1,1})block(x+s*1.092f,1.34f,5.075f,.09f,2.68f,.421f,walnut);
                for(int k=0;k<5;k++){
                    float y=.833f+.414f*k;
                    trim(x,y,5.075f,2.154f,.446f);
                    if(k<4){books(V(x-.991f,y+.05f,4.982f),9,.385f);books(V(x+.057f,y+.05f,4.982f),8,.367f);}
                }
            }else stock(x,5.024f,true);
            pendant(x-.19f,2.373f,3.618f,.95f);
            if(j){
                float seat=j==1?-1.21f:j==2?1.25f:3.68f;
                seating(seat,(j==2?1.41f:1.59f)+.265f,j);
                pendant(seat+.299f,2.218f,1.655f,.86f);
            }
        }
        bar();
        // The threadbare edge of the entry mat and an open umbrella stand.
        block(-3.24f,.147f,1.367f,1.64f,.013f,2.347f,rose);
        for(int s:{-1,1})block(-3.24f+.706f*s,.155f,1.367f,.025f,.003f,2.246f,paper);
        V vase(-4.38f,.14f,1.85f);
        diskAt(vase,.19f,.56f,spruce,.23f,12);
        diskAt(vase+up(.56f),.238f,.039f,brass,.239f,12);
        for(int i=0;i<3;i++){
            V tip=vase+V(.09f*(i-1),1+i*.13f,.12f*(i%2?1:-1));
            rod(vase,tip,.019f,oak);
            rod(vase+up(.11f),mix(vase,tip,.74f),.019f,i==1?wine:teal,8,.073f);
            loop(tip,side(.053f),up(.059f),.016f,brass);
        }
        bouquet(V(-4.347f,.14f,3.79f),2.33f);
        books(V(-2.184f,.14f,5.044f),13,.594f);
        pack();
    }
    void leaf(){
        // In hinge coordinates. Both sides have a knob and brass escutcheon.
        block(.69f,1.335f,.059f,1.38f,2.38f,.105f,spruce);
        for(int s:{-1,1}){
            float z=.059f+.057f*s;
            for(float u:{.134f,1.244f}){
                block(u,1.211f,z+.016f*s,.017f,1.684f,.018f,brass);
                for(float y:{.404f,2.011f})inlay(V(u,y,z+.043f*s),.059f);
            }
            for(int k=0;k<5;k++)block(.191f+k*.249f,1.338f,z,.023f,2.29f,.025f,jade);
            for(float h:{.28f,2.12f})block(.69f,h,z,1.37f,.086f,.048f,walnut);
            for(float h:{.28f,2.12f})for(int k=0;k<4;k++)
                oval(V(.197f+.321f*k,h,z+.027f*s),V(.017f),brass);
            for(float y:{.37f,2.033f})block(.689f,y,z+.017f*s,1.114f,.019f,.02f,brass);
            V knob(1.197f,1.137f,z);
            turn(knob,V(.119f,.186f,.041f),walnut,20,10);
            loop(knob+along(.028f*s),side(.108f),up(.176f),.011f,brass,24);
            turn(knob+along(.093f*s),V(.081f,.079f,.091f),brass,22,10);
            if(s<0){
                // Painted cream cat in the brass roundel, just below eye level.
                V a(.691f,1.674f,z-.031f);
                loop(a,side(.174f),up(.174f),.008f,brass,32);
                turn(a,V(.109f,.081f,.009f),china,24,8);
                for(int sign:{-1,1}){
                    V ear=a+side(.073f*sign);
                    triangle(ear-side(.048f),ear+side(.036f),ear+V(.017f*sign,.119f,0),china);
                    turn(a+V(.043f*sign,.004f,-.01f),V(.009f,.015f,.004f),walnut,8,5);
                }
            }
        }
        pack();
    }
    void pack(){
        V scale(.1f,1/3.32f,1/5.6f);
        for(auto& t:tris){
            t.a=(t.a-V(0,1.66f,2.8f))*scale;
            t.e=t.e*scale;t.f=t.f*scale;
        }
        build();
        if(tree.empty())throw std::runtime_error("Empty parlour");
        for(int j=0;j<3;j++)if(tree[0].low[j]<-.5399f||tree[0].high[j]>.5399f)
            throw std::runtime_error("Parlour bounds");
    }
};
