#ifndef __LOADERS_H
#define __LOADERS_H

#include "common.h"

void func_8001B3C8(void*, int, int);                          /* extern */ // Memset stdutil.s
extern Particle* D_80066F18;
extern Particle* D_80066FD8;
extern int D_80067D00;
extern int D_80068078;
extern int D_80069F30;
extern char D_8006A2B4;
extern char D_8006B400;

// Not sure if I've defined this anywhere else?
typedef struct {
    int* D_8006B284; // ovlStartPtr
    int* D_8006B288; // lvlWadHeaderPtr?
    int* D_8006B28C; // scenePtr
    int* D_8006B290; // envPtr
    int* D_8006B294; // layoutPtr
    int* D_8006B298; // demoInputsPtr
    int* D_8006B29C;
    int* D_8006B2A0;
    int* D_8006B2A4;
    int* D_8006B2A8;
    int* D_8006B2AC; // ptr
    int* D_8006B2B0;
} LoadingData;
extern LoadingData loadingData; //D_8006B2AC

#endif
