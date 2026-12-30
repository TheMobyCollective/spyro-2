#include "common.h"
#include "camera.h"
#include "draw.h"
#include "update.h"
#include "spu.h"
#include "init.h"
#include "cheat.h"

INCLUDE_ASM("asm/nonmatchings/update", func_800159C8);

INCLUDE_ASM("asm/nonmatchings/update", func_80015BE4);

INCLUDE_ASM("asm/nonmatchings/update", func_800161C8);

INCLUDE_ASM("asm/nonmatchings/update", func_80016328);

// https://decomp.me/scratch/e0p81
//INCLUDE_ASM("asm/nonmatchings/update", func_80017164);
void func_80017164(void) {
    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_00 = 0;
    g_DrawUpdateState.field_0C = 0;
    g_DrawUpdateState.field_10 = 0;
    D_800681C8 = 3;
    func_80050AAC();
    D_80068304 = 1;
}

// https://decomp.me/scratch/h710m
//INCLUDE_ASM("asm/nonmatchings/update", func_800171BC);
void func_800171BC(void) {
    func_80017164();
    g_DrawUpdateState.field_04 = 1;
    g_DrawUpdateState.field_00 = 1;
    D_80066F68 = 0xFF;
    D_800670C8 = 1;
    func_8001B3C8(&D_80067414, 0, 0x248);
    func_8001B3C8(&unsavedData, 0, 0x248);
}

INCLUDE_ASM("asm/nonmatchings/update", func_8001722C);

// https://decomp.me/scratch/IMDJ4
//INCLUDE_ASM("asm/nonmatchings/update", func_800175A4);
void func_800175A4(void) {
    int var_a0;
    int var_v1;

    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_08 = 0;
    g_DrawUpdateState.field_00 = 0;
    g_DrawUpdateState.field_0C = 0;
    var_a0 = 0;
    if (D_80066F90 == 0xB) {
        var_a0 = D_8006B084[0] == 0;
    }
    g_DrawUpdateState.field_10 = var_a0;
    g_DrawUpdateState.field_28 = 0;
    D_800681C8 = 4;
    func_800539A8();
    func_800543A8();
    var_v1 = 0;
    D_80066F60 = 0;
    do {
        if (*(&D_8006470C + var_v1) != 0) {
            D_80066F60 += 1;
        }
        var_v1 += 1;
    } while (var_v1 < 0x14);
    func_80050AAC();
    func_80050720(g_SoundTablePtr->pauseSubPageEntry, 0, 0x40);
    D_80068304 = 1;
}

INCLUDE_ASM("asm/nonmatchings/update", func_800176A4);

// https://decomp.me/scratch/LCVQN
//INCLUDE_ASM("asm/nonmatchings/update", func_80019230);
void func_80019230(int arg0) {
    int var_a0;

    var_a0 = arg0;
    D_800681C8 = 5;
    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_00 = 0;
    g_DrawUpdateState.field_30 = 0;
    g_DrawUpdateState.field_10 = (int) *(&D_80063264 + var_a0);
    D_80066EEC = (int) *(&D_80063250 + var_a0);
    if ((var_a0 == 7) && (D_8006B08D != 0)) {
        var_a0 = 9;
    }
    if ((var_a0 == 0xB) && (D_8006B099 != 0)) {
        var_a0 = 0xD;
    }
    g_DrawUpdateState.field_08 = var_a0;
    if (var_a0 != 0) {
        D_80066F90 = (int) *(&D_8006323C + var_a0);
    }
    D_80067E04 = 0;
    D_80069941 = 0;
    D_80069942 = 0;
    D_80069943 = 0;
    D_800699B5 = 0;
    D_800699B6 = 0;
    D_800699B7 = 0;
    D_80066FD0 = D_80066F54;
    func_8004D158(0x1C000);
    func_80050AAC();
    D_80068304 = 1;
}

INCLUDE_ASM("asm/nonmatchings/update", func_80019364);

INCLUDE_ASM("asm/nonmatchings/update", func_80019928);

INCLUDE_ASM("asm/nonmatchings/update", func_80019C40);

// https://decomp.me/scratch/ESf4v
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A290);
void func_8001A290(void) {
    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_00 = 0;
    D_80066EEC = 0;
    D_80067E04 = 0;
    D_800681C8 = 8;
    D_8006715C = D_80066F90 + 0x10;
    func_80050AAC();
    D_80068304 = 1;
}

INCLUDE_ASM("asm/nonmatchings/update", func_8001A2FC);

// https://decomp.me/scratch/bUmyL
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A6F8);
void func_8001A6F8(void) {
    D_800681C8 = 9;
    g_DrawUpdateState.field_04 = 0;
    D_80066F68 = 0;
    if ((D_80066F90 != 0xB) || (D_8006B084[0] != 0)) {
        D_8006715C = D_80064B84[D_80066F54];
    } else {
        D_8006715C = D_80066F90;
    }
    D_80066EEC = 0;
    func_80050AAC();
    D_80068304 = 1;
}

INCLUDE_ASM("asm/nonmatchings/update", func_8001A79C);

