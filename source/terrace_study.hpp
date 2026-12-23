#pragma once
// Chapter 5. Camera and sound share one timeline. The pause before the
// bell is intentional. A cutaway hides the cat's departure.
namespace terrace {
inline Camera camera(float t){
    V eye,look;
    float lens;
    if(t<5.6f){
        float u=smooth(2.38f,4.84f,t);
        eye=mix(V(38.12f,22.26f,z+.39f),V(38.93f,22.23f,z),smooth(0,2.37f,t));
        eye=mix(eye,al,u);
        // A brief downward glance at the threshold before looking up at the visitor.
        look=mix(V(40.24f,22.09f,z-.11f),V(43.39f,22.05f,z-.52f),smooth(.6f,4.03f,t));
        look=mix(look,V(42.43f,22.63f,-.53f),smooth(4.04f,5.47f,t));
        lens=65;
    }else if(t<8.46f){
        eye={42.43f,22.32f,1.77f};
        look={38.33f,22.36f,1.01f};lens=67;
    }else if(t<11.6f){
        float u=smooth(8.46f,11.6f,t);
        eye=mix(al,leticia,u*.34f);
        look=mix(V(42.17f,22.47f,-1.71f),V(43.19f,22.26f,-1.76f),u);
        lens=57.f-20.f*u;
    }else if(t<13.62f){
        float u=smooth(11.6f,13.62f,t);
        eye={42.56f,21.43f,-.30f-.059f*u};
        look={42.58f,22.26f,-1.713f};
        lens=48.f-2.f*u;
    }else if(t<15.93f){
        float u=smooth(13.62f,15.7f,t);
        eye={41.92f,22.145f-.017f*u,-.41f};
        look=watcher(12)+V(0,.228f,.034f+.051f*u);
        lens=25.f-1.5f*u;
    }else if(t<18.53f){
        // Glance back through the closed doors as the first stroke sounds.
        eye={41.99f,22.37f,.31f};look={39.66f,22.64f,1.77f};lens=53;
    }else if(t<23.4f){
        eye={42.56f,21.43f,-.359f};look={42.58f,22.26f,-1.713f};lens=46;
    }else{
        float u=smooth(23.4f,duration,t);
        eye={42.46f,22.32f,3.91f-.38f*u};look={40.15f,22.99f,.19f+.65f*u};lens=68;
    }
    return {world(eye),world(look),lens};
}
inline rain::Take shot(float t){
    if(!std::isfinite(t)||t<0||t>duration)throw std::runtime_error("Balcony time in seconds (0..32)");
    // Early spring on the continuous calendar. No extra moon in camera space.
    auto a=bakery::town(3,687.,hourAt(t));a.moisture=29;a.time+=t;a.camera=camera(t);return a;
}
inline void setPose(float t){
    time=t;open[terraceDoor]=openingAt(t);refreshDoors();
}
inline void render(int width,int spp,const std::filesystem::path& where,float t,int fps=0){
    if(fps)avenue::output(width,spp,where);
    else if(width<320||width>3840||width%16||spp<1||spp>256||where.extension()!=L".png"||
            std::filesystem::exists(where))throw std::runtime_error("Expected valid size, spp and unused PNG");
    for(int i=0;i<(fps?int(duration*fps):1);i++){
        float s=fps?i/float(fps):t;
        auto a=shot(s);if(!i)daybook::prepare(a);
        rain::skyClock=a.observation;setPose(s);
        auto path=fps?where/(std::to_wstring(i)+L".png"):where;
        shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,path.wstring());
    }
}
inline void check(Mesh& m){
    auto expect=[](bool ok,const char* reason){if(!ok)throw std::runtime_error(reason);};
    int leaves=0,rig=0;
    bool seen[count]{};
    for(auto& hand:m.hands){
        if(hand.door==terraceDoor){
            float sign=local(hand.hub).z<z?-1.f:1.f;
            for(int i=0;i<=60;i++){
                float a=i/60.f;
                V centre=local(hand.at(0,a).point(world({x,hallY,z})));
                V target=hingeAt(sign)+V(sinf(pi*.5f*a)*width,0,-sign*cosf(pi*.5f*a)*width);
                expect(len(centre-target)<.001f,"Balcony hinge");
            }
            leaves++;
        }
        // The noon market shares the pose buffer, in its own negative tag range.
        if(hand.door<=firstPart&&!city::meridian::noon::isMarket(hand.door)){
            expect(hand.door>firstPart-count,"Unexpected balcony pose");
            int part=firstPart-hand.door;
            expect(!seen[part]&&hand.first<hand.end&&hand.end<=m.tris.size(),"Duplicate or empty balcony part");
            seen[part]=true;
            rig++;
        }
    }
    expect(leaves==2&&rig==count,"Balcony mesh groups");
    V in=world({38.21f,22.4f,z}),out=world({42.16f,22.4f,z});
    float hit;
    poseTerrace(m,0);
    expect(!m.clear(in,out,hit)&&!m.clear(out,in,hit),"Closed mesh");
    expect(local(glide(in,out-in)).x<x-.3f&&local(glide(out,in-out)).x>x+.3f,"Closed leaves");
    expect(!canSwing({x+.62f,22.4f,z},1,0)&&!canSwing({x+.62f,22.4f,z},0,1),"Shoulder safety");
    expect(canSwing(al,1,0)&&canSwing(leticia,1,0)&&len(leticia-al)>1.1f,"Conversation positions");
    poseTerrace(m,1);
    expect(m.clear(in,out,hit)&&m.clear(out,in,hit),"Open mesh");
    expect(len(glide(in,out-in)-out)<.003f&&len(glide(out,in-out)-in)<.003f,"Threshold walk");
    open[terraceDoor]=0;
    for(int j=0;j<=int(duration*60);j++){
        float t=j/60.f;
        V p=local(camera(t).eye);
        open[terraceDoor]=openingAt(t);
        expect(inside(p)&&clear(p,open[terraceDoor]),"Balcony camera clearance");
        if(visible(t)){
            Gait pose(t);
            for(int k=0;k<4;k++){
                V foot=local(pose.part[legs+k*4+3].point(root()));
                expect(fabsf(foot.x-43)<.08f&&foot.y>=cap-.001f&&foot.y<cap+.05f&&
                       foot.z> -3.64f&&foot.z<4.6f,"Paw off coping");
            }
        }
    }
    poseTerrace(m,0,12);
    Gait atCall(12);
    V face=atCall.part[1].point(root()+axis*.19f+up(.31f));
    for(V p:{al,leticia}){
        // Hit the head itself, after an unobstructed ray from each pair of eyes.
        float range=len(face-world(p));
        expect(!m.clear(world(p),face,hit)&&hit>range-.11f,"Blocked gaze");
        expect(!m.clear(world(p),world(p)-up(2),hit)&&fabsf(p.y-hit-hallY)<.025f,"Balcony floor");
    }
    poseTerrace(m,0);
    for(V p:{al,leticia})expect(m.clear(world(p),face,hit),"After the chime");
    auto still=shot(12);
    auto moon=astro::orbit(still.observation).moon.vector();
    V p=still.camera.eye;
    bool clearMoon=m.clear(p,p+moon*500,hit);
    printf("TERRACE lunar ray %.3f %.3f %.3f, sight %s\n",dot(across,moon),moon.y,dot(axis,moon),
        clearMoon?"clear":"occluded");
    expect(clearMoon&&moon.y>0,"Moon behind roof");
    expect(!visible(bellAt)&&visible(meowAt),"Watcher timing");
    printf("TERRACE two leaves, both approaches, 1921 camera samples, paw and sightlines OK\n");
}
}
