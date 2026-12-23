#pragma once
namespace clockRain {
// Wetness has memory. Compute it over a five-year reference window before
// reducing the biological response. A month maps initial coverage x to
// retained*x + new growth. Rain marks obey an independent affine update.
struct Change {
    float live=1,colonies=0,retained=1,streaks=0;
    void then(const Change& next){
        colonies=next.live*colonies+next.colonies;live*=next.live;
        streaks=next.retained*streaks+next.streaks;retained*=next.retained;
    }
    Change repeat(int n)const{
        Change sum,block=*this;
        for(;n;n>>=1){
            if(n&1)sum.then(block);
            Change copy=block;
            block.then(copy);
        }
        return sum;
    }
};
constexpr int yearEnd[]={0,365,730,1096,1461,1826};
struct Calendar {
    bool monthEnd=false;
    int newYear=0;
};
inline std::array<Calendar,days> calendar(){
    std::array<Calendar,days> dates{};
    constexpr int month[]={31,28,31,30,31,30,31,31,30,31,30,31};
    int d=0;
    for(int y=1;y<=5;y++){
        for(int m=0;m<12;m++){
            d+=month[m]+int(y==3&&m==1);
            dates[d-1].monthEnd=true;
        }
        if(d!=yearEnd[y])throw std::runtime_error("Weather calendar");
        dates[d-1].newYear=y;
    }
    return dates;
}
inline const auto dates=calendar();
struct Ledger {
    Change month,year,cycle;
    void advance(float growth,float stress,float stain,float fade,Calendar date){
        month.then({1.f-growth-stress,growth,1.f-stain-fade,stain});
        if(!date.monthEnd)return;
        year.then(month);month={};
        if(!date.newYear)return;
        cycle.then(year);year={};
    }
};
// For long histories, replay the five-year response by repeated squaring.
// Soil and pore storage at a block boundary use the reference profile.
// The short prefix is the first 0..4 years of the same calendar.
struct Prefix {Change climate;float wet=0;};
struct Timeline {
    Ledger log;
    Prefix tail;
    void remember(int d,float wet){
        if(d&&d==yearEnd[requested%5])tail={log.cycle,wet};
    }
    void project(Sample* base,int stride,float wet,float depth)const;
};
}
