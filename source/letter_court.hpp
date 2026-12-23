// At the bend beyond the last wholesaler. All local heights are relative
// to the cobbles at the centre of the passage, not the gate's sill.
struct LetterCourt : Mews {
    LetterCourt(Block& town):Mews(town){}
    const Paint vermilion{0xb7412e,Wood}, celadon{0x397877,Wood}, parchment{0xffe5ac},
        nightBlue{0x19364b,Wood}, linenBlue{0x33608a,Fabric}, sealing{0xcd321c},
        reed{0x986749,Wood}, paper{0xffedd1}, darkGlass{0x20323c,Glass};
    static constexpr float sill=letters::floorY;
    template<typename F>void during(int part,F draw,int tag=letters::dayTag){
        if(m.staticExport){if(tag==letters::dayTag&&letters::visible(part,8))draw();}
        else show(part,draw,tag);
    }
    void clerk(V p,V d,int costume,int shift,meridian::noon::Activity act){
        if(m.staticExport)return;
        V loc=a.w(p),heading=a.x*d.x+a.z*d.z;
        meridian::noon::Resident resident{meridian::local(loc),{dot(heading,E),0,dot(heading,N)},1.694f,costume,act,-1};
        during(shift,[&]{meridian::Close<Block>{m}.person(resident,true);},letters::peopleTag);
        m.hands.back().hub=loc;
    }
    // A forked tail and swept wings. The bird is pierced metal on the
    // roof, a smaller gilt silhouette on the receiving window's badge.
    void swallow(V p,float r,Paint c){
        auto q=[&](float x,float y){return p+V(r*x,r*y,0);};
        V neck=q(.51f,.068f),rump=q(-.29f,-.113f),belly=q(.142f,-.232f);
        tri(neck,rump,belly,c);tri(neck,q(.1f,.198f),rump,c);
        tri(q(.339f,.077f),q(.504f,.22f),q(.81f,.107f),c);
        tri(q(.326f,-.082f),q(.527f,.107f),q(.81f,.107f),c);
        tri(rump,q(-.913f,.109f),q(.06f,.031f),c);
        tri(rump,q(-.76f,-.56f),q(.03f,-.119f),c);
        tri(q(-.152f,.023f),q(-.355f,.549f),q(.197f,.129f),c);
        tri(q(-.355f,.549f),q(-.85f,.836f),q(-.01f,.587f),c);
        tri(q(-.355f,.549f),q(-.01f,.587f),q(.197f,.129f),c);
        tri(belly,q(-.094f,-.101f),q(.292f,-.568f),c);
        tri(belly,q(.292f,-.568f),q(.754f,-.794f),c);
        pin(q(.49f,.125f)-along(.028f),q(.49f,.125f)+along(.026f),r*.031f,nightBlue);
    }
    void crest(V p){
        pin(p,p-along(.128f),1.379f,nightBlue,36);
        p=p-along(.157f);
        ring(p,1.342f,.083f,brass,36);ring(p,1.208f,.031f,gold,32);
        swallow(p-along(.047f),1.073f,gold);
        for(float s:{-1.f,1.f}){
            V stud=p+side(s*1.11f);
            pin(stud,stud-along(.04f),.052f,brass);
        }
    }
    // Jettied upper storeys. Behind each shop front is an actual recessed
    // public room, including the reveal visible past the counter at a slant.
    void house(bool post){
        float mid=post?-7.f:6.f,w=post?10.6f:8.6f,b=w*.5f,d=post?10.5f:8.4f;
        float e=post?10.51f:7.91f,r=post?5.59f:4.664f,top=4.36f;
        Paint wall=post?Paint(0xb95439,Brick):Paint(0xf4c77f,Wall);
        Paint trim=post?nightBlue:celadon,tiles=post?slateBlue:tileRed;
        auto first=m.tris.size();
        V center(mid,0,d*.5f);
        box(center-up(.55f),w,1.8f,d,a.old);
        box(center+up(sill-.053f),w,.106f,d,plank);
        box({mid,2.1f,d*.5f+1.586f},w,4.4f,d-3.13f,wall);
        box({mid,2.27f,3.146f},w,4.08f,.133f,plaster);
        box(center+up((e+top)*.5f)-along(.136f),w+.226f,e-top,d+.384f,wall);
        box(center+up(top-.098f)-along(.129f),w+.35f,.286f,d+.622f,frameWood);
        // The two halves of the front wall leave a service opening.
        float pane=post?3.33f:2.21f;
        for(float s:{-1.f,1.f}){
            box({mid+s*(b-.167f),2.11f,1.52f},.334f,4.36f,3.32f,wall);
            box({mid+s*(b+pane)*.5f,2.2f,.119f},b-pane,4.33f,.331f,wall);
            V corner(mid+s*(b-.151f),0,-.12f);
            box(corner+up(.456f),.523f,1.24f,.534f,grey);
            box(corner+up(2.628f),.423f,3.064f,.413f,oak);
            box(corner+up((top+e)*.5f)-along(.208f),.402f,e-top,.346f,post?wash:oak);
            for(int j=0;j<4;j++){
                V tie(mid+s*(b+.119f),top+(e-top)*.51f,(j+.455f)*d/4);
                box(tie,.09f,e-top,.134f,post?rust:oak);
                V q=tie+side(s*.035f);
                box(q,.134f,1.94f,1.273f,trim);box(q+side(.091f*s),.065f,1.718f,1.069f,shade);
                box(q+side(.152f*s),.068f,1.737f,.091f,wash);
                box(q+side(.152f*s)+up(.273f),.068f,.091f,1.073f,wash);
                box(q+side(.10f*s)-up(.977f),.421f,.132f,1.56f,wash);
            }
        }
        // Upper sash windows, iron ties, one length of repaired gutter.
        for(int j=0;j<(post?2:1);j++){
            float h=post?5.88f+j*3.05f:6.212f;
            for(int k=-1;k<=1;k++){
                V p(mid+k*b*.604f,h,-.398f);
                sash(p,1.399f,post?1.885f:2.08f,trim,k!=0||!post);
                if(!j&&(post?k==0:k!=0))garden(p+V(0,-1.162f,-.467f),1.82f);
                if(post)box(p+up(1.218f),1.797f,.134f,.318f,wash);
                if(k)box(p+side(-k*b*.301f),.169f,post?3.1f:3.507f,.182f,post?rust:frameWood);
            }
        }
        if(post)box({mid,7.39f,-.393f},w+.41f,.23f,.36f,wash);
        V ridge=center+up(e);
        for(float s:{-1.f,1.f}){
            V g=ridge+along(s*(d*.5f+.163f)-.139f);
            tri(g-side(b+.097f),g+side(b+.097f),g+up(r),wall);
            box(g,w+.699f,.283f,.578f,post?wash:oak);
            m.beam(a.w(ridge+side((b+.511f)*s)-up(.145f)),a.w(ridge+up(r+.38f)),.283f,d+1.12f,tiles,a.z);
            V edge(mid+s*(b+.344f),e-.191f,-.44f);
            pin(edge,edge+along(d+1.07f),.129f,copper,9);
            for(float u:{-1.f,1.f})beam(g+side(u*(b+.446f))+along(.398f*s),g+up(r+.406f)+along(.398f*s),.271f,post?wash:oak);
        }
        box(ridge+up(r+.447f),.393f,.199f,d+1.23f,tiles*.81f);
        chimney({mid+(post?-1.97f:1.74f),e,d*.719f},r*.895f,post);
        V g(mid,e,-.394f);
        if(post){
            // Stepped parapet, courier badge, and the weather vane.
            for(int i=-4;i<=4;i++){
                float h=r*(1.088f-.21f*abs(i))+.803f;
                V step=g+side(i*1.222f);
                box(step+up(h*.5f),1.222f,h,.81f,wall);
                box(step+up(h),1.351f,.218f,.982f,wash);
            }
            crest(g+V(0,2.145f,-.427f));
            V mast=g+up(r*1.088f+.893f);
            pin(mast,mast+up(2.3f),.085f,brass,8,.041f);
            pin(mast+up(.044f),mast+up(.358f),.328f,copper,10,.122f);
            swallow(mast+V(0,1.657f,-.105f),1.04f,gold);
        }else{
            for(int k=-3;k<=3;k++){
                float rise=r*(1-abs(k)*.237f);
                box(g+V(k*.236f*b,.5f*rise,-.101f),.138f,rise,.197f,frameWood);
            }
            for(float s:{-1.f,1.f})beam(g+V(s*2.78f,.076f,-.109f),g+V(s*.438f,2.19f,-.109f),.168f,oak);
            sash(g+V(0,1.48f,-.23f),1.107f,1.566f,celadon,true);
        }
        V drain(mid+(post?-1:1)*(b+.312f),0,-.281f);
        pin(drain-up(.213f),drain+up(e-.32f),.097f,copper,9);
        pin(drain+up(e-.35f),drain+up(e-.076f),.149f,copper,9,.268f);
        for(int j=1;j<e;j+=2)pin(drain+up(float(j)),drain+up(j+.156f),.133f,j==3?brass:iron);
        box(drain+V(0,.201f,-.619f),.42f,.418f,1.52f,mortar);
        box(drain+V(0,.42f,-.619f),.229f,.045f,1.45f,basalt);
        // Dry gallery, one worn lip, oak uprights with stone shoes.
        box({mid,sill-.336f,-1.231f},w,.612f,2.511f,grey);
        for(int i=0;i<12;i++){
            float xx=mid+(i-5.5f)*w/12;
            box({xx,sill-.062f,-1.26f},w/12-.005f,.124f,2.52f,i==3?wash:scree);
            box({xx,sill-.051f,-2.51f},w/12-.01f,.099f,.141f,i==3||i==7?wash:mortar);
        }
        box({mid,3.713f,-1.417f},w+.576f,.214f,3.234f,oak);
        m.beam(a.w({mid,4.564f,-.198f}),a.w({mid,3.714f,-3.175f}),.19f,w+.689f,tiles,a.x);
        box({mid,3.646f,-3.098f},w+.83f,.223f,.232f,trim);
        box({mid,3.411f,-2.289f},w+.452f,.384f,.237f,trim);
        for(int k=-1;k<=1;k++){
            V foot(mid+k*(b-.21f),sill,-2.272f);
            box(foot+up(1.502f),.239f,3.023f,.259f,oak);
            box(foot+up(.255f),.387f,.631f,.442f,grey);
            box(foot+up(.551f),.451f,.119f,.478f,wash);
            for(float s:{-1.f,1.f})if(k*s<=0)
                beam(foot+up(2.03f),foot+V(1.087f*s,2.964f,0),.157f,oak);
            beam(foot+up(2.07f),foot+V(0,2.975f,1.021f),.154f,oak);
        }
        // Shallow approach for the barrow on the low side.
        if(post){
            float x=mid-2.49f;
            V p(x-1.081f,sill+.001f,-2.592f),q=p+side(2.162f);
            V v=contact(p.x,-5.462f)+up(.024f),u=contact(q.x,-5.462f)+up(.024f);
            quad(p,q,u,v,scree);tri(p,v,p-up(.34f),mortar);tri(q,u,q-up(.34f),mortar);
            for(float dx:{.372f,1.789f}){
                V l=p+side(dx)+up(.009f),k=mix(v,u,dx/2.162f)+up(.009f);
                quad(l,l+side(.097f),k+side(.097f),k,mortar);
            }
        }
        for(float s:{-1.f,1.f}){
            if(s<0&&post)continue;
            V step(mid+s*b*.5f,.222f,-2.78f);
            box(step,b-.485f,.141f,.418f,grey);
        }
        for(float s:{-1.f,1.f})lampAt({mid+s*b*.467f,2.909f,-1.237f},.71f,.922f);
        // Doors on the raised porch keep the sills level. The two innermost
        // bays are left free for the collection box and the noticeboard.
        V door(mid+(post?-4.265f:3.132f),sill,-.139f);
        box(door+up(1.322f),1.632f,2.686f,.233f,frameWood);
        box(door+V(0,1.336f,-.124f),1.329f,2.582f,.092f,trim);
        for(float s:{-1.f,1.f}){
            V leaf=door+V(s*.286f,.789f,-.166f);
            box(leaf,.488f,1.32f,.051f,oak);
            box(leaf-along(.025f),.406f,1.214f,.032f,trim);
            for(float y:{1.793f,2.266f})
                box(door+V(s*.276f,y,-.183f),.464f,.377f,.061f,shade);
        }
        V grip=door+V(.413f,1.066f,-.216f);
        box(grip,.147f,.374f,.052f,brass);
        pin(grip,grip-along(.117f),.039f,oak,8,.071f);
        box(door+V(0,.045f,-.214f),1.427f,.103f,.424f,wash);
        box(door+V(.113f,.098f,-.359f),.713f,.013f,.117f,mortar);
        box(door+up(2.724f),1.912f,.174f,.608f,honey);
        if(!post)quillSign(door+V(0,1.663f,-2.38f));
        int lot=keepAddress(a.w(center),-a.z,w,e,d,-2,-1,-1);
        properties.at(lot).use=post?.97f:.55f;properties.at(lot).care=post?.641f:.889f;
        m.assignLot(first,lot);
    }
    // Brass quill let into the fascia above the door. Keep the carved
    // disk above head height and away from the sheltered writing surface.
    void quillSign(V p){
        p=p+V(0,1.272f,-.657f);
        for(float s:{-1.f,1.f}){
            V q=p+side(.308f*s);
            beam(q+up(.39f),q+up(.814f),.028f,brass);
        }
        pin(p,p-along(.124f),.539f,celadon,28);
        p=p-along(.15f);ring(p,.511f,.044f,brass,28);p=p-along(.04f);
        V d(-.634f,.77f,0),n(.77f,.634f,0);
        beam(p-d*.414f,p+d*.447f,.027f,gold);
        for(float s:{-1.f,1.f})for(int i=0;i<7;i++){
            V u=p+d*(i*.076f-.241f);
            float f=.137f*sinf((i+.73f)*pi/8);
            quad(u,u+d*.068f,u+d*.162f+n*(s*f*.77f),u+d*.108f+n*(s*f),s<0?paper:gold);
        }
    }
    // Paper packets are tied in pairs. Even the thin letters have folded
    // flaps, raised wax and a clean strip where the string bears on paper.
    void mail(V p,float w,float h,Paint band){
        float d=.641f*w;
        box(p+up(h*.5f),w,h,d,parchment);
        V face=p+up(h+.002f);
        for(float s:{-1.f,1.f}){
            beam(face+V(w*.497f*s,0,d*.472f),face-along(.089f*w),.008f,reed);
            box(p+V(w*.378f*s,h*.5f,0),.043f*w,h+.011f,d+.013f,band);
        }
        V seal=face-along(.089f*w);
        pin(seal,seal+up(.012f),.084f*w,sealing,12,.078f*w);
        pin(seal+up(.012f),seal+up(.014f),.041f*w,brass,7);
        if(h>.068f){
            V tag=p+V(0,h*.603f,-.504f*d);
            box(tag,w*.384f,h*.47f,.008f,paper);
            V l=tag+V(.167f*w,.163f*h,-.006f),r=l-side(.334f*w);
            printed(l,r,r-up(.321f*h),l-up(.321f*h),.063f,.382f,.868f,.957f);
        }
    }
    void cubbies(){
        V o(-7,1.08f,2.682f);
        box(o+up(1.251f),5.726f,2.568f,.203f,shadow);
        for(int i=0;i<=8;i++)box(o+V((i-4)*.7f,1.245f,-.245f),.063f,2.321f,.586f,oak);
        for(int j=0;j<=4;j++)box(o+V(0,.104f+.572f*j,-.279f),5.731f,.084f,.648f,honey);
        for(int i=0;i<8;i++)for(int j=0;j<4;j++){
            V p=o+V((i-3.5f)*.7f,.147f+.572f*j,-.342f);
            box(p+V(0,-.044f,-.277f),.173f,.054f,.041f,brass);
            if((3*i+j)%5<3){
                float t=.147f+.058f*((j*11+i*7)%4);
                box(p+up(t*.5f)+side(.046f),.434f,t,.326f,(i+j)%2?paper:parchment);
                box(p+up(t*.5f)+side(.046f),.048f,t+.012f,.336f,i%3?wine:linenBlue);
            }
        }
    }
    void inkstand(V p){
        box(p+up(.034f),.342f,.068f,.174f,oak);
        for(float s:{-1.f,1.f}){
            V q=p+V(.076f*s,.068f,0);
            pin(q,q+up(.099f),.065f,s<0?nightBlue:darkGlass,9,.053f);
            pin(q+up(.099f),q+up(.113f),.047f,brass,9,.03f);
            if(s<0)continue;
            V tip=q+V(.216f,.686f,.081f);
            pin(q+up(.111f),tip,.007f,honey,5,.002f);
            for(int i=0;i<13;i++)for(float k:{-1.f,1.f}){
                auto shaft=[&](float j){return mix(q+V(.062f,.237f,.023f),tip,j/13);};
                auto fan=[&](float j){return shaft(j)+V(k*.059f,.038f-k*.021f,-.011f)*sinf(pi*j/13);};
                float t=float(i);
                quad(shaft(t),fan(t),fan(t+.94f),shaft(t+1),k<0?paper:parchment);
            }
        }
    }
    // Map the existing sheets in place, even across the turned lower
    // corners. Viewed from the court, screen right is local -X.
    void printed(V tl,V tr,V br,V bl,float left,float right,float v0,float v1){
        using loom::pack;
        float u=pack(left,v0),v=pack(right,v0),w=pack(right,v1),q=pack(left,v1);
        tri(tl,tr,br,loom::encode(loom::Notice,{u,v,w}));
        tri(tl,br,bl,loom::encode(loom::Notice,{u,w,q}));
    }
    void page(V p,float w,float d){
        box(p+up(.004f),w,.008f,d,paper);
        // The letter faces the clerk. Flat pen strokes, broad on the
        // downstroke and fine on the return. Leave room for the reply.
        Paint sepia(0x553433);
        auto word=[&](float x,float z,float width,int seed,int strokes){
            V last{},edge{};
            for(int j=0;j<=strokes*6;j++){
                int letter=j/6,key=seed*11+letter*7;
                float t=j/(strokes*6.f),u=j*pi/3;
                float h=key%5==0?.019f:key%3==0?.012f:.0075f;
                float y=.0018f*sinf(seed+t*5)+h*(.5f-.5f*cosf(u));
                V here=p+V((x+width*t)*w+.0049f*sinf(u)+.53f*y,.0093f,z*d-y);
                float nib=.00064f+.00036f*cosf(u+.73f);
                V e=V(.63f,0,1)*nib;
                if(j)quad(last-edge,last+edge,here+e,here-e,sepia);
                last=here;edge=e;
            }
        };
        word(-.294f,-.302f,.2f,0,5);word(-.067f,-.302f,.109f,1,3);
        for(int i=0;i<4;i++){
            float x=-.376f,z=-.154f+.076f*i;
            for(int j=0;j<(i==3?2:4);j++){
                int k=i*5+j;
                float length=.127f+.022f*((k*3)%4);
                word(x,z,length,k,3+k%3);
                x+=length+.036f;
            }
        }
    }
    void service(bool post){
        using namespace letters;
        float mid=post?-7.f:6.f,f=post?3.33f:2.21f;
        Paint face=post?vermilion:celadon;
        V ledge(mid,sill+.989f,-.114f);
        box(ledge-up(.525f),f*2,.946f,.397f,face);
        for(int k=-2;k<=2;k++){
            V t=ledge+V(k*f*.38f,-.521f,-.239f);
            box(t,f*.348f,.734f,.14f,oak);
            box(t-along(.061f),f*.307f,.653f,.082f,face);
        }
        box(ledge-up(.05f),2*f+.39f,.10f,.956f,plank);
        box(ledge+V(0,-.083f,-.47f),2*f+.342f,.116f,.043f,honey);
        for(float x:{-.828f,.633f}){
            V hand=ledge+V(x*f,.001f,-.341f);
            box(hand,.438f,.006f,.122f,honey);
            box(hand+V(.071f,-.003f,-.137f),.314f,.017f,.027f,brass);
        }
        for(float s:{-1.f,1.f}){
            V postAt(mid+s*f,2.16f,-.147f);
            box(postAt,.176f,3.568f,.359f,oak);
            box(postAt+up(.967f),.25f,.171f,.434f,honey);
        }
        box({mid,3.78f,0},2*f,.967f,.336f,face);
        for(int i=-4;i<=4;i++){
            V glass(mid+i*f*.21f,3.492f,-.198f);
            box(glass,f*.193f,.29f,.095f,shade);
            beam(glass+V(-f*.086f,-.142f,-.061f),glass+V(f*.086f,.142f,-.061f),.033f,brass);
        }
        box({mid,3.284f,-.096f},2*f+.262f,.129f,.482f,oak);
        if(post)cubbies();
        else{
            box({6,2.137f,2.809f},3.873f,2.862f,.296f,frameWood);
            for(int j=0;j<4;j++){
                box({6,1.043f+.62f*j,2.553f},3.934f,.083f,.541f,honey);
                for(int k=0;k<16;k++){
                    float h=.345f+.041f*((k*3+j)%5);
                    V v(4.321f+.222f*k,1.084f+.62f*j+h*.5f,2.511f);
                    box(v,.174f,h,.31f,k%5==2?claret:k%2?fir:reed);
                    for(float s:{-.31f,.22f})box(v+V(0,h*s,-.163f),.168f,.014f,.014f,brass);
                }
            }
        }
        during(post?Shutters:Blinds,[&]{
            for(int i=0;i<14;i++)
                box({mid+(i-6.5f)*f/7,2.327f,-.211f},f/7-.004f,1.841f,.151f,i==4?face*.8f:face);
            for(float z:{1.666f,2.934f})box({mid,z,-.306f},2*f,.127f,.107f,oak);
            box({mid,2.212f,-.343f},.216f,.46f,.066f,brass);
            halo({mid,2.12f,-.417f},up(),side(),.073f,.019f,iron,10);
        });
        during(post?Counter:Ink,[&]{
            if(post){
                mail(ledge+side(-2.39f),.659f,.344f,canopy);
                mail(ledge+V(-2.376f,.35f,.006f),.423f,.131f,linenBlue);
                mail(ledge+V(1.357f,.004f,-.076f),.319f,.029f,wine);
                mail(ledge+side(2.306f),.708f,.398f,wine);
                // Shallow brass balance for weighing small packets.
                V b=ledge+side(-1.078f);
                box(b+up(.051f),.816f,.102f,.326f,oak);
                pin(b+up(.102f),b+up(.767f),.051f,brass,8,.031f);
                pin(b+up(.764f),b+up(.877f),.112f,brass,10,.011f);
                beam(b+V(-.41f,.709f,0),b+V(.41f,.709f,0),.045f,brass);
                for(float s:{-1.f,1.f}){
                    V pan=b+V(.393f*s,.268f,0);
                    pin(pan,pan+up(.047f),.101f,brass,16,.202f);
                    for(int j=0;j<3;j++)beam(pan+V(.18f*sinf(2*pi*j/3),.05f,.18f*cosf(2*pi*j/3)),pan+up(.435f),.009f,brass);
                }
            }else{
                V desk=ledge+side(.89f);
                box(desk+up(.013f),1.052f,.026f,.654f,felt);
                page(desk+up(.028f),.351f,.47f);
                inkstand(desk+V(.315f,.028f,.122f));
                mail(desk+V(-.38f,.036f,-.061f),.238f,.013f,linenBlue);
                for(int i=0;i<5;i++){
                    V roll=ledge+V(-1.903f+.158f*i,.076f,0);
                    pin(roll-along(.275f),roll+along(.348f),.071f,parchment,11);
                    pin(roll-along(.277f),roll-along(.273f),.031f,oak,11);
                    pin(roll,roll+along(.052f),.075f,wine,11);
                }
            }
        });
        clerk({mid-(post?.453f:.423f),sill,.856f},-along(),post?22:17,post?Counter:Ink,meridian::noon::Serve);
    }
    void underpass(){
        // A kerb returns around the small sunken garden behind the loft.
        for(int i=0;i<10;i++){
            V p=contact(2.585f+i*.981f,12.086f);
            box(p,.991f,.862f,.376f,a.old);
            box(p+up(.42f),.986f,.113f,.493f,i==2?wash:grey);
            if(i%2)m.leaves(a.w(p+V(0,.416f,.47f)),{1.133f,.61f,.51f},50,7);
        }
        // A small bridge loft spans the stepped path. A ribbon of daylight
        // between the two roofs is visible at the far mouth of the passage.
        box({0,4.993f,1.396f},3.433f,2.481f,4.293f,plaster);
        for(float z:{-.77f,3.567f}){
            box({0,3.746f,z},3.605f,.266f,.384f,frameWood);
            box({0,6.209f,z},3.604f,.32f,.379f,oak);
            for(float x:{-1.549f,0.f,1.549f})box({x,5.f,z},.199f,2.389f,.251f,oak);
            if(z<0)for(float x:{-.786f,.786f})sash({x,5.039f,z-.15f},.807f,1.229f,celadon,false);
            for(float s:{-1.f,1.f}){
                beam({s*1.659f,2.486f,z},{s*.701f,3.742f,z},.221f,oak);
                box({s*1.601f,1.441f,z},.233f,4.096f,.264f,oak);
                box({s*1.601f,-.083f,z},.306f,1.547f,.366f,grey);
            }
        }
        for(float s:{-1.f,1.f})
            m.beam(a.w({0,6.345f,1.396f+s*2.659f}),a.w({0,7.277f,1.396f}),.216f,3.591f,verdigris,a.x);
        lampAt({0,2.88f,.33f},.944f,.863f);
        // Round collection box just inside the gallery stays in service
        // after the shutters close. The paper slot faces the public way.
        V c(-2.621f,sill,-.586f);
        pin(c,c+up(.203f),.371f,nightBlue,12,.302f);
        pin(c+up(.186f),c+up(1.322f),.317f,vermilion,16);
        for(float h:{.196f,.34f,1.301f})pin(c+up(h),c+up(h+.06f),.347f,brass,16);
        pin(c+up(1.347f),c+up(1.519f),.412f,copper,16,.13f);
        pin(c+up(1.516f),c+up(1.62f),.081f,gold,8,.044f);
        box(c+V(0,1.1f,-.303f),.462f,.198f,.088f,brass);
        box(c+V(0,1.081f,-.359f),.382f,.068f,.041f,shadow);
        box(c+V(0,1.216f,-.353f),.501f,.051f,.18f,brass);
        V mark=c+V(0,.713f,-.324f);
        box(mark,.361f,.224f,.046f,paper);
        for(float s:{-1.f,1.f})beam(mark+V(.181f*s,.109f,-.028f),mark+V(0,-.043f,-.028f),.019f,oak);
        pin(mark+V(0,-.034f,-.031f),mark+V(0,-.034f,-.053f),.046f,sealing,10);
    }
    // A quiet board under the scribe's canopy. Three illustrated notices
    // also appear on the Ignis board. Leave two small local slips below.
    void board(){
        V p(2.791f,1.997f,-.188f);
        box(p,1.956f,1.641f,.214f,celadon);
        for(int k=-4;k<=4;k++)box(p+V(.194f*k,0,-.108f),.19f,1.399f,.029f,k==1?reed:frameWood);
        for(float s:{-1.f,1.f}){
            box(p+V(.916f*s,0,-.151f),.106f,1.434f,.113f,oak);
            box(p+V(0,.751f*s,-.153f),2.036f,.123f,.154f,oak);
        }
        box(p+V(0,.843f,-.163f),2.173f,.088f,.332f,celadon);
        for(int j=0;j<5;j++){
            float w=j==1?.403f:j==2?.337f:.372f,h=j<3?.534f:.291f;
            V center=p+V(j<3?(j-1)*.534f:j==3?-.492f:.102f,j<3?.298f-.061f*(j%2):-.324f,-.137f);
            float t=j==2?.154f:.032f*(j-1.26f);
            V ex(cosf(t),sinf(t),0),ey(-sinf(t),cosf(t),0);
            auto v=[&](float x,float y){return center+ex*(x*w)+ey*(y*h);};
            V curl(0,0,-.029f);
            pin(v(0,.442f),v(0,.442f)+curl,.015f,j==3?sealing:brass);
            if(j<3){
                int panel=j==0?0:j==1?2:1;
                float u=.009f+.5f*(panel%2),b=panel<2?.009f:.492f;
                float h=panel<2?.466f:.495f;
                V l=v(.5f,-.409f),r=v(-.5f,-.409f);
                printed(v(.5f,.5f),v(-.5f,.5f),r,l,u,u+.482f,b,b+h*.909f);
                printed(l,r,v(-.5f,-.5f)+curl,v(.5f,-.5f)+curl*.29f,
                        u,u+.482f,b+h*.909f,b+h);
                continue;
            }
            float u=j==3?.054f:.597f;
            printed(v(.5f,.5f),v(-.5f,.5f),v(-.5f,-.5f),v(.5f,-.5f),
                    u,u+(j==3?.358f:.321f),.864f,.973f);
            pin(v(-.341f,-.316f),v(-.341f,-.316f)+curl*.691f,.033f,j==3?vermilion:nightBlue,10);
        }
        for(int i=0;i<21;i++){
            V dot=p+V(.745f*sinf(i*2.271f),.621f*cosf(i*.53f),-.121f);
            pin(dot,dot-along(.006f),.006f,shadow,4);
        }
        // A found mitten hangs by the cuff, out of the rain.
        V hook=p+V(.636f,-.157f,-.151f);
        pin(hook,hook-along(.15f),.018f,brass);
        beam(hook-along(.148f),hook+V(0,.046f,-.168f),.029f,brass);
        V top=hook-along(.128f)-up(.039f);
        halo(top,up(),side(),.048f,.011f,linenBlue,9);
        V cuff=top-up(.093f);
        box(cuff,.147f,.091f,.056f,linenBlue);
        for(float h:{-.019f,.018f})box(cuff+up(h),.149f,.009f,.06f,sail);
        pin(cuff-up(.038f),cuff-up(.187f),.065f,linenBlue,10,.073f);
        pin(cuff-up(.186f),cuff-up(.24f),.073f,linenBlue,10,.041f);
        pin(cuff+V(-.039f,-.093f,0),cuff+V(-.116f,-.162f,0),.049f,linenBlue,8,.018f);
    }
    void rest(){
        V foot=contact(11.724f,-5.513f);
        box(foot-up(.106f),2.119f,.283f,.819f,grey);
        foot=foot+up(.036f);
        for(float s:{-1.f,1.f}){
            for(float k:{-1.f,1.f})box(foot+V(.692f*s,.213f,.189f*k),.099f,.436f,.104f,oak);
            box(foot+V(.692f*s,.694f,.199f),.092f,.596f,.093f,frameWood);
        }
        for(int k=-1;k<=1;k++)box(foot+V(0,.445f,.161f*k),1.842f,.082f,.152f,k==1?plank:honey);
        for(int k=0;k<2;k++)box(foot+V(0,.726f+.137f*k,.191f),1.861f,.126f,.071f,k?celadon:oak);
        for(int i=0;i<2;i++){
            V plot=contact(i?11.85f:-12.34f,i?-7.38f:-8.42f);
            box(plot,2.291f,.642f,2.316f,grey);
            box(plot+up(.347f),2.492f,.162f,2.498f,wash);
            box(plot+up(.43f),2.018f,.083f,2.02f,soot);
            m.treeAt(a.w(plot+up(.437f)),i?8.719f:7.68f);
            m.leaves(a.w(plot+up(.529f)),{.968f,.305f,.973f},48,7);
        }
        m.lantern(a.w(contact(10.191f,-7.237f)),3.636f);
        // Two mail runs, separate from the pedestrian shortcut. Bags and
        // the handcart leave together. No through route for full wagons.
        using namespace letters;
        V cart=contact(-6.992f,-6.517f);
        during(Sacks,[&]{
            handcart(cart,5);
            for(int i=0;i<3;i++){
                V p=cart+V((i-1)*.362f,1.305f,.528f);
                Paint cloth=i==0?wine:i==1?linenBlue:canopy;
                pin(p,p+up(.398f),.168f,cloth,10,.19f);
                pin(p+up(.397f),p+up(.579f),.19f,cloth,10,.068f);
                pin(p+up(.573f),p+up(.643f),.072f,cloth,10,.141f);
                pin(p+up(.557f),p+up(.591f),.088f,rope,9);
                box(p+V(0,.249f,-.178f),.141f,.104f,.02f,parchment);
                beam(p+V(0,.57f,-.085f),p+V(0,.29f,-.19f),.011f,twine);
            }
        });
        clerk(contact(-5.364f,-6.187f),-side(),29,Sacks,meridian::noon::Cradle);
    }
    void build(){
        auto start=m.triangleCount();auto seed=m.seed;m.seed=432038;
        a.x=letters::X;a.z=letters::Z;a.o=letters::base();
        house(true);house(false);underpass();board();
        service(true);service(false);rest();m.seed=seed;
        printf("LETTERS two houses and a shared passage, %zu triangles\n",m.triangleCount()-start);
    }
};
