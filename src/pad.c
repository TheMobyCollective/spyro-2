#include "common.h"
#include "pad.h"
#include "init.h"

// https://decomp.me/scratch/wFrtz
//INCLUDE_ASM("asm/nonmatchings/pad", func_80011F50);

void func_80011F50(char* arg0) {
    int i;
    int j;
    char temp_v0;
    char temp_v1;
    unsigned char* var_a1;

    (char*)var_a1 = arg0;
    for (j = 0; j < 4; j++) {
        if ( arg0[j] + 0xF >= 0xBFU ) {
            *(int*)arg0 = 0x7F7F7F7F;
            break;
        }
    }

    *(int*)&g_Pad.unk2[3] = *(int*)arg0;
    for (i = 0; i < 4; i++) {
        temp_v0 = ((char*)&g_Pad.unk2[3])[i] + 0x30;
        ((char*)&g_Pad.unk2b[0])[i] = temp_v0;
        ((char*)&g_Pad.unk2b[2])[i] = -1 - temp_v0;

        temp_v1 = ((char*)&g_Pad.unk2[3])[i];
        ((char*)&g_Pad.unk2b[1])[i] = temp_v1 - 0x30;
        ((char*)&g_Pad.unk2b[3])[i] = temp_v1 - 0x30;
    }
}

// https://decomp.me/scratch/KZPjp - 100%
//INCLUDE_ASM("asm/nonmatchings/pad", func_8001200C);

void func_8001200C(unsigned char* arg0) {
    int var_t0;
    int var_v1;
    unsigned char temp_a2;
    unsigned char temp_a2_2;
    unsigned char temp_v1;
    unsigned char temp_v1_2;

    if (D_80067024 == 0) {
        for (var_t0 = 0; var_t0 < 4; var_t0++) {
            temp_v1 = arg0[var_t0];
            temp_a2 = g_Pad.unk2b[0][var_t0];

            if (temp_v1 > temp_a2)       arg0[var_t0] = (((temp_v1 -   temp_a2) << 7) / g_Pad.unk2b[2][var_t0]) + 0x7F;
            else {
                temp_a2_2 = g_Pad.unk2b[1][var_t0];
                if (temp_v1 < temp_a2_2) arg0[var_t0] = (((temp_v1 - temp_a2_2) << 7) / g_Pad.unk2b[3][var_t0]) - 0x80;
                else                     arg0[var_t0] = 0x7F;
            }
        }
        return;
    }
    for (var_v1 = 0; var_v1 < 4; var_v1++) {
        temp_v1_2 = arg0[var_v1];
        if     (temp_v1_2 >= 0xB0) arg0[var_v1] = (((temp_v1_2 - 0xAF) << 7) / 80) + 0x7F;
        else if (temp_v1_2 < 0x4F) arg0[var_v1] = (((temp_v1_2 - 0x4F) << 7) / 79) - 0x80;
        else                       arg0[var_v1] = 0x7F;
    }
}

