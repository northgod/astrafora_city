#pragma once
namespace city::mills {
constexpr double hours[]={9.72,10.86,10.75,11.47,17.24};
constexpr float offset=36;
inline Camera lens(int i,float t){
    float f=smooth(angling::cuts[i]-.5f,angling::cuts[i+1]+.5f,t);
    switch(i){
    case 0:return {at(13.24f-2.86f*f,9.68f-2.29f*f,8.98f-.88f*f),at(-.61f,4.62f,-1.4f),49};
    case 1:return {at(5.77f-.92f*f,1.09f+.58f*f,1.42f-.53f*f),at(1.12f,1.02f+.47f*f,.05f),48};
    case 2:return {at(5.39f-1.17f*f,6.27f-.43f*f,7.91f-1.49f*f),at(.51f,4.88f,6.24f),49};
    case 3:return {cut::paperBank.point({13.72f-6.84f*f,4.81f-1.82f*f,14.16f+3.4f*f}),
                   cut::paperBank.point({-.32f-3.33f*f,1.53f,24.33f}),51};
    default:return {cut::dyeBank.point({23.6f-5.61f*f,3.32f-1.12f*f,9.14f}),
                    cut::dyeBank.point({4.13f,1.43f,21.47f}),47};
    }
}
inline void preview(int width,int samples,const std::wstring& channel){
    auto a=bakery::town(3,astro::fullDate,hours[0]);int last=-1;
    intake::renderToPipe(width,samples,channel,angling::seconds,[&](float t){
        int i=angling::shot(t);
        if(i!=last){
            last=i;a=bakery::town(3,astro::fullDate,hours[i]);
            daybook::prepare(a);rain::skyClock=a.observation;
        }
        a.time=offset+t;a.camera=lens(i,t);return a;
    });
}
inline void check(const Mesh& mesh,const wchar_t* wav){
    int wet=0;
    auto probe=[&](float x,float z,float& last){
        float y=0;V p=at(x,0,z);
        if(island.surface(p,y)<256||y>last+.001f||y<.187f||y>.732f)
            throw std::runtime_error("Mill channel broken: "+std::to_string(x)+", "+std::to_string(z));
        last=y;wet++;
    };
    for(float z:{-3.79f,0.f,3.79f}){
        float last=.8334f;
        for(int j=-87;j<=int((37.f-z)*4);j++)probe(.25f*j,z,last);
        for(int j=int(z*4)+1;j<=105;j++)probe(37.f-z,j*.25f,last);
        if(last>.22f)throw std::runtime_error("Mill outfall above pond");
    }
    for(int i=-21;i<=32;i++)for(float z:{-4.19f,4.19f})
        if(island.waterAt(at(float(i),0,z)))throw std::runtime_error("Flooded bank");
    // The press feet and the swing of its handle must leave the full
    // approach to the paper loft clear, even when carrying a wet board.
    for(float z:{29.31f,29.95f,30.59f})for(float h:{.15f,.79f,1.86f}){
        float dist=0;
        if(!mesh.clear(cut::paperBank.point({.82f,h,z}),cut::paperBank.point({4.68f,h,z}),dist))
            throw std::runtime_error("Paper loft doorway blocked");
    }
    V paper=cut::paperBank.point({1.85f,0,24.34f}),dye=cut::dyeBank.point(cut::firstPan);
    float gap=len(paper-at(8.23f,4.41f,-7.035f));
    if(gap<190||len(dye-paper)<650||cut::dyeBank.s<765.4f||cut::paperBank.s>360)
        throw std::runtime_error("Dry and wet trades too close or out of river order");
    // Probe actual geometry. A gap at the return of the old gable or a
    // missing panel would expose the hopper to the working channel again.
    float distance=0;
    for(float h:{4.84f,5.77f,6.73f,7.64f}){
        for(float x:{6.51f,7.9f,8.83f,10.17f})for(float z:{-5.12f,-9.08f}){
            if(mesh.clear(at(x,h,z-.45f),at(x,h,z+.45f),distance))
                throw std::runtime_error("Missing grain-room partition");
        }
        for(float z:{-5.47f,-6.48f,-7.53f,-8.71f})for(float x:{5.89f,10.74f}){
            if(mesh.clear(at(x-.45f,h,z),at(x+.45f,h,z),distance))
                throw std::runtime_error("Open grain-room end wall at "+std::to_string(x)+", "+
                                         std::to_string(h)+", "+std::to_string(z));
        }
    }
    for(auto& b:{cut::paperBank,cut::dyeBank}){
        if(!island.waterAt(b.point({1.61f,0,10.28f})))throw std::runtime_error("Dry pump inlet");
        for(float z:{11.53f,12.02f,12.41f})for(float h:{.16f,.71f,1.53f}){
            float y=.99f+h-b.floor;
            if(!mesh.clear(b.point({-.51f,y,z}),b.point({4.25f,y,z}),distance))
                throw std::runtime_error("Pipe across landing");
        }
        for(float z:{15.73f,17.07f,18.31f})for(float h:{.26f,1.32f,2.18f}){
            float d=0;
            for(int i=-18;i<18;i++){
                auto path=[&](int j){V p=cut::at(b.s+j,0,z);return on(p)+up(h);};
                if(!mesh.clear(path(i),path(i+1),d))
                    throw std::runtime_error("Towpath blocked at "+std::to_string(b.s+i));
            }
        }
    }
    printf("MILL dry to vat %.1f m; wet quays %.0f and %.0f m, partitions, decks and towpaths PASS\n",
            gap,cut::paperBank.s,cut::dyeBank.s);
    if(kw(0)!=0||speed(0)!=0||kw(.4f)>=kw(1)||kw(1)>9.81f*discharge(1)*(head-tail))
        throw std::runtime_error("Mill power balance");
    int handCount=0;float mid=0;
    for(const auto& h:mesh.hands)if(h.door==drive||h.door==stamp||h.door==stoneRig){
        ++handCount;
        for(int i=0;i<=432;i++){
            float t=i/24.f;auto pose=motion(h,t);
            if(h.door==drive){
                V v=pose.point(h.hub+side(1.f));
                if(fabsf(len(v-h.hub)-1)>.0003f)throw std::runtime_error("Wheel radius");
                if(i==1&&opening>0&&dot(pose.vector(-up()),intake::D)<=0)
                    throw std::runtime_error("Paddles moving upstream");
                if(opening==0&&len(pose.vector(side())-side())>.00001f)throw std::runtime_error("Motion with closed gate");
            }
            if(h.door==stamp){
                V nose=pose.vector(intake::D*1.91f);
                if(nose.y<-.001f||nose.y>.327f)throw std::runtime_error("Hammer lift");
                mid=fmaxf(mid,nose.y);
            }
        }
    }
    if(handCount!=5||(opening>0&&mid<.32f)||(opening==0&&mid>0))throw std::runtime_error("Mill gearing");
    if(opening>0){
        int strikes=0;
        for(int i=0;i<3;i++){
            float prev=lift(0,i);
            for(int j=1;j<=2400;j++){
                float v=lift(j/(2400*speed(opening)),i);
                if(prev>0&&v<=0)strikes++;
                prev=v;
            }
        }
        if(strikes!=12)throw std::runtime_error("Check the three hammer releases");
    }
    for(int j=0;j<576;j++){
        float t=j/24.f,d=0;Camera c=lens(angling::shot(t),t);
        if(!mesh.clear(c.eye,c.eye+unit(c.look-c.eye)*.92f,d))
            throw std::runtime_error("Mill lens struck at "+std::to_string(t));
    }
    double rms[5]{};angling::stereo(wav,lens,hours,offset,rms);
    printf("MILL audio %.6f %.6f %.6f %.6f %.6f, peak lift %.4f\n",rms[0],rms[1],rms[2],rms[3],rms[4],mid);
    for(double r:rms)if(!(r>.00001&&r<.32))throw std::runtime_error("Mill sound");
    printf("MILL %d wet probes, gate %.2f, 5 drives and 576 camera samples PASS\n",wet,opening);
}
}
