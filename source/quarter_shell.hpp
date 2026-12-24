// Part of Block. The district plan never draws from the town's random stream.
// Keep the foundation inside the original parcel. Only roofs project above the street.
void quarterShell(int plot,int slot,V b,V axis,float w,float d,float h,V summit,Paint wall,Paint roof){
    auto spec=quarter::plan[plot];
    auto key=scramble((plot+1)*193u+slot);
    bool manor=spec.style==4,pair=spec.style==2,flats=spec.style==3;
    V f=axis*float(spec.face),x=rightOf(f);
    float half=w*.5f,depth=d*.5f,rise=summit.y-b.y-h;
    float step=on(b+f*depth).y-b.y;
    // A common rhythm along the street. Paired houses share their roof dye,
    // while the colour of their front doors belongs to the residents.
    const unsigned lime[]={0xf1cf9a,0xb3d4ca,0xf2c88b,0xc87555,0xe3d0ac,0x85aeb8,0xd5a179,0xead7ac};
    const unsigned tiles[]={0xac5535,0x894734,0x4a5b71,0xb85939,0x764237};
    if(manor){
        wall=Paint(mix(wall.albedo,rgb(0xf3dfa9),.32f),Town);
    }else{
        wall=Paint(mix(wall.albedo,rgb(lime[(key+spec.block)%8]),.79f),Town);
        roof=Paint(mix(roof.albedo,rgb(tiles[(spec.block+plot/6)%5]),.54f),Shingle);
    }
    Paint frame=manor?trim:dark;
    size_t first=tris.size();
    int id=keepAddress(b,f,w,h,d,-2,-1,-1,manor);
    auto& home=properties[id];
    home.style=spec.style;home.life=spec.life;home.wardTone=spec.block%6;
    home.landing=step;home.pitchMM=(unsigned short)roundf(rise*1000);
    V e=b+up(h);
    // Gable returns are real, so even a side view casts the pointed shadow.
    float lip=pair?.022f:.184f;
    for(float sign:{-1.f,1.f}){
        V dx=x*(half*sign),dz=f*(depth*sign),v=e+dz;
        quad(v-dx,v+dx,v+dx-up(h+6),v-dx-up(h+6),wall);
        triangle(v-dx,v+dx,summit+dz,wall);
        V sideWall=e+dx;
        quad(sideWall-dz,sideWall+dz,sideWall+dz-up(h+6),sideWall-dz-up(h+6),wall);
        V verge=sideWall+x*(lip*sign)-up(rise*lip/half);
        V reach=f*(depth+.345f);
        quad(verge-reach,verge+reach,summit+reach,summit-reach,roof);
        quad(verge-reach,verge+reach,verge+reach-up(.157f),verge-reach-up(.157f),frame);
        for(float end:{-1.f,1.f}){
            V a=verge+reach*end,c=summit+reach*end;
            quad(a,c,c-up(.185f),a-up(.185f),frame);
        }
    }
    // The small roofs break up the skyline. Roof lights sit on the actual pitch.
    if(!manor&&(key%5!=0||flats)&&rise*.553f>2.17f){
        float s=(key&4)?1.f:-1.f;
        float shoulder=half*.553f;
        V a=e+f*(d*(.075f+(key%4)*.053f))+x*(s*shoulder)+up(rise*.447f);
        float hw=flats?1.19f:.853f;
        V u=f*hw,retreat=x*(-s*(1.42f*half/rise));
        V t=a+up(1.42f),peak=t+up(.74f),back=peak+retreat*1.5211f;
        quad(a-u,a+u,t+u,t-u,Paint(0x604540,Wood));
        triangle(t-u,t+u,peak,frame);
        for(float j:{-1.f,1.f}){
            V edge=t+u*j;
            triangle(edge,edge+retreat,a+u*j,Paint(wall.albedo,Wall));
            quad(edge,peak,back,edge+retreat,roof);
            V p=a+u*(.384f*j)+x*(.022f*s)+up(.757f);
            quad(p-u*.298f-up(.505f),p+u*.298f-up(.505f),p+u*.298f+up(.505f),p-u*.298f+up(.505f),Paint(0x476077,Plain));
        }
    }
    // Keep the ridge of a double plot legible above the shared eaves.
    if((key%3==1||manor)&&(!pair||slot==0)){
        V c=summit-f*(d*.249f)+x*(half*.28f);
        rect(c-up(.17f),f,.79f,3.14f,.91f,manor?ashlar:Paint(0x885344,Brick));
        rect(c+up(1.342f),f,.991f,.225f,1.109f,frame);
    }
    V mid=b+f*depth+up(step);
    // One apron with a paved cross-path. Only use the existing ground,
    // never place a horizontal mesh across the crest of a slope.
    // The GPU rotates the stored axis by +90 degrees to obtain forward.
    quarterWalks.push_back({mid,w*.5f+1.26f,4.65f,QuarterWalk,-x});
    float span=manor?1.836f:flats?1.636f:1.22f;
    V ledge=mid+up(2.688f),front=ledge+f*.683f-up(.283f);
    if(manor){
        rect(ledge+up(.37f),f,4.04f,.248f,.938f,trim);
        for(float s:{-1.f,1.f})
            rect(mid+x*(s*1.54f)+up(1.32f)+f*.18f,f,.345f,3.20f,.43f,pale);
        triangle(ledge+up(.498f)+f*.472f-x*2,ledge+up(.498f)+f*.472f+x*2,ledge+up(1.34f)+f*.472f,trim);
    }else{
        V u=x*span;
        quad(ledge-u,ledge+u,front+u,front-u,roof);
        quad(front-u,front+u,front+u-up(.116f),front-u-up(.116f),frame);
        for(float s:{-1.f,1.f}){
            V pt=ledge+u*s;
            triangle(pt,pt-up(.604f),front+u*s,oak);
        }
    }
    // Flower shelves and folded cloth face the lane, not the party wall.
    if(spec.life==2||spec.life==1||spec.life==4){
        V a=mid+up((h-step)/quarterLevels(h)+.883f)+x*(w*.287f);
        V edge=a+f*.352f,l=x*fminf(w*.136f,1.28f);
        quad(a-l,a+l,edge+l,edge-l,oak);
        quad(edge-l,edge+l,edge+l-up(.263f),edge-l-up(.263f),plank);
        if(spec.life==2){
            for(int i=-2;i<=2;i++){
                V c=edge+l*(i*.374f);
                triangle(c-l*.23f,c+l*.22f,c+up(i%2?.353f:.518f),Paint(i%2?0x678234:0x386049,Leaf));
                triangle(c+up(.226f)-x*.133f,c+up(.246f)+x*.128f,c+up(.467f),Paint(i%2?0xe66d58:0xffdeb2,Plain));
            }
        }else{
            for(int i:{-1,1}){
                V c=edge+l*(i*.427f)+f*.023f,q=l*.356f;
                V low=c-up(i<0?.962f:spec.life==4?.48f:.74f)+f*.056f;
                quad(c-q,c+q,low+q,low-q,i<0?cream:(spec.life==4?crimson:azure));
            }
        }
    }
    assignLot(first,id);
}
