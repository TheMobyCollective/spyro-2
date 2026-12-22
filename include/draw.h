#ifndef __DRAW_H
#define __DRAW_H

#include "common.h"

extern void func_800155A0(int);                                 /* extern */
extern void func_8004D104(int);                                 /* extern */
extern void func_80052B88();                                  /* extern */

typedef struct {
    int field_00; // 0x00: D_800698EC
    int field_04; // 0x04: D_800698F0
    int field_08; // 0x08: D_800698F4
    int field_0C; // 0x0C: D_800698F8
    int field_10; // 0x10: D_800698FC
    int field_14; // 0x14: D_80069900
    int field_18; // 0x18: D_80069904
    int field_1C; // 0x1C: D_80069908
    int field_20; // 0x20: D_8006990C
    int field_24; // 0x24: D_80069910
    int field_28; // 0x28: D_80069914
    int field_2C; // 0x2C: D_80069918
    int field_30; // 0x30: D_8006991C
    int field_34; // 0x34: D_80069920
    int field_38; // 0x38: D_80069924
} DrawUpdateState;
extern DrawUpdateState g_DrawUpdateState;

extern char D_80069941;
extern char D_80069942;
extern char D_80069943;
extern char D_800699B5;
extern char D_800699B6;
extern char D_800699B7;

extern void func_titlescreen_and_loading_800733B0();                                  /* extern */

extern void func_credits_8006EE18();                                  /* extern */

extern void func_titlescreen_and_loading_8007BFC4();                                  /* extern */

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Unk_80069F30; // D_80070260 is an array of these, there's so many 0x14 structs though

void func_80029170();                                  /* extern */
void func_80048128();                                  /* extern */
void func_8004A8D4();                                  /* extern */
void func_8004AC78();                                  /* extern */
void func_8004B194();                                  /* extern */
void func_8004B72C();                                  /* extern */
void func_8004BAA4(Unk_80069F30*);                                /* extern */
void func_8004C4FC();                                  /* extern */
void func_8004C534();                                  /* extern */
void func_8004C66C();                                  /* extern */
void func_8004D604();                                  /* extern */
void func_8004D748(int, int, int, int);                  /* extern */
void func_80053E78();                                  /* extern */
void func_800540B0();                                  /* extern */
extern int D_80066F68;
extern int D_80067150;
extern Unk_80069F30 D_80069F30[];

extern int D_80066F90;

void func_titlescreen_and_loading_80070EEC();

void func_titlescreen_and_loading_80072B90();

typedef struct {
    int unk0;   // 0x0
    int unk4;   // 0x4
    Colour m_BackgroundColor;   // 0x8
    void* unkC; // layout Skybox 0xC
} Cyclorama;
extern Cyclorama g_Cyclorama; // 0x800681B8

#endif
