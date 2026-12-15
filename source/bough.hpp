#pragma once
// Included inside garden. One crown segment is instanced on each of the
// nine scaffold branches of a street tree. All cuts in the silhouette are
// actual boundary edges, also visible to the sun and the reflection rays.
struct Bough : Bouquet {
    int species;
    Bough(int which,std::vector<LeafFace>& attrs):Bouquet(FlowerForms+which,attrs),species(which){}
    void twig(V a,V b,float r,float tip,V col,int sides=4,uint16_t from=65535,uint16_t to=65535){
        V d=unit(b-a),x=tangent(d),z=cross(d,x);
        auto point=[&](int i,bool end){
            float angle=tau*(i%sides)/sides;
            V n=x*cosf(angle)+z*sinf(angle);
            return Vertex{(end?b:a)+n*(end?tip:r),n,V(0,float(end),9),end?to:from};
        };
        for(int i=0;i<sides;i++){
            auto p=point(i,false),q=point(i+1,false),u=point(i+1,true),v=point(i,true);
            facet(p,q,v,col);facet(v,q,u,col);
        }
    }

    void lamina(V p,V axis,V sun,float length,V pigment){
        V d=unit(axis),x=unit(cross(d,sun)),n=unit(cross(x,d));
        float bend=pick(.12f,.47f),twist=pick(-.36f,.36f),width=pick(.86f,1.14f);
        float fold=species==Willow?.43f:pick(.10f,.27f);
        // x runs across the leaf, y follows the midrib. A shallow trough,
        // rolled edges and a downturned point break up the specular planes.
        auto vertex=[&](float u,float y){
            float a=u*width;
            float height=.17f*y-bend*y*y+fold*fabsf(a)+twist*y*a;
            V normal=unit(n-x*((u<0?-fold:u>0?fold:0)+twist*y)-d*(.17f-2*bend*y+twist*a));
            return Vertex{p+length*(d*y+x*a+n*height),normal,V(u,y,float(species+5))};
        };
        // Fan the leaf from the main vein, retaining notches between lobes.
        // The two outlines begin at the stalk and end at the drip tip.
        if(species==Maple||species==Linden){
            static constexpr float maple[][2]={{0,0},{.19f,-.035f},{.176f,.011f},
                {.358f,-.024f},{.318f,.042f},{.54f,.162f},{.39f,.189f},
                {.431f,.238f},{.216f,.275f},{.51f,.40f},{.452f,.42f},
                {.618f,.625f},{.431f,.586f},{.43f,.646f},{.205f,.435f},
                {.172f,.690f},{.121f,.664f},{.093f,.812f},{.074f,.78f},{0,1}};
            static constexpr float heart[][2]={{0,0},{.105f,-.067f},{.20f,-.068f},
                {.28f,-.031f},{.347f,.031f},{.392f,.125f},{.412f,.233f},
                {.404f,.327f},{.372f,.434f},{.32f,.53f},{.246f,.62f},
                {.165f,.693f},{.083f,.777f},{.037f,.865f},{0,1}};
            auto outline=species==Maple?maple:heart;
            int count=species==Maple?int(std::size(maple)):int(std::size(heart));
            auto centre=vertex(0,species==Maple?.137f:.29f);
            for(int sign:{1,-1}){
                auto prev=vertex(0,0);
                for(int j=1;j<count;j++){
                    float u=outline[j][0],v=outline[j][1];
                    auto next=vertex(u*sign,v);
                    if(species==Linden&&j>4&&j<12){
                        auto tooth=vertex((u+outline[j-1][0])*.5f*sign-.013f*sign,v-.048f);
                        facet(centre,prev,tooth,pigment);prev=tooth;
                    }
                    facet(centre,prev,next,pigment);prev=next;
                }
            }
        }else{
            // A round-lobed oak and a slender hanging willow use strips
            // along the midrib, so even the narrow leaves have a curved tip.
            static constexpr float oak[]={0,.087f,.13f,.123f,.098f,.197f,.213f,.184f,
                .12f,.251f,.276f,.255f,.156f,.247f,.259f,.203f,.121f,.161f,.116f,0};
            int last=species==Willow?6:int(std::size(oak))-1;
            for(int sign:{1,-1}){
                Vertex a=vertex(0,0),b=a;
                for(int i=1;i<=last;i++){
                    float y=float(i)/last;
                    float u=species==Oak?oak[i]:.106f*sinf(pi*y)*(.68f+.66f*(1-y));
                    Vertex c=vertex(0,y),e=vertex(i==last?0:u*sign,y);
                    facet(a,b,c,pigment);facet(c,b,e,pigment);
                    a=c;b=e;
                }
            }
        }
    }
    void grow(){
        constexpr unsigned cold[]={0x45754c,0x3e7745,0x31634b,0x467c71};
        constexpr unsigned light[]={0xabc855,0xb8b44b,0x88ac55,0x8dbd79};
        V wood=rgb(0x63513a),shoot=rgb(0x807143);
        bool trailing=species==Willow;
        int arms=trailing?26:19;
        // Start the finer shoots at staggered points along short leaders.
        V leader[5];
        for(int j=0;j<5;j++){
            float y=.32f*(j-2);
            leader[j]=(disk(j*2.39996f)*sqrtf(1-y*y)+up(y))*.15f;
            twig(V(),leader[j],.0102f,.0048f,wood,5);
        }
        for(int i=0;i<arms;i++){
            float phase=i*2.39996f+pick(-.21f,.21f);
            float h=(i+.5f)/arms;
            float y=trailing?-.33f+1.1f*h:-.8f+1.73f*h;
            V out=disk(phase),sideways=disk(phase+pi*.5f);
            V tip=(out*sqrtf(1-y*y)+up(y))*pick(.313f,.405f);
            V joint=tip*.51f+sideways*pick(-.046f,.046f)+up(.036f);
            V junction=leader[i%5]*(.39f+.56f*(i+.5f)/arms);
            // The short leaders grow out of the animated scaffold. Finer
            // growth follows the next bend, with extra travel in pendulous tips.
            float give=trailing?.105f:species==Oak?.041f:.064f;
            V hinge=unit(sideways+side(.32f));
            float wave=phase*.74f;
            auto link=[&](uint16_t parent,V at,float u,float lag){
                return stems.link(parent,at,hinge,give*flex::weight(u),.09f+.18f*u+lag,wave+lag*6);
            };
            uint16_t fork=link(0,joint,.35f,0),endJoint=link(fork,tip,.64f,0);
            twig(junction,joint,.0058f,.0042f,wood,5,0,fork);
            twig(joint,tip,.0042f,.0018f,wood,4,fork,endJoint);
            for(int j=0;j<4;j++){
                float sign=j%2?-1.f:1.f;
                V start=mix(joint,tip,.22f+j*.243f);
                V radial=disk(phase+sign*pick(.41f,1.44f));
                V end=start+radial*pick(.061f,.127f)+up(pick(-.052f,.077f));
                if(trailing)end=start+radial*.063f-up(pick(.164f,.274f));
                V axis=unit(end-start),x=unit(cross(axis,trailing?out:up()));
                V bend=mix(start,end,.51f)+up(.018f)+radial*.017f;
                uint16_t mid=link(fork,bend,.77f,j*.019f),last=link(mid,end,1,j*.019f);
                twig(start,bend,.0024f,.0016f,shoot,4,fork,mid);
                twig(bend,end,.0016f,.00080f,shoot,3,mid,last);
                int number=trailing?11:7;
                float age=pick(-.32f,.33f);
                for(int k=0;k<number;k++){
                    float t=(k+1.f)/number;
                    V a=t<.5f?mix(start,bend,t*2):mix(bend,end,t*2-1);
                    V spread=turn(x,axis,pick(-.65f,.65f))*(k%2?-1.f:1.f);
                    V dir=k==number-1?axis:unit(axis*pick(.34f,.84f)+spread);
                    if(trailing)dir=unit(dir*.64f-up(.74f));
                    else dir=unit(dir+up(pick(-.43f,.49f)));
                    V facing=turn(tangent(dir),dir,pick(-.72f,.72f));
                    if(!trailing)facing=turn(up(),dir,pick(-.91f,.91f));
                    if(len(cross(facing,dir))<.13f)facing=tangent(dir);
                    float size=pick(.061f,.091f)*(1.08f-.15f*t)*(trailing?1.58f:species==Oak?1.19f:1);
                    V petiole=a+dir*(size*(trailing?.082f:.182f));
                    bone=t<.5f?fork:(k+1==number?last:mid);
                    twig(a,petiole,.00089f,.00052f,shoot,3);
                    float tone=sat(.25f+t*.23f+age+a.y*.73f+pick(-.20f,.18f));
                    V pigment=mix(rgb(cold[species]),rgb(light[species]),tone)*pick(.89f,1.10f);
                    lamina(petiole,dir,facing,size,pigment);
                }
            }
        }
        finish();
    }
};
