#ifndef __SAVEPOINT_H
#define __SAVEPOINT_H

#include "common.h"

/*typedef struct {
    int updated; // since entering?                  8006718c               0x0
    int collection[8]; // bitmask                    8006718d - 800671af    0x1-0x23
    Vector3D spawnPos; // 0x24                       800671b0               0x24
    int unk30; //                                    800671bc               0x30
    int unk34[3]; //                                 800671c0 - 800671cb    0x34-0x3F
    int savedMemoryCount[128]; //                    800671cc - 800673cb    0x40-0x23F
    int unk5; //                                     800673cc               0x240
    int swimState; //0 standing, 1 surface, 2 dive   800673d0               0x244
} Savepoint;*/

typedef struct {
    int updated; // since entering?                  8006718c               0x0
    int collection[8]; // bitmask                    8006718d - 800671af    0x1-0x23
    Vector3D spawnPos; // 0x24                       800671b0               0x24
    int unk30; //                                    800671bc               0x30
    int unk34[3]; // 800671c0 - 800671cb 0x34-0x3F
    struct {
        int ptr; // upper byte is the data type
        int val;
    } savedMemory[64];
    int savedMemoryCount;   //0x240
    int swimState; //0 standing, 1 surface, 2 dive   800673d0               0x244
} Savepoint;

void func_80017164();                                  /* extern */
void func_8001B3C8(int*, int, int);                          /* extern */
void func_8001B40C(int*, int*, int);                       /* extern */

extern Savepoint unsavedData; //8006718c

extern Moby* D_80066F14;
extern int D_80066FB0;
extern Moby* D_800670BC;

#endif
