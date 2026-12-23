#pragma once
namespace city::angling {
inline void verifyCast(const Mesh& mesh,Cast selected=Cast::Keeper){
    bool linked[sections+1]{};
    for(auto& h:mesh.hands)if(h.door==(selected==Cast::Keeper?tackle:guestTackle)){
        int j=int(h.initial);
        if(j<0||j>sections||linked[j]||h.end<=h.first||h.travel!=travel)
            throw std::runtime_error("Invalid line binding");
        linked[j]=true;
    }
    for(bool item:linked)if(!item)throw std::runtime_error("Missing line section");
    V anchor=bob(0,0,selected);
    float reach=0,join=0,span=0,low=10,high=-10;
    auto test=[&](float t,const squall::Flow& wind){
        Motion a;a.evaluate(t,wind,selected);
        const auto& cork=a.joints[0];
        V eye=cork.point(anchor+up(.164f)),joint=tip(selected);
        float surface=0;
        V p=cork.point(anchor);
        if(island.surface(p,surface)<256||cork.point(anchor-up(.149f)).y>surface||
           cork.point(anchor+up(.18f)).y<surface||fabsf(dot(cork.x,cork.y))>.0001f)
            throw std::runtime_error("Float contact");
        reach=fmaxf(reach,len(p-anchor));
        low=fminf(low,p.y-surface);high=fmaxf(high,p.y-surface);
        for(int k=1;k<=sections;k++){
            V start=rest(k-1,selected),finish=rest(k,selected);
            const auto& line=a.joints[k];
            join=fmaxf(join,len(line.point(start)-joint));
            joint=line.point(finish);
            span=fmaxf(span,len(joint-finish));
        }
        join=fmaxf(join,len(joint-eye));
    };
    for(int j=0;j<3;j++){
        squall::Flow flow{nullptr,j,1.19f,14,.35f};
        for(int i=0;i<=43*30;i++)test(i/30.f,flow);
    }
    printf("ANGLING travel %.5f line %.5f seam %.6f m contact %.4f..%.4f m, 3873 samples\n",
        reach,span,join,low,high);
    if(reach+.06f>travel||span+.003f>travel||join>.0006f||low>-.071f||high<.012f)
        throw std::runtime_error("Cork travel and line continuity");
}
// Cut on the view of the fishing spot. Both ears and camera follow the
// same lens path, including on a replay started mid-shot.
constexpr int seconds=24;
constexpr int cuts[]={0,4,8,12,19,24};
constexpr double hours[]={8.34,9.54,9.62,9.62,17.55};
inline int shot(float t){return t<4?0:t<8?1:t<12?2:t<19?3:4;}
inline Camera eye(int i,float t){
    using intake::at;
    float u=smooth(cuts[i]-.46f,cuts[i+1]+.46f,t);
    switch(i){
    case 0:return {at(-2.08f+.52f*u,6.286f,21.96f-.44f*u),at(.55f,5.969f,20.66f),55};
    case 1:return {at(20.81f-1.236f*u,5.283f-.62f*u,1.21f+.6f*u),at(6.13f,4.21f-.36f*u,14.88f),48};
    case 2:return {at(9.488f+.68f*u,2.694f,9.41f),at(12.519f,1.759f,12.37f),42};
    case 3:return {at(14.14f-.118f*u,.818f-.086f*u,6.461f-.07f*u),at(12.967f,.339f,7.73f),25};
    default:return {at(19.963f+.65f*u,2.515f+.42f*u,6.522f-.31f*u),at(10.12f,2.467f,10.852f),43};
    }
}
inline void preview(int width,int samples,const std::wstring& pipe){
    int last=-1;
    auto a=bakery::town(3,astro::fullDate,hours[0]);
    intake::renderToPipe(width,samples,pipe,seconds,[&](float t){
        int i=shot(t);
        if(i!=last){
            a=bakery::town(3,astro::fullDate,hours[i]);
            daybook::prepare(a);rain::skyClock=a.observation;last=i;
        }
        a.time=79+t;a.camera=eye(i,t);return a;
    });
}
inline void stereo(const wchar_t* record,Camera (*lens)(int,float),const double (&times)[5],
                   float startTime,double (&rms)[5]){
    lane::Sounds bank;
    std::ofstream out;
    if(record){
        std::filesystem::path file(record);
        if(std::filesystem::exists(file)||file.extension()!=L".wav")throw std::runtime_error("New WAV required");
        out.exceptions(std::ios::badbit|std::ios::failbit);out.open(file,std::ios::binary);
        auto word=[&](unsigned n,int bytes=4){out.write(reinterpret_cast<const char*>(&n),bytes);};
        constexpr int bytes=seconds*lane::rate*4;
        out<<"RIFF";word(36+bytes);out<<"WAVEfmt ";word(16);word(1,2);word(2,2);
        word(lane::rate);word(lane::rate*4);word(4,2);word(16,2);out<<"data";word(bytes);
    }
    lane::PCM pcm[5]{},mix{};
    std::array<std::unique_ptr<lane::Mixer>,5> tracks;
    for(auto& mix:tracks)mix=std::make_unique<lane::Mixer>(bank);
    for(int k=0;k<seconds*100;k++){
        float t=k*.01f;
        for(int i=0;i<5;i++){
            if(t<cuts[i]-1.f||t>=cuts[i+1]+.4f)continue;
            lane::Listener ear{};
            ear.camera=lens(i,t);ear.citySound=true;ear.wind=.53f;
            ear.filmTime=startTime+t;
            ear.hour=times[i]+t/3600;ear.day=astro::fullDate;
            tracks[i]->render(ear,pcm[i]);
            if(shot(t)==i)for(short v:pcm[i])rms[i]+=double(v)*v;
        }
        if(!out.is_open())continue;
        for(int j=0;j<lane::block*2;j++){
            float a=t+(j/2)/float(lane::rate),value=0;
            for(int i=0;i<5;i++){
                float start=float(cuts[i]),end=float(cuts[i+1]);
                if(a>=start-.24f&&a<=end+.24f)value+=pcm[i][j]*
                    smooth(start-.24f,start+.24f,a)*smooth(end+.24f,end-.24f,a);
            }
            mix[j]=short(value*smooth(0,.25f,a)*smooth(seconds,seconds-.61f,a));
        }
        out.write(reinterpret_cast<char*>(mix.data()),sizeof(mix));
    }
    if(out.is_open())out.close();
    for(int i=0;i<5;i++)rms[i]=sqrt(rms[i]/(2*lane::rate*(cuts[i+1]-cuts[i])))/32768;
}

inline void check(const Mesh& mesh,const wchar_t* record){
    verifyCast(mesh);
    double rms[5]{};
    stereo(record,eye,hours,79,rms);
    printf("KEEPER stereo RMS desk %.5f, reach %.5f, tea %.5f, cork %.5f, dusk %.5f\n",
           rms[0],rms[1],rms[2],rms[3],rms[4]);
    if(rms[0]<=.0003||rms[0]>=rms[2]||rms[3]<.02||rms[3]>.29)
        throw std::runtime_error("Check watch house attenuation");
}
}
