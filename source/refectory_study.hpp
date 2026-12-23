// Included in city::ignis. The first four marks are the same on both evenings.
inline const Still dinnerViews[]={
    {L"hall",{31,22.467f,11.278f},{31,23.649f,-4.41f},58,18.48},
    {L"hearth",{33.31f,22.425f,8.046f},{39.78f,23.806f,dining::fireZ},59,18.48},
    {L"service",{30.18f,22.399f,-17.263f},{31.146f,22.251f,-21.737f},57,18.48},
    {L"aisle",{33.686f,22.404f,6.365f},{36.742f,22.578f,2.661f},56,18.48},
    {L"breakfast",{33.686f,22.404f,6.365f},{36.742f,22.578f,2.661f},56,7.4},
    {L"after",{31,22.467f,11.278f},{31,23.649f,-4.41f},58,23.72},
    // The two inserts use a free camera over the furniture, away from the walking tour.
    {L"slice",{35.24f,22.389f,7.75f},{36.21f,21.73f,6.683f},43,18.48},
    {L"first",{31.326f,22.157f,8.36f},{31.092f,22.283f,4.32f},56,18.48},
    {L"supper",{31,22.48f,10.79f},{31.6f,23.987f,-6.71f},74,18.48},
    {L"fromStairs",{28.34f,22.48f,9.809f},{34.86f,23.12f,-1.694f},55,18.48},
    {L"return",{24.13f,22.421f,-19.964f},{23.28f,21.812f,-21.81f},55,18.48},
    {L"layout",{31,30.17f,10.94f},{31,20.93f,-.7f},79,17.61},
    {L"chimney",{46.81f,32.88f,-2.96f},{40.35f,30.09f,9.77f},62,16.48},
    {L"fireside",{33.625f,22.485f,1.28f},{36.48f,23.41f,9.69f},62,18.48},
    {L"queues",{30.97f,22.51f,-13.45f},{31,22.73f,-21.78f},73,18.48},
    {L"paintings",{33.625f,22.41f,6.61f},{22.31f,24.25f,-3.36f},56,18.48},
    {L"homeward",{31,22.41f,7.97f},{31,25.55f,11.74f},61,18.48},
    {L"honey",{28.375f,22.41f,-15.55f},{22.32f,25.02f,-15.63f},31,7.4},
    // Seated insert from the right side of the centre table, outside the walk.
    {L"eveningStar",{31.85f,hallY+1.21f,seatZ(rows[1],10)},{22.32f,24.73f,5.63f},32,18.48},
    {L"riverDusk",{28.375f,22.41f,7.46f},{31,25.53f,11.74f},62,18.48},
    // A level view above the chandelier and a wide shot from the window aisle.
    {L"bridge",{31,27.21f,8.91f},{31,27.21f,11.74f},81,18.48},
    {L"sixBays",{38.08f,22.41f,dining::crossZ},{22.32f,24.07f,-5.f},53,18.48},
    {L"lilies",{28.375f,22.41f,-6.34f},{22.32f,25.36f,-7.28f},38,18.48},
    {L"armillary",{28.375f,22.41f,5.89f},{22.32f,25.09f,5.60f},31,18.48},
    {L"compass",{27.381f,22.52f,7.345f},{dining::writingX,dining::trestleTop,6.627f},16,18.48},
    {L"cuttings",{38.466f,22.429f,5.837f},{39.608f,22.249f,5.536f},39,18.48},
    {L"lostKey",{25.264f,22.517f,10.037f},{25.31f,22.363f,11.56f},45,18.48},
    {L"lastPlace",{26.59f,22.175f,7.089f},{dining::writingX,dining::trestleTop,6.64f},28,11.18},
    {L"mantel",{37.731f,22.479f,9.278f},{39.473f,24.225f,8.494f},29,15.43},
    {L"morningBells",{38.508f,22.421f,5.097f},{39.614f,22.236f,5.491f},39,7.4}
};
// 30..33 use the same mantel camera with a different calendar date.
inline constexpr int seasonalMantel=30;
static_assert(std::size(dinnerViews)==seasonalMantel,"Keep seasonal still IDs free");
// On the first evening a full place setting covers part of the carving.
inline constexpr int diningStops[]={0,1,2,3,10,15,21,22,23,16,26,25,24,28,4,29,17,5};
inline int stopCount(){return welcome?12:int(std::size(diningStops));}
inline rain::Take diningTake(int i,float seconds=0){
    if(i<0||i>=seasonalMantel+4)throw std::runtime_error("Dining view 0..33");
    auto v=dinnerViews[i>=seasonalMantel?28:i];
    auto a=take(seconds,v.hour);
    if(i>=seasonalMantel)a.observation.day+=(i-seasonalMantel)*astro::year*.25-astro::fullDate;
    a.camera=fixedOut(v.eye,v.look,v.lens);
    return a;
}
inline void diningStill(int view,int width,int spp,const std::filesystem::path& name,float seconds){
    if(width<320||width>3840||width%16||spp<1||spp>256||seconds<0||!std::isfinite(seconds)||
       name.extension()!=L".png"||std::filesystem::exists(name))
        throw std::runtime_error("Dining still expects view, width (320..3840 step 16), spp (1..256), new .png, optional seconds");
    auto a=diningTake(view,seconds);
    daybook::prepare(a);
    rain::skyClock=a.observation;
    shoot(a.camera,width,width*9/16,spp,a.dusk,a.time,name.wstring());
}
inline void diningBenchmark(){
    constexpr int w=960,h=540;
    std::vector<unsigned> pixels(w*h);
    auto a=diningTake(0);
    daybook::prepare(a);
    rain::skyClock=a.observation;
    // Same moving preview, sample count, readback and warm-up as kitchenBudget.
    for(int view:{0,1,6,15,16,24,25,26}){
        Camera lens=diningTake(view).camera;
        std::vector<double> ms;
        for(int i=-4;i<21;i++){
            auto start=steady_clock::now();
            draw(lens,w,h,a.dusk,a.time+(i+4)/24.f,0,true,pixels.data());
            if(i>=0)ms.push_back(millis(start));
        }
        std::sort(ms.begin(),ms.end());
        printf("DINING PREVIEW %s %d 960x540 median %.3f p95 %.3f ms\n",welcome?"welcome":"daily",view,ms[10],ms[19]);
    }
}
inline void checkDining(Mesh& mesh){
    auto require=[](bool ok,const char* what){if(!ok)throw std::runtime_error(what);};
    int groups=0,probes=0;size_t serviceTriangles=0;
    for(const auto& h:mesh.hands)if(h.door==diningService){
        require(h.visibilityOnly&&h.end>h.first&&h.end<=mesh.tris.size(),"Invalid dining group");
        ++groups;serviceTriangles+=h.end-h.first;
    }
    require(groups==6,"Six trestle tables");
    int flowers[4]{};
    for(const auto& h:mesh.hands)if(isMantel(h.door)){
        require(h.visibilityOnly&&h.end>h.first&&h.end<=mesh.tris.size(),"Mantel range");
        ++flowers[mantelBoughs(0)-h.door];
    }
    for(int season=0;season<4;season++){
        require(flowers[season]==1&&astro::dial(diningTake(seasonalMantel+season).observation).season==season,
                "Seasonal arrangement");
    }
    require(diningTake(28).observation.season()==2,"Autumn mantel");
    int notes=0,stubs=0;
    for(const auto& t:mesh.tris)if(t.mat.mode==IgnisSilk&&loom::index(t.mat.albedo)==loom::Notice){
        V p=local(t.a);
        if(p.z>11.48f&&p.z<11.59f&&fabsf(p.x-dining::noticeX)<.94f){
            require(p.y>hallY+1.27f&&p.y<hallY+1.86f,"Notice out of reach");
            if(len(t.e)<.14f&&len(t.f)<.14f)++stubs;
            else ++notes;
        }
    }
    require(notes==12&&stubs==10,"Three working notices with folded ends and five counterfoils");
    for(int i=0;i<dining::planterCount;i++){
        auto pot=dining::planter(i);
        require(pot.bay!=dining::terraceBay&&pot.bay!=dining::fireBay&&pot.x-.142f*pot.size>39.439f,
                "Saucer outside window reveal");
        float hit=0;
        V foot=world({pot.x,dining::ledgeY,dining::firstWindow+pot.bay*dining::bayStep+pot.z});
        require(!mesh.clear(foot+up(.09f),foot+up(.002f),hit)&&fabsf(hit-(.09f-.017f*pot.size))<.0005f,
                "Missing saucer or pot on wrong sill");
    }
    V star=world({dining::writingX,dining::trestleTop,dining::writingZ});
    float starHit=0;
    require(!mesh.clear(star+up(.005f),star-up(.005f),starHit)&&fabsf(starHit-.005f)<.0002f,
            "Engraving off table");
    if(!welcome)require(mesh.clear(world(dinnerViews[24].eye),star+up(.001f),starHit),"Chair hides compass");
    printf("HALL 4 seasonal cuttings, 3 notices within reach, compass on oak\n");
    require(!diningNow(5.99f,false)&&diningNow(6,false)&&!diningNow(9,false)&&
            diningNow(11.5f,false)&&!diningNow(14,false)&&!diningNow(12,true)&&
            diningNow(17.5f,true)&&!diningNow(20.5f,true)&&!diningNow(23,false),"Meal clock");
    for(int i:diningStops)require(inside(dinnerViews[i].eye),"Dining camera outside aisle");
    // Check the built canvas faces, not just their nominal placement. A pier
    // from the courtyard used to protrude through the left edge of each work.
    int occupancy[8]{};
    float minGap=100.f;
    for(const auto& p:hallPictures){
        require(p.pierBay>=1&&p.pierBay<=6,"Painting outside plaster wall");
        occupancy[p.pierBay]++;
        require(fabsf(p.offset)+p.halfWidth()<dining::bayStep*.5f-.352f-.24f,"Frame at pier");
        float edge=.765f*p.width+.228f*p.rail;
        require(p.height-edge>2.90f&&p.height+edge<6.95f,"Frame at rail or flowers");
        for(const auto& q:hallPictures)if(q.z()>p.z()){
            minGap=fminf(minGap,q.z()-p.z()-q.halfWidth()-p.halfWidth());
        }
    }
    require(occupancy[1]==2&&!occupancy[2]&&occupancy[3]==1&&occupancy[4]==1&&
            !occupancy[5]&&occupancy[6]==2&&minGap>.395f,"Dining picture spacing");
    int faces[7]{};
    for(const auto& t:mesh.tris)if(t.mat.mode==IgnisSilk){
        int sheet=loom::index(t.mat.albedo);
        if(sheet!=loom::HallCycle&&sheet!=loom::Homeward)continue;
        bool river=sheet==loom::Homeward;
        V corners=loom::decode(t.mat.albedo),uv=loom::unpack(corners.x);
        int slot=river?6:int(3*uv.x)+3*int(2*uv.y);
        require(slot>=0&&slot<7&&((slot==6)==river),"Invalid painting");
        if(!river){
            const auto& p=hallPictures[slot];
            for(V corner:{t.a,t.a+t.e,t.a+t.f}){
                V v=local(corner);
                require(fabsf(fabsf(v.z-p.z())-.5f*p.width)<.003f&&
                        fabsf(fabsf(v.y-hallY-p.height)-.765f*p.width)<.003f,"Dining canvas misplaced");
            }
            // Check the sightline past lamp brackets as well as the local
            // wall. Stay in from the bevel at the very edge of the painting.
            V centre=world({local(t.a).x,hallY+p.height,p.z()});
            for(V corner:{t.a,t.a+t.e,t.a+t.f}){
                float hit=0;
                V target=mix(centre,corner,.94f)+across*.003f;
                require(mesh.clear(world(dinnerViews[21].eye),target,hit),"Obstructed window-aisle view");
            }
        }
        faces[slot]++;
        V out=river?-axis:across;
        for(int j=0;j<9;j++)for(int i=0;i<9-j;i++){
            V q=t.a+t.e*((i+.25f)/9)+t.f*((j+.25f)/9);
            float hit=0;
            require(mesh.clear(q+out*.35f,q+out*.002f,hit),"Masonry in front of painting");
        }
    }
    for(int n:faces)require(n==2,"Missing dining canvas");
    printf("HALL 2 pairs, 2 singles + 1 overdoor, 2 empty bays, %.3f m min gap, unobstructed surfaces\n",minGap);
    // Measure the built furniture, including the occasional chair left pulled
    // out. A ray just behind the middle of each seat avoids the satchel.
    int seats=0;
    float nearest=100.f;
    for(int col=0;col<3;col++)for(int row=0;row<2;row++){
        float x=columns[col],z=rows[row];
        require(fabsf(x-(31.f+5.25f*(col-1)))<.001f,"Off-axis trestle");
        for(float sign:{-1.f,1.f})for(int j=0;j<16;j++){
            float u=x+sign*seatOffset(seatKey(col*2+row,j,sign)),v=seatZ(z,j);
            V top=world({u+sign*.165f,hallY+.56f,v});
            float hit=0;
            require(!mesh.clear(top,top-up(.12f),hit)&&fabsf(hit-.049f)<.004f,"Missing chair");
            float dx=dining::slabX-u-.245f,dz=fmaxf(0,fabsf(v-dining::fireZ)-dining::slabHalf-.245f);
            nearest=fminf(nearest,sqrtf(dx*dx+dz*dz));
            seats++;
        }
    }
    require(seats==192&&nearest>2.30f,"Seat count or hearth clearance");
    require(!inside({39.2f,hallY+1.6f,dining::fireZ})&&inside({39.1f,hallY+1.6f,5.625f}),
            "Hearth collision did not follow the masonry");
    float stoneHit=0;
    V slab=world({dining::slabX-1,hallY+.12f,dining::fireZ});
    require(!mesh.clear(slab,slab+across*1.3f,stoneHit)&&fabsf(stoneHit-1)<.004f,"Hearth edge");
    printf("HALL %d seats, nearest chair to hearth %.3f m\n",seats,nearest);
    // Compare the projection of the seat and the top rail (including draped
    // scarves) with the opposing chair or pier. Sample the built mesh so that
    // moving the furniture without updating the plan is caught here.
    auto clearance=[&](float x){
        float minimum=10;
        for(float row:rows)for(int j=0;j<16;j++)for(float dz:{-.21f,0.f,.21f}){
            float span=0;
            for(float sign:{-1.f,1.f}){
                float nearestEdge=3.f;
                for(float h:{.47f,1.059f,1.095f}){
                    V p=world({x,hallY+h,seatZ(row,j)+dz});
                    float hit=0;
                    if(!mesh.clear(p,p+across*(sign*3.f),hit))nearestEdge=fminf(nearestEdge,hit);
                }
                span+=nearestEdge;
            }
            minimum=fminf(minimum,span);
        }
        return minimum;
    };
    float window=clearance(38.48f),left=clearance(33.625f),right=clearance(28.375f),drop=clearance(23.52f);
    printf("CLEARANCE window %.3f / aisles %.3f %.3f / return %.3f / cross %.3f m\n",
           window,left,right,drop,rows[1]-rows[0]-tableLength);
    require(window>1.74f&&drop>1.74f&&left>2.73f&&right>2.73f,"Dining clear width");
    require(fabsf(rows[1]-rows[0]-tableLength-2.4f)<.001f,"Cross aisle width");
    auto route=[&](float x,float z,float u,float v){
        V a(x,hallY+1.6f,z),b(u,hallY+1.6f,v);
        V dir=unit(world(b)-world(a)),edge=unit(cross(dir,up()))*.33f;
        require(len(flat(local(glide(world(a),world(b)-world(a)))-b))<.006f,"Walk blocked");
        int count=1+int(len(b-a)*10);
        for(int i=0;i<=count;i++){
            V p=mix(a,b,float(i)/count),q=world(p);float hit=0;
            bool clear=inside(p)&&mesh.clear(q-up(1.2f),q+up(.29f),hit)&&
                       !mesh.clear(q,q-up(2),hit)&&fabsf(hit-1.6f)<.12f;
            // The oak tray is 58 cm wide. Check 4 cm extra on either side.
            for(float sign:{-1.f,1.f}){
                V side=q+edge*sign;
                clear=clear&&mesh.clear(side-up(1.54f),side+up(.24f),hit);
            }
            if(!clear)printf("blocked %.3f %.3f\n",p.x,p.z);
            require(clear,"Dining path blocked");++probes;
        }
    };
    route(31,13.08f,31,9);route(23.29f,9,38,9);
    for(float x:{23.29f,28.28f,33.69f,38.f})route(x,9,x,-19.43f);
    route(23.2f,-19.43f,38,-19.43f);route(23.29f,-4.12f,38,-4.12f);
    for(float x:passX)route(x,-19.43f,x,-20.98f);
    route(23.2f,-19.43f,23.2f,-20.98f);
    poseTerrace(mesh,1);
    route(38,1.42f,42.11f,1.42f);
    route(42.11f,1.42f,38,1.42f);
    poseTerrace(mesh,0);
    // Approach on either side of the centre table, split at the hatches,
    // cross after supper and reach the dish drop without entering the kitchen.
    for(float t:{-1.f,1.f}){
        float x=dining::centre+t*dining::pitch*.5f;
        route(31,10.93f,x,9.27f);route(x,9.27f,x,-17.5f);
        for(float hatch:{passX[1],t>0?passX[2]:passX[0]}){
            route(x,-17.5f,hatch,-18.35f);route(hatch,-18.35f,hatch,-20.96f);
            route(hatch,-20.96f,hatch,-18.35f);route(hatch,-18.35f,x,-17.5f);
        }
        route(x,-17.5f,x,dining::crossZ);route(x,dining::crossZ,23.52f,dining::crossZ);
    }
    route(23.52f,dining::crossZ,23.52f,-18.52f);
    route(23.52f,-18.52f,dining::returnX,-20.96f);
    route(serviceX,-17.76f,serviceX,-23.38f);
    route(38.48f,8.16f,38.48f,-15.88f);
    route(37.53f,9.46f,38.48f,8.16f);
    printf("DININGCHECK %s %d probes, 3 hatches + return + balcony, %d service groups / %zu food tris / %zu total\n",
        welcome?"welcome":"daily",probes,groups,serviceTriangles,mesh.tris.size());
}
