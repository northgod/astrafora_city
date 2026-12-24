#pragma once
// Dimensions are metres. Beds use world axes. At a door, out points
// towards the pavement. Recording a contact never consumes the scene RNG.
enum ContactKind {FlowerPot,FlowerBed,Cask,Doorstep,Drain,YardSweep,YardRut,YardSoil,QuarterWalk,ContactKinds};
struct Contact {
    V p;
    float rx,rz;
    ContactKind kind;
    V out;
};
constexpr int FirstBlade=7,BladeCount=9,ContactBins=65536;
HD int contactCell(float p){return int(floorf(p*.33333334f));}
HD unsigned contactBin(int x,int z){
    return scramble(unsigned(x)*3418731287u+unsigned(z)*1328979871u)&(ContactBins-1);
}
struct ContactMap {
    const Contact *source;
    const int *start,*ids;
};
extern "C" void bindContacts(const Contact*,int);
