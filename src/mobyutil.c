#include "common.h"
#include "mobyutil.h"

// https://decomp.me/scratch/RdXgB
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800375C8);

void func_800375C8(Moby* arg0) {
    arg0->lowDrawDistance = 0x10;
    arg0->updateDistance = 0xFF;
    arg0->unknown4 = 4;
    arg0->animationState.nextFrame = 1;
    arg0->animationProgress = 0x30;
    arg0->unknown3[0] = 1;
    arg0->animationRun = 0xFF;
    arg0->highDrawDistance = 0x40;
    arg0->subtype = 0xFF;
}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80037608);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800379F4);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80037BB0);

// https://decomp.me/scratch/W7wWm
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80037C80);

void func_80037C80(void) {

}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80037C88);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80037DA8);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80037EF0);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80037FCC);

// https://decomp.me/scratch/qnDu8
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800381EC);

int func_800381EC(Moby* arg0) {
    int x;

    arg0->position.z += 0x5DC;
    x = func_8003EE84(&arg0->position, 0x1000);
    arg0->position.z -= 0x5DC;
    return x;
}

// https://decomp.me/scratch/pALOr
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038238);

int func_80038238(Moby* arg0, int arg1) {
    int x;
    arg0->position.z += arg1;
    x = func_8003EE84(&arg0->position, 0x1000);
    arg0->position.z -= arg1;
    return x;
}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038290);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038388);

// https://decomp.me/scratch/DGrUv
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800384B4);

int func_800384B4(int arg0, int arg1, int arg2) {
    int diff;
    int absDiff;

    diff = func_800385D8(arg0, arg1); // arg1 - arg0
    absDiff = ABS(diff); // |arg1 - arg0|
    if (arg2 < absDiff) {
        if (diff < 0) return func_800385F8(arg1, arg2);  // if arg1 < arg0,  return arg1 + arg2
        else          return func_800385F8(arg1, -arg2); // if arg1 >= arg0, return arg1 - arg2
    }
    return arg0;
}

// https://decomp.me/scratch/YYyH0 - 100%
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003853C);

int func_8003853C(int arg0, int arg1, unsigned char arg2) {
    return func_800385F8(arg1, (func_800385D8(arg1, arg0) * arg2) >> 8); // y + ((x - y) * z) / 256
}

// https://decomp.me/scratch/49pIt - 100%
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038594);

int func_80038594(int arg0, int arg1, int arg2, int arg3) {
    return func_8003853C(func_800384B4(arg0, arg1, arg2), arg1, arg3 & 0xFF);
}

// https://decomp.me/scratch/z60iU
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800385D8); //SubAngle8()

int func_800385D8(int arg0, int arg1) {
    int var_a0;

    var_a0 = (arg1 - arg0) & 0xFF;
    if (var_a0 > 0x80) {
        var_a0 -= 0x100;
    }
    return var_a0;
}


// https://decomp.me/scratch/xwlwc
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800385F8);

int func_800385F8(int arg0, int arg1) {
    return (arg0 + arg1) & 0xFF;
}

// https://decomp.me/scratch/tVQ9i
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038604);

void func_80038604(Angle* arg0) {
    arg0->roll = (char) -Atan2(SquareRoot0((collData.D_8006AB88.x * collData.D_8006AB88.x) + (collData.D_8006AB88.z * collData.D_8006AB88.z)), collData.D_8006AB88.y, 0);
    arg0->pitch = (char) -Atan2(collData.D_8006AB88.z, collData.D_8006AB88.x, 0);
}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003869C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003873C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038844);

// https://decomp.me/scratch/SOfiu - 100%
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003891C);

int func_8003891C(int arg0, int arg1) {
    return (func_80059D2C() % (int) ((arg1 - arg0) + 1)) + arg0;
}

// https://decomp.me/scratch/x0rzd
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003898C);

int func_8003898C(int low, int high) {
    int r;
    int out;

    r = func_80059D2C();
    out = (r % ((high - low) + 1)) + low;
    if (r & 1) {
        return out;
    }
    return -out;
}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038A0C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038ACC);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038B9C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038C44);

// https://decomp.me/scratch/9iI4A
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038E08);

int func_80038E08(int arg0) {
    int temp_v0;

    temp_v0 = -((arg0 - (int)D_80066F14) * 0x45D1745D);
    // I do not like the double bitshift of 3 and 5 but it matches so I'll leave it for now.
    return ((int) *(&D_80067418 + ((temp_v0 >> 3) >> 5)) >> ((temp_v0 >> 3) & 0x1F)) & 1;
}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038E6C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80038F90);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003912C);

// https://decomp.me/scratch/kCKO0
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800391F8);

void func_800391F8(void) {
    func_80049EFC();
}

// https://decomp.me/scratch/cfUpx
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80039218);

int func_80039218(int arg0) { // counts a specific set of live mobys?
    int liveMobys;
    short temp_a1;
    short* var_a0;

    liveMobys = 0;
    if (arg0 >= D_80066F4C) return 0;

    var_a0 = D_800670E0[arg0];
    do {
        temp_a1 = *var_a0;
        if (D_80066F14[temp_a1 & 0x7FFF].state < 0x80) liveMobys++; // Moby is live, increment
        var_a0++;
    } while (0 <= temp_a1);
    return liveMobys;
}

// https://decomp.me/scratch/5MbGF
INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800392A8);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80039334);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80039678);

// https://decomp.me/scratch/JhZ8d
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003986C);

void func_8003986C(Moby* arg0) {
    arg0->position.z = func_800381EC(arg0) + arg0->distanceToGround;
    func_80041A8C(arg0);
    func_80041AB8(arg0);
}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800398B0);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_800399C0);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_80039DE4);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003A0D8);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003A568);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003A86C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003A98C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003ACD4);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003AD84);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003B164);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003B77C);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003BB14);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003BE50);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003C310);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003C444);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003C87C);

// https://decomp.me/scratch/XpGL2
//INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003C99C);

int func_8003C99C(Vector3D *arg0, Plane *arg1) {
    int sum = arg1->normal.x * arg0->x + arg1->normal.y * arg0->y + arg1->normal.z * arg0->z;
    return ABS((sum >> 10) + arg1->offset);
}

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003CA00);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003CAFC);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003CBF0);

INCLUDE_ASM("asm/nonmatchings/mobyutil", func_8003CCB4);
