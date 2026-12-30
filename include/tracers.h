#ifndef __TRACERS_H
#define __TRACERS_H

#include "common.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Unknown; // could be anything, needs investigation

// .bss 8006c7f8
extern Unknown D_80069F30[8]; // fMemset(&DAT_80070260,0,0xa0); something basic

typedef struct {
    Vector3D16* unk0;    //0x0 0x2 0x4
    Vector3D16 unk4[6];  //0x6 0xC 0x12 0x18 0x1E 0x24
    unsigned char unk64; //0x2A
    unsigned char unk65; //0x2B
    unsigned char unk66; //0x2C
    unsigned char unk67; //0x2D
    Colour unk68;        //0x2E
} Tracer;
extern Tracer D_8006A2B4[0x20]; // 0xD80

void VecToShortVecScaled(Vector3D16*, Vector3D16*); // fDivVectorBy4AndMakeShort
void ShortVecCopy(Vector3D16*, Vector3D16*); // fSetShortVector

#endif
