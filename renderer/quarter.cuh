#pragma once
// Projected domestic woodwork. Ground, openings and ties share the same
// frame as the geometric canopy. Thin strips fade before larger colour fields.
__device__ __noinline__ V quarterWall(const Upkeep& h,V base,V pos,V normal,float fp,float night,V& lit){
    V q=localHouse(h,pos);
    bool end=fabsf(dot(normal,h.f))>.7f,front=end&&q.z>0,estate=h.style==4;
    float width=end?h.width:h.depth,x=end?q.x:q.z,ax=fabsf(x);
    float foot=end?(front?h.landing:-h.landing):h.landing*2*q.z/h.depth;
    float loft=h.height-foot,levels=quarterLevels(h.height);
    float y=q.y-foot,storey=loft/levels,level=floorf(y/storey);
    float z=y-level*storey;
    float fine=smooth(.126f,.024f,fp),mid=smooth(.38f,.078f,fp),broad=smooth(.97f,.295f,fp);
    float aa=fminf(.31f,fp*.68f+.008f);
    int bays=2*int(floorf(width/(estate?7.f:5.88f)))+1;
    if(bays<3)bays=3;
    float spacing=width/float(bays),column=floorf(x/spacing+.5f);
    float dx=x-column*spacing,u=fabsf(dx);
    V coat=h.wardTone==1?V(.057f,.165f,.231f):h.wardTone==2?V(.302f,.061f,.046f):
           h.wardTone==3?V(.197f,.205f,.055f):V(.036f,.167f,.147f);
    if(h.life==4)coat=V(.353f,.06f,.041f);
    if(h.life==3)coat=V(.067f,.129f,.232f);
    V timber=V(.121f,.052f,.032f)*(.62f+.67f*h.care);
    V frame=estate?V(.69f,.555f,.38f):timber;
    float grain=noise(x*5.6f,y*.96f)-.5f;
    float repair=smooth(.22f,.03f,fabsf(x+.33f*width))*smooth(.77f,.36f,fabsf(y-1.48f));
    base=base*(1+.12f*mid*grain+.132f*repair);
    float corner=width*.5f-ax;
    float belt=fminf(z,storey-z);
    float posts=fminf(corner,spacing*.5f-u);
    float braces=(1-smooth(.07f,.07f+aa,fabsf(u-(z-.29f)*spacing*.22f)))*fine;
    float skeleton=1-smooth(.087f,.087f+aa,fminf(posts,belt));
    if(y<.42f&&!(front&&y>.031f&&column==0&&u<(estate?1.126f:h.style==3?1.011f:.858f))){
        V stone=V(.27f,.224f,.167f)*(.86f+.3f*grain);
        return mix(base,stone,mid);
    }
    if(y>loft){
        float v=y-loft;
        float pane=fabsf(v-.42f*.001f*h.pitchMM);
        float r=estate?sqrtf(ax*ax+pane*pane):fmaxf(ax,pane*.81f);
        V attic=mix(base,frame,mid*(1-smooth(.078f,.078f+aa,fminf(grid(x/1.28f)*1.28f,v))));
        if(r<.66f)attic=mix(attic,r<.462f&&fminf(ax,pane)>.045f?V(.038f,.075f,.103f):frame,broad);
        return attic;
    }
    if(!estate&&level>0&&h.style!=3&&(h.lot>.23f||level==1))skeleton=fmaxf(skeleton,braces*.85f);
    if(estate)skeleton=fmaxf(skeleton,mid*(1-smooth(.11f,.17f+aa,corner)));
    V out=mix(base,frame*(1+.22f*grain),skeleton*mid);
    bool door=front&&level==0&&column==0;
    float hw=door?(estate?.969f:h.style==3?.853f:.688f):fminf(.726f,spacing*.266f);
    if(!door&&h.style!=4)hw*=.78f+.206f*h.lot;
    float sill=door?0.f:storey*(estate?.225f:.286f);
    float top=door?2.337f:storey*.816f;
    float edge=fminf(hw-u,fminf(z-sill,top-z));
    if(estate&&!door&&z>top-.42f)edge=fminf(edge,hw-sqrtf(u*u+(z-top+.42f)*(z-top+.42f)));
    if(!estate&&!door&&front&&z>=sill-.12f&&z<=top+.12f&&u<hw+.485f&&u>hw+.162f&&h.lot>.38f){
        float slat=smooth(.032f,.076f+aa,grid(z*5.f)*.2f);
        out=mix(out,coat*(.67f+.25f*slat+.16f*grain),mid);
    }
    if(edge<-.24f-aa)return out;
    float lip=smooth(-.167f-aa,-.167f+aa,edge);
    float open=smooth(-aa,aa,edge);
    V mould=frame*(1+mid*.4f*(dx>0?1.f:-.6f));
    if(!door&&z<sill+.043f)mould=estate?V(.78f,.651f,.492f):V(.362f,.216f,.134f);
    V inset;
    if(door){
        float panels=grid((dx+hw)/hw)*hw;
        float score=fminf(panels,grid(z/.887f)*.887f);
        inset=coat*(.51f+.52f*smooth(.045f,.07f+aa,score)+.206f*grain);
        if(z<.65f)inset=inset*(.63f+.39f*h.care);
        if(z>1.84f)inset=mix(timber,V(.124f,.215f,.255f),fine*smooth(.038f,.094f,panels));
        if(fabsf(dx-.29f)<.067f&&fabsf(z-1.17f)<.086f)inset=V(.85f,.48f,.119f);
    }else{
        float g=hash(int(column)+unsigned(h.lot*7919),int(level)+23);
        float v=(z-sill)/(top-sill);
        V glass=mix(V(.038f,.061f,.084f),V(.159f,.286f,.393f),sat(v*.83f+.31f*g));
        float curtains=smooth(.59f,.89f,u/hw+.12f*sinf(v*5.f))*(g>.465f?.82f:.18f);
        glass=mix(glass,coat+V(.178f,.122f,.06f),curtains);
        float bars=fminf(u,grid(v*3)*.47f);
        if(h.style!=4&&h.care>.49f)bars=fminf(bars,fabsf(u-hw*.53f));
        float sash=fine*(1-smooth(.029f,.031f+aa,bars));
        inset=mix(glass,estate?frame:timber,sash);
        if(night>.001f&&g>.357f){
            float glow=night*awake(g,-2)*(.21f+g*.823f)*open*broad*(1-sash)*(.91f-curtains*.56f);
            lit=V(1.38f,.615f,.178f)*glow;
        }
    }
    return mix(out,mix(mould,inset,open),broad*lip);
}