// https://decomp.me/scratch/DZuSH
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A910);

void func_8001A910(void) {
    D_800681C8 = 0xA;
    D_800670EC = 0;
    D_800670E8 = 0;
    D_80066F0C = 0;
    D_80066EE8 = -1;
    D_80067080 = 0;
    D_80067184 = 0;
    D_80067128 = 0;
    D_8006707C = 0;
    D_80066F34 = 0;
    func_80013810(D_800682D8, D_80011110, wadHeader.unk2.size, wadHeader.unk2.offset);
    func_80050AAC();
}

// https://decomp.me/scratch/f7Bd3
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A9B0);

void func_8001A9B0(void) {
    int temp_v1;

    switch (D_80066EE8) {                           /* irregular */
        case 0x63:
            D_80066EEC = 1;
            if (D_80067048 != -1) {
                func_80019230(0);
                temp_v1 = D_80067048;
                D_80067048 = -1;
                D_80066EEC = 0;
                D_80066F90 = temp_v1;
            } else {
                func_80019230(0x10);
            }
            D_80067128 = 0;
            D_80066EE8 = D_80066EE8 + 1;
            return;
        case 0x64:
            D_80067128 += D_80067018;
            func_8001D658();
            return;
        default:
            func_credits_8006D96C();
            return;
    }
}

INCLUDE_ASM("asm/nonmatchings/update", func_8001AAA4);

// https://decomp.me/scratch/IrXxG
//INCLUDE_ASM("asm/nonmatchings/update", func_8001AC20);
void func_8001AC20(void) {
    func_titlescreen_and_loading_80079DF0();
}

INCLUDE_ASM("asm/nonmatchings/update", func_8001AC40);

// https://decomp.me/scratch/bgYzz
//INCLUDE_ASM("asm/nonmatchings/update", func_8001AF18);

void func_8001AF18(void) {
    int temp_v0;

    g_DrawUpdateState.field_00 = (int) (g_DrawUpdateState.field_00 + 1);
    if (g_DrawUpdateState.field_04 != 0) {
        func_8002E304();
        if (g_DrawUpdateState.field_00 < 9) {
            D_80066F68 = (8 - g_DrawUpdateState.field_00) << 5;
        }
        if (g_DrawUpdateState.field_00 < 0x21) {
            g_Spyro.m_Position.z += 0x20;
            g_Spyro.m_Rotation_0x0C.yaw += 8;
        } else {
            temp_v0 = func_80031B94(&D_8006B2C4);
            g_Spyro.m_Rotation_0x0C.roll = 0;
            g_Spyro.m_Rotation_0x0C.pitch = 0;
            func_8001D87C();
            if (temp_v0 == 0) {
                func_800351D8(0);
                D_800681C8 = 3;
                g_DrawUpdateState.field_04 = 2;
                g_DrawUpdateState.field_00 = 0;
                D_800698F8 = 0;
                D_80066F68 = 0;
                D_800670C8 = 1;
            }
        }
    }
    func_8001B050(0x63);
    D_80067008 += 1;
}

// https://decomp.me/scratch/yUF5A - 100%
//INCLUDE_ASM("asm/nonmatchings/update", func_8001B050);

void func_8001B050(enum UpdateFlags arg0) { // update from flags

    if (arg0 & UPDATE_ENV) {
        func_800225F8(D_80067018);
        func_80023778();
        func_80023994();
        func_80023A9C();
    }
    if (arg0 & UPDATE_MOBYS) {
        if (D_800670F0 != 0) {
            D_800670F0();
        }
    }
    if (arg0 & UPDATE_SPYRO) {
        func_8002A07C();
    }
    if (arg0 & UPDATE_PARTS) {
        if (D_800670F8 != 0) {
            D_800670F8(D_80067018);
        }
        func_800504A8();
    }
    if (arg0 & UPDATE_CAMERA) {
        func_8001D87C();
    }
    if (arg0 & UPDATE_HUD) {
        func_80051D94();
    }

}

// https://decomp.me/scratch/uE60Z - 100%
//INCLUDE_ASM("asm/nonmatchings/update", func_8001B140);
void func_8001B140(void) {
    D_800670C8 = 0;
    func_8001271C();
    func_80012CBC();
    switch (D_800681C8) {
        case 0:
            func_800159C8();
            break;
        case 1:
            func_80016328();
            break;
        case 2:
            if (g_Camera.m_CameraSubstate == 2) {
                D_80066F84();
                func_8001B050(0x11);
            } else {
                func_8001B050(0x10);
            }
            break;
        case 3:
            func_8001722C();
            break;
        case 4:
            func_800176A4();
            break;
        case 5:
            func_80019364();
            break;
        case 6:
            func_titlescreen_and_loading_800742F8();
            break;
        case 7:
            func_80019C40();
            break;
        case 8:
            func_8001A2FC();
            break;
        case 9:
            func_8001A79C();
            break;
        case 10:
            func_8001A9B0();
            break;
        case 11:
            func_8001AC20();
            break;
        case 12:
            func_8001AF18();
            break;
    }
    func_80050D38();
}
