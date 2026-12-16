#pragma once
// Astrafora, from a foggy morning to the first lanterns. These are coloured
// lobes for painted backgrounds, evaluated in world space. Direct light uses
// the existing sun visibility test. No extra lights, rays or random samples.
D V lampReflection(int k,float nh,float gloss,float fallback){
    float p=sat(gloss);
    float broad=nh*nh; broad*=broad; broad*=broad; broad*=broad; // cos^16
    float soft=broad*broad;
    float core=soft*soft;core*=core;
    V amber(1.f,.389f,.078f);
    if(k==Street){
        float wet=smooth(.19f,.92f,p);
        return amber*(.048f*soft*p+wet*(.29f*broad+.65f*soft+.88f*core))
             +V(1.f,.638f,.236f)*(1.82f*core*core*wet*wet);
    }
    if(k==Gilt){
        return V(1.f,.435f,.094f)*((.09f+.62f*p)*broad+.76f*soft*p)
             +V(1.f,.774f,.357f)*(core*core*p*p*6.4f);
    }
    if(k==Wood)return V(1.f,.508f,.177f)*p*(.091f*broad+.17f*soft*p+.23f*core*p);
    if(k==Marble)return V(1.f,.57f,.253f)*p*(.16f*broad+.72f*soft*p);
    if(k==Metal)return V(.91f,.53f,.26f)*(.048f*soft+.22f*core);
    return amber*fallback;
}

// A broad, low contrast sky and a narrow, mobile band of light give the
// materials different silhouettes against one another even under an awning.
__device__ __noinline__ V surfaceReflection(const Film& f,int k,V n,V d,V pigment,float gloss,
                                           float vis,V direct,V face){
    float night=evening(f.dusk),dawn=seaMist(f.dusk),lamps=lampsOn(f.dusk);
    V r=reflected(d,n);
    float eye=sat(dot(n,-d)),rim=1-eye;rim*=rim;
    float p=sat(gloss);
    float skyward=smooth(-.21f,.46f,r.y);
    float open=.29f+.71f*vis;
    float horizon=1-smooth(.04f,.65f,fabsf(r.y-.09f));
    float west=nocturne::clockFace.sky.enabled?sat(dot(r,nocturne::clockFace.sky.sun.vector())):sat(-.97f*r.x-.24f*r.z);
    V morning=mix(V(.69f,.806f,1.0f),V(.459f,.826f,1.12f),dawn);
    V skylight=mix(morning,V(.129f,.207f,.498f),night);
    V duskBand=V(.94f,.301f,.096f)*(west*west*horizon*lamps*(1-night*.81f));
    V fill=(skylight*(.44f+.56f*skyward)+duskBand)*open;
    float beam=sat(dot(r,f.sun));
    if(k==Gilt||k==Metal){
        // The upper half reflects a high window of sky, the bottom picks
        // up the pavement. Tarnished brass keeps a muted, warm reflection.
        float brass=k==Gilt?1.f:0.f;
        float finish=brass?p:.27f;
        float polish=smooth(.36f,.87f,finish);
        V tint=mix(V(.47f,.573f,.697f),V(1,.514f,.151f),brass);
        float strip=smooth(.035f,.083f,r.y)*(1-smooth(.111f,.182f,r.y));
        float key=sat(dot(r,unit(f.sun+up(.69f))));
        float soft=powf(key,16.f),hot=powf(key,105.f);
        V skyTint=mix(V(.94f,.94f,1.14f),V(1.12f,.714f,.389f),lamps);
        V highlight=skyTint*((.006f+.32f*soft+2.73f*hot)*polish*(1-night)*open);
        V brassBand=fill*tint*((.02f+.46f*strip+.065f*rim)*(.34f+finish)+.17f*polish*skyward);
        float returnBand=smooth(.37f,.96f,-r.y+.31f*r.z-.16f*r.x);
        V ground=V(.671f,.283f,.053f)*((.015f+.18f*returnBand*polish)*(1-skyward)*(.64f+.36f*lamps)*brass);
        return brassBand+highlight+ground+direct*tint*((.16f+1.41f*polish)*powf(beam,62.f));
    }
    if(k==Wood){
        // The material normal already follows the fibre. The broad lobe
        // below survives the ridges, while the narrow mark breaks on them.
        float facing=sat(dot(n,unit(up(.87f)-d)));
        float sash=smooth(-.29f,.25f,r.y)*(1-smooth(.25f,.86f,r.y));
        float brush=smooth(.41f,.8f,p)*(.38f+.62f*sash);
        float film=p*(.007f+.079f*rim+.046f*sash+.037f*powf(facing,8.f));
        V bounce=V(1,.462f,.13f)*(lamps*p*(.007f+.031f*sash)*open);
        return fill*(film*(.72f+.89f*dawn)+.024f*brush)+bounce*(1+.56f*brush)+direct*(p*p*(.083f+.57f*beam)*powf(beam,7.f));
    }
    if(k==Street){
        if(face.y<.82f)return V();
        float wet=smooth(.20f,.88f,p);
        float crown=smooth(.73f,.99f,n.y);
        float glass=wet*(.019f+.063f*rim+.077f*dawn)*(.32f+.68f*crown);
        return fill*glass+direct*(wet*(.06f+.47f*powf(beam,23.f))*.74f);
    }
    if(k==Marble){
        float polish=smooth(.12f,.59f,p);
        float satin=polish*(.091f+.181f*rim+.076f*dawn);
        V hearth=V(.88f,.437f,.149f)*(lamps*polish*(.023f+.060f*rim)*open);
        return fill*(.008f*p+satin)+hearth+direct*(polish*(.053f+.293f*powf(beam,8.f)));
    }
    // Limewash and brick keep a matte shoulder. Slate has a dim blue rim.
    float amount=k==Wall?.118f:k==Brick?.086f:k==Shingle?.086f:.063f;
    return fill*pigment*(amount*(.14f+.75f*dawn+.34f*rim))
        +fill*(p*rim*(k==Shingle?.092f:.029f));
}
