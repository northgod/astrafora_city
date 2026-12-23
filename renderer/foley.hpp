#pragma once
// Small mono instruments for the lane. Generated once per listening session.
// All envelopes and modal decays are in seconds. No samples or external codecs.
namespace lane {
constexpr int rate=48000, block=480;
struct Dice {
    unsigned state;
    float unit01(){
        state^=state<<13;state^=state>>17;state^=state<<5;
        return (state>>8)*5.96046448e-8f;
    }
    float range(float lo,float hi){return lo+(hi-lo)*unit01();}
    float noise(){return (unit01()-.5f)*3.4641016f;}
};
struct Band {
    float low,high,scale,a=0,b=0;
    Band(float floorHz,float ceilHz){
        low=1-expf(-tau*floorHz/rate);high=1-expf(-tau*ceilHz/rate);
        scale=1/sqrtf(low/(2-low)+high/(2-high)-2*low*high/(low+high-low*high));
    }
    float operator()(float x){
        a+=low*(x-a);b+=high*(x-b);
        return (b-a)*scale;
    }
};
struct Clip {
    std::vector<float> wave;
    template<class Fn> void add(float at,float duration,Fn sample){
        int first=int(at*rate),n=int(duration*rate);
        if(int(wave.size())<first+n)wave.resize(first+n);
        for(int i=0;i<n;i++){
            float t=i/float(rate);
            wave[first+i]+=sample(t)*(1-smooth(duration*.92f,duration,t));
        }
    }
    void tone(float at,float level,float hz,float decay,float bend=0,float rise=.00045f){
        add(at,decay*7,[=](float t){
            float turns=hz*(t+.009f*bend*(1-expf(-t/.009f)));
            return level*sinf(tau*turns)*smooth(0,rise,t)*expf(-t/decay);
        });
    }
    void rub(Dice& d,float at,float level,float lo,float hi,float attack,float decay){
        Band band(lo,hi);
        add(at,attack+decay*6,[&](float t){
            return band(d.noise())*level*smooth(0,attack,t)*expf(-fmaxf(t-attack,0)/decay);
        });
    }
    void roll(Dice& d,float k){
        // Roll touches wood; the hand brushes the floured board.
        rub(d,0,.082f,58,370,.004f,.028f);
        rub(d,0,.035f,380,1800,.004f,.018f);
        tone(0,.18f,148*k,.034f,.09f,.003f);
        tone(.001f,.096f,294*k,.027f,.02f,.002f);
        tone(.001f,.052f,517*k,.019f);
        tone(.002f,.04f,967*k,.016f);
        rub(d,.10f,.018f,430,2400,.038f,.036f);
        rub(d,.23f,.022f,520,5300,.046f,.067f);
        for(int j=0;j<11;j++)rub(d,d.range(.19f,.33f),.014f,1400,6000,.0012f,.0032f);
    }
    void china(Dice& d,float k){
        for(auto t:{0.f,.084f,.296f}){
            float a=t==0?.65f:t<.1f?.37f:.25f;
            rub(d,t,a*.12f,540,6100,.0004f,.004f);
            tone(t,a*.24f,418*k,.023f);
            tone(t,a*.22f,1612*k,.096f);
            tone(t,a*.116f,1621*k,.084f);
            tone(t,a*.18f,3197*k,.071f);
            tone(t,a*.13f,5533*k,.041f);
        }
        rub(d,.27f,.014f,460,2450,.03f,.023f);
    }
    void ember(Dice& d){
        float base=d.range(520,2700);
        for(int j=0;j<6;j++){
            float t=j?d.range(.004f,.19f):0;
            float a=j?d.range(.04f,.37f):1;
            rub(d,t,a*.16f,base*.28f,base*3,.0002f,d.range(.001f,.008f));
            tone(t,a*.17f,base*d.range(.4f,1.1f),.005f,-.24f);
            rub(d,t,a*.051f,120,670,.0007f,.012f);
        }
    }
    void ripple(Dice& d){
        for(int j=0;j<14;j++){
            float t=d.range(.012f,.51f),f=d.range(320,2050);
            tone(t,d.range(.018f,.099f),f,d.range(.005f,.018f),-.28f,.0015f);
            rub(d,t,.019f,300,2600,.005f,.013f);
        }
        rub(d,0,.041f,115,850,.12f,.19f);
        rub(d,.1f,.024f,750,4800,.15f,.16f);
    }
    // Same noise bands and bubble voices as ripple(), on a continuous
    // bed. Omit the slow swell associated with a boat wake.
    void spray(Dice& d){
        constexpr float seconds=1.04f;
        Band jet(530,3100),fine(2200,8200),deep(180,870);
        add(0,seconds,[&](float){
            return .012f*jet(d.noise())+.008f*fine(d.noise())+.0052f*deep(d.noise());
        });
        for(int j=0;j<173;j++){
            float t=d.range(0,.99f),hz=d.range(540,4180),a=d.range(.005f,.026f);
            tone(t,a,hz,d.range(.0011f,.0047f),-.31f,.00049f);
            if(j%4==0)rub(d,t,.012f,740,4850,.0011f,.005f);
        }
        for(size_t i=0;i<wave.size();i++){
            float t=i/float(rate);
            wave[i]*=sinf(pi*sat(t/seconds));
        }
    }
    void bracket(Dice& d){
        // Short groan of a swinging shop sign, a slightly slack lower ring.
        float phase=0;
        add(0,.69f,[&](float t){
            float f=288+67*sinf(5.7f*t)+11*sinf(t*97)+d.noise()*11;
            phase+=f*tau/rate;
            return smooth(0,.16f,t)*(1-smooth(.21f,.68f,t))*(.79f+.15f*sinf(88*t)+.06f*sinf(253*t))*
                (.088f*sinf(phase)+.032f*sinf(phase*2)+.058f*sinf(phase*3)+.022f*sinf(phase*5));
        });
        rub(d,.06f,.026f,224,2300,.109f,.137f);
        for(float t:{.354f,.453f}){
            float a=t<.4f?1.f:.45f;
            tone(t,.113f*a,512,.023f);
            tone(t,.061f*a,1263,.108f);
            tone(t,.093f*a,2558,.115f);
            rub(d,t,.059f*a,410,4600,.001f,.013f);
        }
    }
    void cooling(Dice& d){
        for(int j=0;j<21;j++){
            float t=d.range(0,.84f);
            float f=d.range(890,4500),gain=d.range(.13f,.88f);
            rub(d,t,.085f*gain,f*.45f,f*2,.00043f,.0024f);
            tone(t,.077f*gain,f,.0027f,.22f);
        }
    }
    void song(Dice& d,int motif){
        // A long bent opening syllable, a gap, then a faster answering phrase.
        float base=d.range(1620,2490),time=0;
        int count=motif%3==0?2:motif%3==1?4:7;
        for(int j=0;j<count;j++){
            float length=j==0?.18f:j<3?d.range(.074f,.135f):d.range(.038f,.073f);
            float a=base*(j<3?d.range(.89f,1.29f):1.54f);
            float b=base*(j<3?d.range(1.15f,1.72f):1.13f);
            if(motif%3==1)std::swap(a,b);
            float bend=base*(j<3?d.range(-.24f,.25f):.17f);
            float level=d.range(.15f,.3f)*(j<3?1:.53f),phase=0;
            add(time,length,[&](float t){
                float u=t/length;
                float hz=a+(b-a)*smooth(.08f,.95f,u)+bend*sinf(pi*u)+38*sinf(193*t)+d.noise()*20;
                phase+=tau*hz/rate;
                return level*smooth(0,.19f,u)*(1-smooth(.49f,1,u))*
                    (sinf(phase)+.081f*sinf(2*phase)+.025f*sinf(3*phase));
            });
            time+=length+(j==0?.094f:j==2?.135f:d.range(.009f,.04f));
        }
    }
};
struct Sounds {
    Clip bread[4],cups[4],sparks[10],laps[6],birds[6],cloth,crust[3],sign;
    Clip jets[8],rise,mallet[3];
    Sounds(){
        // Keep the v031 environment timbres. Start at the random state of
        // the first roll, without building the old twelve shoe clips.
        Dice d{1477998885u};int i=0;
        for(auto& c:bread)c.roll(d,d.range(.92f,1.04f));
        for(auto& c:cups)c.china(d,d.range(.84f,1.18f));
        for(auto& c:sparks)c.ember(d);
        for(auto& c:laps)c.ripple(d);
        for(auto& c:birds)c.song(d,i++);
        sign.bracket(d);
        for(auto& c:crust)c.cooling(d);
        cloth.rub(d,0,.041f,510,3800,.113f,.111f);
        cloth.rub(d,.22f,.025f,940,6100,.056f,.092f);
        cloth.rub(d,.29f,.046f,150,970,.066f,.052f);
        Dice water{83177u};
        for(auto& c:jets)c.spray(water);
        // A single swallowed bubble and two small drops. Use the same
        // oscillator and water bands as the bank, with no boat-wake swell.
        rise.rub(water,0,.218f,125,1290,.002f,.032f);
        rise.tone(.003f,.224f,488,.024f,-.69f,.0018f);
        rise.rub(water,.019f,.132f,640,4300,.004f,.036f);
        rise.tone(.032f,.116f,853,.012f,-.38f);
        rise.tone(.117f,.047f,1640,.007f,-.36f);
        // The grain mortar has a dry timber knock and a short scatter
        // of kernels. Only the paddles down in the race should splash.
        for(int i=0;i<3;i++){
            auto& hit=mallet[i];
            hit.roll(water,.69f+i*.046f);
            hit.wave.resize(int(rate*.098f));
            for(int j=0;j<int(hit.wave.size());j++)
                hit.wave[j]*=smooth(.098f,.072f,j/float(rate));
            hit.tone(.001f,.136f,68.f+5*i,.055f,-.03f);
            hit.tone(.002f,.077f,391.f+19*i,.018f,.045f);
            hit.rub(water,.009f,.059f,1360,4660,.001f,.015f);
        }
    }
};
} // namespace lane