// https://decomp.me/scratch/8h3vJ
//INCLUDE_ASM("asm/nonmatchings/pad", func_800121B0);
void func_800121B0(void) {
    int historyCopyCount;
    int remappedHeldButtons;

    unsigned char previousControllerType;
    unsigned char *controllerTypePtr;
    unsigned char *stickControllerTypePtr;

    PadState *historyBase;
    PadState *historySource;
    PadState *historyDestination;
    PadState *padState;

    // Remember the previous controller type.
    controllerTypePtr = &g_Pad.controllerType;
    previousControllerType = *controllerTypePtr;

    // Determine the connected controller type.
    if (g_PsyqPad.status != 0) {
        *controllerTypePtr = CONTROLLER_TYPE_DISCONNECTED;
        g_Pad.unk1c = 0;
        g_Pad.unk1d = 0;
        g_Pad.unk1b = 0;
    } else {
        switch (g_PsyqPad.size_type) {
        case 0x41:
            *controllerTypePtr = CONTROLLER_TYPE_DPAD;
            break;

        case 0x53:
        case 0x73:
            stickControllerTypePtr = &g_Pad.controllerType;

            if (*stickControllerTypePtr != CONTROLLER_TYPE_STICK) {
                func_80011F50(&g_PsyqPad.stick[0]);
            }

            *stickControllerTypePtr = CONTROLLER_TYPE_STICK;
            break;

        default:
            g_Pad.controllerType = CONTROLLER_TYPE_INVALID;
            break;
        }

        // Reset controller input state when the controller type changes.
        if (g_Pad.controllerType != previousControllerType) {
            g_Pad.unk2[0] = 1;
            g_Pad.unk1d = 0;
            g_Pad.unk1b = 0;
        }
    }

    // Shift the previous three pad samples back by one position.
    historyCopyCount = 3;
    historyBase = &D_8006A9AC[0];
    historySource = historyBase + 2;
    historyDestination = historyBase + 3;

    do {
        func_8001B40C((int*)historyDestination, (int*)historySource, 0x10);
        historySource--;
        historyCopyCount -= 1;
        historyDestination--;
    } while (historyCopyCount > 0);

    // Process input when a valid controller is connected.
    if (g_Pad.controllerType >= CONTROLLER_TYPE_DPAD) {
        padState = &D_8006A9AC[0];

        // Convert the inverted two-byte controller button state.
        padState->held =
            (int)(~((g_PsyqPad.input[0] << 8) |
                    g_PsyqPad.input[1]) & 0xFFFF);

        if (g_Pad.controllerType == CONTROLLER_TYPE_STICK) {
            D_8006A9B8 = *(int *)&g_PsyqPad.stick[0];

            func_8001200C(&padState->stick[0]);

            // Remap button bits for controller protocol 0x53.
            if (g_PsyqPad.size_type == 0x53) {
                remappedHeldButtons = padState->held & ~0x9E;

                if (padState->held & 0x80) {
                    remappedHeldButtons |= 2;
                }

                if (padState->held & 0x10) {
                    remappedHeldButtons |= 8;
                }

                if (padState->held & 8) {
                    remappedHeldButtons |= 0x10;
                }

                if (padState->held & 2) {
                    remappedHeldButtons |= 4;
                }

                if (padState->held & 4) {
                    remappedHeldButtons |= 0x80;
                }

                padState->held = remappedHeldButtons;
            }

            // Generate directional input from the analogue stick
            // when no directional-pad input is already active.
            if (!(padState->held & 0xF000)) {
                if (padState->stick[2] >= 0xC1U) {
                    padState->held |= 0x2000;
                } else if (padState->stick[2] < 0x40U) {
                    padState->held |= 0x8000;
                }

                if (padState->stick[3] >= 0xC1U) {
                    padState->held =
                        (int)(padState->held | 0x4000);
                } else if (padState->stick[3] < 0x40U) {
                    padState->held =
                        (int)(padState->held | 0x1000);
                }
            }
        } else {
            D_8006A9B8 = 0x7F7F7F7F;
        }

        // Calculate newly pressed and released buttons by comparing
        // the current sample with the previous sample.
        padState->pressed =
            (int)(~padState[1].held & padState->held);

        padState->released =
            (int)(padState[1].held & ~padState->held);
    }

    D_80067160 += 1;
}

// https://decomp.me/scratch/YjKA2 - 100%
//INCLUDE_ASM("asm/nonmatchings/pad", func_80012488);

void func_80012488(void) {
    int i;
    int x;

    g_Pad.unk3[0] = 0;
    g_Pad.unk3[1] = 0;
    g_Pad.unk3[2] = 0;
    if (D_80067024 == 2) {
        *(int*)&D_80066F04->status = *(int*)&g_PsyqPad.status;
        x = ((int)D_80066F04 - (int)D_80066F28) >> 2;
        *(int*)&D_80066F04->stick = *(int*)&g_PsyqPad.stick;
        *D_80066F28 = (x + 1) / 2;
    }
    for (i = 0; i < 2; i++) {
        D_8006700C++;
        *(int*)&g_PsyqPad.status = *(int*)&D_80066F04->status;
        *(int*)&g_PsyqPad.stick = *(int*)&D_80066F04->stick;
        func_800121B0();
    };
    if (D_80067024 == 2) {
        func_80058EDC(2);
    }
    *(int*)&g_PsyqPad.status = 0xFFFF7300;
    *(int*)&g_PsyqPad.stick = 0x7F7F7F7F;
    D_80066F04++;
}

