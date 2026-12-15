#pragma once
constexpr int WindX=11,WindY=8,WindHz=24,WindFrames=6*WindHz,WindKinds=4;
constexpr int WindCount=WindKinds*WindFrames*WindX*WindY;
struct WindSample {float x,y,z;};
void simulateCloth(WindSample *out);
