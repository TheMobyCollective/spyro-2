#ifndef __DRAW_H
#define __DRAW_H

#include "common.h"

extern void func_800155A0(int);                                 /* extern */
extern void func_8004D104(int);                                 /* extern */
extern void func_80052B88();                                  /* extern */
extern int D_800698EC;
extern int D_800698F0;
extern int D_800698F8;
extern char D_80069941;
extern char D_80069942;
extern char D_80069943;
extern char D_800699B5;
extern char D_800699B6;
extern char D_800699B7;

extern void func_titlescreen_and_loading_800733B0();                                  /* extern */
extern int D_800698F0;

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
