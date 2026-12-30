#include "common.h"
#include "hud.h"
#include "spu.h"

INCLUDE_ASM("asm/nonmatchings/hud", func_8005199C);

// https://decomp.me/scratch/Mphfx
//INCLUDE_ASM("asm/nonmatchings/hud", func_80051D00);
void func_80051D00(SpriteInfo* arg0, int arg1) {
    arg0->x = 0;
    arg0->clutX = 0;
    arg0->y = 0xFF;
    arg0->clutY = arg1;
}

// https://decomp.me/scratch/QrESW
INCLUDE_ASM("asm/nonmatchings/hud", func_80051D18);

INCLUDE_ASM("asm/nonmatchings/hud", func_80051D94);

INCLUDE_ASM("asm/nonmatchings/hud", func_800520CC);

INCLUDE_ASM("asm/nonmatchings/hud", func_80052328);

// https://decomp.me/scratch/VhVBi
//INCLUDE_ASM("asm/nonmatchings/hud", func_80052430);
void func_80052430(int arg0, int arg1, int arg2) {
    unsigned int *primitive;
    func_80052328(arg0, arg1, arg2);
    primitive = func_800520CC(&D_80063544, 0xF8, arg1, 2);
    primitive[1] = 0x64C0C0C0;
    func_80052328(0xF0, arg1, arg2);
}

INCLUDE_ASM("asm/nonmatchings/hud", func_80052498);

INCLUDE_ASM("asm/nonmatchings/hud", func_8005251C);

INCLUDE_ASM("asm/nonmatchings/hud", func_80052690);

INCLUDE_ASM("asm/nonmatchings/hud", func_80052960);

INCLUDE_ASM("asm/nonmatchings/hud", func_80052B88);

INCLUDE_ASM("asm/nonmatchings/hud", func_80052D84);

//INCLUDE_ASM("asm/nonmatchings/hud", func_80052FE4);

Moby* func_80052FE4(void) {
    Moby* temp_v0;

    temp_v0 = D_800670B4(0x71, D_80066F78);
    temp_v0->position.x = 0xF0;    //unkC
    temp_v0->position.y = 0xEE;    //unk10
    temp_v0->position.z = 0x880;    //unk14
    temp_v0->angle.pitch = 0xC;    //unk45
    temp_v0->angle.yaw = 0x20;    //unk54
    temp_v0->colour.r = 2;    //unk46
    temp_v0->lowDrawDistance = 0x80;    //unk4C
    temp_v0->unknown4 = 0x20;    //unk47
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/hud", func_8005304C);

INCLUDE_ASM("asm/nonmatchings/hud", func_80053454);

INCLUDE_ASM("asm/nonmatchings/hud", func_8005389C);

// https://decomp.me/scratch/CBsJ5
INCLUDE_ASM("asm/nonmatchings/hud", func_800539A8);

INCLUDE_ASM("asm/nonmatchings/hud", func_80053A24);

INCLUDE_ASM("asm/nonmatchings/hud", func_80053D28);

INCLUDE_ASM("asm/nonmatchings/hud", func_80053E78);

// https://decomp.me/scratch/6Kf9h
//INCLUDE_ASM("asm/nonmatchings/hud", func_800540B0);
void func_800540B0(void) {
    int var_a1;
    int var_a2;

    if ((D_80066F90 == 0x37) && (D_8006ABF8 != 0) && ((D_800681C8 == 0) || (D_800681C8 == 4))) {
        func_8004D104(0x38);
        var_a1 = D_8006A9A0 - 0x10;
        var_a2 = D_8006A9A4 - 0x10;
        func_800520CC(&D_8006358C, var_a1, var_a2, 1);
    } else {
        var_a1 = 0xF0;
        if (D_80067114 != 0) {
            func_8004D104(0x38);
            var_a2 = 0x68;
            func_800520CC(&D_8006358C, var_a1, var_a2, 1);
        }
    }

}

// Plays the sound when opening up a menu when paused, but not when opening the pause menu itself
// https://decomp.me/scratch/urcn8
//INCLUDE_ASM("asm/nonmatchings/hud", func_80054170);
void func_80054170(void) {
    func_80050720(g_SoundTablePtr->pauseSubPageEntry, 0, 0);
}

// Plays the sound when closing anything in the pause menu, including itself
// https://decomp.me/scratch/CnzzI
//INCLUDE_ASM("asm/nonmatchings/hud", func_800541A0);
void func_800541A0(void) {
    func_80050720(g_SoundTablePtr->pauseExit, 0, 0);
}

// Plays the sound when moving up and down in the pause menu
// https://decomp.me/scratch/C3wBx
//INCLUDE_ASM("asm/nonmatchings/hud", func_800541D0);
void func_800541D0(void) {
    int sound = func_80050720(g_SoundTablePtr->pauseMove, 0, 0);
    if (sound >= 0) {
        func_80050CF4(sound, 0x640);
    }
}

// Plays the sound when changing an option in the pause menu
// https://decomp.me/scratch/ZoTFQ
//INCLUDE_ASM("asm/nonmatchings/hud", func_80054210);
void func_80054210(void) {
    int sound = func_80050720(g_SoundTablePtr->changeOption, 0, 0);
    if (sound >= 0) {
        func_80050CF4(sound, 0xC00);
    }
}

// https://decomp.me/scratch/i6oJ6
//INCLUDE_ASM("asm/nonmatchings/hud", func_80054250);
void func_80054250(void) {
    func_80050720(g_SoundTablePtr->gemCollect, 0, 0);
}

// https://decomp.me/scratch/44uL7
//INCLUDE_ASM("asm/nonmatchings/hud", func_80054280);
void func_80054280(void) {
    int sound = func_80050720(g_SoundTablePtr->changeOption, 0, 0);
    if (sound >= 0) {
        func_80050CF4(sound, 0x2000);
        func_80050C64(sound, 0x600);
    }
}

// https://decomp.me/scratch/80Txx
//INCLUDE_ASM("asm/nonmatchings/hud", func_800542D8);
void func_800542D8(void) {
    int sound = func_80050720(g_SoundTablePtr->gemChime, 0, 0);
    if (sound >= 0) {
        func_80050CF4(sound, 0x2000);
    }
}

// Plays the sound when flipping a guidebook page
// https://decomp.me/scratch/DQDpd
//INCLUDE_ASM("asm/nonmatchings/hud", func_80054318);
void func_80054318(void) {
    int sound = func_80050720(g_SoundTablePtr->guidebookPageTurn, 0, 0);
    if (sound >= 0) {
        func_80050CF4(sound, 0xC00);
        func_80050C64(sound, 0x1200 - ((func_80059D2C() % 5) << 7));
    }
}
