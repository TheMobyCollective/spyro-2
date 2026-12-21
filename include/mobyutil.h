#ifndef __MOBYUTIL_H
#define __MOBYUTIL_H

#include "common.h"

void func_80049EFC();                                  /* extern */

int func_800385D8(int, int); // subtraction
int func_800385F8(int, int); // addition

int func_800384B4(int arg0, int arg1, int arg2);
int func_8003853C(int arg0, int arg1, unsigned char arg2);

int func_80059D2C();  //rand                              /* extern */

int func_800381EC();                                /* extern */
void func_80041A8C(Moby*);                             /* extern */
void func_80041AB8(Moby*);                             /* extern */

int func_8003EE84(Vector3D*, int);                            /* extern */


extern int D_80067418;

extern Moby* D_80066F14; // MobyArrayPointer
extern Moby* D_80066F78;
extern int D_80066F4C; // shrug... unsure of type
extern unsigned short** D_800670E0; // fuck knows!

typedef struct {
    int D_8006AB70; // 8006AB70 0x0
    int D_8006AB74; // 8006AB74 0x4
    int D_8006AB78; // 8006AB78 0x8
    Vector3D TargetedPosition; // 8006AB7C 8006AB80 8006AB84   0xC 0x10 0x14
    Vector3D D_8006AB88; // 8006AB88 8006AB8C 8006AB90  0x18 0x1C 0x20
    int D_8006AB94; // 8006AB94 0x24
    int D_8006AB98; // 8006AB98 0x28
    int D_8006AB9C; // 8006AB9C 0x2C
    int D_8006ABA0; // 8006ABA0 0x30
    int D_8006ABA4; // 8006ABA4 0x34
} CollisionData;

extern CollisionData collData; // D_8006AB70, this type name is probably inaccurate

typedef struct {
    short m_NodeCount;
    unsigned char m_CurrentNode;
    char unk_0x2[4];  // No clue, padding? Usually 0
    short m_Reversed; // Path traversal: -1 = normal, 1 = reversed
    struct {
        Vector3D m_Position;
        int unk_0xC; // Padding I assume
    } m_Nodes[1];
} PathData;

typedef struct {
    char model; // animation state
    char zAngle;
    char zOffset;
    char colour;
} TalkTextData;

extern TalkTextData D_80063500[7]; // [ARRAY / STRUCT] TriangleToTalkData
extern Moby* (*D_800670B4)(int, Moby*); // spawn moby

extern int D_80067018;

extern short D_80061BD8[];  /* Sine lookup table. */
extern short D_80061C58[];  /* Cosine lookup table. */

#endif
