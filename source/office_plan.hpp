// Local metres. The staff room fits the narrow space between both galleries.
constexpr float officeX=6.f,officeZ=16.75f,staffX=13.32f,staffZ=18.f,staffSpan=1.24f;
inline V officePivot(int door){
    return door==officeEntry?V(officeX,hallY,officeZ-staffSpan*.5f):V(staffX+staffSpan*.5f,hallY,staffZ);
}
inline V officeDir(int door,float a){
    float t=pi*.5f*a;
    return door==officeEntry?V(sinf(t),0,cosf(t)):V(-cosf(t),0,-sinf(t));
}
inline bool officeClear(V p,int door,float a){
    V d=officeDir(door,a),r=flat(p-officePivot(door));
    return len(r-d*std::clamp(dot(r,d),0.f,staffSpan))>.339f;
}
inline bool inOffice(V p){
    float x=p.x,z=p.z;
    if(!officeClear(p,officeEntry,open[officeEntry])||!officeClear(p,officeExit,open[officeExit]))return false;
    if(x<6.51f)return fabsf(z-officeZ)<.307f;
    if(z>17.48f)return fabsf(x-staffX)<.307f;
    if(x>14.61f||z<16.01f)return false;
    if(x<9.49f&&z<16.37f&&x>7.25f)return false;
    if(x<9.51f&&z>17.27f)return false;
    if(x>9.08f&&x<11.96f&&z>16.76f)return false;
    if(x>9.98f&&x<11.12f&&z>16.28f)return false;
    if(x>11.25f&&x<12.84f&&z<16.33f)return false;
    if(x>11.93f&&x<12.66f&&z>17.2f)return false;
    return true;
}
