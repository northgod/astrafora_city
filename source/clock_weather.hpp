#pragma once
#include "sidereal.hpp"
#include "tower_map.hpp"
#include <thread>
#include <future>
#include <chrono>
#include <array>
#include <fstream>

void clockSurvey(V origin,const V* sky,towerMap::Exposure* out);
void clockUpload(const towerMap::Sample* host);
void clockLayer(int age);
void cityInspect(int total,V clock,const V* sky,cityMap::Face* verify);
void cityUpload(const towerMap::Sample* table);
void cityLayer(int page,int years);

namespace clockRain {
using namespace towerMap;
constexpr unsigned seed=710438u;
constexpr int days=1826;
constexpr int ages[layers]={0,365,1096,days};
inline const char* sides[]={"S","E","N","W"};
inline int requested=5,age=layers-1;
inline int yearOf(int i){return i<layers?years[i]:i==layers?100:i==layers+1?1000:requested;}
inline int slot(int y){for(int i=0;i<stored;i++)if(yearOf(i)==y)return i;throw std::runtime_error("Missing climate page");}
inline void selectAge(int id){
    clockLayer(id);cityLayer(id,yearOf(id));age=id;
    city::riverbed::seek(yearOf(id)*12);
}
inline int nextAge(){
    int next=1001;
    for(int i=0;i<stored;i++)if(yearOf(i)>yearOf(age))next=std::min(next,yearOf(i));
    return slot(next==1001?0:next);
}
}
#include "climate_cycle.hpp"
namespace clockRain {

// A synthetic, replayable maritime history for the art pass. This short
// daily model is independent of the street's minute-by-minute rain clock.
// All four walls see a single storm, with a common wind and cloud cover.
struct Day {
    int bin;
    float mm,transmission,dry,heat,soil,impact[8];
};
using Climate=std::vector<Day>;
inline Climate season(){
    Climate history;
    uint32_t state=seed;
    auto random=[&](){return rnd(state);};
    float wind=0,soil=0;
    bool raining=false;
    for(int d=0;d<days;d++){
        float season=float(d/astro::year-floor(d/astro::year));
        float warmth=.5f+.5f*sinf(tau*(season-.058f));
        raining=random()<(raining?.657f:.29f)-.085f*warmth;
        float cloud=raining?.69f+.29f*random():.11f+.61f*random();
        float speed=.17f+.83f*random();
        wind+=random()<.34f?tau*random():random()*1.6f-.8f;
        Day a{};
        a.bin=int(bins*season);
        float intensity=random(),duration=random();
        a.mm=raining?.27f+15.3f*intensity*duration+1.53f*speed:0;
        a.transmission=1-.88f*cloud;
        a.heat=.5f+.5f*warmth;
        a.dry=(.16f+.18f*speed+.22f*warmth)*(.57f+.79f*a.transmission);
        soil=.832f*soil+.168f*sat(.64f*a.mm);
        a.soil=soil;
        for(int face=0;face<4;face++)
            a.impact[face]=.028f+(.114f+.215f*speed)*fmaxf(0,cosf(wind-face*pi*.5f));
        for(int i=0;i<4;i++)
            a.impact[4+i]=.028f+(.114f+.215f*speed)*fmaxf(0,cosf(wind-(i+.5f)*pi*.5f));
        history.push_back(a);
    }
    return history;
}
inline std::vector<Exposure> survey(){
    if(len(city::N-astro::north())>.0001f||len(city::E-astro::east())>.0001f)
        throw std::runtime_error("Tower and sky survey axes disagree");
    std::array<V,bins*rays> sky;
    for(int b=0;b<bins;b++)for(int i=0;i<rays;i++){
        astro::Epoch date{(b+.5)*astro::year/bins,5.+2*i,1};
        date.cycle=true;
        sky[b*rays+i]=astro::orbit(date).sun.vector();
    }
    std::vector<Exposure> field(cells);
    clockSurvey(city::S::clock,sky.data(),field.data());
    return field;
}

struct Result {
    double sun=0,wet=0,moss=0,flow=0;
    int n=0;
    void add(const Result& a){sun+=a.sun;wet+=a.wet;moss+=a.moss;flow+=a.flow;n+=a.n;}
};
struct Report {
    Result face[layers][4]{};
    std::vector<Sample> pages;
    float maxError=0;
};
struct Patch {
    float depth,area,catchment,shelter,cap,wick,adhere;
    float water=0,wet=0,flow=0,light=0,moss=0,marks=0;
    bool sample;
    Timeline time;
};
inline unsigned char byte(float a){return static_cast<unsigned char>(sat(a)*255+.5f);}

inline void Timeline::project(Sample* base,int stride,float wet,float depth)const{
    for(int i=layers;i<stored;i++){
        int y=yearOf(i),cycles=y/5,remaining=y%5;
        Change history=log.cycle.repeat(cycles);
        float moisture=wet*cycles;
        if(remaining){
            history.then(tail.climate);moisture+=tail.wet;
        }
        int length=cycles*days+yearEnd[remaining];
        base[i*stride]={byte(history.colonies),byte(history.streaks),byte(length?moisture/length:0),byte(depth/25.5f)};
    }
}
inline float balance(Patch& p,const Day& weather,float hours,float incoming,Calendar date){
    float water=p.water+incoming;
    float runoff=fmaxf(0,water-p.cap)*p.area;
    float store=fminf(p.cap,water);
    float loss=weather.dry*(.78f+.22f*p.shelter)+.327f*weather.heat*hours;
    // Fraction of one day above 22% of pore capacity.
    float wet=sat((store-.22f*p.cap)/loss);
    p.water=fmaxf(0,store-loss);
    p.wet+=wet;p.light+=hours;p.flow+=runoff;
    float growth=wet*weather.heat*sat(store/p.cap)*.0026f;
    float stress=(1-wet)*(.00034f+.00032f*hours);
    float stain=sat(runoff/(p.area*2.2f))*.0029f,fade=hours*.000034f;
    p.time.log.advance(growth,stress,stain,fade,date);
    // Retain the original daily reference for the aggregation audit.
    p.moss=sat(p.moss+growth*(1-p.moss)-stress*p.moss);
    p.marks=sat(p.marks+stain*(1-p.marks)-p.marks*hours*.000034f);
    return runoff;
}
inline float deviation(const Patch& p){
    auto c=p.time.log.cycle;
    return fmaxf(fabsf(c.colonies-p.moss),fabsf(c.streaks-p.marks));
}

// Work in independent vertical strips. Volumes passed down are litres per
// metre of width; storage and evaporation are mm on each receiving face.
// Water at a drip edge can fall clear of the next course. Air gaps break
// the route. This is a facade approximation, not a 3-D fluid solver.
inline Report calculate(const std::vector<Exposure>& scene,const Climate& history,bool sun=true){
    Report out;
    out.pages.resize(stored*cells);
    std::array<float,4*W> error{};
    std::vector<std::array<Result,layers>> stats(4*W);
    auto strip=[&](int column){
        int face=column/W,i=column%W;
        std::array<Patch,H> wall{};
        float previous=0;
        for(int j=H-1;j>=0;--j){
            auto& patch=wall[j];
            const auto& e=scene[index(face,i,j)];
            float depth=e.depth;
            if(depth==0){previous=0;continue;}
            float area=height(j+1)-height(j),y=height(j)+.5f*area;
            float lip=previous>0?fmaxf(0,depth-previous):.18f;
            float over=previous>0?fmaxf(0,previous-depth):0;
            // Vary the pores identically at matching points on opposite
            // walls. Orientation enters only through wind and the survey.
            float pores=(scramble(uint32_t(311*j+37*i+9007))>>8)*5.96046448e-8f;
            patch.depth=depth;
            patch.area=area;
            patch.catchment=fminf(1.35f,lip)*(.23f+.77f*e.ledge);
            patch.shelter=.118f+.882f*e.rain;
            patch.cap=1.122f+.486f*pores;
            patch.adhere=(.97f-.812f*sat(over*2.36f))*(.88f+.109f*pores);
            // A damp paving course replenishes the foot by capillarity.
            patch.wick=1.27f*expf(-1.85f*y);
            patch.sample=y<1.25f&&fabsf(at(i))>=8.25f&&fabsf(at(i))<12.75f;
            previous=depth;
            out.pages[index(face,i,j)].depth=byte(depth/25.5f);
        }
        int page=1;
        for(int d=0;d<days;d++){
            const auto& weather=history[d];
            float rain=weather.mm,drive=rain*weather.impact[face];
            float runoff=0;
            for(int j=H-1;j>=0;--j){
                auto& p=wall[j];
                if(!p.depth){runoff=0;continue;}
                auto& e=scene[index(face,i,j)];
                float hours=sun?weather.transmission*e.sun[weather.bin]:0.f;
                float incoming=drive*p.shelter+weather.soil*p.wick+
                               (rain*p.catchment+runoff*p.adhere)/p.area;
                runoff=balance(p,weather,hours,incoming,dates[d]);
            }
            if(!dates[d].newYear)continue;
            for(auto& p:wall)if(p.depth){
                p.time.remember(d+1,p.wet);
                error[column]=fmaxf(error[column],deviation(p));
            }
            if(d+1!=ages[page])continue;
            auto& result=stats[column][page];
            for(int j=0;j<H;j++){
                auto& p=wall[j];if(!p.depth)continue;
                auto& pixel=out.pages[page*cells+index(face,i,j)];
                pixel={byte(p.moss),byte(p.marks),byte(p.wet/(d+1)),byte(p.depth/25.5f)};
                if(d+1==days)p.time.project(&out.pages[index(face,i,j)],cells,p.wet,p.depth);
                if(p.sample){
                    result.sun+=p.light/(d+1);result.wet+=p.wet/(d+1);
                    result.moss+=p.moss;result.flow+=p.flow;result.n++;
                }
            }
            ++page;
        }
    };
    unsigned tasks=std::clamp(std::thread::hardware_concurrency()/2,1u,8u);
    std::vector<std::future<void>> jobs;
    for(unsigned k=0;k<tasks;k++)jobs.emplace_back(std::async(std::launch::async,[&,k](){
        for(int i=k;i<4*W;i+=tasks)strip(i);
    }));
    for(auto& job:jobs)job.get();
    out.maxError=*std::max_element(error.begin(),error.end());
    for(int i=0;i<4*W;i++)for(int page=1;page<layers;page++)
        out.face[page][i/W].add(stats[i][page]);
    return out;
}
// --towerclimate runs three counterfactuals outside the playback path.
inline void verify(const Report& real,const Climate& weather,const std::vector<Exposure>& field){
    for(auto& p:field){
        if(!(p.depth>=0&&p.depth<=20&&p.rain>=0&&p.rain<1.001f))throw std::runtime_error("Tower survey bounds");
        for(float sun:p.sun)if(!(sun>=0&&sun<=16.01f))throw std::runtime_error("Tower sun sample");
    }
    printf("REDUCTION 60 months -> 5 years tower max absolute error %.9g\n",real.maxError);
    if(!(real.maxError<.00005f))throw std::runtime_error("Tower monthly versus daily mismatch");
    auto same=calculate(field,season());
    for(size_t i=0;i<same.pages.size();i++){
        auto a=real.pages[i],b=same.pages[i];
        if(a.moss!=b.moss||a.mark!=b.mark||a.damp!=b.damp||a.depth!=b.depth)
            throw std::runtime_error("Tower replay mismatch");
    }
    auto without=calculate(field,weather,false);
    auto dry=weather;
    for(auto& day:dry)day.mm=day.soil=0;
    auto arid=calculate(field,dry);
    for(auto& p:arid.pages)if(p.moss||p.mark||p.damp)throw std::runtime_error("Water without rain");
    for(int i=0;i<cells;i++){
        auto& p=real.pages[i];
        if(p.moss||p.mark||p.damp)throw std::runtime_error("Tower cleaning baseline");
    }
    double total=0;
    for(int page=1;page<layers;page++){
        for(int k=ages[page-1];k<ages[page];k++)total+=weather[k].mm;
        for(int f=0;f<4;f++){
            auto a=real.face[page][f],b=without.face[page][f];
            if(a.n!=360||b.n!=a.n||a.wet>b.wet+.0001||a.moss>b.moss+.0001||!(a.wet>0&&a.wet<=a.n&&a.moss>0&&a.moss<a.n&&a.flow>0))
                throw std::runtime_error("Tower base sampling");
            printf("BASE %s y%d days %d rain %.1f mm n %d sun %.3f h/d wet %.2f%% moss %.4f noSunWet %.2f%% noSunMoss %.4f runoff %.3f L/m\n",
                   sides[f],years[page],ages[page],total,a.n,a.sun/a.n,a.wet*100/a.n,a.moss/a.n,b.wet*100/b.n,b.moss/b.n,a.flow/a.n);
        }
    }
    auto s=real.face[3][0],n=real.face[3][2],dark=without.face[3][0];
    if(!(s.sun>n.sun&&dark.wet>s.wet&&dark.moss>s.moss))
        throw std::runtime_error("Solar response of tower failed");
    printf("CLOCK WEATHER PASS %d days, exact replay, dry and no-direct-sun controls\n",days);
}
}
#include "city_weather.hpp"
