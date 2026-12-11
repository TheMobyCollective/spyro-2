#include "common.h"
#include "camera.h"
#include "savepoint.h"

// https://decomp.me/scratch/zO3yN
//INCLUDE_ASM("asm/nonmatchings/savepoint", func_8004C0C8);

void func_8004C0C8(Savepoint* save, Vector3D* spawnPos, int arg2) {
    save->updated = 1;

    VecCopy(&save->spawnPos, spawnPos);
    save->unk30 = (int) ((arg2 * 0x10) & 0xFFF);

    save->spawnPos.z = (int) (save->spawnPos.z + 0x164);
    func_8001B40C(save->unk34, unsavedData.unk34, 0xC);

    func_8001B40C(&save->savedMemory[0].ptr, &unsavedData.savedMemory[0].ptr, 0x200);
    save->savedMemoryCount = (int) unsavedData.savedMemoryCount;
    func_8001B40C(save->collection, unsavedData.collection, 0x20);

    switch((int)g_Spyro.m_0x58) {
        case 10:
            save->swimState = 1;
            break;
        case 11:
        case 12:
            save->swimState = 2;
            break;
        default:
            save->swimState = 0;
            break;
    }
}


// https://decomp.me/scratch/wppGF
//INCLUDE_ASM("asm/nonmatchings/savepoint", func_8004C1AC); ResetToSavepoint()

void func_8004C1AC(Savepoint* arg0) {
    if (arg0->updated != 0) {
        func_8001B40C((int*)&unsavedData, (int*)arg0, 0x248);
    } else {
        func_8001B3C8((int*)&unsavedData, 0, 0x248);
    }
    func_80017164();
    g_Camera.m_0x40 = 0;
}

// https://decomp.me/scratch/8Sgoj Similar to func_8003B7B4 in Spyro 3
INCLUDE_ASM("asm/nonmatchings/savepoint", func_8004C214);

// https://decomp.me/scratch/W4B2DSeems to break Decomp.me at the moment? But similar to func_8003B918 in Spyro 3
//INCLUDE_ASM("asm/nonmatchings/savepoint", func_8004C31C);

void func_8004C31C(Savepoint* save) {
    int sizeAndPtr;
    int size;
    int setPtr;
    int i;

    for (i = 0; i < save->savedMemoryCount; i++) {
        sizeAndPtr = save->savedMemory[i].ptr;
        size = sizeAndPtr >> 0x18;
        setPtr = (sizeAndPtr & 0xFFFFFF) | 0x80000000;
        switch (size) {
            case 1:
                *(char*)setPtr = save->savedMemory[i].val;
                break;
            case 2:
                *(short*)setPtr = save->savedMemory[i].val;
                break;
            case 4:
                *(int*)setPtr = save->savedMemory[i].val;
                break;
        }
    }
}


// https://decomp.me/scratch/YQoPU Similar to func_8003BA00 in Spyro 3
//INCLUDE_ASM("asm/nonmatchings/savepoint", func_8004C3D4);

void func_8004C3D4(Moby* arg0) {
    int temp_v1;
    int temp_v1_2;

    if ((arg0 >= D_80066F14) && (arg0 < D_800670BC)) {
        temp_v1 = -(((unsigned int)arg0 - (unsigned int)D_80066F14) * 0x45D1745D);
        temp_v1_2 = temp_v1 >> 3 & 0x1f;
        unsavedData.collection[temp_v1 >> 8] |= 1 << temp_v1_2;
        D_80066FB0 += arg0->difficultyFlags & 0x7F;
    }
}