// https://decomp.me/scratch/fSmuO - 100%
//INCLUDE_ASM("asm/nonmatchings/pad", func_800125C8);

void func_800125C8(void) {
    cdState.readTime++;
    if (D_80067024 == 0) {
        D_8006710C = 0;
        D_8006710D = 0;
        D_8006700C += 1;
        if ((g_Pad.unk1d != 0) && (g_Pad.vibrationMode != 0)) {
            if (g_Pad.unk3[2] != 0) {
                g_Pad.unk3[2] -= 1;
                D_8006710C = 0;
                D_8006710D = (char) g_Pad.unk3[3];
            }
            if (g_Pad.unk3[1] != 0) {
                g_Pad.unk3[1]  -= 1;
                D_8006710C = 1;
                D_8006710D = 0;
            }
            if (g_Pad.unk3[0] != 0) {
                g_Pad.unk3[0] -= 1;
                D_8006710C = 1;
                D_8006710D = 0x78;
            }
        } else {
            g_Pad.unk3[0] = 0;
            g_Pad.unk3[1]  = 0;
            g_Pad.unk3[2] = 0;
        }
        if (D_80067024 == 0) {
            func_800121B0();
        }
    }
}

// https://decomp.me/scratch/nrjq5
//INCLUDE_ASM("asm/nonmatchings/pad", func_8001271C);
void func_8001271C(void) {
    int padSampleCount;
    PadState *padSampleSourceEnd;
    int calibrationSampleIndex;
    int controllerType;
    int padSampleIndex;
    int calibrationTotal;
    int calibrationCount;

    if (D_80067024 != 0) {
        func_80012488();
    }

    // Consume the number of newly collected pad samples.
    padSampleCount = D_80067160;
    D_80067160 = 0;

    // Reset the per-update input states and classification flags.
    g_Pad.state.pressed = 0;
    g_Pad.state.released = 0;

    g_Pad.buttonPressed = 1;
    g_Pad.dpadPressed = 1;
    g_Pad.unk4 = 0;

    D_80067018 = padSampleCount;

    // Calculate button transitions when at least four samples are available.
    if (padSampleCount >= 4) {
        g_Pad.state.pressed =
            ~g_Pad.state.held & D_8006A9DC.held;

        g_Pad.state.released =
            g_Pad.state.held & ~D_8006A9DC.held;
    }

    // Process no more than four buffered samples.
    if (padSampleCount >= 5) {
        D_80067018 = 4;
    }

    // Copy buffered samples into the pad history, combining their input states.
    for (padSampleIndex = 0;
         padSampleIndex < D_80067018;
         padSampleIndex++) {

        // Establish the source end and traverse the samples backwards.
        padSampleSourceEnd =
            (PadState *)D_8006A99C + D_80067018;

        func_8001B40C(
            (int*)&g_Pad.store[padSampleIndex],
            (int*)(padSampleSourceEnd - padSampleIndex),
            sizeof(g_Pad.store[padSampleIndex])
        );

        // Accumulate pressed and released inputs across the buffered samples.
        g_Pad.state.pressed |=
            g_Pad.store[padSampleIndex].pressed;

        g_Pad.state.released |=
            g_Pad.store[padSampleIndex].released;

        // Check whether the final stick pair contains non-neutral input.
        if (g_Pad.store[padSampleIndex].stick[2] != 0x7F ||
            g_Pad.store[padSampleIndex].stick[3] !=
                g_Pad.store[padSampleIndex].stick[2]) {
            g_Pad.unk4 = 1;
            g_Pad.dpadPressed = 0;
        } else if ((g_Pad.store[padSampleIndex].held & 0xF000) != 0) {
            g_Pad.dpadPressed = 0;
        }

        // Clear the button classification when the sample contains input
        // that does not satisfy the current button/d-pad conditions.
        if (g_Pad.dpadPressed == 0 ||
            (g_Pad.store[padSampleIndex].held & 0xF0FF) != 0) {
            g_Pad.buttonPressed = 0;
        }
    }

    // Refresh the current held-button and stick states from the latest sample.
    g_Pad.state.held = D_8006A9AC[0].held;

    *(int *)&g_Pad.state.stick[0] =
        *(int *)&D_8006A9AC[0].stick[0];

    // Maintain a minimum history count of two samples.
    if (D_80067018 < 2) {
        D_80067018 = 2;
    }

    // Handle controller-specific initialisation and calibration.
    if (g_Pad.unk2[0] != 0) {
        controllerType = func_80058448(0);

        if (controllerType == 2) {
            g_Pad.unk1b = 1;
            g_Pad.unk2[0] = 0;
        } else if (controllerType == 6) {
            if (g_Pad.unk1c == 0 || g_Pad.unk1b == 0) {
                g_Pad.unk1d = 0;

                if (func_80058514(0, 4, 1) == 7) {
                    // Retrieve the number of available calibration readings.
                    calibrationCount = func_8005860C(0, -1, 0);

                    if (calibrationCount == 2) {
                        calibrationTotal = 0;

                        // Accumulate the calibration readings.
                        for (calibrationSampleIndex = 0;
                             calibrationSampleIndex < calibrationCount;
                             calibrationSampleIndex++) {
                            calibrationTotal +=
                                func_8005860C(0, calibrationSampleIndex, 4);
                        }

                        if (calibrationTotal < 0x3C) {
                            if (g_Pad.unk1b == 0) {
                                func_80058760(0, &D_8006710C, 2);

                                if (func_800586E0(0, &D_80061BB0) != 0) {
                                    g_Pad.unk1b = 1;
                                }
                            }

                            g_Pad.unk1d = 1;

                            if (func_80058718(0, 1, 0) != 0) {
                                g_Pad.unk1c = 1;
                            }
                        } else {
                            g_Pad.unk2[0] = 0;
                        }
                    } else {
                        g_Pad.unk2[0] = 0;
                    }
                }
            } else {
                g_Pad.unk2[0] = 0;
            }
        }
    }
}

