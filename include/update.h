#ifndef __UPDATE_H
#define __UPDATE_H

void func_titlescreen_and_loading_80079DF0();          /* extern */

void func_80050AAC();                                  /* extern */
extern int D_800681C8;
extern int D_80068304;

void func_80017164();                                  /* extern */
void func_8001B3C8(void*, int, int);                          /* extern */ //  Memset from stdutil.s  
extern int D_80066F68;
extern int D_800670C8;
extern int unsavedData;
extern int D_80067414;

extern int D_80066EEC;
extern int D_80066F90;
extern int D_8006715C;
extern int D_80067E04;

extern unsigned char D_80064B84[32];
extern int D_80066F54;
extern unsigned char D_8006B084[8];

void func_800539A8(void);                               /* extern */
void func_800543A8();                                  /* extern */
extern char D_8006470C;
extern int D_80066F60;

void func_8004D158(int);                                 /* extern */
void func_80050AAC();                                  /* extern */
extern char D_8006323C;
extern char D_80063250;
extern char D_80063264;
extern int D_80066FD0;
extern char D_80069941;
extern char D_80069942;
extern char D_80069943;
extern char D_800699B5;
extern char D_800699B6;
extern char D_800699B7;
extern unsigned char D_8006B08D;
extern unsigned char D_8006B099;

void func_8001271C();                                  /* extern */
void func_80012CBC();                                  /* extern */
void func_800159C8();                                  /* extern */
void func_80016328();                                  /* extern */
void func_8001722C();                                  /* extern */
void func_800176A4();                                  /* extern */
void func_80019364();                                  /* extern */
void func_80019C40();                                  /* extern */
void func_8001A2FC();                                  /* extern */
void func_8001A79C();                                  /* extern */
void func_8001A9B0();                                  /* extern */
void func_8001AC20();                                  /* extern */
void func_8001AF18();                                  /* extern */
void func_80050D38();                                  /* extern */
void func_titlescreen_and_loading_800742F8();          /* extern */
extern void (*D_80066F84)();

void func_80013810(int, int, int, int);                /* extern */
extern int D_80011110;
extern short D_80066EE8;
extern short D_80066F0C;
extern int D_80066F34;
extern short D_8006707C;
extern int D_80067080;
extern short D_800670E8;
extern short D_800670EC;
extern short D_80067128;
extern int D_80067184;
extern int D_800682D8;

extern void func_8001D87C(); // UpdateCamera() - to check
extern void func_800225F8(int); // something environmenty, to check
extern void func_80023778(); // env - to check
extern void func_80023994(); // env - to check
extern void func_80023A9C(); // env - to check
extern void func_80051D94(); // UpdateHud() to check
extern void func_8002A07C(); // UpdateSpyro() to check
extern int D_80067018; // frame timer countdown
extern int (*D_800670F8)(int); //ovlHeader
extern int (*D_800670F0)();

void func_800504A8(); // UpdateParts() - to check

void func_80019230(int);                                 /* extern */
void func_8001D658();                                  /* extern */
void func_credits_8006D96C();                          /* extern */

void func_8001B050(enum UpdateFlags arg0);                                 /* extern */
void func_8001D87C();                                  /* extern */
void func_8002E304();                                  /* extern */
int func_80031B94(Vector3D *targetPosition) ;                             /* extern */
void func_800351D8(int state);                                 /* extern */
extern int D_800670C8;
extern DrawUpdateState g_DrawUpdateState;
extern int D_800698F8;
extern Vector3D D_8006B2C4;

#endif
