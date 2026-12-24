// The paper lane turns behind the print works. North light for two makers,
// an east-facing hall across the reading court. All dimensions in metres.
struct BookCourt : PrintWorks {
    BookCourt(Block& town):PrintWorks(town){}
    int site=0;
    const Paint mulberry{0x65364b,Wood}, malachite{0x216057,Wood}, damson{0x351c34},
        saffronWall{0xedad69,Wall}, vellumWall{0xf8dba9,Wall}, bone{0xf8ddb0,Brick},
        lampBlack{0x171723}, bottleGreen{0x28474b,Metal}, redLead{0xa73627},
        river{0x27638a}, ember{0xff772c,Bulb}, stamped{0xdca749,Gilt};
    template<class F>void timed(bool daytime,F draw){
        int k=site*2+!daytime;
        if(m.staticExport){if(bookcourt::visible(k,12))draw();}
        else show(k,draw,bookcourt::tag);
    }
    void stoop(){
        auto s=bookcourt::sites[site];
        float d=s.depth,w=s.half;
        box({0,-1,(d-1.5f)*.5f},w*2+.33f,1.86f,d+1.84f,basalt);
        box({0,-.052f,-.75f},w*2+.42f,.104f,1.5f,slab);
        box({0,-.052f,d*.5f},2*w+.38f,.104f,d,site==bookcourt::Library?plank:slab);
        box({0,-.194f,-1.672f},w*2+.47f,.137f,.126f,limestone);
        // The two lines rubbed into the ramp continue onto the doorstep.
        auto pt=[&](float x,float z){return V(x,bookcourt::approach(site,x,z).y-a.o.y,z);};
        for(float t:{-1.f,1.f}){
            float x=t*bookcourt::edge;
            V h=pt(x,bookcourt::toe),g=pt(x,bookcourt::lip);
            if(t<0)quad(h,g,pt(-x,g.z),pt(-x,h.z),scree);
            quad(h,g,g-up(1.1f),h-up(.12f),grey);
            beam(h,g,.102f,limestone);
            V u=pt(t*.6f,h.z)+up(.008f),v=pt(t*.6f,g.z)+up(.008f);
            quad(u-side(.112f),v-side(.128f),v+side(.12f),u+side(.09f),scree*.86f);
            for(int j=0;j<3;j++){
                V p(t*(2.53f+j*(w-2.82f)*.47f),.006f,-.747f);
                box(p,.035f,.012f,1.461f,joint);
            }
        }
        box({0,.015f,.024f},2.91f,.036f,.6f,honey);
        box({.254f,.036f,-.031f},1.23f,.008f,.366f,endWood);
    }
    // Square spandrels cut out around a real circular arch.
    void arch(V c,float r,Paint wall,Paint rim,bool glass=false){
        V last=c+side(r);
        for(int j=1;j<=18;j++){
            float t=j*tau/36;
            V b=c+side(cosf(t)*r)+up(sinf(t)*r);
            V l=last+up(c.y+r+.04f-last.y),q=b+up(c.y+r+.04f-b.y);
            quad(last,b,q,l,wall);
            beam(last,b,.192f,rim);
            if(glass&&!m.staticExport)tri(last,b,c,Paint(clearSash,LeadLight));
            last=b;
        }
    }
    void doubleDoor(Paint paint){
        for(float t:{-1.f,1.f}){
            V p(t*1.47f,0,-.033f);
            box(p+up(1.64f),.247f,3.28f,.405f,frameWood);
            box(p+up(.303f),.427f,.606f,.533f,limestone);
            box(p+up(3.18f),.394f,.132f,.534f,brass);
        }
        timed(false,[&](){
            for(float t:{-1.f,1.f}){
                V p(t*.686f,1.586f,0);
                box(p,1.366f,3.172f,.134f,paint);
                for(float k:{-1.f,1.f}){
                    box(p+V(0,k*.754f,-.081f),1.132f,.104f,.058f,iron);
                    box(p+V(k*.533f,0,-.083f),.092f,3.068f,.047f,frameWood);
                }
                ring(p+V(-t*.455f,-.347f,-.136f),.094f,.026f,brass,10);
            }
        });
        timed(true,[&](){
            for(float t:{-1.f,1.f}){
                V p(t*1.473f,1.58f,.774f);
                box(p,.144f,3.16f,1.34f,paint);
                for(float k:{-1.f,1.f})
                    box(p+V(-.08f*t,k*.837f,0),.061f,.098f,1.194f,iron);
                pin(p+along(.473f),p+V(-t*.156f,0,.473f),.074f,brass);
            }
        });
        box({0,3.257f,0},3.27f,.175f,.401f,frameWood);
    }
    void pendant(V p,float length){
        V top=p+up(.38f);
        pin(top,p+up(length),.022f,bronze);
        pin(p-up(.174f),p+up(.22f),.151f,lampGlass,8,.2f);
        pin(p+up(.211f),top,.265f,bronze,8,.053f);
        pin(p-up(.245f),p-up(.168f),.063f,brass,8,.193f);
        for(int j=0;j<4;j++){
            V v=disk(tau*j/4);
            beam(p+v*.143f-up(.178f),p+v*.196f+up(.217f),.023f,iron);
        }
    }
    void sash(V p,V u,float width,float ht,int n,int parts=CompleteGrid){
        daylight(p,u,width,ht,n,parts);
        V l=p-u*(width*.5f),r=p+u*(width*.5f);
        for(V q:{l,r})beam(q,q+up(ht),.201f,frameWood);
        beam(l,r,.278f,limestone);
        beam(l+up(ht),r+up(ht),.204f,frameWood);
    }
    void flank(float x,float d,float top,Paint wall){
        box({x,.532f,d*.5f},.303f,1.064f,d,wall);
        box({x,(top+4.45f)*.5f,d*.5f},.298f,top-4.45f,d,wall);
        for(int j=0;j<3;j++){
            float z=d*(j+.5f)/3;
            sash({x,1.064f,z},along(),d/3-.5f,3.386f,6);
            for(float t:{-1.f,1.f})
                box({x,2.756f,z+t*(d/6-.125f)},.337f,3.423f,.252f,wall);
        }
        for(int j=0;j<=3;j++){
            box({x,top*.5f,d*j/3},.448f,top,.326f,frameWood);
            box({x,.393f,d*j/3},.567f,.786f,.466f,limestone);
        }
    }
    void shopShell(bool cast){
        float h=6.9f,d=10.4f,e=5.6f,peak=9.78f;
        Paint wall=cast?ruskin:saffronWall,wood=cast?pine:mulberry,cover=cast?redRoof:blueSlate;
        doubleDoor(wood);
        for(float t:{-1.f,1.f}){
            flank(h*t,d,e,wall);
            box({4.18f*t,.554f,0},5.44f,1.108f,.34f,wall);
            box({4.18f*t,.268f,-.033f},5.54f,.536f,.437f,basalt);
            sash({t*4.181f,1.108f,0},side(),4.71f,2.986f,9);
            for(float k:{-1.f,1.f})
                box({t*4.18f+k*2.54f,2.65f,0},.381f,3.092f,.357f,wood);
            V peakA(0,peak,-.722f),tip(t*7.59f,e-.419f,-.722f);
            quad(peakA,tip,tip+along(11.738f),peakA+along(11.738f),cover);
            beam(tip,tip+along(11.738f),.257f,verdigris);
            for(float end:{-.733f,11.023f}){
                beam({0,peak,end},{tip.x,tip.y,end},.323f,wood);
                beam({0,peak+.125f,end},{tip.x,tip.y+.125f,end},.073f,brass);
            }
            for(float z:{.173f,3.45f,6.9f,10.259f}){
                V foot(t*6.688f,5.297f,z);
                beam(foot,{0,9.53f,z},.296f,frameWood);
                beam(foot-up(1.751f),foot-side(t*1.976f),.226f,honey);
                beam(foot,{0,5.297f,z},.231f,frameWood);
            }
            V pot(t*6.175f,0,-.639f);
            pin(pot,pot+up(.621f),.304f,rust,10,.427f);
            m.leaves(a.w(pot+up(.72f)),{.46f,.272f,.412f},21,3);
        }
        box({0,3.681f,0},2.848f,.869f,.252f,wood);
        box({0,4.842f,0},13.84f,1.51f,.308f,wall);
        box({0,4.128f,-.115f},14.11f,.222f,.376f,wood);
        box({0,5.516f,0},14.188f,.256f,.548f,frameWood);
        box({0,2.804f,d},13.871f,5.612f,.327f,wall);
        for(float z:{0.f,d}){
            tri({-h,e,z},{h,e,z},{0,peak,z},wall);
            for(int j=-3;j<=3;j++)
                box({1.693f*j,7.621f-.49f*std::abs(j),z},.196f,4.024f-.98f*std::abs(j),.394f,wood);
        }
        beam({0,peak,-.8f},{0,peak,d+.78f},.28f,verdigris);
        box({0,4.25f,-.764f},4.73f,.181f,1.498f,wood);
        for(float t:{-1.f,1.f}){
            beam({t*1.742f,3.438f,-.166f},{t*1.742f,4.221f,-1.345f},.14f,honey);
            pendant({t*1.994f,3.107f,-1.108f},1.161f);
            pendant({t*2.507f,3.482f,3.45f},1.803f);
        }
        // Round trade signs: a droplet in a brass ring and three sorts of type.
        V c(0,5.834f,-.418f);
        pin(c+along(.11f),c,1.231f,wood,28);
        ring(c-along(.044f),1.175f,.081f,brass,28);
        if(cast){
            for(int j=-1;j<2;j++){
                V b=c+V(j*.424f,-.538f,-.065f);
                float ht=j==0?1.278f:.891f;
                box(b+up(ht*.5f),.324f,ht,.073f,bone);
                box(b+up(ht*.69f)-along(.047f),.33f,.071f,.023f,wood);
                box(b+up(ht),.261f,.101f,.09f,stamped);
            }
        }else{
            V b=c-up(.231f)-along(.058f);
            pin(b,b-along(.029f),.508f,stamped,20);
            tri(b-side(.469f),b+side(.469f),b+up(1.084f),stamped);
            star(b-along(.047f),.338f,damson);
        }

    }
    void bottle(V b,Paint c,float scale=1){
        auto h=[&](float y){return b+up(y*scale);};
        pin(b,h(.229f),.121f*scale,c,8,.131f*scale);
        pin(h(.224f),h(.296f),.131f*scale,c,8,.057f*scale);
        pin(h(.296f),h(.351f),.065f*scale,c,8);
        pin(h(.351f),h(.394f),.047f*scale,honey);
        box(h(.115f)-along(.124f*scale),.132f*scale,.108f*scale,.012f,vellum);
        star(h(.115f)-along(.133f*scale),.047f*scale,redLead);
    }
    void workStool(V b){
        pin(b+up(.528f),b+up(.595f),.322f,honey,12);
        halo(b+up(.217f),side(),along(),.24f,.037f,bronze,9);
        for(int j=0;j<3;j++){
            V v=disk(j*tau/3);
            pin(b+v*.3f,b+v*.194f+up(.539f),.04f,frameWood,6,.055f);
        }
    }
    // Mark consignments with the same star as the proofs. Different wax
    // seals tie the packages to different suppliers at the north gate.
    void deliveries(bool cast){
        V b(-3.551f,0,-.776f);
        if(cast){
            chest(b,1.612f,.613f,.878f,true);
            for(int j=0;j<7;j++){
                V q=b+V(-.383f+.228f*(j%4)+.113f*(j/4),.691f+.144f*(j/4),0);
                box(q,.207f,.144f,.518f,j<4?typeGrey:pewter);
                box(q-up(.014f)-along(.263f),.134f,.042f,.013f,bronze);
            }
        }else{
            for(int j=0;j<2;j++){
                V q=b+side(j?.418f:-.416f);
                pin(q,q+up(.43f),.251f,oak,12,.34f);
                pin(q+up(.43f),q+up(.856f),.34f,oak,12,.259f);
                for(float y:{.125f,.415f,.714f})pin(q+up(y),q+up(y+.046f),y==.415f?.354f:.294f,iron,12);
                pin(q+up(.857f),q+up(.884f),.238f,honey,12);
                pin(q+V(.093f,.885f,0),q+V(.093f,.922f,0),.038f,frameWood);
            }
        }
        V q=b+V(-.358f,cast?.363f:.486f,cast?-.453f:-.358f);
        box(q,.297f,.208f,.021f,vellum);
        star(q-along(.016f),.081f,cast?lapis:redLead);
    }
    void inkShop(){
        // Slab and muller in the light, stock behind them and dry swatches above.
        Paint colours[]={lampBlack,bottleGreen,river,redLead,damson,malachite};
        for(int j=0;j<2;j++){
            float x=j?3.26f:-3.26f;
            tableTop({x,0,4.56f},3.42f,1.48f,.912f);
            V b(x,1.026f,4.42f);
            box(b-up(.057f),1.74f,.114f,1.021f,Paint(0xcfbca2));
            workStool({x+1.518f,0,3.514f});
            Paint dye=j?lampBlack:river;
            for(int k=0;k<13;k++){
                float r=.008f+.003f*(k%4);
                V drop=b+V(-.562f+.112f*sinf(k*3.9f),.003f,.309f*cosf(k*8.347f));
                pin(drop,drop+up(.003f),r,dye*.76f,6);
            }
            for(int k=0;k<5;k++){
                V c=b+V(.06f*k,.006f+.002f*k,.024f*(k%2));
                pin(c,c+up(.003f),.356f-.037f*k,dye,24);
            }
            V u=b+V(-.253f,.011f,.097f);
            pin(u,u+up(.18f),.152f,bottleGreen,12,.062f);
            pin(u+up(.18f),u+up(.27f),.065f,celadon,10,.093f);
            beam(b+V(.164f,.024f,-.117f),b+V(.614f,.054f,-.114f),.066f,pewter);
            pin(b+V(.601f,.054f,-.114f),b+V(.947f,.04f,-.108f),.052f,honey);
            for(float dx:{.643f,.873f})pin(b+V(dx,.044f,-.11f),b+V(dx+.026f,.044f,-.11f),.058f,brass);
            V rim=b+V(1.232f,-.11f,.682f);
            pin(rim,rim+up(.172f),.103f,celadon,10,.172f);
            pin(rim+up(.167f),rim+up(.178f),.15f,dye,10);
            for(int k=0;k<3;k++){
                V h=rim+V(-.112f+.116f*k,.404f+.078f*k,.037f*k);
                pin(rim+up(.113f),h,.012f,honey);
                pin(h,h+up(.048f),.016f,brass);
                pin(h+up(.047f),h+up(.123f),.024f,colours[k+1],7,.003f);
            }
            for(int k=0;k<4;k++)
                bottle({x-1.452f+.342f*(k%2),.912f,4.303f+.428f*(k/2)},colours[k+j],.869f+.114f*k);
            packet({x+1.306f,.912f,4.441f},.55f,.777f,.084f,vellum);
            V c(x,2.647f,5.436f);
            for(float t:{-1.f,1.f})pin(c+side(t*1.629f),c+V(t*1.629f,-1.968f,-.209f),.038f,honey);
            pin(c-side(1.659f),c+side(1.659f),.019f,twine);
            for(int k=0;k<5;k++){
                V p=c+side((k-2)*.586f);
                float tall=.596f+.116f*(k%2);
                V page=p-up(tall*.5f)-along(.024f);
                box(page,.48f,tall,.016f,vellum);
                box(p-along(.048f),.047f,.132f,.063f,honey);
                star(page+up(.075f)-along(.014f),.15f,colours[k]);
                for(int y=0;y<3;y++)box(page+V(0,-.124f-.044f*y,-.014f),.33f-.04f*y,.021f,.008f,colours[k]*(1+.212f*y));
            }
        }
        for(int j=0;j<4;j++){
            V b(-5.19f+1.37f*(j%2),0,7.91f+1.319f*(j/2));
            pin(b,b+up(.626f),.483f,oak,14,.569f);
            pin(b+up(.626f),b+up(1.294f),.569f,oak,14,.48f);
            for(float y:{.13f,.661f,1.171f})pin(b+up(y),b+up(y+.063f),y==.661f?.578f:.519f,iron,14);
            pin(b+up(1.29f),b+up(1.324f),.447f,honey,14);
        }
        for(int j=0;j<4;j++){
            float y=.46f+j*.722f;
            box({2.76f,y,9.627f},6.4f,.115f,.823f,honey);
            for(int k=0;k<10;k++)
                if((j*5+k)%7!=4)bottle({.146f+.574f*k,y+.058f,9.551f},colours[(j+k/3)%6],.952f+.127f*((k+j)%4));
        }
        for(float x:{-.31f,2.76f,5.83f})box({x,1.449f,9.313f},.166f,2.898f,.136f,frameWood);
        for(float x:{-4.1f,4.1f}){
            box({x,1.134f,.348f},4.327f,.082f,.587f,honey);
            for(int j=0;j<7;j++)bottle({x+(j-3)*.469f,1.175f,.381f},colours[j%6],.713f+.191f*(j%3));
        }
        plate({-4.325f,3.383f,10.198f},side(1.012f),up(1.186f));

    }
    void caster(){
        // Brick hearth under its own flue. Tools are cold after closing.
        V o(-2.588f,0,8.712f);
        box(o+up(.43f),3.652f,.86f,2.618f,brick);
        box(o+up(.879f),3.81f,.157f,2.776f,basalt);
        box(o+V(0,1.961f,.861f),3.617f,2.121f,.474f,soot);
        for(float t:{-1.f,1.f}){
            box(o+V(1.568f*t,1.932f,0),.525f,2.044f,2.426f,russet);
            box(o+V(1.568f*t,2.236f,0),.674f,.194f,2.534f,limestone);
        }
        arch(o+V(0,2.25f,-1.164f),1.317f,brick,basalt);
        box(o+up(4.222f),3.809f,1.241f,2.646f,russet);
        box(o+up(3.67f),4.016f,.251f,2.805f,iron);
        box(o+up(8.199f),1.729f,7.129f,1.769f,brick);
        for(float y:{4.866f,10.512f,11.606f})box(o+up(y),2.037f,.251f,2.023f,limestone);
        for(int k=0;k<19;k++){
            V b=o+V(-1.066f+.333f*(k%7),.972f,-.811f+.405f*(k/7));
            pin(b,b+up(.084f+.046f*(k%4)),.199f,soot,6,.129f);
        }
        timed(true,[&](){
            for(int k=0;k<13;k++){
                V b=o+V(-.986f+.32f*(k%7),1.031f,-.739f+.434f*(k/7));
                pin(b,b+up(.14f+.063f*(k%3)),.122f,ember,6,.061f);
            }
        });
        V crucible=o+V(.118f,1.202f,-.43f);
        for(float t:{-1.f,1.f})
            beam(o+V(t*1.45f,1.182f,-.43f),crucible+side(.276f*t),.081f,iron);
        pin(crucible,crucible+up(.513f),.325f,iron,12,.447f);
        pin(crucible+up(.512f),crucible+up(.521f),.394f,pewter,12);
        pin(crucible+up(.414f),crucible+V(1.046f,.683f,-.828f),.048f,iron);
        tableTop({3.151f,0,4.458f},3.729f,1.756f,.94f);
        workStool({4.826f,0,3.146f});
        V b(3.052f,.94f,4.231f);
        box(b+up(.038f),1.728f,.076f,.926f,frameWood);
        // Two separated cheeks of the hand mould, copper matrices, gauge.
        for(float t:{-1.f,1.f}){
            V q=b+V(t*.222f,.077f,0);
            box(q+up(.07f),.244f,.14f,.498f,pewter);
            box(q+V(t*.084f,.169f,0),.08f,.077f,.464f,iron);
            pin(q+up(.069f),q+V(t*.521f,.084f,0),.068f,honey,9,.092f);
            for(float r:{.167f,.439f})
                pin(q+V(t*r,.078f,0),q+V(t*(r+.037f),.081f,0),r<.2f?.08f:.093f,brass,10);
            box(q+V(0,.086f,-.21f),.111f,.21f,.062f,brass);
            pin(q+V(0,.069f,-.248f),q+V(0,.069f,-.265f),.035f,bronze,8);
            box(q+V(-t*.079f,.142f,.012f),.049f,.01f,.271f,soot);
            for(float u:{-.126f,.143f})pin(q+V(t*.084f,.206f,u),q+V(t*.084f,.221f,u),.024f,pewter,8);
        }
        for(int k=0;k<12;k++){
            V p=b+V(-1.366f+.139f*(k%3),.018f,-.324f+.157f*(k/3));
            box(p,.117f,.036f,.131f,brass);
            box(p+up(.022f),.061f,.008f,.075f,bronze);
            V q=p+up(.028f);
            if(k%3==0)box(q,.048f,.005f,.008f,brass);
            if(k%3==1)box(q+along(.022f),.044f,.005f,.007f,brass);
            if(k%3==2)box(q+side(.015f),.009f,.005f,.061f,brass);
            box(q-side(.009f),.008f,.005f,.058f,brass);
        }
        V g=b+V(1.241f,0,.034f);
        box(g+up(.043f),.786f,.086f,.819f,iron);
        box(g+V(0,.347f,.307f),.684f,.582f,.104f,brass);
        for(int j=0;j<5;j++){
            V p=g+V((j-2)*.117f,.087f,.027f);
            box(p+up(.164f),.109f,.328f,.145f,typeGrey);
            box(p+up(.327f),.074f,.038f,.109f,pewter);
        }
        box(g+V(0,.453f,.081f),.728f,.043f,.386f,brass);
        for(int j=0;j<=20;j++)
            box(g+V((j-10)*.034f,.477f,-.078f),.006f,.006f,j%5?.043f:.067f,bronze);
        for(int j=0;j<3;j++){
            V p=b+V(-.965f+.316f*j,.018f,.579f);
            pin(p,p+side(.272f),.043f,typeGrey,6);
            box(p+side(.282f),.028f,.061f,.065f,pewter);
        }
        // Tool rail and long tongs above the boxes of incoming stock.
        box({2.745f,3.218f,10.049f},5.975f,.322f,.279f,frameWood);
        for(int j=0;j<7;j++){
            V c(.352f+.79f*j,3.213f,9.823f);
            pin(c+along(.168f),c-along(.086f),.052f,brass);
            ring(c-along(.04f),.119f,.028f,iron,10);
            V end=c-up(1.292f+.218f*(j%3));
            if(j%2){
                for(float t:{-1.f,1.f}){
                    V h=end+side(.117f*t);
                    beam(c+side(-t*.098f),h,.042f,iron);
                    beam(h,h+V(-.083f*t,-.173f,0),.051f,iron);
                }
            }else{
                beam(c-up(.115f),end,.077f,honey);
                box(end,.437f,.204f,.212f,typeGrey);
            }
        }
        tableTop({-3.75f,0,3.664f},3.777f,1.44f,.91f);
        for(int j=0;j<3;j++){
            V p(-4.931f+1.221f*j,.91f,3.591f);
            box(p+up(.048f),1.138f,.096f,1.129f,honey);
            for(int u=0;u<5;u++)for(int v=0;v<4;v++){
                V c=p+V(-.424f+.214f*u,.155f,-.393f+.26f*v);
                box(c,.176f,.146f,.209f,typeGrey);
                box(c+up(.081f),.121f,.021f,.147f,pewter);
            }
        }
        for(int j=0;j<5;j++){
            V p(1.46f+(j%3)*1.513f,0,8.406f+1.254f*(j/3));
            chest(p,1.328f,.767f,1.086f,true);
        }
        for(float x:{-4.1f,4.1f}){
            box({x,1.126f,.289f},4.424f,.104f,.635f,honey);
            for(int i=0;i<4;i++){
                V p(x-1.44f+.962f*i,1.179f,.326f);
                packet(p,.684f,.491f,.281f,typeGrey);
            }
        }

    }
    // Two low reading aisles flank the tall room. The books are kept out
    // of direct sun on the back wall, the tables run under the windows.
    void publicHall(){
        doubleDoor(malachite);
        constexpr float d=11.8f;
        for(float t:{-1.f,1.f}){
            flank(t*9.6f,d,5.64f,bone);
            V ridge(0,13.42f,-.71f),hip(4.71f*t,9.574f,-.71f),under(4.33f*t,8.022f,-.71f),eave(10.26f*t,5.359f,-.71f);
            V end=along(d+1.42f);
            quad(ridge,hip,hip+end,ridge+end,blueSlate);
            quad(under,eave,eave+end,under+end,blueSlate);
            for(V v:{hip,eave})beam(v,v+end,.246f,verdigris);
            box({t*4.33f,8.681f,d/2},.22f,2.202f,d,ochreLime);
            for(float z:{0.f,d}){
                float f=z==0?-.711f:d+.711f;
                beam({0,13.42f,f},{hip.x,hip.y,f},.324f,malachite);
                beam({under.x,under.y,f},{eave.x,eave.y,f},.311f,malachite);
                beam({0,13.596f,f},{hip.x,hip.y+.176f,f},.092f,brass);
                beam({under.x,under.y+.176f,f},{eave.x,eave.y+.176f,f},.093f,brass);
                tri({0,9.834f,z},{0,13.424f,z},{4.38f*t,9.834f,z},vellumWall);
                tri({4.33f*t,5.634f,z},{4.33f*t,8.022f,z},{9.61f*t,5.634f,z},ochreLime);
                box({4.327f*t,4.934f,z},.493f,9.876f,.503f,malachite);
                if(z>0)box({6.97f*t,2.818f,z},5.253f,5.636f,.328f,bone);
                else{
                    box({6.97f*t,.605f,0},5.253f,1.21f,.343f,bone);
                    box({6.97f*t,5.299f,0},5.253f,.674f,.343f,bone);
                    for(float k:{-1.f,1.f})box({t*6.97f+k*2.181f,3.081f,0},.908f,3.769f,.353f,bone);
                    sash({6.97f*t,1.21f,0},side(),3.47f,3.752f,7);
                }
            }
            // Piers, braces and collar ties laid out on the same module as the windows.
            for(int j=0;j<=3;j++){
                float z=d*j/3;
                V foot(4.276f*t,0,z);
                box(foot+up(4.89f),.349f,9.78f,.359f,frameWood);
                box(foot+up(.418f),.647f,.836f,.648f,basalt);
                for(float y:{.877f,4.43f,7.919f,9.4f})box(foot+up(y),.567f,.168f,.574f,brass);
                beam(foot+up(9.583f),{0,13.157f,z},.302f,honey);
                beam(foot+up(7.783f),{9.414f*t,5.329f,z},.263f,honey);
                beam(foot+up(4.48f),{.785f*t,9.491f,z},.188f,honey);
                beam(foot+up(4.48f),{6.728f*t,6.477f,z},.203f,honey);
                beam(foot+up(9.51f),{0,9.51f,z},.26f,frameWood);
                for(float k:{-1.f,1.f})if(j+k>=0&&j+k<=3)
                    beam(foot+up(3.664f),foot+V(0,5.982f,k*1.864f),.174f,honey);
            }
            beam({t*4.276f,6,0},{t*4.276f,6,d},.204f,honey);
            // Stone reveals around the tall front lights.
            for(float k:{-1.f,1.f}){
                V b(6.92f*t+1.913f*k,0,-.384f);
                box(b+up(3.043f),.431f,6.086f,.804f,limestone);
                box(b+up(.614f),.744f,1.228f,1.084f,basalt);
                box(b+up(5.787f),.618f,.34f,.989f,bone);
            }
            box({6.927f*t,1.219f,-.314f},3.609f,.286f,.472f,limestone);
            pendant({2.443f*t,3.386f,-1.293f},1.158f);
        }
        box({0,2.635f,d},8.506f,5.269f,.32f,ochreLime);
        for(float t:{-1.f,1.f}){
            box({t*2.858f,2.656f,0},2.844f,5.312f,.417f,vellumWall);
            box({t*2.43f,1.686f,-.252f},.33f,3.372f,.502f,malachite);
        }
        box({0,4.302f,0},3.168f,1.983f,.401f,ochreLime);
        for(float z:{0.f,d}){
            sash({0,5.257f,z},side(),8.372f,4.583f,16);
            box({0,5.231f,z},8.955f,.294f,.665f,malachite);
            box({0,9.807f,z},8.905f,.274f,.553f,frameWood);
            for(int j=-2;j<=2;j++){
                float y=3.431f-std::abs(j)*1.104f;
                box({1.358f*j,9.915f+y*.5f,z},.152f,y,.378f,malachite);
            }
        }
        // A rising sun between two open pages. No text required from the street.
        V c(0,7.462f,-.312f);
        for(float r:{1.909f,1.765f,.803f})ring(c,r,r>1.8f?.164f:.068f,r>1.8f?malachite:stamped,36);
        for(int i=0;i<16;i++){
            float f=tau*i/16;
            V v(cosf(f),sinf(f),0);
            beam(c+v*.79f,c+v*1.761f,i%2?.041f:.083f,brass);
        }
        star(c-along(.048f),.763f,stamped);
        V b(0,4.535f,-.899f);
        box(b-up(.511f),6.642f,.178f,2.032f,malachite);
        for(float t:{-1.f,1.f}){
            beam({t*2.43f,3.092f,-.428f},{t*2.43f,4.026f,-1.694f},.195f,honey);
            V u(0,4.39f,-1.051f),v(t*1.47f,4.743f,-1.051f);
            quad(u,v,v+up(.819f),u+up(.85f),vellum);
            beam(u-up(.102f),v-up(.102f),.139f,mulberry);
            for(int j=1;j<=3;j++)
                beam(mix(u,v,.221f)+up(.181f*j),mix(u,v,.856f)+up(.181f*j),.038f,brass);
        }
        pin({0,4.246f,-1.086f},{0,5.291f,-1.086f},.064f,brass);
        pin({0,13.439f,0},{0,14.44f,0},.068f,brass);
        star({0,14.251f,-.07f},.512f,stamped);
    }
    void shelves(V b,int seed){
        constexpr float width=2.075f;
        box(b+V(0,1.403f,.222f),width,2.802f,.133f,tar);
        for(float t:{-1.f,1.f})
            box(b+V(t*.997f,1.403f,0),.093f,2.787f,.572f,frameWood);
        box(b+up(2.838f),2.183f,.136f,.689f,honey);
        box(b+up(.191f),width,.382f,.562f,frameWood);
        box(b+V(0,.198f,-.293f),1.653f,.223f,.042f,malachite);
        Paint dyes[]={wine,felt,linenBlue,plum,canopy,saffron,claret,twine};
        for(int j=0;j<6;j++){
            V p=b+up(.386f+j*.396f);
            box(p,width,.061f,.599f,honey);
            int k=seed*173+j*11;
            float x=-.939f;
            while(x<.859f){
                k=(k*37+251)%997;
                float w=.05f+.007f*(k%5),h=.214f+.013f*((k/7)%9);
                V q=p+V(x,.032f,-.273f+.008f*(k%6)),u=side(w),v=up(h);
                // A single textured spine and the top of the page block.
                quad(q,q+u,q+u+v,q+v,dyes[k%8]);
                quad(q+v,q+v+u,q+v+u+along(.381f),q+v+along(.381f),parchment);
                if(x<-.93f||x+w>=.859f||k%6==0){
                    V a0=q+(x<-.93f?V():u);
                    quad(a0,a0+v,a0+v+along(.373f),a0+along(.373f),dyes[k%8]);
                }
                x+=w+.003f;
            }
        }
    }
    void seat(V p,float t){
        box(p+up(.482f),.526f,.078f,.521f,honey);
        for(float u:{-1.f,1.f})for(float v:{-1.f,1.f}){
            float h=v==t?.997f:.451f;
            box(p+V(.205f*u,h/2,.211f*v),.062f,h,.062f,frameWood);
        }
        box(p+V(0,.929f,t*.21f),.51f,.19f,.071f,malachite);
    }
    void spread(V b,float w,int print){
        box(b+up(.026f),w*2.16f,.052f,w*1.569f,mulberry);
        for(float s:{-1.f,1.f}){
            V p=b+side(w*.506f*s);
            box(p+up(.087f),w*.991f,.072f,w*1.456f,vellum);
            if(s>0)plate(p+up(.128f),side(w*.443f),along(w*.67f),print);
            else bodyText(p+up(.128f),side(w*.397f),along(w*.603f),15);
        }
        box(b+V(0,.13f,-w*.414f),.032f,.016f,w*1.064f,wine);
    }
    // The river, rendered as inlaid wood and raised brass. The two lines
    // that join beneath the star echo the open pages outside.
    void inlay(){
        V b(0,4.018f,11.581f);
        box(b,7.18f,1.869f,.15f,frameWood);
        box(b-along(.079f),6.962f,1.657f,.033f,lapis);
        for(float t:{-1.f,1.f}){
            box(b+V(0,t*.787f,-.102f),6.876f,.038f,.029f,brass);
            box(b+V(t*3.397f,0,-.101f),.039f,1.581f,.031f,brass);
            for(int j=0;j<9;j++){
                float x=t*(.986f+j*.267f),y=.171f+.214f*((j*13)%5)/4;
                if(j==3)y+=.322f;
                V foot=b+V(x,-.124f,-.117f);
                box(foot+up(y*.5f),.238f,y,.038f,j==3?brass:green);
                V e=foot+up(y)-along(.023f);
                tri(e-side(.122f),e+side(.122f),e+up(j==3?.224f:.136f),stamped);
            }
            for(int k=0;k<3;k++){
                auto dotAt=[&](int j){
                    float x=j/17.f;
                    return b+V(t*x*3.287f,-.321f-.113f*k+.138f*sinf(x*6.51f+k*.49f),-.136f);
                };
                for(int j=1;j<=17;j++)beam(dotAt(j-1),dotAt(j),k==1?.061f:.035f,k==1?copper:brass);
            }
            for(int j=0;j<4;j++)star(b+V(t*(.772f+j*.727f),.509f+.105f*(j%2),-.147f),.088f,stamped);
        }
        ring(b+V(0,.115f,-.143f),.494f,.049f,brass,24);
        star(b+V(0,.115f,-.153f),.427f,stamped);
    }
    void readersDesk(){
        // Leave space for a returning reader to set a stack down beside
        // the register. One atlas is waiting for a replacement cover.
        V b(-2.953f,0,.858f);
        tableTop(b,2.237f,.932f,.888f);
        box(b+V(0,.424f,.371f),2.026f,.721f,.083f,malachite);
        spread(b+V(.276f,.888f,0),.343f,loom::Logbook);
        for(int j=0;j<4;j++)volume(b+V(-.61f+.032f*(j%2),.889f+.096f*j,-.047f),j%2?lapis:claret);
        bottle(b+V(.858f,.888f,-.174f),bottleGreen,.717f);
        for(float t:{-1.f,1.f}){
            V p(t*2.873f,2.444f,.287f);
            box(p,1.482f,1.817f,.171f,frameWood);
            box(p+along(.092f),1.346f,1.692f,.047f,brass);
            plate(p+along(.122f),-side(.632f),up(.794f),t<0?loom::Sketch:loom::Folio);
        }
        // Movable steps parked against the high shelves.
        V p(6.617f,0,10.648f);
        for(float t:{-1.f,1.f}){
            beam(p+V(t*.353f,0,-.241f),p+V(t*.353f,1.306f,.212f),.064f,honey);
            beam(p+V(t*.353f,0,.217f),p+V(t*.353f,1.306f,.212f),.064f,frameWood);
        }
        for(int j=0;j<3;j++)box(p+V(0,.24f+.239f*j,-.141f+.09f*j),.782f,.058f,.242f,honey);
        box(p+V(0,1.275f,.19f),.789f,.098f,.094f,brass);
    }
    void readingRoom(){
        inlay();
        readersDesk();
        for(int j=-4;j<=4;j++)shelves({2.079f*j,0,11.227f},j+5);
        // Bring the spines to the readers, smooth backing to the front windows.
        a.x=-a.x;a.z=-a.z;
        for(float t:{-1.f,1.f})for(int j=0;j<2;j++)
            shelves({t*(5.722f+j*2.105f),0,-3.386f},14+j+int(3*t));
        a.x=-a.x;a.z=-a.z;
        for(float t:{-1.f,1.f}){
            for(int j=0;j<2;j++){
                V q(t*(5.722f+j*2.105f),1.43f,3.072f);
                box(q,2.068f,2.786f,.071f,frameWood);
                box(q-along(.049f),1.849f,2.483f,.041f,malachite);
                for(float k:{-1.f,1.f})box(q+V(.773f*k,0,-.085f),.038f,2.25f,.037f,brass);
            }
            for(int j=0;j<2;j++){
                V b(7.382f*t,0,5.213f+3.16f*j);
                tableTop(b,2.517f,1.092f,.801f);
                seat(b-along(.832f),-1);
                spread(b+up(.802f),.356f,j?loom::Sketch:loom::Volume);
                volume(b+V(-t*.799f,.802f,.097f),j?lapis:ivy);
                pendant(b+up(2.846f),3.619f);
                pin(b+up(6.332f),b+V(0,6.332f,j?-.52f:-1.28f),.037f,brass);
            }
            box({1.986f*t,.014f,5.346f},.056f,.009f,8.3f,stamped);
        }
        box({0,.006f,5.346f},4.228f,.012f,8.41f,felt);
        for(int j=0;j<=9;j++)for(float t:{-1.f,1.f}){
            V p(t*1.805f,.024f,1.644f+j*.831f);
            quad(p-side(.103f),p+along(.234f),p+side(.103f),p-along(.234f),stamped);
        }
        // One well-lit place for a large atlas that is impractical to take home.
        V b(0,.823f,5.872f);
        tableTop({0,.012f,b.z},5.826f,1.983f,.811f);
        for(float t:{-1.f,1.f}){
            seat({2.046f*t,.012f,b.z-1.343f},-1);
            seat({1.431f*t,.012f,b.z+1.351f},1);
            spread(b+side(2.073f*t),.44f,t<0?loom::Sketch:loom::Volume);
            for(int j=0;j<(t<0?3:1);j++)
                volume(b+V(2.595f*t,.096f*j,.628f),j%2?lapis:claret);
            V p=b+V(t*1.374f,0,.239f);
            pin(p,p+up(.074f),.144f,bronze);
            pin(p+up(.071f),p+up(.589f),.031f,brass);
            pin(p+up(.56f),p+up(.834f),.238f,malachite,12,.124f);
            pin(p+up(.547f),p+up(.579f),.24f,brass,12);
            pin(p+up(.501f),p+up(.548f),.117f,lampGlass);
        }
        box(b+up(.023f),2.279f,.046f,1.541f,frameWood);
        plate(b+up(.052f),side(1.071f),along(.727f),loom::FieldMap);
        for(float t:{-1.f,1.f})pin(b+V(1.097f*t,.088f,-.812f),b+V(1.097f*t,.088f,.812f),.057f,brass);
        for(float z:{3.9333f,7.8667f}){
            V c(0,4.478f,z);
            halo(c,side(),along(),1.236f,.079f,brass,24);
            for(int i=0;i<6;i++){
                V p=c+disk(i*tau/6)*1.236f;
                pendant(p-up(.531f),.558f);
                if(i%2==0)pin(p,c+up(1.378f),.031f,bronze);
            }
            pin(c+up(1.378f),c+up(5.031f),.041f,brass);
        }
    }
    void gardenCourt(){
        for(V t:{V(-99.618f,8.165f,137.101f),V(-72.289f,8.999f,165.941f),V(-88.142f,7.292f,143.13f)}){
            V b=northgate::floor(t.x,t.z);
            a.o=b;
            box({0,.035f,0},2.63f,.623f,2.595f,basalt);
            box({0,.372f,0},2.814f,.185f,2.781f,limestone);
            box({0,.461f,0},2.469f,.072f,2.457f,soot);
            m.treeAt(b+up(.491f),t.y);
            m.leaves(b+up(.58f),{1.037f,.327f,1.086f},52,4);
            for(float k:{-1.f,1.f}){
                V p(k*1.574f,.473f,0);
                box(p,.537f,.078f,2.371f,honey);
                for(float t:{-1.f,1.f})box(p+V(0,-.276f,t*.839f),.386f,.485f,.183f,frameWood);
            }
        }
    }
    void build(){
        auto start=m.tris.size();auto seed=m.seed;m.seed=504931;
        for(site=0;site<bookcourt::Yard;site++){
            auto first=m.tris.size();
            a.o=bookcourt::at(site,{});a.x=bookcourt::axisX(site);a.z=bookcourt::axisZ(site);
            auto s=bookcourt::sites[site];
            stoop();
            if(site==bookcourt::Library){publicHall();readingRoom();}
            else{
                bool cast=site==bookcourt::Foundry;
                shopShell(cast);
                if(cast)caster();else inkShop();
                deliveries(cast);
            }
            int id=keepAddress(a.w({0,0,s.depth*.5f}),-a.z,s.half*2,site==bookcourt::Library?9.81f:5.6f,s.depth,-2,-1,-1);
            properties.at(id).care=site==bookcourt::Library?.894f:.659f;
            properties.at(id).use=.925f;
            m.assignLot(first,id);
        }
        gardenCourt();m.seed=seed;
        printf("BOOKCOURT ink, type and public reading room, %zu triangles\n",m.tris.size()-start);
    }
};