// https://decomp.me/scratch/068hb - 100%
//INCLUDE_ASM("asm/nonmatchings/pad", func_80012AC0);
// PadReset
void func_80012AC0(Pad* arg0) {
    int var_v1;

    *(int*)&arg0->state.stick = 0x7F7F7F7F;
    arg0->state.held = 0;
    arg0->state.pressed = 0;
    arg0->state.released = 0;
    arg0->buttonPressed = 1;
    arg0->dpadPressed = 1;
    arg0->unk4 = 0;
    for (var_v1 = 0; var_v1 < 4; var_v1++) {
        arg0->store[var_v1].held = 0;
        arg0->store[var_v1].pressed = 0;
        arg0->store[var_v1].released = 0;
        *(int*)&arg0->store[var_v1].stick = 0x7F7F7F7F;
    }
}

// https://decomp.me/scratch/mT4cz
//INCLUDE_ASM("asm/nonmatchings/pad", func_80012B1C);

void func_80012B1C(Pad* arg0, Pad* arg1) {
    func_8001B40C((int*)arg1, (int*)arg0, 0x80);
    func_80012AC0(arg0);
}

// https://decomp.me/scratch/Br9rq
//INCLUDE_ASM("asm/nonmatchings/pad", func_80012B58);

void func_80012B58(void) {
    g_Pad.unk2[0] = 1;
    g_Pad.unk1c = 0;
    g_Pad.unk1d = 0;
    g_Pad.unk1b = 0;
}

