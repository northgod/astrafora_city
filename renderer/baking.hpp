#pragma once
namespace bake {
// Minutes within one day. Heat is a normalized reserve in the brickwork,
// not a temperature in degrees. Between firings the shop uses the residual
// heat. On any seek the same three bakes are reconstructed from the day.
struct Firing {float start,load,done,initial;};
struct Shift {
    Firing run[3];
    unsigned date;
    explicit Shift(double day){
        date=scramble(unsigned(int(std::floor(day))));
        auto delay=[&](unsigned n){return 8.f*(float(scramble(date+n)>>8)*5.96046448e-8f-.5f);};
        float end=0,stone=0;
        for(int k=0;k<3;k++){
            auto& b=run[k];
            b.start=(k==0?254.f:k==1?535.f:805.f)+delay(73+k);
            b.initial=stone*=expf(-(b.start-end)/164);
            // Stoke until the bricks are hot, rake out the coals, load
            // the oven and integrate the heat delivered to the dough.
            int m=0;
            while(stone<.84f){stone+=(1-stone)*.026f;++m;}
            b.load=b.start+m;
            float dose=0;
            while(dose<25.f){stone*=expf(-1.f/164);dose+=stone;++m;}
            b.done=end=b.start+m;
        }
    }
    Frame at(float minute,float wind)const{
        Frame f{};f.enabled=1;f.breeze=wind;
        int batch=-1;
        for(int k=0;k<3;k++){
            auto b=run[k];
            if(minute<b.start)break;
            float age=minute-b.start,loaded=minute-b.load;
            float fire=smooth(0,6,age)*(1-smooth(-4,3,loaded));
            f.flame=fire;
            f.heat=(1-(1-b.initial)*powf(.974f,fminf(age,b.load-b.start)))*expf(-fmaxf(0,loaded)/164);
            f.smoke=smooth(1,6,age)*(1-.47f*smooth(8,34,age))*(1-smooth(-2,14,loaded));
            if(minute>=b.done)batch=k;
        }
        auto show=[&](int id){f.mask[id>>5]|=1u<<(id&31);};
        // Three groups of jars with some breathing room between preserves.
        if(minute>run[0].done-12&&minute<1140)
            for(int i=0;i<21;i++)if(i%7!=6&&minute>=run[0].done-12+i*.37f&&minute<1140-i*.28f)show(jars+i);
        if(batch<0)return f;
        auto b=run[batch];
        float last=batch==2?1120.f:run[batch+1].done-7;
        for(int tray=0;tray<trays;tray++){
            float age=minute-(b.done+2+tray*2.25f);
            f.steam[tray]=smooth(0,2,age)*(1-smooth(4,34,age));
            f.flour[tray]=smooth(0,2,age)*(1-smooth(last-b.done-4,last-b.done+1,age+2+tray*2.25f));
        }
        // Order is stable within a batch. Front rows go earlier, the
        // back rows last through the quiet hour. Stock never replenishes
        // until another bake finishes, even after rewinding.
        for(int i=0;i<items;i++){
            if(i>=jars&&i<upper)continue;
            auto random=[&](int j){return float(scramble(date+i*3761u+batch*523u+j)>>8)*5.96046448e-8f;};
            float out=i<rolls?2+(i/9)*2.25f+.18f*(i%9):11+(i-lower)*.16f;
            float row=i<rolls?float(2-i%3)/2:random(5);
            float sold=.15f+.55f*random(2)+.30f*row;
            if(minute>=b.done+out&&minute<b.done+(last-b.done)*sold)show(i);
        }
        return f;
    }
};
inline Frame sample(double day,double hour,float wind){
    static double previous=0;
    static Shift shift(0);
    if(day!=previous){shift=Shift(day);previous=day;}
    return shift.at(float(hour*60),wind);
}
} // namespace bake
