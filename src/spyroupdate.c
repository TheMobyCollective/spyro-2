#include "common.h"
#include "spyroupdate.h"
#include "camera.h"
#include "tracers.h"
#include "pad.h"
#include "mobyutil.h"

extern void VecNormalizeToSize(Vector3D *vector, int targetMagnitude);
extern void VecScaleToLength(Vector3D *vector, int currentMagnitude, int targetMagnitude);
extern void VecCopy(Vector3D *destination, Vector3D *source);
extern void VecAdd(Vector3D *destination, Vector3D *source, Vector3D *offset);

extern Tracer *func_800502FC(void *arg0, int arg1, int arg2, int arg3);

void func_8002A164(void);
void func_8002A4C8(void);
void func_8002A78C(void);
void func_8002E304(void);
void func_8002E64C(void);
void func_80030A14(void);
void func_80030C94(void);
void func_800313E4(void);
void func_80031E4C(void);
void func_80031EAC(void);
void func_800327F0(void);
void func_80032E74(void);
void func_8003305C(int frameIndex, Vector3D *outputVector);
void func_800347A4(void);
void func_80034E0C(void);
void func_800350D0(int arg0);
void func_800351D8(int state);
void func_80035D38();

// https://decomp.me/scratch/ZlfJs
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002A07C);
void func_8002A07C(void) {
    VecNull(&g_Spyro.m_WorkingMovementVector);
    func_80031EAC();
    func_80030C94();
    func_8002A164();
    func_8002A4C8();
    func_80035D38();
    func_8002FC20();
    func_8002E304();
    func_8002F08C();
    func_8002F7A8();
    func_80031E4C();
    func_800327F0();
    func_800313E4();
    
    if (g_Spyro.m_0x58 == 6) {
        func_8003305C(0x3F, &g_Spyro.m_Vector_0x284);
        func_8003305C(0x3E, &g_Spyro.m_Vector_0x290);
    }
    if ((D_800698BE != 0) && (g_Spyro.m_Rotation_0x10.pitch == 0)) {
        g_Spyro.m_Rotation_0x10.pitch = 1;
    }
}

// https://decomp.me/scratch/ONlbV
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002A164);
void func_8002A164(void) {
    int i;
    unsigned char *pBigHead;

    for (i = 0; i < D_80067018; i++) {
        func_80033300(i);
    }

    func_8002A78C();
    func_800347A4();
    func_80034E0C();

    for (i = 0; i < D_80067018; i++) {
        func_800350D0(i);
    }

    // Update Spyro's rotation values.
    g_Spyro.m_Rotation_0x0C.roll = g_Spyro.m_Vector_0x64.x >> 4;
    g_Spyro.m_Rotation_0x0C.pitch = g_Spyro.m_Vector_0x64.y >> 4;
    g_Spyro.m_Rotation_0x0C.yaw = g_Spyro.m_Vector_0x64.z >> 4;

    // Generate and combine Spyro's rotation matrices.
    RotVec8ToMatrix(
        &g_Spyro.m_Rotation_0x0C,
        &g_Spyro.m_RotationMatrix_0x30,
        nullptr
    );

    RotVec8ToMatrix(
        &g_Spyro.m_Rotation_0x10,
        &g_Spyro.m_RotationMatrix_0x19C,
        nullptr
    );

    func_80059D6C(
        &g_Spyro.m_RotationMatrix_0x30,
        &g_Spyro.m_RotationMatrix_0x19C,
        &g_Spyro.m_RotationMatrix_0x19C
    );

    // Apply the Big Head cheat.
    pBigHead = (unsigned char *)&D_800698BE;

    if (*pBigHead != 0) {
        func_80059E7C(
            &g_Spyro.m_RotationMatrix_0x19C,
            (char *)(pBigHead + 2)
        );
    }

    if (g_Spyro.m_Position.z < 0x400 ||
        (g_Spyro.m_0x50 == 6 &&
         g_Spyro.m_0x54 == 1 &&
         g_Spyro.m_0x5C >= 0x3C)) {

        func_80032E74();
        return;
    }

    // Handle the Z-position threshold.
    if (g_Spyro.m_Position.z < D_80060234[D_80066F54]) {

        if (g_Spyro.m_0x50 != 6) {
            func_800351D8(6);
        }

        g_Spyro.m_0x54 = 1;

        if (g_Camera.m_CameraMode != 9) {
            g_Camera.m_RequestedCameraMode = 9;
            func_800216D8(9);
            g_Camera.m_CameraSubstate = 2;

            VecCopy(
                &g_Camera.m_MotionPositionOrigin,
                &g_Camera.m_Position
            );
        }

        VecCopy(
            &g_Camera.m_0x184,
            &g_Spyro.m_Position
        );

        func_8001EE18(
            &g_Camera.m_0x170,
            &g_Camera.m_MotionPositionOrigin,
            &g_Spyro.m_Position
        );

        g_Camera.m_0x170.yaw = 0;
        g_Camera.m_0x170.pitch = 0;

        return;
    }

    // Handle the X/Y position boundary.
    if (g_Spyro.m_Position.x < 0x800 ||
        g_Spyro.m_Position.y < 0x800) {

        if (g_Spyro.m_0x50 == 6) {
            g_Spyro.m_Vector_0xA0.x = 0;
            g_Spyro.m_Vector_0xA0.y = 0;

            g_Spyro.m_Vector_0x94.x = 0;
            g_Spyro.m_Vector_0x94.y = 0;
        }
        else {
            VecNull(&g_Spyro.m_Vector_0xA0);
            VecNull(&g_Spyro.m_Vector_0x94);
            func_800351D8(6);
        }

        g_Spyro.m_0x54 = 1;

        if (g_Camera.m_CameraMode != 9) {
            g_Camera.m_RequestedCameraMode = 9;
            func_800216D8(9);
            g_Camera.m_CameraSubstate = 2;
        }

        VecCopy(
            &g_Camera.m_0x184,
            &g_Spyro.m_Position
        );

        func_8001EE18(
            &g_Camera.m_0x170,
            &g_Camera.m_Position,
            &g_Spyro.m_Position
        );
    }
}

// https://decomp.me/scratch/rHWJ3
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002A4C8);
void func_8002A4C8(void) {
    int commandResult;

    // Process the command entries in sequence.
    commandResult = 0;
    if (g_Spyro.m_0xC0 == 0) {
        commandResult = func_8002AAFC(g_Spyro.m_0x114, 1);
    }

    if ((commandResult == 0) &&
        (func_8002AAFC(g_Spyro.m_0x110, 0) == 0)) {
        func_8002AAFC(g_Spyro.m_0x118, 2);

        // Select the state-dependent effect when the vertical trigger is active.
        if ((g_Spyro.m_0xFC != 0) && (g_Spyro.m_Timer >= 0)) {
            if (D_80069894 >= 0) {
                if (g_Spyro.m_0x58 != 8) {
                    func_800351D8(0x37);
                }
            } else if ((g_Spyro.m_0x58 == 0xB) ||
                       (g_Spyro.m_0x50 == 0x39)) {
                if (g_Spyro.m_Position.z >= g_Spyro.m_0xFC) {
                    if (g_Spyro.m_0x50 == 0x28) {
                        if (g_Spyro.m_0x54 != 1) {
                            func_800351D8(0x2C);
                        }
                    } else {
                        func_800351D8(0x2C);
                    }
                }
            } else if (g_Spyro.m_0x58 == 0xC) {
                if ((g_Spyro.m_Position.z >= g_Spyro.m_0xFC) &&
                    (g_Spyro.m_0x54 != 1)) {
                    func_800351D8(0x15);
                }
            } else if ((g_Spyro.m_Vector_0xA0.z <= 0) &&
                       (g_Spyro.m_0x58 != 0xA) &&
                       ((g_Spyro.m_0xFC + 0xB2) >= g_Spyro.m_Position.z)) {
                if ((g_Spyro.m_0x50 == 0x15) ||
                    (g_Spyro.m_0x50 == 0x2E)) {
                    if (D_80064682 != 0) {
                        if (func_8003EE3C(&g_Spyro.m_Position, 0x400, 1, 0) != 0) {
                            func_800351D8(0x2C);
                        } else {
                            func_800351D8(0x2A);
                        }
                    } else {
                        func_800351D8(0x2C);
                    }
                } else {
                    func_800351D8(0x2C);
                }
            }
        }
    }

    // Recalculate the vertical offset using Spyro's position first.
    g_Spyro.m_0x2C = 0;
    if ((func_8003EE84(&g_Spyro.m_Position, 0xC00) != 0) &&
        (func_8002B078(collData.D_8006AB94) == 4)) {
        g_Spyro.m_0x2C = g_Spyro.m_Position.z - collData.D_8006AB78;
    }

    // Fall back to the camera position if the Spyro check left the offset unset.
    if ((g_Spyro.m_0x2C == 0) &&
        (func_8003EE84(&g_Camera.m_Position, 0x1000) != 0) &&
        (func_8002B078(collData.D_8006AB94) == 4)) {
        g_Spyro.m_0x2C = g_Spyro.m_Position.z - collData.D_8006AB78;
    }
}

// https://decomp.me/scratch/3OgO1
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002A78C);
void func_8002A78C(void) {
    Vector3D movementVector;
    Vector3D adjustmentVector;
    int movementProjection;
    int projectionAngleY;
    int projectionAngleZ;
    int thresholdAngleY;
    int thresholdAngleZ;
    int movementMagnitude;
    int adjustedMagnitude;
    int magnitudeWithOffset;

    // Check whether movement adjustment is enabled.
    if (g_Spyro.m_MovementFlags & 1) {
        VecNull(&adjustmentVector);

        // Build a working vector from Spyro's current movement vector.
        VecCopy(&movementVector, &g_Spyro.m_WorkingMovementVector);
        VecShiftRight(&movementVector, 6);
        VecAdd(
            &movementVector,
            &movementVector,
            &g_Spyro.m_Position
        );
        VecSub(
            &movementVector,
            &g_Spyro.m_Vector_0x248,
            &movementVector
        );

        // Calculate the magnitude, optionally including the Z component.
        if (g_Spyro.m_MovementFlags & 4) {
            movementMagnitude = VecMagnitude(&movementVector, 1);
        } else {
            movementMagnitude = VecMagnitude(&movementVector, 0);
            movementVector.z = 0;
        }

        // Apply the directional projection adjustment.
        if (g_Spyro.m_MovementFlags & 2) {
            if (movementMagnitude >= g_Spyro.m_MovementThreshold) {
                VecShiftRight(&movementVector, 6);
                VecNormalizeToSize(&movementVector, 0x1000);

                // Calculate the movement vector's projection onto
                // Spyro's current movement vector (12-bit fixed point).
                movementProjection = (int) (
                    (movementVector.x * g_Spyro.m_WorkingMovementVector.x) +
                    (movementVector.y * g_Spyro.m_WorkingMovementVector.y) +
                    (movementVector.z * g_Spyro.m_WorkingMovementVector.z)
                ) >> 0xC;

                if (movementProjection < 0) {
                    // Calculate the Y angular difference when enabled.
                    if (g_Spyro.m_MovementFlags & 4) {
                        projectionAngleY = (Atan2(
                            VecMagnitude(&movementVector, 0),
                            movementVector.z,
                            1
                        ) - g_Spyro.m_Vector_0x64.y) & 0xFFF;

                        adjustmentVector.y = projectionAngleY;

                        // Convert the 12-bit angle to a signed difference.
                        if (projectionAngleY >= 0x801) {
                            adjustmentVector.y = projectionAngleY - 0x1000;
                        }
                    }

                    // Calculate the Z angular difference.
                    projectionAngleZ = (Atan2(
                        movementVector.x,
                        movementVector.y,
                        1
                    ) - g_Spyro.m_Vector_0x64.z) & 0xFFF;

                    adjustmentVector.z = projectionAngleZ;

                    if (projectionAngleZ >= 0x801) {
                        adjustmentVector.z = projectionAngleZ - 0x1000;
                    }

                    VecShiftRight(&adjustmentVector, 5);

                    // Apply the angular corrections.
                    g_Spyro.m_Vector_0x64.y += adjustmentVector.y;
                    g_Spyro.m_Vector_0x64.z += adjustmentVector.z;

                    // Scale the movement vector and apply the correction.
                    VecScaleToLength(
                        &movementVector,
                        0x1000,
                        -movementProjection
                    );

                    VecAdd(
                        &g_Spyro.m_WorkingMovementVector,
                        &g_Spyro.m_WorkingMovementVector,
                        &movementVector
                    );
                }
            }
        } else if ((g_Spyro.m_MovementThreshold - 0x2000) < movementMagnitude) {
            // Calculate the amount of movement adjustment required.
            magnitudeWithOffset = movementMagnitude + 0x2000;
            adjustedMagnitude = magnitudeWithOffset - g_Spyro.m_MovementThreshold;

            VecScaleToLength(
                &movementVector,
                movementMagnitude,
                adjustedMagnitude
            );

            VecAdd(
                &g_Spyro.m_WorkingMovementVector,
                &g_Spyro.m_WorkingMovementVector,
                &movementVector
            );

            // Calculate the Y angular difference when enabled.
            if (g_Spyro.m_MovementFlags & 4) {
                thresholdAngleY = (Atan2(
                    VecMagnitude(&movementVector, 0),
                    movementVector.z,
                    1
                ) - g_Spyro.m_Vector_0x64.y) & 0xFFF;

                adjustmentVector.y = thresholdAngleY;

                if (thresholdAngleY >= 0x801) {
                    adjustmentVector.y = thresholdAngleY - 0x1000;
                }
            }

            // Calculate the Z angular difference.
            thresholdAngleZ = (Atan2(
                movementVector.x,
                movementVector.y,
                1
            ) - g_Spyro.m_Vector_0x64.z) & 0xFFF;

            adjustmentVector.z = thresholdAngleZ;

            if (thresholdAngleZ >= 0x801) {
                adjustmentVector.z = thresholdAngleZ - 0x1000;
            }

            // Limit the adjustment magnitude to 0x2000.
            if (adjustedMagnitude >= 0x2001) {
                adjustedMagnitude = 0x2000;
            }

            VecScaleToLength(&adjustmentVector, 0x2000, adjustedMagnitude);
            VecShiftRight(&adjustmentVector, 3);

            // Apply the angular corrections.
            g_Spyro.m_Vector_0x64.y += adjustmentVector.y;
            g_Spyro.m_Vector_0x64.z += adjustmentVector.z;
        }
    }
}

// https://decomp.me/scratch/VT80W
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002AAFC);
int func_8002AAFC(int commandIndex, int mode) {
    unsigned char *commandEntry;
    unsigned char *effectObject;
    int *commandData;
    int *statusValuePtr;
    unsigned char commandType;
    int spyroState;
    int effectAngle;

    commandIndex &= 0x3F;

    if (commandIndex == 0x3F) {
        return 0;
    }

    commandEntry = &g_Environment.m_SurfaceData[commandIndex]->m_Type;
    commandType = commandEntry[0];
    commandData = (int *)(commandEntry + 4);

    if (commandType >= 0xB) {
        return 0;
    }

    switch (commandType) {
        case 0:
            if (mode != 1) {
                return 0;
            }

            if (g_Spyro.m_Vector_0xA0.z > 0) {
                return 0;
            }

            if (g_Spyro.m_0x1D4 != 0) {
                return 0;
            }

            if (g_Spyro.m_0x50 == 0x1E) {
                return 1;
            }

            g_Spyro.m_0x25C = 0x5A;

            if (commandData[0] != 0) {
                g_Spyro.m_Timer = -1;
            } else if (g_Spyro.m_Timer >= 0) {
                g_Spyro.m_Timer--;
            }

            func_800351D8(0x1E);
            return 1;

        case 2:
            if (g_Spyro.m_0x58 != 6) {
                return 0;
            }

            if (D_80069894 < 0) {
                return 0;
            }

            func_800351D8(0x3D);
            return 1;

        case 4:
            if (mode != 1) {
                return 0;
            }

            spyroState = g_Spyro.m_0x58;

            if (spyroState == 0x10) {
                return 0;
            }

            if (spyroState == 7 || spyroState == 8) {
                return 0;
            }

            if (spyroState == 0) {
                return 0;
            }

            if (g_Spyro.m_0x50 == 0xD) {
                return 0;
            }

            func_800351D8(9);
            return 1;

        case 5:
            if (mode == 2) {
                if (g_Spyro.m_0x50 != 0xD) {
                    func_800351D8(0xD);
                }

                VecNormalizeToSize(&g_Spyro.m_Vector_0xE0, 0x800);

                VecCopy(
                    &g_Spyro.m_Vector_0x94,
                    &g_Spyro.m_Vector_0xE0
                );

                VecCopy(
                    &g_Spyro.m_Vector_0x88,
                    &g_Spyro.m_Vector_0xE0
                );

                effectObject = D_800670B4(0x2CC, 0);

                if (effectObject != nullptr) {
                    VecCopy(
                        (Vector3D *)(effectObject + 0xC),
                        &g_Spyro.m_Position
                    );

                    effectAngle = Atan2(
                        g_Spyro.m_Vector_0xE0.x,
                        g_Spyro.m_Vector_0xE0.y,
                        0
                    );

                    effectObject[0x46] = (unsigned char)effectAngle;
                }

                return 1;
            } else if (mode == 0) {
                if (g_Spyro.m_0x50 != 0xD) {
                    func_800351D8(0xD);
                }

                VecNormalizeToSize(&g_Spyro.m_Vector_0x11C, 0x800);

                VecCopy(
                    &g_Spyro.m_Vector_0x94,
                    &g_Spyro.m_Vector_0x11C
                );

                VecCopy(
                    &g_Spyro.m_Vector_0x88,
                    &g_Spyro.m_Vector_0x11C
                );

                effectObject = D_800670B4(0x2CC, 0);

                if (effectObject != nullptr) {
                    VecCopy(
                        (Vector3D *)(effectObject + 0xC),
                        &g_Spyro.m_Position
                    );

                    effectAngle = Atan2(
                        g_Spyro.m_Vector_0x11C.x,
                        g_Spyro.m_Vector_0x11C.y,
                        0
                    );

                    effectObject[0x46] = (unsigned char)effectAngle;
                }

                return 1;
            }

            return 0;

        case 6:
            func_80019928(commandData[0]);
            return 0;

        case 7:
            if (mode != 1) {
                return 0;
            }

            if (g_Spyro.m_Vector_0xA0.z > 0) {
                return 0;
            }

            if (g_Spyro.m_0x1D4 != 0) {
                return 0;
            }

            if (g_Spyro.m_0x58 == 8) {
                return 0;
            }

            g_Spyro.m_0x25C = 0x5A;

            if (g_Spyro.m_Timer < 0 || --g_Spyro.m_Timer < 0) {
                if (*(int *)((unsigned char *)D_80068C94 + 0x124) != 0) {
                    func_800351D8(0x3A);
                } else {
                    func_800351D8(0x1F);
                }
            } else {
                func_800351D8(8);
            }

            return 1;

        case 1:
            if ((g_Spyro.m_0x20C & 0x40000) != 0) {
                return 0;
            }

            if (mode != 1) {
                return 0;
            }

            if (g_Spyro.m_0x1D4 != 0) {
                return 0;
            }

            spyroState = g_Spyro.m_0x58;

            if (spyroState == 8) {
                return 0;
            }

            if (spyroState == 2 || spyroState == 7) {
                if (g_Spyro.m_Vector_0xA0.z > 0) {
                    return 0;
                }
            }

            statusValuePtr = &D_80069894;

            if (*statusValuePtr >= 0) {
                if (g_Spyro.m_0x58 == 8) {
                    return 1;
                }

                func_800351D8(0x3A);
                return 1;
            }

            g_Spyro.m_0x25C = 0x5A;

            if (g_Spyro.m_Timer >= 0) {
                g_Spyro.m_Timer--;

                if (g_Spyro.m_Timer >= 0) {
                    func_800351D8(0x1C);
                    return 1;
                }
            }

            if (*(int *)((unsigned char *)D_80068C94 + 0x124) != 0) {
                func_800351D8(0x3A);
                return 1;
            }

            func_800351D8(0x1F);

            if (*statusValuePtr < 0) {
                return 1;
            }

            g_Spyro.m_0x54 = 1;
            return 1;

        case 9:
            if (g_Spyro.m_0x50 != 0x3D) {
                return 0;
            }

            g_Spyro.m_0x54 = 1;
            return 0;

        case 10:
            if (mode != 1) {
                return 0;
            }

            spyroState = g_Spyro.m_0x58;

            if (spyroState == 0x11) {
                return 0;
            }

            if (spyroState == 7 || spyroState == 8) {
                return 0;
            }

            func_800351D8(0x31);
            return 1;

        default:
            return 0;
    }
}

// https://decomp.me/scratch/FvjTR
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002AFDC);
int func_8002AFDC(SHORTMATRIX *rotationMatrix, Vector3D *point1, Vector3D *point2) {
    int result;

    // Transform the first point using the supplied rotation matrix.
    VecRotateByMatrix(rotationMatrix, point1, point1);
    VecAdd(point1, point1, &g_Spyro.m_Position);

    // Transform the second point using the currently loaded GTE matrix.
    VecRotateByMatrix(nullptr, point2, point2);
    VecAdd(point2, point2, &g_Spyro.m_Position);

    if (func_8003CE94(point1, point2) != 0) {
        result = func_8002B078(collData.D_8006AB94);
    } else {
        result = -1;
    }

    return result;
}

// https://decomp.me/scratch/FRUhP
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002B078);

int func_8002B078(int surfaceFlags) {
    int idx = surfaceFlags & 0x3F;

    // Flags are 0x3F when not touching a special surface
    if (idx == 0x3F) return -1;

    return g_Environment.m_SurfaceData[idx]->m_Type;
}


// https://decomp.me/scratch/ksfn1
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002B0B8);
int func_8002B0B8(void) {
    int flags;
    int timer;
    int event;

    if (g_Spyro.m_0x25C != 0) {
        return 0;
    }

    if (g_Spyro.m_0x1D4 != 0) {
        return 0;
    }

    flags = g_Spyro.m_Flags_0x24;

    if ((flags & 0x1F9) != 0) {
        timer = g_Spyro.m_Timer;
        g_Spyro.m_0x25C = 0x5A;

        if (timer >= 0) {
            g_Spyro.m_Timer = timer - 1;
        }

        if (flags & 0x1) {
            if (g_Spyro.m_0x58 == 0xB ||
                g_Spyro.m_0x58 == 0xC) {
                event = 0x39;
            } else {
                event = 0xF;
            }
        } else if (flags & 0x10) {
            event = 0x1A;
        } else if (flags & 0x20) {
            event = 0x8;
        } else if (flags & 0x80) {
            event = 0x1D;
        } else if (flags & 0x100) {
            event = 0x17;
        } else if (flags & 0x8) {
            if (g_Spyro.m_Timer < 0) {
                if (*(int *)((char *)D_80068C94 + 0x124) != 0) {
                    event = 0x3A;
                } else {
                    event = 0x1F;
                }
            } else {
                event = 0x1C;
            }
        } else if (flags & 0x40) {
            if (g_Spyro.m_Timer >= 0 ||
                *(int *)((char *)D_80068C94 + 0x128) == 0) {
                event = 0x38;
            } else {
                event = 0x3B;
            }
        } else {
            return 1;
        }

        func_800351D8(event);

        return 1;
    }

    return 0;
}

// https://decomp.me/scratch/zWIn9
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002B228);
int func_8002B228(void) {
    int spyroState;
    int angleDifference;
    Vector3D relativeVector;

    spyroState = g_Spyro.m_0x58;

    if (spyroState == 9) {
        if ((g_Spyro.m_Flags_0x24 & 0x4000) == 0) {
            return 0;
        }

        func_800351D8(0xD);
        return 1;
    }

    switch (g_Spyro.m_Flags_0x24 & 0x6) {
        case 2:
            if (g_Spyro.m_CollisionObject == nullptr) {
                return 0;
            }

            if (spyroState == 0xC) {
                return 0;
            }

            VecSub(
                &relativeVector,
                &g_Spyro.m_CollisionObject->m_Vector_0x0C,
                &g_Spyro.m_Position
            );

            SUB_ANGLE(
                angleDifference,
                Atan2(relativeVector.x, relativeVector.y, 1),
                g_Spyro.m_Vector_0x64.z
            );

            if (ABS(angleDifference) > 0x1FF) {
                return 0;
            }

            func_800351D8(0xD);
            return 1;

        case 4:
            if (spyroState == 0xC) {
                return 0;
            }

            func_800351D8(0xD);
            return 1;

        case 6:
            return func_8002B0B8();

        default:
            return 0;
    }
}

// https://decomp.me/scratch/N666V
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002B36C);

// https://decomp.me/scratch/Ozwac
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002B4E4);
void func_8002B4E4(Vector3D *outputVector, int useCameraRotation) {
    int inputComponents[2];
    int relativeAngle;

    if (g_Pad.unk4 != 0) {
        inputComponents[0] = D_80066F38[0xE] - 0x7F;
        inputComponents[1] = 0x7F - D_80066F38[0xF];
    } else {
        if ((*(unsigned int *)D_80066F38 & 0x1000) != 0) {
            inputComponents[1] = 0x7F;
        } else if ((*(unsigned int *)D_80066F38 & 0x4000) != 0) {
            inputComponents[1] = -0x7F;
        } else {
            inputComponents[1] = 0;
        }

        if ((*(unsigned int *)D_80066F38 & 0x2000) != 0) {
            inputComponents[0] = 0x7F;
        } else if ((*(unsigned int *)D_80066F38 & 0x8000) != 0) {
            inputComponents[0] = -0x7F;
        } else {
            inputComponents[0] = 0;
        }
    }

    if (useCameraRotation != 0) {
        relativeAngle = (
            g_Spyro.m_Vector_0x64.z - g_Camera.m_Rotation.z
        ) & 0xFFF;

        outputVector->x = (
            (-inputComponents[0] * Cos(relativeAngle)) -
            (inputComponents[1] * Sin(relativeAngle))
        ) >> 12;

        outputVector->y = (
            (inputComponents[1] * Cos(relativeAngle)) -
            (inputComponents[0] * Sin(relativeAngle))
        ) >> 12;
    } else {
        outputVector->x = inputComponents[0];
        outputVector->y = inputComponents[1];
    }
}

// https://decomp.me/scratch/9waFL
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002B694);
void func_8002B694(Vector3D *outputVector, Vector3D *controlVector, int forceControlY) {
    int adjustedComponents[2];
    int centeringAdjustment;

    if (g_Pad.unk4 != 0) {
        adjustedComponents[0] = D_80066F38[0xE] - 0x7F;
        adjustedComponents[1] = 0x7F - D_80066F38[0xF];

        adjustedComponents[0] -= controlVector->z;

        if (adjustedComponents[0] < -0x10) {
            adjustedComponents[0] = -0x10;
        }

        if (adjustedComponents[0] > 0x10) {
            adjustedComponents[0] = 0x10;
        }

        controlVector->z += adjustedComponents[0];

        if (controlVector->z < -0x7F) {
            controlVector->z = -0x7F;
        }

        if (controlVector->z >= 0x80) {
            controlVector->z = 0x7F;
        }

        adjustedComponents[0] = controlVector->z;

        adjustedComponents[1] -= controlVector->y;

        if (adjustedComponents[1] < -0x10) {
            adjustedComponents[1] = -0x10;
        }

        if (adjustedComponents[1] > 0x10) {
            adjustedComponents[1] = 0x10;
        }

        controlVector->y += adjustedComponents[1];

        if (controlVector->y < -0x7F) {
            controlVector->y = -0x7F;
        }

        if (controlVector->y >= 0x80) {
            controlVector->y = 0x7F;
        }

        adjustedComponents[1] = controlVector->y;
    } else {
        if ((*(unsigned int *)D_80066F38 & 0x1000) != 0) {
            controlVector->y += 0x10;

            if (controlVector->y >= 0x80) {
                controlVector->y = 0x7F;
            }
        } else if ((*(unsigned int *)D_80066F38 & 0x4000) != 0) {
            controlVector->y -= 0x10;

            if (controlVector->y < -0x7F) {
                controlVector->y = -0x7F;
            }
        } else {
            centeringAdjustment = -controlVector->y;

            if (centeringAdjustment >= 0x21) {
                centeringAdjustment = 0x20;
            }

            if (centeringAdjustment < -0x20) {
                centeringAdjustment = -0x20;
            }

            controlVector->y += centeringAdjustment;
        }

        adjustedComponents[1] = controlVector->y;

        if ((*(unsigned int *)D_80066F38 & 0x2000) != 0) {
            controlVector->z += 0x10;

            if (controlVector->z >= 0x80) {
                controlVector->z = 0x7F;
            }
        } else if ((*(unsigned int *)D_80066F38 & 0x8000) != 0) {
            controlVector->z -= 0x10;

            if (controlVector->z < -0x7F) {
                controlVector->z = -0x7F;
            }
        } else {
            centeringAdjustment = -controlVector->z;

            if (centeringAdjustment >= 0x21) {
                centeringAdjustment = 0x20;
            }

            if (centeringAdjustment < -0x20) {
                centeringAdjustment = -0x20;
            }

            controlVector->z += centeringAdjustment;
        }

        adjustedComponents[0] = controlVector->z;
    }

    outputVector->x = -adjustedComponents[0];

    if (adjustedComponents[1] != 0 || forceControlY != 0) {
        outputVector->y = adjustedComponents[1];
    } else {
        outputVector->y = g_Spyro.m_Vector_0x64.y >> 3;

        if (outputVector->y >= 0x80) {
            outputVector->y = 0x7F;
        }

        if (outputVector->y < -0x7F) {
            outputVector->y = -0x7F;
        }
    }
}

// https://decomp.me/scratch/r0Tpr
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002B9A0);

// https://decomp.me/scratch/jRQZK
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002BB24);
int func_8002BB24(int maxValue, int acceleration) {
    int angleDifference;

    // Calculate the shortest angular difference.
    angleDifference = (g_Spyro.m_CameraRelativeMovementAngle - g_Spyro.m_Vector_0x64.z) & 0xFFF;

    if (angleDifference >= 0x801) {
        angleDifference -= 0x1000;
    }

    if (angleDifference > 0) {
        // Accelerate turning in the positive direction.
        if (g_Spyro.m_0xB0 < 0) {
            g_Spyro.m_0xB0 = 0;
        }

        g_Spyro.m_0xB0 += acceleration;

        if (g_Spyro.m_0xB0 > maxValue) {
            g_Spyro.m_0xB0 = maxValue;
        }

        // Prevent overshooting the target angle.
        if (g_Spyro.m_0xB0 > angleDifference) {
            g_Spyro.m_0xB0 = angleDifference;
        }
    }
    else if (angleDifference < 0) {
        // Accelerate turning in the negative direction.
        if (g_Spyro.m_0xB0 > 0) {
            g_Spyro.m_0xB0 = 0;
        }

        g_Spyro.m_0xB0 -= acceleration;

        if (g_Spyro.m_0xB0 < -maxValue) {
            g_Spyro.m_0xB0 = -maxValue;
        }

        // Prevent overshooting the target angle.
        if (g_Spyro.m_0xB0 < angleDifference) {
            g_Spyro.m_0xB0 = angleDifference;
        }
    }
    else {
        g_Spyro.m_0xB0 = 0;
        return 0;
    }

    func_8002B9A0(g_Spyro.m_0xB0);

    return angleDifference;
}

// https://decomp.me/scratch/vFmXh
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002BC68);
int func_8002BC68(void) {
    Vector3D analogueInput;
    int inputMagnitude;
    int angleMagnitude;
    int angleDifference;
    int result;

    result = 0;

    if (g_Pad.unk4 != 0) {
        if ((g_Spyro.m_0x20C & 0x40) == 0) {

            // Ignore centred analogue input.
            if ((*(unsigned int *)(D_80066F38 + 0xC) & 0xFFFF0000) != 0x7F7F0000) {
                analogueInput.x = D_80066F38[0xE] - 0x7F;
                analogueInput.y = D_80066F38[0xF] - 0x7F;
                analogueInput.z = 0;

                inputMagnitude = VecMagnitude(&analogueInput, 0);

                if (inputMagnitude < 0x60) {
                    // Calculate the shortest angular difference.
                    angleDifference =
                        (g_Spyro.m_CameraRelativeMovementAngle - g_Spyro.m_Vector_0x64.z) & 0xFFF;

                    if (angleDifference >= 0x801) {
                        angleDifference -= 0x1000;
                    }

                    // Flag significant angular differences.
                    angleMagnitude = ABS(angleDifference);

                    if (angleMagnitude >= 0x101) {
                        result = 1;
                    }

                    // Apply magnitude-scaled angular correction.
                    g_Spyro.m_CameraRelativeMovementAngle =
                        (g_Spyro.m_Vector_0x64.z +
                         ((inputMagnitude * angleDifference) >> 9)) & 0xFFF;
                }
            }
        }
    }

    return result;
}

// https://decomp.me/scratch/ARvzX
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002BD70);
void func_8002BD70(int increaseAmount, int decreaseAmount) {
    if (g_Spyro.m_MovementSpeed > g_Spyro.m_SmoothedMovementSpeed) {
        g_Spyro.m_SmoothedMovementSpeed += increaseAmount;

        if (g_Spyro.m_MovementSpeed < g_Spyro.m_SmoothedMovementSpeed) {
            g_Spyro.m_SmoothedMovementSpeed = g_Spyro.m_MovementSpeed;
        }
    }
    else {
        g_Spyro.m_SmoothedMovementSpeed -= decreaseAmount;

        if (g_Spyro.m_SmoothedMovementSpeed < g_Spyro.m_MovementSpeed) {
            g_Spyro.m_SmoothedMovementSpeed = g_Spyro.m_MovementSpeed;
        }
    }
}

// https://decomp.me/scratch/h7Esy
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002BDBC);
void func_8002BDBC(void) {
    g_Spyro.m_Vector_0x88.x = g_Spyro.m_SmoothedMovementSpeed;
    g_Spyro.m_Vector_0x88.y = 0;
    g_Spyro.m_Vector_0x88.z = 0;

    VecRotateByMatrix(
        &g_Spyro.m_RotationMatrix_0x30,
        &g_Spyro.m_Vector_0x88,
        &g_Spyro.m_Vector_0x88
    );
}

// https://decomp.me/scratch/pCZKb
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002BE04);
void func_8002BE04(void) {
    Vector3D rotatedPoint;
    Vector3D unrotatedPoint;

    if (g_Spyro.m_0x58 == 1 || g_Spyro.m_0x58 == 0x10) {        
        rotatedPoint.y = 0;
        rotatedPoint.x = 0;
        rotatedPoint.z = -g_Spyro.m_0x270 + 0x20;
        
        unrotatedPoint.y = 0;
        unrotatedPoint.x = g_Spyro.m_0x270 + 0x60;
        unrotatedPoint.z = rotatedPoint.z;
    } else if (g_Spyro.m_0x58 == 0xA) {        
        rotatedPoint.y = 0;
        rotatedPoint.x = 0;
        rotatedPoint.z = 0;

        unrotatedPoint.x = g_Spyro.m_0x270 + 0x60;
        unrotatedPoint.y = 0;
        unrotatedPoint.z = 0;
    } else if (g_Spyro.m_0x58 == 0xD) {        
        rotatedPoint.y = 0;
        rotatedPoint.x = 0;
        rotatedPoint.z = -g_Spyro.m_0x270;

        unrotatedPoint.y = 0;
        unrotatedPoint.x = g_Spyro.m_0x270 + 0xA0;
        unrotatedPoint.z = -g_Spyro.m_0x270 - 0x40;
    } else {       
        rotatedPoint.y = 0;
        rotatedPoint.x = 0;
        rotatedPoint.z = -g_Spyro.m_0x270;

        unrotatedPoint.y = 0;
        unrotatedPoint.x = g_Spyro.m_0x270 + 0x60;
        unrotatedPoint.z = -g_Spyro.m_0x270 - 0x40;
    }

    VecRotateByMatrix(
        &g_Spyro.m_RotationMatrix_0x30,
        &rotatedPoint,
        &rotatedPoint
    );

    VecAdd(
        &rotatedPoint,
        &rotatedPoint,
        &g_Spyro.m_Position
    );

    VecRotateByMatrix(
        nullptr,
        &unrotatedPoint,
        &unrotatedPoint
    );

    VecAdd(
        &unrotatedPoint,
        &unrotatedPoint,
        &g_Spyro.m_Position
    );

    if (func_8003CE94(&rotatedPoint, &unrotatedPoint) != 0) {
        if ((signed char)Atan2(
                collData.D_8006AB88.z,
                VecMagnitude(&collData.D_8006AB88, 0),
                0
            ) >= 0x17) {
            g_Spyro.m_MovementThresholdFlag = 1;

            VecCopy(
                &g_Spyro.m_Vector_0xE0,
                &collData.D_8006AB88
            );

            g_Spyro.m_0x118 = collData.D_8006AB94;
        }
    }
}

// https://decomp.me/scratch/jXiWC
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002BFBC);
void func_8002BFBC(void) {
    Vector3D vectorDifference;

    // Check the magnitude of the source vector, ignoring Z.
    if (VecMagnitude(&g_Spyro.m_Vector_0x94, 0) >= 0x181) {

        // Calculate the difference between the vectors at 0xA0 and 0x94.
        VecSub(&vectorDifference, &g_Spyro.m_Vector_0xA0, &g_Spyro.m_Vector_0x94);

        // Check the magnitude of the resulting difference, ignoring Z.
        if (VecMagnitude(&vectorDifference, 0) >= 0xC1) {
            vectorDifference.z = 0;

            VecCopy(&g_Spyro.m_Vector_0xE0, &vectorDifference);

            g_Spyro.m_MovementThresholdFlag = 1;
        }
    }
}

// https://decomp.me/scratch/H9ldj
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002C038);
void func_8002C038(void) {
    int dotProduct;

    VecCopy(
        &g_Spyro.m_Vector_0x94,
        &g_Spyro.m_Vector_0x88
    );

    if (g_Spyro.m_MovementThresholdFlag != 0) {
        g_Spyro.m_Vector_0xE0.z = 0;

        VecNormalizeToSize(
            &g_Spyro.m_Vector_0xE0,
            0x1000
        );

        dotProduct =
            ((-g_Spyro.m_Vector_0x94.x * g_Spyro.m_Vector_0xE0.x) -
             (g_Spyro.m_Vector_0x94.y * g_Spyro.m_Vector_0xE0.y)) >> 12;

        if (dotProduct > 0) {
            VecScaleToLength(
                &g_Spyro.m_Vector_0xE0,
                0x1000,
                dotProduct
            );

            VecAdd(
                &g_Spyro.m_Vector_0x94,
                &g_Spyro.m_Vector_0x94,
                &g_Spyro.m_Vector_0xE0
            );
        }
    }
}

// https://decomp.me/scratch/HTGkv
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002C0F4);

// https://decomp.me/scratch/9PjBt
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002CC88);
void func_8002CC88(void) {
    int collisionAngle;
    int *stateCounter;
    int collisionCheckResult;
    int effectQueryResult;
    Vector3D *firstAngleVector;
    Vector3D *secondAngleVector;

    struct {
        int firstCollisionOffset[4];   // 0x00–0x0F
        int secondCollisionOffset[4];  // 0x10–0x1F
        int effectQueryPosition[4];    // 0x20–0x2F
    } collisionScratch;

    stateCounter = &g_Spyro.m_0xC0;
    firstAngleVector = (Vector3D *)(stateCounter + 5);

    *stateCounter += 1;
    VecNull(firstAngleVector);

    g_Spyro.m_Vector_0xD4.z = 0x1000;
    g_Spyro.m_0xEC = 0;
    g_Spyro.m_0x104 = 0;
    g_Spyro.m_0x29C = -1;

    if (g_Spyro.m_0x105 == 0) {
        collisionScratch.firstCollisionOffset[0] = 0;
        collisionScratch.secondCollisionOffset[0] = 0;
        collisionScratch.firstCollisionOffset[1] = 0;
        collisionScratch.secondCollisionOffset[1] = 0;

        collisionScratch.firstCollisionOffset[2] =
            -g_Spyro.m_0x270 + 0x60;

        collisionScratch.secondCollisionOffset[2] =
            -g_Spyro.m_0x270 - 0x60;

        VecRotateByMatrix(
            &g_Spyro.m_RotationMatrix_0x30,
            (Vector3D *)collisionScratch.firstCollisionOffset,
            (Vector3D *)collisionScratch.firstCollisionOffset
        );

        VecAdd(
            (Vector3D *)collisionScratch.firstCollisionOffset,
            (Vector3D *)collisionScratch.firstCollisionOffset,
            &g_Spyro.m_Position
        );

        VecRotateByMatrix(
            nullptr,
            (Vector3D *)collisionScratch.secondCollisionOffset,
            (Vector3D *)collisionScratch.secondCollisionOffset
        );

        VecAdd(
            (Vector3D *)collisionScratch.secondCollisionOffset,
            (Vector3D *)collisionScratch.secondCollisionOffset,
            &g_Spyro.m_Position
        );

        collisionCheckResult = func_8003CE38(
            (Vector3D *)collisionScratch.firstCollisionOffset,
            (Vector3D *)collisionScratch.secondCollisionOffset,
            4,
            0,
            0
        );

        if (collisionCheckResult != 0) {
            VecCopy(
                firstAngleVector,
                &collData.D_8006AB88
            );

            collisionAngle = VecMagnitude(&collData.D_8006AB88, 0);

            collisionAngle = (signed char)Atan2(
                collData.D_8006AB88.z,
                collisionAngle,
                0
            );

            g_Spyro.m_0xEC = collisionAngle;

            if (g_Spyro.m_0xEC < 0) {
                g_Spyro.m_0xEC = 0x400;
            }

            if (collData.D_8006AB9C < 0) {
                g_Spyro.m_0x144 = collData.D_8006ABA0;
            } else {
                g_Spyro.m_0x144 = 0;
            }

            if (g_Spyro.m_0xEC < 0x21) {
                g_Spyro.m_0xC0 = 0;
                g_Spyro.m_0x1BD = g_Spyro.m_0xEC < 0x17;
                g_Spyro.m_0x114 = collData.D_8006AB94;
                g_Spyro.m_0x29C = collData.D_8006AB9C;

                if (collData.D_8006AB9C >= 0) {
                    func_8001C214(
                        collData.D_8006AB9C,
                        &g_Spyro.m_Vector_0x2A0
                    );
                }

                collisionScratch.firstCollisionOffset[0] =
                    g_Spyro.m_0x270 - 0x60;

                collisionScratch.firstCollisionOffset[1] = 0;

                collisionScratch.firstCollisionOffset[2] =
                    -g_Spyro.m_0x270 + 0x60;

                collisionScratch.secondCollisionOffset[0] =
                    g_Spyro.m_0x270 + 0x60;

                collisionScratch.secondCollisionOffset[1] = 0;

                collisionScratch.secondCollisionOffset[2] =
                    -g_Spyro.m_0x270 - 0x60;

                VecRotateByMatrix(
                    &g_Spyro.m_RotationMatrix_0x30,
                    (Vector3D *)collisionScratch.firstCollisionOffset,
                    (Vector3D *)collisionScratch.firstCollisionOffset
                );

                VecAdd(
                    (Vector3D *)collisionScratch.firstCollisionOffset,
                    (Vector3D *)collisionScratch.firstCollisionOffset,
                    &g_Spyro.m_Position
                );

                VecRotateByMatrix(
                    0,
                    (Vector3D *)collisionScratch.secondCollisionOffset,
                    (Vector3D *)collisionScratch.secondCollisionOffset
                );

                VecAdd(
                    (Vector3D *)collisionScratch.secondCollisionOffset,
                    (Vector3D *)collisionScratch.secondCollisionOffset,
                    &g_Spyro.m_Position
                );

                if (func_8003CE94(
                        (Vector3D *)collisionScratch.firstCollisionOffset,
                        (Vector3D *)collisionScratch.secondCollisionOffset
                    ) == 0) {

                    g_Spyro.m_0x104 = 1;
                }
            }

        } else {
            g_Spyro.m_0x144 = 0;
        }

        if (g_Spyro.m_0x50 != 0xC &&
            g_Spyro.m_0x50 != 2 &&
            g_Spyro.m_0xC0 != 0 &&
            g_Spyro.m_UpdateCounter == 0) {

            collisionScratch.firstCollisionOffset[0] = 0;
            collisionScratch.firstCollisionOffset[1] = 0;
            collisionScratch.secondCollisionOffset[0] = 0;
            collisionScratch.secondCollisionOffset[1] = 0;

            collisionScratch.firstCollisionOffset[2] =
                -g_Spyro.m_0x270 + 0x60;

            collisionScratch.secondCollisionOffset[2] =
                -g_Spyro.m_0x270 - 0x60;

            VecAdd(
                (Vector3D *)collisionScratch.firstCollisionOffset,
                (Vector3D *)collisionScratch.firstCollisionOffset,
                &g_Spyro.m_Position
            );

            VecAdd(
                (Vector3D *)collisionScratch.secondCollisionOffset,
                (Vector3D *)collisionScratch.secondCollisionOffset,
                &g_Spyro.m_Position
            );

            collisionCheckResult = func_8003CE38(
                (Vector3D *)collisionScratch.firstCollisionOffset,
                (Vector3D *)collisionScratch.secondCollisionOffset,
                4,
                0,
                0
            );

            if (collisionCheckResult != 0) {
                secondAngleVector = &g_Spyro.m_Vector_0xD4;

                VecCopy(
                    secondAngleVector,
                    &collData.D_8006AB88
                );

                collisionAngle = VecMagnitude(secondAngleVector, 0);

                collisionAngle = (signed char)Atan2(
                    g_Spyro.m_Vector_0xD4.z,
                    collisionAngle,
                    0
                );

                g_Spyro.m_0xEC = collisionAngle;

                if (g_Spyro.m_0xEC < 0) {
                    g_Spyro.m_0xEC = 0x400;
                }

                if (g_Spyro.m_0xEC < 0x21) {
                    g_Spyro.m_0xC0 = 0;
                    g_Spyro.m_0x1BD = g_Spyro.m_0xEC < 0x17;
                    g_Spyro.m_0x114 = collData.D_8006AB94;
                    g_Spyro.m_0x29C = collData.D_8006AB9C;

                    if (collData.D_8006AB9C >= 0) {
                        func_8001C214(
                            collData.D_8006AB9C,
                            &g_Spyro.m_Vector_0x2A0
                        );
                    }
                }
            }
        }
    }

    VecCopy(
        (Vector3D *)collisionScratch.effectQueryPosition,
        &g_Spyro.m_Position
    );

    collisionScratch.effectQueryPosition[2] += 0x264;

    effectQueryResult = func_8003EE84(
        collisionScratch.effectQueryPosition,
        0x4C8
    );

    collisionScratch.effectQueryPosition[2] = effectQueryResult;

    if (effectQueryResult != 0 && collData.D_8006ABA4 != 0) {
        g_Spyro.m_0x108 = 1;
        g_Spyro.m_0xFC = effectQueryResult;

    } else {
        if (g_Spyro.m_0x108 == 0) {
            g_Spyro.m_0xFC = 0;
        }

        g_Spyro.m_0x108 = 0;
    }
}

// https://decomp.me/scratch/0TcrL
// INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002D0F8);
void func_8002D0F8(void) {
    int angleResult;
    int componentMagnitude;
    int *angleVector;
    unsigned char *angleModeFlag;

    struct {
        int firstOffsetMatrix[4];       // 0x00–0x0F
        int secondOffsetMatrix[4];      // 0x10–0x1F
        Vector3D offsetVector;          // 0x20–0x2B
        char pad_0x2C[4];               // 0x2C–0x2F
        char angles[3];                 // 0x30–0x32
        char pad_0x33[5];               // 0x33–0x37
        Vector3D directionVector;       // 0x38–0x43
        char pad_0x44[0x10];            // 0x44–0x53
    } collisionScratch;

    angleModeFlag = &g_Spyro.m_MovementThresholdFlag;

    if (*angleModeFlag != 0) {
        collisionScratch.angles[0] = 0;

        angleVector = (int *)(angleModeFlag - 0x26);

        angleResult = VecMagnitude(angleVector, 0);

        collisionScratch.angles[1] = -Atan2(
            angleResult,
            g_Spyro.m_Vector_0xE0.z,
            0
        );

        collisionScratch.angles[2] = Atan2(
            -angleVector[0],
            -g_Spyro.m_Vector_0xE0.y,
            0
        );

    } else {
        collisionScratch.angles[0] = g_Spyro.m_Vector_0x64.x >> 4;
        collisionScratch.angles[1] = g_Spyro.m_Vector_0x64.y >> 4;
        collisionScratch.angles[2] = g_Spyro.m_Vector_0x64.z >> 4;
    }

    RotVec8ToMatrix(
        collisionScratch.angles,
        &collisionScratch.directionVector,
        nullptr
    );

    collisionScratch.offsetVector.x = g_Spyro.m_0x270;
    collisionScratch.offsetVector.y = 0;
    collisionScratch.offsetVector.z = 0;

    VecCopy(
        (Vector3D *)collisionScratch.secondOffsetMatrix,
        &collisionScratch.offsetVector
    );

    collisionScratch.secondOffsetMatrix[0] += 0xA0;

    VecCopy(
        (Vector3D *)collisionScratch.firstOffsetMatrix,
        &collisionScratch.offsetVector
    );

    collisionScratch.firstOffsetMatrix[0] -= 0x80;

    VecRotateByMatrix(
        &collisionScratch.directionVector,
        (Vector3D *)collisionScratch.firstOffsetMatrix,
        (Vector3D *)collisionScratch.firstOffsetMatrix
    );

    VecAdd(
        (Vector3D *)collisionScratch.firstOffsetMatrix,
        &g_Spyro.m_Position,
        (Vector3D *)collisionScratch.firstOffsetMatrix
    );

    VecRotateByMatrix(
        nullptr,
        (Vector3D *)collisionScratch.secondOffsetMatrix,
        (Vector3D *)collisionScratch.secondOffsetMatrix
    );

    VecAdd(
        (Vector3D *)collisionScratch.secondOffsetMatrix,
        &g_Spyro.m_Position,
        (Vector3D *)collisionScratch.secondOffsetMatrix
    );

    VecRotateByMatrix(
        0,
        &collisionScratch.offsetVector,
        &collisionScratch.offsetVector
    );

    VecAdd(
        &collisionScratch.offsetVector,
        &g_Spyro.m_Position,
        &collisionScratch.offsetVector
    );

    if (func_8003CE94(
            (Vector3D *)collisionScratch.firstOffsetMatrix,
            (Vector3D *)collisionScratch.secondOffsetMatrix
        ) != 0) {

        VecSub(
            &collisionScratch.offsetVector,
            &collData.D_8006AB70,
            &collisionScratch.offsetVector
        );

        componentMagnitude = collisionScratch.offsetVector.x;
        if (componentMagnitude < 0) {
            componentMagnitude = -componentMagnitude;
        }

        if (componentMagnitude < 8) {
            collisionScratch.offsetVector.x = 0;
        }

        componentMagnitude = collisionScratch.offsetVector.y;
        if (componentMagnitude < 0) {
            componentMagnitude = -componentMagnitude;
        }

        if (componentMagnitude < 8) {
            collisionScratch.offsetVector.y = 0;
        }

        componentMagnitude = collisionScratch.offsetVector.z;
        if (componentMagnitude < 0) {
            componentMagnitude = -componentMagnitude;
        }

        if (componentMagnitude < 8) {
            collisionScratch.offsetVector.z = 0;
        }

        VecAdd(
            &g_Spyro.m_Position,
            &g_Spyro.m_Position,
            &collisionScratch.offsetVector
        );
    }
}

// https://decomp.me/scratch/JzGQb
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002D328);

// https://decomp.me/scratch/CViIK
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002D7F8);
void func_8002D7F8(void) {
    int componentMagnitude;
    int *collisionData;

    struct {
        Vector3D offsetVector;          // 0x00–0x0B
        char pad_0x0C[4];               // 0x0C–0x0F
        int positiveOffsetMatrix[4];    // 0x10–0x1F
        int negativeOffsetMatrix[4];    // 0x20–0x2F
    } collisionScratch;

    collisionScratch.offsetVector.x = 0;
    collisionScratch.offsetVector.y = 0;
    collisionScratch.offsetVector.z = -g_Spyro.m_0x270;

    VecCopy(
        (Vector3D *)collisionScratch.negativeOffsetMatrix,
        &collisionScratch.offsetVector
    );

    collisionScratch.negativeOffsetMatrix[2] -= 0x80;

    VecCopy(
        (Vector3D *)collisionScratch.positiveOffsetMatrix,
        &collisionScratch.offsetVector
    );

    collisionScratch.positiveOffsetMatrix[2] += 0x80;

    VecRotateByMatrix(
        &g_Spyro.m_RotationMatrix_0x30,
        collisionScratch.negativeOffsetMatrix,
        collisionScratch.negativeOffsetMatrix
    );

    VecAdd(
        (Vector3D *)collisionScratch.negativeOffsetMatrix,
        &g_Spyro.m_Position,
        (Vector3D *)collisionScratch.negativeOffsetMatrix
    );

    VecRotateByMatrix(
        nullptr,
        (Vector3D *)collisionScratch.positiveOffsetMatrix,
        (Vector3D *)collisionScratch.positiveOffsetMatrix
    );

    VecAdd(
        (Vector3D *)collisionScratch.positiveOffsetMatrix,
        &g_Spyro.m_Position,
        (Vector3D *)collisionScratch.positiveOffsetMatrix
    );

    VecRotateByMatrix(
        nullptr,
        &collisionScratch.offsetVector,
        &collisionScratch.offsetVector
    );

    VecAdd(
        &collisionScratch.offsetVector,
        &g_Spyro.m_Position,
        &collisionScratch.offsetVector
    );

    if (func_8003CE94(
            (Vector3D *)collisionScratch.positiveOffsetMatrix,
            (Vector3D *)collisionScratch.negativeOffsetMatrix
        ) != 0 &&
        (collisionData = &collData.D_8006AB88.z,
         *collisionData > 0)) {

        VecSub(
            &collisionScratch.offsetVector,
            collisionData - 8,
            &collisionScratch.offsetVector
        );

        componentMagnitude = collisionScratch.offsetVector.x;
        if (componentMagnitude < 0) {
            componentMagnitude = -componentMagnitude;
        }

        if (componentMagnitude < 8) {
            collisionScratch.offsetVector.x = 0;
        }

        componentMagnitude = collisionScratch.offsetVector.y;
        if (componentMagnitude < 0) {
            componentMagnitude = -componentMagnitude;
        }

        if (componentMagnitude < 8) {
            collisionScratch.offsetVector.y = 0;
        }

        componentMagnitude = collisionScratch.offsetVector.z;
        if (componentMagnitude < 0) {
            componentMagnitude = -componentMagnitude;
        }

        if (componentMagnitude < 8) {
            collisionScratch.offsetVector.z = 0;
        }

        VecAdd(
            &g_Spyro.m_Position,
            &g_Spyro.m_Position,
            &collisionScratch.offsetVector
        );

        g_Spyro.m_0xC0 = 0;
        g_Spyro.m_0x114 = collData.D_8006AB94;
        return;
    }

    g_Spyro.m_0xC0++;
}

// https://decomp.me/scratch/9LtW3
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002D9C4);
int func_8002D9C4(void) {
    int vectorIndex;

    struct {
        Vector3D transformedVectors[3];    // 0x00–0x23
        char pad_0x24[4];                  // 0x24–0x27
        Vector3D accumulatedVector;        // 0x28–0x33
    } vectorScratch;

    if (g_Spyro.m_0x29C >= 0) {
        VecNull(&vectorScratch.accumulatedVector);

        func_8001C214(
            g_Spyro.m_0x29C,
            vectorScratch.transformedVectors
        );

        vectorIndex = 0;

        do {
            VecSub(
                &vectorScratch.transformedVectors[vectorIndex],
                &vectorScratch.transformedVectors[vectorIndex],
                &g_Spyro.m_Vector_0x2A0[vectorIndex]
            );

            VecAdd(
                &vectorScratch.accumulatedVector,
                &vectorScratch.accumulatedVector,
                &vectorScratch.transformedVectors[vectorIndex]
            );

            vectorIndex++;
        } while (vectorIndex < 3);

        vectorScratch.accumulatedVector.x /= 3;
        vectorScratch.accumulatedVector.y /= 3;
        vectorScratch.accumulatedVector.z /= 3;

        VecShiftLeft(&vectorScratch.accumulatedVector, 6);

        VecAdd(
            &g_Spyro.m_WorkingMovementVector,
            &g_Spyro.m_WorkingMovementVector,
            &vectorScratch.accumulatedVector
        );

        if (VecMagnitude(&vectorScratch.accumulatedVector, 1) >= 0x21) {
            return 1;
        }
    }

    return 0;
}

// https://decomp.me/scratch/INMRv
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002DB08);
void func_8002DB08(int targetMagnitude) {
    VecCopy(&g_Spyro.m_Vector_0xF0,  &g_Spyro.m_Vector_0xD4);
    VecNormalizeToSize(&g_Spyro.m_Vector_0xF0, targetMagnitude);
    
    g_Spyro.m_Vector_0xF0.x = -g_Spyro.m_Vector_0xF0.x;
    g_Spyro.m_Vector_0xF0.y = -g_Spyro.m_Vector_0xF0.y;
    g_Spyro.m_Vector_0xF0.z = -g_Spyro.m_Vector_0xF0.z;
}

// https://decomp.me/scratch/WwOiV
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002DB8C);
void func_8002DB8C(Vector3D *inputVector) {
    int cosineX;
    int sineX;
    int cosineY;
    int sineY;
    int angularVelocityX;

    struct {
        Vector3D workingVector;     // 0x00–0x0B
        char pad_0x0C[4];           // 0x0C–0x0F
        Vector3D angleAdjustment;   // 0x10–0x1B
        char pad_0x1C[4];           // 0x1C–0x1F
    } rotationScratch;

    if (g_Spyro.m_0xEC >= 0x17 && g_Spyro.m_0x58 != 0x11) {
        inputVector = nullptr;
    }

    if (inputVector != nullptr) {
        sineX = Cos(g_Spyro.m_Vector_0x64.z);
        cosineX = Sin(g_Spyro.m_Vector_0x64.z);

        rotationScratch.workingVector.x =
            ((inputVector->x * sineX) + (inputVector->y * cosineX)) >> 12;

        sineY = Cos(g_Spyro.m_Vector_0x64.z);
        cosineY = Sin(g_Spyro.m_Vector_0x64.z);

        rotationScratch.workingVector.y =
            ((inputVector->y * sineY) - (inputVector->x * cosineY)) >> 12;

        rotationScratch.workingVector.z = inputVector->z;

        rotationScratch.angleAdjustment.x = -Atan2(
            SquareRoot0(
                (rotationScratch.workingVector.x * rotationScratch.workingVector.x) +
                (rotationScratch.workingVector.z * rotationScratch.workingVector.z)
            ),
            rotationScratch.workingVector.y,
            1
        );

        rotationScratch.angleAdjustment.y = -Atan2(
            rotationScratch.workingVector.z,
            rotationScratch.workingVector.x,
            1
        );
    } else {
        rotationScratch.angleAdjustment.x = 0;
        rotationScratch.angleAdjustment.y = 0;
    }

    SUB_ANGLE(
        rotationScratch.angleAdjustment.x,
        rotationScratch.angleAdjustment.x,
        g_Spyro.m_Vector_0x64.x
    );

    SUB_ANGLE(
        rotationScratch.angleAdjustment.y,
        rotationScratch.angleAdjustment.y,
        g_Spyro.m_Vector_0x64.y
    );

    angularVelocityX = g_Spyro.m_SmoothedMovementVector.x;

    angularVelocityX +=
        ((rotationScratch.angleAdjustment.x << 2) >> 4) -
        ((angularVelocityX << 4) >> 6);

    g_Spyro.m_SmoothedMovementVector.x = angularVelocityX;

    g_Spyro.m_SmoothedMovementVector.y +=
        ((rotationScratch.angleAdjustment.y << 2) >> 4) -
        ((g_Spyro.m_SmoothedMovementVector.y << 4) >> 6);

    rotationScratch.angleAdjustment.x = angularVelocityX >> 2;
    rotationScratch.angleAdjustment.y = g_Spyro.m_SmoothedMovementVector.y >> 2;

    ADD_ANGLE(
        g_Spyro.m_Vector_0x64.x,
        g_Spyro.m_Vector_0x64.x,
        rotationScratch.angleAdjustment.x
    );

    ADD_ANGLE(
        g_Spyro.m_Vector_0x64.y,
        g_Spyro.m_Vector_0x64.y,
        rotationScratch.angleAdjustment.y
    );

    if (inputVector != nullptr &&
        (unsigned char)(g_Spyro.m_Rotation_0x0C.roll - 0x20) >= 0xC1 &&
        (unsigned char)(g_Spyro.m_Rotation_0x0C.pitch - 0x20) >= 0xC1) {

        rotationScratch.workingVector.y =
            ((-Sin(rotationScratch.angleAdjustment.x)) *
             (g_Spyro.m_0x270 + 0x10)) >> 12;

        rotationScratch.workingVector.x =
            ((-Sin(rotationScratch.angleAdjustment.y)) *
             (g_Spyro.m_0x270 + 0x10)) >> 12;

        rotationScratch.workingVector.z =
            ((0x2000
              - Cos(rotationScratch.angleAdjustment.x)
              - Cos(rotationScratch.angleAdjustment.y)) *
             (g_Spyro.m_0x270 + 0x10)) >> 12;

        VecRotateByMatrix(
            &g_Spyro.m_RotationMatrix_0x30,
            &rotationScratch.workingVector,
            &rotationScratch.workingVector
        );

        VecAdd(
            &g_Spyro.m_Position,
            &g_Spyro.m_Position,
            &rotationScratch.workingVector
        );
    }
}

// https://decomp.me/scratch/eqtoS
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002DED0);
void func_8002DED0(Vector3D *inputVector) {
    int angularVelocityX;

    Vector3D angleAdjustment;

    angleAdjustment.x = 0;

    angleAdjustment.z = VecMagnitude(inputVector, 0);

    angleAdjustment.y =
        Atan2(angleAdjustment.z, inputVector->z, 1) + 0x8E;

    SUB_ANGLE(
        angleAdjustment.x,
        angleAdjustment.x,
        g_Spyro.m_Vector_0x64.x
    );

    SUB_ANGLE(
        angleAdjustment.y,
        angleAdjustment.y,
        g_Spyro.m_Vector_0x64.y
    );

    angularVelocityX = g_Spyro.m_SmoothedMovementVector.x;

    angularVelocityX +=
        ((angleAdjustment.x << 2) >> 4) -
        ((angularVelocityX << 4) >> 6);

    g_Spyro.m_SmoothedMovementVector.x = angularVelocityX;

    g_Spyro.m_SmoothedMovementVector.y +=
        ((angleAdjustment.y << 2) >> 4) -
        ((g_Spyro.m_SmoothedMovementVector.y << 4) >> 6);

    angleAdjustment.x = angularVelocityX >> 2;
    angleAdjustment.y = g_Spyro.m_SmoothedMovementVector.y >> 2;

    ADD_ANGLE(
        g_Spyro.m_Vector_0x64.x,
        g_Spyro.m_Vector_0x64.x,
        angleAdjustment.x
    );

    ADD_ANGLE(
        g_Spyro.m_Vector_0x64.y,
        g_Spyro.m_Vector_0x64.y,
        angleAdjustment.y
    );
}

// https://decomp.me/scratch/uShQs
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002E00C);
void func_8002E00C(Vector3D *inputVector) {
    int angle;
    int angularVelocityX;
    int angleValue;

    Vector3D angleAdjustment;
    Vector3D translation;

    struct {
        int transformMatrix[4];     // 0x00–0x0F
        char packedAngles[3];       // 0x10–0x12
        char pad_0x13[5];           // 0x13–0x17
        Vector3D localVector;       // 0x18–0x23
        char pad_0x24[0x14];        // 0x24–0x37
    } rotationScratch;

    angleAdjustment.x = 0;

    if (g_Spyro.m_MovementThresholdFlag != 0) {
        angle = VecMagnitude(inputVector, 0);

        angleAdjustment.y = Atan2(inputVector->z, angle, 1);
        angleAdjustment.z = Atan2(-inputVector->x, -inputVector->y, 1);
    } else {
        angleAdjustment.y = g_Spyro.m_Vector_0x64.y + 0x400;
        angleAdjustment.z = g_Spyro.m_Vector_0x64.z;
    }

    SUB_ANGLE(
        angleAdjustment.x,
        angleAdjustment.x,
        g_Spyro.m_Vector_0x64.x
    );

    angleValue = g_Spyro.m_Vector_0x64.y + 0x400;

    SUB_ANGLE(
        angleAdjustment.y,
        angleAdjustment.y,
        angleValue
    );

    SUB_ANGLE(
        angleAdjustment.z,
        angleAdjustment.z,
        g_Spyro.m_Vector_0x64.z
    );

    angleValue = angleAdjustment.x;
    angularVelocityX = g_Spyro.m_SmoothedMovementVector.x;

    angularVelocityX +=
        ((angleValue << 2) >> 4) -
        ((angularVelocityX << 4) >> 6);

    g_Spyro.m_SmoothedMovementVector.x = angularVelocityX;

    angle = angleAdjustment.y;

    g_Spyro.m_SmoothedMovementVector.y +=
        ((angle << 2) >> 4) -
        ((g_Spyro.m_SmoothedMovementVector.y << 4) >> 6);

    g_Spyro.m_SmoothedMovementVector.z +=
        ((angleAdjustment.z << 2) >> 4) -
        ((g_Spyro.m_SmoothedMovementVector.z << 4) >> 6);

    angleAdjustment.x = angularVelocityX >> 2;
    angleAdjustment.y = g_Spyro.m_SmoothedMovementVector.y >> 2;
    angleAdjustment.z = g_Spyro.m_SmoothedMovementVector.z >> 2;

    ADD_ANGLE(
        g_Spyro.m_Vector_0x64.x,
        g_Spyro.m_Vector_0x64.x,
        angleAdjustment.x
    );

    ADD_ANGLE(
        g_Spyro.m_Vector_0x64.y,
        g_Spyro.m_Vector_0x64.y,
        angleAdjustment.y
    );

    ADD_ANGLE(
        g_Spyro.m_Vector_0x64.z,
        g_Spyro.m_Vector_0x64.z,
        angleAdjustment.z
    );

    translation.x = 0x164;
    translation.z = 0;
    translation.y = 0;

    VecCopy((Vector3D *)rotationScratch.transformMatrix, &translation);

    VecRotateByMatrix(
        &g_Spyro.m_RotationMatrix_0x30,
        &translation,
        &translation
    );

    rotationScratch.packedAngles[0] = g_Spyro.m_Vector_0x64.x >> 4;
    rotationScratch.packedAngles[1] = g_Spyro.m_Vector_0x64.y >> 4;
    rotationScratch.packedAngles[2] = g_Spyro.m_Vector_0x64.z >> 4;

    RotVec8ToMatrix(
        rotationScratch.packedAngles,
        &rotationScratch.localVector,
        0
    );

    VecRotateByMatrix(
        &rotationScratch.localVector,
        rotationScratch.transformMatrix,
        rotationScratch.transformMatrix
    );

    VecSub(
        rotationScratch.transformMatrix,
        rotationScratch.transformMatrix,
        &translation
    );

    VecSub(
        &g_Spyro.m_Position,
        &g_Spyro.m_Position,
        rotationScratch.transformMatrix
    );
}

// https://decomp.me/scratch/oS4EW
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002E2BC);
void func_8002E2BC(void) {
    VecNull(&g_Spyro.m_Vector_0xA0);
    VecNull(&g_Spyro.m_Vector_0x88);
    VecNull(&g_Spyro.m_Vector_0x94);

    g_Spyro.m_SmoothedMovementSpeed = 0;
}

// https://decomp.me/scratch/O1eJr
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002E304);
void func_8002E304(void) {
    int stackPadding[2];
    int i;

    i = 0;

    if (D_80067018 > 0) {
        do {
            if (g_Spyro.m_0x1F0 != 0 ||
                g_Spyro.m_0x50 != g_Spyro.m_0x1EC) {
                func_8002E64C();
            } else {
                func_8002E440();
            }

            if (g_Spyro.m_AnimationFrame == g_Spyro.m_AnimationTransitionIndex) {
                if (g_Spyro.m_AnimationTransitionState == 0) {
                    func_8002EB00();
                } else if (g_Spyro.m_AnimationTransitionState == 6) {
                    func_80030A14();
                } else {
                    func_8002EBC8();
                }
            } else {
                func_8002EBC8();
            }

            i++;
        } while (i < D_80067018);
    }
}

// https://decomp.me/scratch/oeHZZ
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002E3F8);

void func_8002E3F8(int arg0) {
    if (g_Spyro.m_0x1C >= 16) {
        g_Spyro.m_0x1F8 = D_80062868[g_Spyro.m_0x1C];
        g_Spyro.m_0x1C = g_Spyro.m_0x1F8 >> 4;
    }
    g_Spyro.m_0x1F4 = arg0;
}

// https://decomp.me/scratch/vYysm
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002E440);

// https://decomp.me/scratch/U3nAH
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002E568);

// https://decomp.me/scratch/vpz2D
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002E64C);
void func_8002E64C(void) {
    unsigned char action;
    int previousState;
    int currentState;

    // Handle the special transition states.
    if (g_Spyro.m_0x1F0 != 0) {
        switch (g_Spyro.m_0x1F0) {
            case 4:
                previousState = g_Spyro.m_0x1EC;
                currentState = g_Spyro.m_0x50;

                action = D_8006042C[previousState][currentState];

                if (action == 4 || action == 5 ||
                    currentState == previousState) {
                    func_8002E568();
                    return;
                }

                break;

            case 5:
                if (D_80062868[g_Spyro.m_0x1C] >= 0x60) {
                    g_Spyro.m_0x14 = g_Spyro.m_0x15;
                    g_Spyro.m_animationFrame_0x16 = g_Spyro.m_0x17;
                }

                g_Spyro.m_0x1C = 0x71;
                g_Spyro.m_0x17 = D_80060335[g_Spyro.m_0x14 * 4];
                g_Spyro.m_0x1F0 = 4;

                return;

            default:
                break;
        }
    }

    // Handle the default transition.
    if (g_Spyro.m_0x1EC == g_Spyro.m_0x50) {
        return;
    }

    // Look up the action for the previous-to-current state transition.
    action = D_8006042C[g_Spyro.m_0x1EC][g_Spyro.m_0x50];

    switch (action) {
        case 1: {
            int currentState;

            if (D_80062868[g_Spyro.m_0x1C] >= 0x60) {
                g_Spyro.m_0x14 = g_Spyro.m_0x15;
                g_Spyro.m_animationFrame_0x16 = g_Spyro.m_0x17;
            }

            currentState = g_Spyro.m_0x50;

            g_Spyro.m_0x17 = 0;
            g_Spyro.m_0x1C = 0x71;

            g_Spyro.m_0x1F0 = 0;
            g_Spyro.m_0x15 = currentState;
            g_Spyro.m_0x1EC = currentState;

            break;
        }

        case 2: {
            int currentState;

            currentState = g_Spyro.m_0x50;

            g_Spyro.m_animationFrame_0x16 = 0;
            g_Spyro.m_0x14 = currentState;
            g_Spyro.m_0x15 = currentState;

            if (currentState == 0x1A) {
                g_Spyro.m_0x17 = 0;
                g_Spyro.m_0x1C = 0;
            } else {
                g_Spyro.m_0x17 = 1;

                g_Spyro.m_0x1C =
                    (*(int *)(D_80066F24[(unsigned char)currentState] + 0x14) >> 14) & 0xF0;
            }

            g_Spyro.m_0x1F0 = 0;
            g_Spyro.m_0x1EC = g_Spyro.m_0x50;

            break;
        }

        case 3:
            if (D_80062868[g_Spyro.m_0x1C] >= 0x60) {
                g_Spyro.m_animationFrame_0x16 = g_Spyro.m_0x17;
                g_Spyro.m_0x17++;

                if (g_Spyro.m_0x17 >=
                    D_80060335[g_Spyro.m_0x14 * 4]) {
                    g_Spyro.m_0x17 = D_80060334[g_Spyro.m_0x14 * 4];
                }
            }

            g_Spyro.m_0x1C = 0x31;
            g_Spyro.m_0x1F0 = 0;
            g_Spyro.m_0x15 = g_Spyro.m_0x50;
            g_Spyro.m_0x1EC = g_Spyro.m_0x50;

            break;

        case 4:
            g_Spyro.m_0x1F0 = 4;
            func_8002E568();
            break;

        case 5:
            if (D_80062868[g_Spyro.m_0x1C] >= 0x60) {
                g_Spyro.m_0x14 = g_Spyro.m_0x15;
                g_Spyro.m_animationFrame_0x16 = g_Spyro.m_0x17;
            }

            g_Spyro.m_0x1C = 0x71;

            if (g_Spyro.m_0x1EC == 6 &&
                g_Spyro.m_0x60 < 0x18) {
                g_Spyro.m_0x17 = 1;
                g_Spyro.m_0x1F0 = 0;
                g_Spyro.m_0x15 = g_Spyro.m_0x50;
                g_Spyro.m_0x1EC = g_Spyro.m_0x50;
            } else {
                g_Spyro.m_0x17 = D_80060335[g_Spyro.m_0x14 * 4];
                g_Spyro.m_0x1F0 = 4;
            }

            break;

        case 6:
        case 7:
        case 8:
        case 9:
            break;

        case 10:
            if (D_80062868[g_Spyro.m_0x1C] >= 0x60) {
                g_Spyro.m_0x14 = g_Spyro.m_0x15;
                g_Spyro.m_animationFrame_0x16 = g_Spyro.m_0x17;
            }

            g_Spyro.m_0x15 = g_Spyro.m_0x50;
            g_Spyro.m_0x17 = D_80060334[(g_Spyro.m_0x50 & 0xFF) * 4];
            g_Spyro.m_0x1C = 0x71;
            g_Spyro.m_0x1EC = g_Spyro.m_0x50;
            g_Spyro.m_0x1F0 = 0;

            break;

        default:
            break;
    }
}

// https://decomp.me/scratch/wYROl
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002EB00);

// https://decomp.me/scratch/rSQuO
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002EBC8);

// https://decomp.me/scratch/5Gqzq
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002F08C);

// https://decomp.me/scratch/99rQu
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002F7A8);

// https://decomp.me/scratch/GNcf0
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8002FC20);

// https://decomp.me/scratch/ibqi2
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800308D4);
void func_800308D4(void) {
    int angle;

    angle = (g_Spyro.m_Vector_0x184.x - g_Spyro.m_0x178) & 0xFFF;

    if (angle >= 0x801) {
        angle -= 0x1000;
    }

    g_Spyro.m_0x190 +=
        ((angle << 7) - (g_Spyro.m_0x190 << 4)) >> 6;

    g_Spyro.m_0x178 += g_Spyro.m_0x190 >> 6;


    angle = (g_Spyro.m_Vector_0x184.y - g_Spyro.m_0x17C) & 0xFFF;

    if (angle >= 0x801) {
        angle -= 0x1000;
    }

    g_Spyro.m_0x194 +=
        ((angle << 7) - (g_Spyro.m_0x194 << 4)) >> 6;

    g_Spyro.m_0x17C += g_Spyro.m_0x194 >> 6;


    angle = (g_Spyro.m_Vector_0x184.z - g_Spyro.m_0x180) & 0xFFF;

    if (angle >= 0x801) {
        angle -= 0x1000;
    }

    g_Spyro.m_0x198 +=
        ((angle << 7) - (g_Spyro.m_0x198 << 4)) >> 6;

    g_Spyro.m_0x180 += g_Spyro.m_0x198 >> 6;


    g_Spyro.m_Rotation_0x10.roll = g_Spyro.m_0x178 >> 4;
    g_Spyro.m_Rotation_0x10.pitch = g_Spyro.m_0x17C >> 4;
    g_Spyro.m_Rotation_0x10.yaw = g_Spyro.m_0x180 >> 4;
}

// https://decomp.me/scratch/pP1O7
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80030A14);
void func_80030A14(void) {
    g_Spyro.m_0x18 = g_Spyro.m_0x14;
    g_Spyro.m_0x19 = g_Spyro.m_0x15;
    g_Spyro.m_0x1A = g_Spyro.m_animationFrame_0x16;
    g_Spyro.m_0x1B = g_Spyro.m_0x17;
    g_Spyro.m_0x1D = g_Spyro.m_0x1C;
}

// https://decomp.me/scratch/2pBX2
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80030A6C);
void func_80030A6C(void) {
    Vector3D savedPosition;
    Vector3D savedMovementVector;
    int timer;

    if (g_Spyro.m_0x264 >= 0) {
        if (func_80050B20(
                g_Spyro.m_0x268,
                g_Spyro.m_0x264
            ) != 0) {
            func_80050A40(g_Spyro.m_0x264);
        }
    }

    if (g_Spyro.m_0x26C >= 0) {
        if (func_80050B20(
                g_SoundTablePtr[6],
                g_Spyro.m_0x26C
            ) != 0) {
            func_80050A40(g_Spyro.m_0x26C);
        }
    }

    VecCopy(&savedPosition, &g_Spyro.m_Position);

    VecCopy(
        &savedMovementVector,
        &g_Spyro.m_Vector_0x64
    );

    timer = g_Spyro.m_Timer;

    func_8001B3C8(&g_Spyro, 0, 0x2C4);

    g_Spyro.m_0x264 = -1;
    g_Spyro.m_0x26C = -1;

    g_Spyro.m_0x110 = 0xFF;
    g_Spyro.m_0x114 = 0xFF;
    g_Spyro.m_0x118 = 0xFF;

    g_Spyro.m_0x29C = -1;

    VecCopy(&g_Spyro.m_Position, &savedPosition);

    VecCopy(
        &g_Spyro.m_Vector_0x12C,
        &g_Spyro.m_Position
    );

    VecCopy(
        &g_Spyro.m_Vector_0x64,
        &savedMovementVector
    );

    RotVec8ToMatrix(
        &g_Spyro.m_Rotation_0x0C,
        &g_Spyro.m_RotationMatrix_0x30,
        0
    );

    RotVec8ToMatrix(
        &g_Spyro.m_Rotation_0x10,
        &g_Spyro.m_RotationMatrix_0x19C,
        0
    );

    func_80059D6C(
        &g_Spyro.m_RotationMatrix_0x30,
        &g_Spyro.m_RotationMatrix_0x19C,
        &g_Spyro.m_RotationMatrix_0x19C
    );

    g_Spyro.m_Timer = timer;

    if (D_80069894 >= 0) {
        func_800351D8(0x21);

        g_Spyro.m_SmoothedMovementSpeed = 0x800;
        g_Spyro.m_0x100 = D_800601B4[D_80066F54];

        func_8002BDBC();

        VecCopy(
            &g_Spyro.m_Vector_0x94,
            &g_Spyro.m_Vector_0x88
        );

        VecCopy(
            &g_Spyro.m_Vector_0xA0,
            &g_Spyro.m_Vector_0x88
        );
    } else {
        func_800351D8(0);
    }

    g_Spyro.m_0x1C = 0x10;
    g_Spyro.m_0x1D = 0x10;

    g_Spyro.m_AnimationTransitionState = 6;
}

// https://decomp.me/scratch/UyO4f
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80030C94);
void func_80030C94(void) {
    Vector3D movementAdjustment;
    Vector3D movementDelta;
    Vector3D targetDirection;
    char pad[2]; // Required to preserve the matching stack-frame layout.

    int headingDifference;
    int headingTableIndex;
    int distance;
    int flagEntryIndex;
    int currentSpyroState;

    int sourceFlagWord;
    int currentFlagWord;
    int loopCount;

    int flagEntryCount;
    int *flagEntry;

    int *destination;
    int *end;
    int sourceOffsetBytes;

    unsigned char *inputFieldAddress;
    Vector3D *inputVector;

    // Process the flagged updates when the update mask is active.
    if ((g_Spyro.m_0x20C & 0x10000000) != 0) {

        if ((g_Spyro.m_0x20C & 0x2) != 0) {
            func_80012B1C(&g_Pad, &D_80068238);

            g_Spyro.m_0x240 = 1;
            g_Spyro.m_0x1C1 = 0;
        }

        if ((g_Spyro.m_0x20C & 0x4000) != 0) {
            func_80012B1C(&g_Pad, &D_80068238);
        }

        if ((g_Spyro.m_0x20C & 0x8) != 0) {
            VecCopy(
                &movementAdjustment,
                &g_Spyro.m_Vector_0x21C
            );

            VecShiftLeft(&movementAdjustment, 6);

            VecAdd(
                &g_Spyro.m_WorkingMovementVector,
                &g_Spyro.m_WorkingMovementVector,
                &movementAdjustment
            );

            g_Spyro.m_Vector_0x64.z =
                (g_Spyro.m_Vector_0x64.z + (signed char)g_Spyro.m_0x22A) & 0xFFF;
        }

        if ((g_Spyro.m_0x20C & 0x10) != 0) {
            if (g_Spyro.m_0x50 != 0x14) {
                func_800351D8(0x14);
            }
        }

        if ((g_Spyro.m_0x20C & 0x20) != 0) {
            if (g_Spyro.m_0x58 != 0xE &&
                g_Spyro.m_0x58 != 0x6 &&
                g_Spyro.m_0x58 != 0x9) {
                func_800351D8(0x12);
            }
        }

        if ((g_Spyro.m_0x20C & 0x40) != 0) {
            func_80012B1C(&g_Pad, &D_80068238);

            if ((g_Spyro.m_0x210 & 0x40) == 0) {
                VecSub(
                    &movementDelta,
                    &g_Spyro.m_Position,
                    &g_Spyro.m_Vector_0x22C
                );

                if (VecMagnitude(&movementDelta, 0) < 0x100 &&
                    g_Spyro.m_MovementVectorMagnitude < 0x640) {
                    g_Spyro.m_0x214 = 1;
                }
            }

            inputFieldAddress = (unsigned char *)&g_Spyro.m_0x218;
            inputVector = *(Vector3D **)inputFieldAddress;

            if (inputVector != nullptr) {
                inputVector++;
                inputFieldAddress += 0x14;

                func_800315BC(
                    (Vector3D *)inputFieldAddress,
                    inputVector
                );
            } else {
                inputFieldAddress += 0x14;

                func_800315BC(
                    (Vector3D *)inputFieldAddress,
                    inputVector
                );
            }

            g_Spyro.m_0x240 = 1;
            g_Spyro.m_0x1C1 = 0;
        }

        if ((g_Spyro.m_0x20C & 0x80) != 0) {
            if (g_Spyro.m_0x58 != 0x8 &&
                g_Spyro.m_0x50 != g_Spyro.m_0x23C) {
                func_800351D8(g_Spyro.m_0x23C);
            }
        }

        if ((g_Spyro.m_0x20C & 0x100) != 0) {
            func_80012B1C(&g_Pad, &D_80068238);

            func_80031960(&g_Spyro.m_Vector_0x22C);

            g_Spyro.m_0x240 = 1;
            g_Spyro.m_0x1C1 = 0;
        }

        if ((g_Spyro.m_0x20C & 0x400) != 0) {
            VecCopy(
                &g_Spyro.m_Vector_0x94,
                &g_Spyro.m_Vector_0x21C
            );

            VecShiftLeft(&g_Spyro.m_Vector_0x94, 6);

            VecCopy(
                &g_Spyro.m_Vector_0x88,
                &g_Spyro.m_Vector_0x94
            );
        }

        // Adjust the heading using the secondary input vector.
        if ((g_Spyro.m_0x20C & 0x800) != 0) {
            VecSub(
                &targetDirection,
                (Vector3D *)g_Spyro.m_0x218 + 1,
                &g_Spyro.m_Position
            );

            headingDifference = Atan2(
                targetDirection.x,
                targetDirection.y,
                1
            );

            headingDifference =
                (headingDifference - g_Spyro.m_Vector_0x64.z) & 0xFFF;

            headingTableIndex = headingDifference >> 4;

            targetDirection.x = (D_80061C58[headingTableIndex] * 13) >> 5;
            targetDirection.y = (D_80061BD8[headingTableIndex] * 13) >> 5;
            targetDirection.z = 0x200;

            VecAdd(
                &targetDirection,
                &targetDirection,
                (Vector3D *)g_Spyro.m_0x218 + 1
            );

            if (headingDifference >= 0x801) {
                headingDifference -= 0x1000;
            }

            headingDifference >>= 3;

            if (headingDifference >= 0x21) {
                headingDifference = 0x20;
            }

            if (headingDifference < -0x20) {
                headingDifference = -0x20;
            }

            g_Spyro.m_0x240 = 1;
            g_Spyro.m_0x1C1 = 0;

            g_Spyro.m_Vector_0x64.z += headingDifference;

            VecSub(
                &targetDirection,
                &targetDirection,
                &g_Spyro.m_Position
            );

            distance = VecMagnitude(&targetDirection, 1);

            if (distance >= 0x81) {
                if (distance >= 0x1001) {
                    VecScaleToLength(&targetDirection, distance, 0x1000);
                }

                VecAdd(
                    &g_Spyro.m_WorkingMovementVector,
                    &g_Spyro.m_WorkingMovementVector,
                    &targetDirection
                );
            }
        }

        if ((g_Spyro.m_0x20C & 0x2000) != 0) {
            g_Spyro.m_0x260 = 1;
        }

        if ((g_Spyro.m_0x20C & 0x8000) != 0) {
            func_80012B1C(&g_Pad, &D_80068238);

            g_Spyro.m_0x240 = 1;
            g_Spyro.m_0x1C1 = 0;

            if (g_Spyro.m_0x50 != g_Spyro.m_0x23C) {
                func_800351D8(g_Spyro.m_0x23C);
            }

            VecCopy(
                &g_Spyro.m_Position,
                &g_Spyro.m_Vector_0x22C
            );

            g_Spyro.m_Vector_0x64.x = g_Spyro.m_0x228 << 4;
            g_Spyro.m_Vector_0x64.y = g_Spyro.m_0x229 << 4;
            g_Spyro.m_Vector_0x64.z = g_Spyro.m_0x22A << 4;
        }

        if ((g_Spyro.m_0x20C & 0x10000) != 0) {
            g_Spyro.m_0x105 = 1;
        }

        if ((g_Spyro.m_0x20C & 0x20000) != 0) {
            if (g_Spyro.m_0x58 != 0) {
                func_800351D8(0);
            }

            flagEntryIndex = 0;

            flagEntry = (int *)&g_Pad.state.held;
            flagEntryCount = D_80067018;

            *flagEntry |= 0x10;

            // Set the 0x10 flag in each 16-byte entry.
            if (flagEntryCount > 0) {
                do {
                    flagEntry += 4;
                    *flagEntry |= 0x10;
                    flagEntryIndex++;
                } while (flagEntryIndex < flagEntryCount);
            }

            func_80012B1C(&g_Pad, &D_80068238);

            sourceFlagWord = D_8006826C;
            currentFlagWord = g_Pad.state.pressed;
            loopCount = D_80067018;

            g_Pad.state.pressed = currentFlagWord | (sourceFlagWord & 0x20);

            // Copy the 0x20 flag from each source entry to its corresponding destination entry.
            if (loopCount > 0) {
                destination = (int *)&g_Pad.store[0].pressed;
                sourceOffsetBytes = 0;
                end = (int *)((unsigned char *)destination + (loopCount << 4));

                do {
                    *destination |=
                        *(int *)((unsigned char *)&D_8006827C + sourceOffsetBytes) & 0x20;

                    destination += 4;
                    sourceOffsetBytes += 0x10;

                } while ((int)destination < (int)end);
            }

            g_Spyro.m_0x1C1 = 1;
            g_Spyro.m_0x240 = 1;
        }

    } else {
        currentSpyroState = g_Spyro.m_0x50;

        g_Spyro.m_0x20C = 0;
        g_Spyro.m_0x214 = 0;
        g_Spyro.m_0x240 = 0;

        switch (currentSpyroState) {
            case 0:
            case 7:
            case 14:
            case 19:
            case 37:
            case 38:
            case 39:
            case 41:
            case 44:
            case 47:
            case 53:
            case 54:
                if (g_Spyro.m_0x1C2 != 0) {
                    if ((*(int *)&g_Pad.state.held & 0x10) == 0) {
                        g_Spyro.m_0x1C2 = 0;
                        g_Spyro.m_0x1C1 = 1;
                    }
                } else {
                    g_Spyro.m_0x1C1 = 1;
                }
                break;

            case 46:
                g_Spyro.m_0x1C2 = 1;
                g_Spyro.m_0x1C1 = 0;
                break;

            default:
                g_Spyro.m_0x1C2 = 0;
                g_Spyro.m_0x1C1 = 0;
                break;
        }
    }
}

// https://decomp.me/scratch/lXc34
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800313E4);
void func_800313E4(void) {
    if (g_Spyro.m_0x20C & 0x2C142) {
        func_80012B1C(&D_80068238, &g_Pad);
    } else {
        g_Spyro.m_0x240 = 0;
    }
    if (!(g_Spyro.m_0x20C & 0x140)) {
        g_Spyro.m_0x214 = 0;
    }
    g_Spyro.m_0x210 = g_Spyro.m_0x20C;
    g_Spyro.m_0x20C = 0;
}

// https://decomp.me/scratch/z8lGX
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80031468);
void func_80031468(unsigned char *sourceData) {
    Vector3D workingVector;
    int spyroState;
    int directionAngle;
    int tableValue;

    spyroState = g_Spyro.m_0x58;

    // Ignore invalid states.
    if (spyroState < 0) {
        return;
    }

    // States 10 and 11 use the source pointer without vector processing.
    if (spyroState >= 2) {
        if (spyroState >= 12) {
            return;
        }

        if (spyroState < 10) {
            return;
        }

        g_Spyro.m_0x218 = sourceData;
        g_Spyro.m_0x20C |= 0x10000800;

        return;
    }

    // Enable the vector-processing state flags.
    g_Spyro.m_0x20C |= 0x10000040;

    // Calculate the vector between Spyro's position and the reference position.
    VecSub(
        &workingVector,
        &g_Spyro.m_Position,
        (Vector3D *)((char *)D_80066F78 + 0xC)
    );

    // Store the angle derived from the calculated vector.
    directionAngle = Atan2(
        -workingVector.x,
        -workingVector.y,
        0
    );

    g_Spyro.m_0x238 = directionAngle;

    // Calculate the X component using the source's indexed table value.
    tableValue = D_80061C58[((unsigned char *)sourceData)[0x46]];
    workingVector.x = (tableValue * 13) >> 5;

    // Calculate the Y component using the corresponding table.
    tableValue = D_80061BD8[((unsigned char *)sourceData)[0x46]];
    workingVector.y = (tableValue * 13) >> 5;

    workingVector.z = 0;

    // Transform the calculated vector using the source vector.
    VecAdd(
        &g_Spyro.m_Vector_0x22C,
        &workingVector,
        (Vector3D *)((char *)sourceData + 0xC)
    );

    // Clear the temporary source pointer.
    g_Spyro.m_0x218 = nullptr;
}

// https://decomp.me/scratch/EAXFb
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800315BC);

// https://decomp.me/scratch/leZhf
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80031960);

// https://decomp.me/scratch/4zH0E
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80031B94);
int func_80031B94(Vector3D *targetPosition) {
    Vector3D offsetVector;
    int angle;
    int headingDifference;
    int maxHeadingStep;
    int movementScale;
    int targetDistance;

    // Calculate the offset between the target and Spyro.
    VecSub(&offsetVector, targetPosition, &g_Spyro.m_Position);

    // Calculate the target heading and its angular difference from Spyro's yaw.
    angle = Atan2(offsetVector.x, offsetVector.y, 1);
    headingDifference = AngleDistance12Bit(angle, g_Spyro.m_Vector_0x64.z);

    // Determine movement speed and the maximum permitted heading adjustment.
    if (headingDifference >= 0x320) {
        movementScale = 0;
        maxHeadingStep = 0x80;
    } else {
        movementScale = (0x320 - headingDifference) >> 2;

        if (movementScale >= 0x65) {
            movementScale = 0x64;
        }

        maxHeadingStep = (headingDifference >> 3) + 4;
    }

    // Apply a clamped adjustment to Spyro's yaw.
    headingDifference = AngleDifference12Bit(angle, g_Spyro.m_Vector_0x64.z);

    if (headingDifference < -maxHeadingStep) {
        headingDifference = -maxHeadingStep;
    }

    if (headingDifference > maxHeadingStep) {
        headingDifference = maxHeadingStep;
    }

    g_Spyro.m_Vector_0x64.z += headingDifference;

    // Reset the working movement vector and update the camera-relative state.
    VecNull(&g_Spyro.m_Vector_0x184);
    func_800308D4();

    // Correct Spyro's pitch, keeping the adjustment within the allowed range.
    angle = (-g_Spyro.m_Vector_0x64.y) & 0xFFF;

    if (angle >= 0x801) {
        angle -= 0x1000;
    }

    if (angle < -0x1E) {
        angle = -0x1E;
    }

    if (angle >= 0x1F) {
        angle = 0x1E;
    }

    g_Spyro.m_Vector_0x64.y += angle;

    // Correct Spyro's roll, also applying a limited angular adjustment.
    angle = ((-headingDifference << 3) - g_Spyro.m_Vector_0x64.x) & 0xFFF;

    if (angle >= 0x801) {
        angle -= 0x1000;
    }

    if (angle < -0x10) {
        angle = -0x10;
    }

    if (angle >= 0x11) {
        angle = 0x10;
    }

    g_Spyro.m_Vector_0x64.x += angle;

    // Convert the working angles into Spyro's rotation fields.
    g_Spyro.m_Rotation_0x0C.roll = g_Spyro.m_Vector_0x64.x >> 4;
    g_Spyro.m_Rotation_0x0C.pitch = g_Spyro.m_Vector_0x64.y >> 4;
    g_Spyro.m_Rotation_0x0C.yaw = g_Spyro.m_Vector_0x64.z >> 4;

    // Rebuild the rotation matrix.
    RotVec8ToMatrix(
        &g_Spyro.m_Rotation_0x0C,
        &g_Spyro.m_RotationMatrix_0x30,
        0
    );

    // Calculate the remaining distance to the target.
    targetDistance = VecMagnitude(&offsetVector, 0);

    if (targetDistance < 0x101) {
        // Snap Spyro's position to the target when sufficiently close.
        VecCopy(&g_Spyro.m_Position, targetPosition);
        return 0;
    } else {
        // Apply movement and advance Spyro towards the target.
        g_Spyro.m_SmoothedMovementSpeed = movementScale;

        func_8002BDBC();

        g_Spyro.m_Position.x += g_Spyro.m_Vector_0x88.x;
        g_Spyro.m_Position.y += g_Spyro.m_Vector_0x88.y;
        g_Spyro.m_Position.z += offsetVector.z * movementScale / targetDistance;

        return targetDistance;
    }
}

// https://decomp.me/scratch/5xfUG
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80031E4C);
void func_80031E4C(void) {
    g_Spyro.m_0x274 = -1;
    g_Spyro.m_Flags_0x24 = 0;

    if (g_Spyro.m_0x58 != 7) {
        g_Spyro.m_0x25C -= D_80067018;

        if (g_Spyro.m_0x25C < 0) {
            g_Spyro.m_0x25C = 0;
        }
    }
}

// https://decomp.me/scratch/F5uqV
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80031EAC);
void func_80031EAC(void) {
    int spyroState;
    int waveTableIndex;
    short waveSample;
    int waveTableIndex2;
    short waveSample2;
    int colorComponent;
    int spyroZ;
    unsigned char *effectData;
    int waveTimer;

    // Enforce a minimum duration while the corresponding flag is active.
    if (D_800698B8 != 0) {
        if (g_Spyro.m_0x1D4 < 0x1E) {
            g_Spyro.m_0x1D4 = 0x1E;
        }
    }

    // Clear the timer if Spyro has moved beyond the stored Z threshold.
    if (D_80069894 < 0) {
        if (g_Spyro.m_0xC0 == 0) {
            spyroZ = g_Spyro.m_Position.z;
            if (g_Spyro.m_0x100 < spyroZ) {
                g_Spyro.m_0x1C4 = 0;
            }
        }
    }

    // Decrement the active timers by the current frame step.
    g_Spyro.m_0x1C4 -= D_80067018;
    if (g_Spyro.m_0x1C4 < 0) g_Spyro.m_0x1C4 = 0;

    g_Spyro.m_0x1D4 -= D_80067018;
    if (g_Spyro.m_0x1D4 < 0) g_Spyro.m_0x1D4 = 0;

    // On animation frame 6, keep these timers at 1 rather than allowing them to expire.
    if (g_Spyro.m_0x1D8 != 0 &&
        g_Spyro.m_AnimationFrame == 6) {
        g_Spyro.m_0x1D8 -= D_80067018;
        if (g_Spyro.m_0x1D8 <= 0) g_Spyro.m_0x1D8 = 1;
    } else {
        g_Spyro.m_0x1D8 -= D_80067018;
        if (g_Spyro.m_0x1D8 < 0) g_Spyro.m_0x1D8 = 0;
    }

    if (g_Spyro.m_0x1DC != 0 &&
        g_Spyro.m_AnimationFrame == 6) {
        g_Spyro.m_0x1DC -= D_80067018;
        if (g_Spyro.m_0x1DC <= 0) g_Spyro.m_0x1DC = 1;
    } else {
        g_Spyro.m_0x1DC -= D_80067018;
        if (g_Spyro.m_0x1DC < 0) g_Spyro.m_0x1DC = 0;
    }

    if (g_Spyro.m_0x1E4 != 0 &&
        g_Spyro.m_AnimationFrame == 6) {
        g_Spyro.m_0x1E4 -= D_80067018;
        if (g_Spyro.m_0x1E4 <= 0) g_Spyro.m_0x1E4 = 1;
    } else {
        g_Spyro.m_0x1E4 -= D_80067018;
        if (g_Spyro.m_0x1E4 < 0) g_Spyro.m_0x1E4 = 0;
    }

    g_Spyro.m_0x1E8 -= D_80067018;
    if (g_Spyro.m_0x1E8 < 0) {
        g_Spyro.m_0x1E8 = 0;
    }

    // Reset the active effects for this mode, except for effect 0x2A.
    if (D_800681C8 == 1) {
        g_Spyro.m_0x1C4 = 0;
        if (D_80066F90 != 0x2A) {
            g_Spyro.m_0x1D4 = 0;
        }
        g_Spyro.m_0x1D8 = 0;
        g_Spyro.m_0x1DC = 0;
        g_Spyro.m_0x1E4 = 0;
        g_Spyro.m_0x1E8 = 0;
    }

    // Resolve the pending action according to Spyro's current state.
    if (g_Spyro.m_Vector_0x1C8.x != 0) {
        spyroState = g_Spyro.m_0x58;
        if (spyroState == 7 || spyroState == 8 || spyroState == 6 ||
            g_Spyro.m_0x1C4 == 0) {
            g_Spyro.m_Vector_0x1C8.x = 0;
        } else if (spyroState == 5 ||
                   (spyroState == 2 && g_Spyro.m_Vector_0xA0.z < 0)) {
            func_800351D8(0x21);
            g_Spyro.m_Vector_0x1C8.x = 0;
        } else if (spyroState != 2) {
            func_800351D8(5);
            g_Spyro.m_0x14C = 1;
        }
    }

    // Process and consume the one-shot effect request.
    if (g_Spyro.m_Vector_0x1C8.z != 0) {
        func_800351D8(0x3D);
        g_Spyro.m_0x54 = 2;
    }

    g_Spyro.m_Vector_0x1C8.z = 0;
    if (g_Spyro.m_0x1E0 != 0) {
        func_800351D8(0x1B);
    }

    // Apply a minimum duration and enable the associated flag.
    if (D_80069894 >= 0) {
        if (g_Spyro.m_0x1C4 < 0x1E) g_Spyro.m_0x1C4 = 0x1E;
        g_Spyro.m_Vector_0x1C8.y = 1;
    }

    // Select the colour values from the active timed effect or a fixed preset.
    if (g_Spyro.m_0x1D4 != 0) {
        if (g_Spyro.m_0x1D4 >= 0xB5 ||
            (g_Spyro.m_0x1D4 != 0 &&
             (g_Spyro.m_0x1D4 & 0x10) != 0)) {
            g_Spyro.m_0x20 = 0x90;
            g_Spyro.m_0x21 = 0x20;
            g_Spyro.m_0x22 = 0x10;
            g_Spyro.m_0x23 = 0xD8;
        } else {
            g_Spyro.m_0x23 = 0;
        }
    } else if ((waveTimer = g_Spyro.m_0x1D8) != 0) {
        // Convert the timer into an 8-bit phase for the waveform lookup.
        waveTableIndex2 = waveTimer << 1;
        if (waveTimer < 0xB4) {
            waveTableIndex2 += (0xB4 - waveTimer) << 3;
        }

        g_Spyro.m_0x20 = 0x90;

        // Keep the colour component staged across the waveform lookup.
        colorComponent = 0x10;
        waveSample2 = D_80061C58[waveTableIndex2 & 0xFF];
        g_Spyro.m_0x22 = colorComponent;
        colorComponent = 0xD8;
        g_Spyro.m_0x23 = colorComponent;

        // Convert the table sample to a signed amplitude.
        waveSample2 = (int)((unsigned int)waveSample2 << 16) >> 21;
        g_Spyro.m_0x21 = ABS(waveSample2) + 0x20;

    } else if ((waveTimer = g_Spyro.m_0x1DC) != 0) {
        waveTableIndex2 = waveTimer << 1;
        if (waveTimer < 0xB4) {
            waveTableIndex2 += (0xB4 - waveTimer) << 3;
        }

        g_Spyro.m_0x20 = 0x10;
        colorComponent = 0x90;
        waveSample2 = D_80061C58[waveTableIndex2 & 0xFF];
        g_Spyro.m_0x22 = colorComponent;
        colorComponent = 0x80;
        g_Spyro.m_0x23 = colorComponent;
        waveSample2 = (int)((unsigned int)waveSample2 << 16) >> 21;
        g_Spyro.m_0x21 = ABS(waveSample2) + 0x20;

    } else if ((waveTimer = g_Spyro.m_0x1E8) != 0) {
        waveTableIndex2 = waveTimer << 1;
        if (waveTimer < 0xB4) {
            waveTableIndex2 += (0xB4 - waveTimer) << 3;
        }

        g_Spyro.m_0x20 = 0x10;
        colorComponent = 0x90;
        waveSample2 = D_80061C58[waveTableIndex2 & 0xFF];
        g_Spyro.m_0x22 = colorComponent;
        colorComponent = 0xA0;
        g_Spyro.m_0x23 = colorComponent;
        waveSample2 = (int)((unsigned int)waveSample2 << 16) >> 21;
        g_Spyro.m_0x21 = ABS(waveSample2) + 0x20;

    } else if (g_Spyro.m_0x1E4 != 0) {
        waveTableIndex = g_Spyro.m_0x1E4 << 1;
        if (g_Spyro.m_0x1E4 < 0xB4) {
            waveTableIndex += (0xB4 - g_Spyro.m_0x1E4) << 3;
        }

        waveSample = (short)D_80061C58[waveTableIndex & 0xFF];
        waveSample /= 48;

        g_Spyro.m_0x21 = 0xFF;
        g_Spyro.m_0x22 = 0;
        g_Spyro.m_0x23 = 0xA0;
        g_Spyro.m_0x20 = ABS(waveSample) + 0x30;

    } else if (D_800698CC != 0) {
        // Use a fixed colour preset when no timed effect is active.
        switch (D_800698CC - 1) {
            case 0:
                g_Spyro.m_0x20 = 0x90;
                g_Spyro.m_0x21 = 0;
                g_Spyro.m_0x22 = 0;
                g_Spyro.m_0x23 = 0xA0;
                break;
            case 1:
                g_Spyro.m_0x20 = 0x18;
                g_Spyro.m_0x21 = 0x30;
                g_Spyro.m_0x22 = 0xA0;
                g_Spyro.m_0x23 = 0xA0;
                break;
            case 2:
                g_Spyro.m_0x20 = 0xFF;
                g_Spyro.m_0x21 = 0x80;
                g_Spyro.m_0x22 = 0x80;
                g_Spyro.m_0x23 = 0xA0;
                break;
            case 3:
                g_Spyro.m_0x20 = 0x10;
                g_Spyro.m_0x21 = 0x90;
                g_Spyro.m_0x22 = 0;
                g_Spyro.m_0x23 = 0xA0;
                break;
            case 4:
                g_Spyro.m_0x20 = 0xFF;
                g_Spyro.m_0x21 = 0xFF;
                g_Spyro.m_0x22 = 0x80;
                g_Spyro.m_0x23 = 0xFF;
                break;
            case 5:
                g_Spyro.m_0x20 = 0x18;
                g_Spyro.m_0x21 = 0x18;
                g_Spyro.m_0x22 = 0x18;
                g_Spyro.m_0x23 = 0xFF;
                break;
        }
    } else {
        g_Spyro.m_0x23 = 0;
    }

    // Maintain the two auxiliary effects while Spyro is in state 6.
    if (g_Spyro.m_0x58 == 6) {
        if (g_Spyro.m_0x27C == nullptr) {
            g_Spyro.m_0x27C = func_800502FC(
                &g_Spyro.m_Vector_0x284, -3, 6, 0x303030);
        }
        if (g_Spyro.m_0x280 == nullptr) {
            g_Spyro.m_0x280 = func_800502FC(
                &g_Spyro.m_Vector_0x290, -3, 6, 0x303030);
        }

        // Hold their parameter at 3 in mode 0x22; otherwise increment it up to 6.
        if (g_Spyro.m_0x50 == 0x22) {
            if (g_Spyro.m_0x27C != nullptr) {
                effectData = g_Spyro.m_0x27C;
                effectData[0x29] = 3;
            }
            if (g_Spyro.m_0x280 != nullptr) {
                effectData = g_Spyro.m_0x280;
                effectData[0x29] = 3;
            }
        } else {
            if (g_Spyro.m_0x27C != nullptr) {
                ((unsigned char *)g_Spyro.m_0x27C)[0x29]++;
                if (((unsigned char *)g_Spyro.m_0x27C)[0x29] >= 7) {
                    ((unsigned char *)g_Spyro.m_0x27C)[0x29] = 6;
                }
            }
            if (g_Spyro.m_0x280 != nullptr) {
                ((unsigned char *)g_Spyro.m_0x280)[0x29]++;
                if (((unsigned char *)g_Spyro.m_0x280)[0x29] >= 7) {
                    ((unsigned char *)g_Spyro.m_0x280)[0x29] = 6;
                }
            }
        }
    } else {
        // Release the auxiliary effects when leaving state 6.
        if (g_Spyro.m_0x27C != nullptr) {
            func_800504A0(g_Spyro.m_0x27C);
            g_Spyro.m_0x27C = nullptr;
        }
        if (g_Spyro.m_0x280 != nullptr) {
            func_800504A0(g_Spyro.m_0x280);
            g_Spyro.m_0x280 = nullptr;
        }
    }
}

// https://decomp.me/scratch/YPqGB
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800327F0);
void func_800327F0(void) {
    Vector3D cameraTestPosition;
    int angle;

    VecSub(
        &cameraTestPosition,
        &g_Camera.m_Position,
        &g_Spyro.m_Position
    );

    angle = Atan2(
        cameraTestPosition.x,
        cameraTestPosition.y,
        0
    );

    cameraTestPosition.x = (D_80061C58[angle] * 89) >> 10;
    cameraTestPosition.y = (D_80061BD8[angle] * 89) >> 10;
    cameraTestPosition.z = 0;

    VecAdd(
        &cameraTestPosition,
        &cameraTestPosition,
        &g_Spyro.m_Position
    );

    if (func_8001F618(&g_Camera.m_Position, &cameraTestPosition, 0) == 0) {
        g_Spyro.m_0x1E = 0;
    } else {
        g_Spyro.m_0x1E = 5;
    }
}

// https://decomp.me/scratch/ky8E7
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800328E8);
void func_800328E8(Vector3D *targetPosition) {
    int transform[8];
    Vector3D targetOffset;

    targetOffset.x = 100;
    targetOffset.y = 0;
    targetOffset.z = 64;

    VecRotateByMatrix(&g_Spyro.m_RotationMatrix_0x30, &targetOffset, &targetOffset);
    VecAdd(&targetOffset, &targetOffset, &g_Spyro.m_Position);
    VecSub(&targetOffset, targetPosition, &targetOffset);

    TransposeMatrix(transform, &g_Spyro.m_RotationMatrix_0x30);
    VecRotateByMatrix(transform, &targetOffset, &targetOffset);

    g_Spyro.m_Vector_0x184.y =
        Atan2(VecMagnitude(&targetOffset, 0), targetOffset.z, 1) & 0xFFF;

    if (g_Spyro.m_Vector_0x184.y >= 0x801) {
        g_Spyro.m_Vector_0x184.y -= 0x1000;
    }

    if (g_Spyro.m_Vector_0x184.y < -0x180) {
        g_Spyro.m_Vector_0x184.y = -0x180;
    }

    if (g_Spyro.m_Vector_0x184.y >= 0x181) {
        g_Spyro.m_Vector_0x184.y = 0x180;
    }

    g_Spyro.m_Vector_0x184.z = Atan2(targetOffset.x, targetOffset.y, 1) & 0xFFF;

    if (g_Spyro.m_Vector_0x184.z >= 0x801) {
        g_Spyro.m_Vector_0x184.z -= 0x1000;
    }

    if (g_Spyro.m_Vector_0x184.z < -0x200) {
        g_Spyro.m_Vector_0x184.z = -0x200;
    }

    if (g_Spyro.m_Vector_0x184.z >= 0x201) {
        g_Spyro.m_Vector_0x184.z = 0x200;
    }

    g_Spyro.m_0x20C |= 0x10000004;
}

// https://decomp.me/scratch/zm8aX
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80032A90);
void func_80032A90(Vector3D *arg0) {
    func_8003305C(0xBB, arg0);
}

// https://decomp.me/scratch/9JfGE
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80032AB4);
void func_80032AB4(void) {
    Vector3D collisionPosition;
    int collisionFlags = 0x80000;
    int *currentStatePtr;
    unsigned char *stateEntry;

    // Start with Spyro's position and apply the vertical offset.
    VecCopy(&collisionPosition, &g_Spyro.m_Position);
    collisionPosition.z -= g_Spyro.m_0x270;

    // Perform the collision tests at the adjusted position.
    func_8004055C(&collisionPosition, 0x80, 1, 0, collisionFlags, 0);

    if (func_8003DC64(&collisionPosition, 0x80, 1, 0, collisionFlags, 0) != 0) {
        currentStatePtr = &collData.D_8006AB94;

        if (func_8002B078(*currentStatePtr) == 3) {
            stateEntry = &g_Environment.m_SurfaceData[*currentStatePtr & 0x3F]->m_Type;
            *(int *)(stateEntry + 4) |= collisionFlags;
        }
    }
}

// https://decomp.me/scratch/jtWfK
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80032B94);
void func_80032B94(void) {
    int effectFlags;
    Vector3D effectPosition;

    // Select effect flags based on Spyro's state.
    if (g_Spyro.m_0x138 & 0x40000) {
        effectFlags = 0x600000;
    } else if (g_Spyro.m_0x138 & 0x20000) {
        effectFlags = 0x200000;
    } else {
        return;
    }

    // Calculate the effect position from Spyro's movement vector.
    VecCopy(&effectPosition, &g_Spyro.m_Vector_0x88);
    VecShiftRight(&effectPosition, 3);
    VecAdd(
        &effectPosition,
        &effectPosition,
        &g_Spyro.m_Position
    );

    // Apply the effect using the selected flags.
    func_8003CE38(&g_Spyro.m_Position, &effectPosition, 0, effectFlags, 0);
}

// https://decomp.me/scratch/Mff3m
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80032C34);

// https://decomp.me/scratch/H6BJi
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80032E74);
void func_80032E74(void) {
    int mode;
    int type;
    int status;
    int countdown;
    unsigned char state;

    mode = D_80067024;

    if (mode == 1) {
        D_80067178 = mode;
        return;
    }

    type = D_80066F90;

    if (type == 0x1A) {
        D_80066E78++;
    } else if (type == 0x2E) {
        D_80066E79++;
    } else if (type == 0x42) {
        state = *((unsigned char *)(*(void **)((int)D_80066F14 + 0xB0)) + 6);

        if (state < 3) {
            D_80066E7A++;
        } else if (state < 4) {
            D_80066E7A++;
            D_80066E7B++;
        } else {
            D_80066E7A++;
            D_80066E7B++;
            D_80066E7C++;
        }
    }

    status = D_80069894;
    D_80061AAC = 0;

    if (status < 0) {
        countdown = D_8006712C - 1;

        g_Spyro.m_Timer = D_80061A8C;
        D_8006712C = countdown;

        if (countdown >= 0) {
            func_8004C1AC(&D_80067414);
            D_800698F8 = 1;
            g_Spyro.m_0x240 = 0;
        } else {
           func_8001A6F8();
        }
    } else {
        func_8004C1AC(&D_80067414);
    }
}

// https://decomp.me/scratch/gVXoj
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_8003305C);
void func_8003305C(int frameIndex, Vector3D *outputVector) {
    Vector3D blendVector;
    Vector3D decodedVector;
    Vector3D decodedSecondVector;
    int frameCount;
    int useSecondFrame;
    int blendWeight;
    int packedVector;

    frameCount = D_80066F24[0][2];
    useSecondFrame = 0;

    if (frameIndex >= frameCount) {
        useSecondFrame = 1;
        frameIndex -= frameCount;
    }

    func_800418C8(
        frameIndex,
        outputVector,
        g_Spyro.m_0x14,
        g_Spyro.m_animationFrame_0x16,
        useSecondFrame
    );

    blendWeight = D_80062868[g_Spyro.m_0x1C];

    if (blendWeight != 0) {
        func_800418C8(
            frameIndex,
            &blendVector,
            g_Spyro.m_0x15,
            g_Spyro.m_0x17,
            useSecondFrame
        );

        blendWeight = D_80062868[g_Spyro.m_0x1C];

        VecMult(
            outputVector,
            outputVector,
            0x100 - blendWeight
        );

        blendWeight = D_80062868[g_Spyro.m_0x1C];

        VecMult(
            &blendVector,
            &blendVector,
            blendWeight
        );

        VecAdd(
            outputVector,
            outputVector,
            &blendVector
        );

        VecShiftRight(outputVector, 8);
    }

    if (useSecondFrame == 0) {
        VecRotateByMatrix(
            &g_Spyro.m_RotationMatrix_0x30,
            outputVector,
            outputVector
        );

        VecAdd(
            outputVector,
            outputVector,
            &g_Spyro.m_Position
        );

        return;
    }

    packedVector = *(int *)(
        (((g_Spyro.m_animationFrame_0x16 * 5) << 2) +
        D_80066F24[g_Spyro.m_0x14]) + 0x1C
    );

    decodedVector.x = packedVector >> 21;
    decodedVector.y = (packedVector << 11) >> 21;
    decodedVector.z = (packedVector << 22) >> 21;

    blendWeight = D_80062868[g_Spyro.m_0x1C];

    if (blendWeight != 0) {
        packedVector = *(int *)(
            (((g_Spyro.m_0x17 * 5) << 2) +
            D_80066F24[g_Spyro.m_0x15]) + 0x1C
        );

        decodedSecondVector.x = packedVector >> 21;
        decodedSecondVector.y = (packedVector << 11) >> 21;
        decodedSecondVector.z = (packedVector << 22) >> 21;

        blendWeight = D_80062868[g_Spyro.m_0x1C];

        VecMult(
            &decodedVector,
            &decodedVector,
            0x100 - blendWeight
        );

        blendWeight = D_80062868[g_Spyro.m_0x1C];

        VecMult(
            &decodedSecondVector,
            &decodedSecondVector,
            blendWeight
        );

        VecAdd(
            &decodedVector,
            &decodedVector,
            &decodedSecondVector
        );

        VecShiftRight(&decodedVector, 8);
    }

    VecRotateByMatrix(
        &g_Spyro.m_RotationMatrix_0x30,
        &decodedVector,
        &decodedVector
    );

    VecRotateByMatrix(
        &g_Spyro.m_RotationMatrix_0x19C,
        outputVector,
        outputVector
    );

    VecAdd(
        outputVector,
        outputVector,
        &g_Spyro.m_Position
    );

    VecAdd(
        outputVector,
        outputVector,
        &decodedVector
    );
}

// https://decomp.me/scratch/eNnPQ
INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80033300);

// https://decomp.me/scratch/Ne6Jo
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800347A4);
void func_800347A4(void) {
    int movementSpeed;
    int vectorMagnitude;

    if (g_Spyro.m_0x20C & 0x8000) {
        return;
    }

    if (g_Spyro.m_0xC0 == 0) {
        g_Spyro.m_0x128 = g_Spyro.m_0x114;
    }

    switch (g_Spyro.m_0x50) {
    case 0:
    case 14:
        if (func_8002D9C4() == 0) {
            func_8002D7F8();
        }

        func_8002C0F4();
        g_Spyro.m_UpdateCounter = 0;
        func_8002CC88();
        g_Spyro.m_0x28 = 0;
        break;

    case 1:
    case 22:
        func_8002D9C4();
        func_8002C0F4();
        func_8002CC88();
        func_8002BE04();
        func_8002DB08(0xC00);

        if (g_Spyro.m_MovementVectorMagnitude != 0) {
            movementSpeed = (g_Spyro.m_MovementVectorMagnitude * 21) >> 8;
        } else {
            movementSpeed = g_Spyro.m_0xB0 << 2;
        }

        if (movementSpeed < 0x10) {
            movementSpeed = 0x10;
        }

        if (movementSpeed >= 0x61) {
            movementSpeed = 0x60;
        }

        func_8002E3F8(movementSpeed);
        g_Spyro.m_0x28 = 0;
        break;

    case 2:
        func_8002D9C4();
        func_8002C0F4();
        func_8002CC88();
        func_8002BE04();
        func_8002DB08(0xC00);
        g_Spyro.m_0x28 = 0;
        break;

    case 3:
        func_8002D9C4();
        func_8002C0F4();
        func_8002CC88();
        func_8002BE04();
        func_8002DB08(0xC00);

        if (D_800670FC != nullptr) {
            D_800670FC(1, 0x21, 0, 0);
        }

        g_Spyro.m_0x28 = 0;
        break;

    case 4:
        func_8002D9C4();
        func_8002C0F4();
        func_8002CC88();
        func_8002BE04();
        func_8002DB08(0xC00);

        if (D_800670FC != nullptr) {
            D_800670FC(1, 0x21, 0, 0);
        }

        g_Spyro.m_0x28 = 0;
        break;

    case 5:
        func_8002C0F4();
        func_8002CC88();
        func_8002BE04();

        if (g_Spyro.m_0x58 == 0xD) {
            func_8002D0F8();

            if (g_Spyro.m_Vector_0xA0.z < 0 &&
                g_Spyro.m_0x5C >= 4) {
                g_Spyro.m_0x54 =
                    (g_Spyro.m_0x54 & 0x80) | 1;
            } else if ((g_Spyro.m_0x54 & 0x80) == 0) {
                if ((g_Pad.state.held & 0x40) == 0) {
                    g_Spyro.m_0x54 = 2;
                }
            }

            if (g_Spyro.m_0x54 & 0x80) {
                if (g_Spyro.m_Position.z <= g_Spyro.m_0x14C) {
                    g_Spyro.m_0x54 &= ~0x80;
                }
            }
        } else {
            if (g_Spyro.m_Vector_0xA0.z < 0 &&
                g_Spyro.m_0x5C >= 4) {
                if ((unsigned int)(g_Spyro.m_0x54 - 3) < 2) {
                    g_Spyro.m_0x54 = 4;
                } else {
                    g_Spyro.m_0x54 = 1;
                }
            } else if (g_Spyro.m_0x54 == 0) {
                if ((g_Pad.state.held & 0x40) == 0 &&
                    g_Spyro.m_0x14C == 0) {
                    g_Spyro.m_0x54 = 2;
                }
            }
        }

        g_Spyro.m_0x28 = 0;
        break;

    case 12:
        func_8002D9C4();
        func_8002C0F4();
        func_8002CC88();

        if (g_Spyro.m_0xC0 != 0 && g_Spyro.m_UpdateCounter == 0) {
            vectorMagnitude = VecMagnitude(&g_Spyro.m_Vector_0xC8, 0);

            g_Spyro.m_0xEC = (signed char)Atan2(
                g_Spyro.m_Vector_0xC8.z,
                vectorMagnitude,
                0
            );
        }

        func_8002DB08(0xC00);
        func_80032B94();

        g_Spyro.m_0x28 = 0;

        if (func_80050B20(g_SoundTablePtr[0x21], g_Spyro.m_0x264) == 0) {
            g_Spyro.m_0x264 = func_80050720(g_SoundTablePtr[0x21], nullptr, 4);
            g_Spyro.m_0x268 = g_SoundTablePtr[0x21];
        }
        break;

    case 6:
    case 7:
    case 13:
    case 31:
        func_8002C0F4();
        func_8002CC88();
        g_Spyro.m_0x28 = 0;
        break;

    case 15:
        func_8002C0F4();
        func_8002CC88();
        func_8002DB08(0xC00);
        g_Spyro.m_0x28 = 0;
        break;

    case 16:
    case 17:
    case 24:
        func_8002C0F4();
        func_8002CC88();
        func_8002BE04();
        g_Spyro.m_0x28 = 0;
        break;

    case 21:
        func_8002C0F4();
        func_8002CC88();
        func_8002BE04();
        func_80032B94();

        if (g_Spyro.m_0x58 == 9 && D_800670FC != nullptr) {
            D_800670FC(1, 9, 0, 0);
        }

        if (g_Spyro.m_Vector_0xA0.z < 0 &&
            g_Spyro.m_0x5C >= 4) {
            g_Spyro.m_0x54 = 1;
        } else if (g_Spyro.m_0x54 == 0 &&
                   (g_Pad.state.held & 0x40) == 0) {
            g_Spyro.m_0x54 = 2;
        }

        g_Spyro.m_0x28 = 0;
        break;

    case 46:
        func_8002C0F4();
        func_8002CC88();

        if (g_Spyro.m_0x54 == 1) {
            func_80032AB4();
        }

        g_Spyro.m_0x28 = 0;
        break;

    case 8:
    case 9:
    case 10:
    case 11:
    case 18:
    case 19:
    case 20:
    case 23:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    default:
        if (D_80067074 != nullptr) {
            D_80067074();
        }
        break;
    }

    if (g_Spyro.m_0xC0 != 0) {
        g_Spyro.m_0x114 = g_Spyro.m_0x128;
    }

    g_Spyro.m_0x105 = 0;
}

// https://decomp.me/scratch/dVZFf
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80034E0C);
void func_80034E0C(void) {
    int result;

    if ((unsigned int)(g_Spyro.m_0x58 - 0xB) < 2) {
        if (func_80050B20(g_SoundTablePtr[6], g_Spyro.m_0x26C) == 0) {
            g_Spyro.m_0x26C = func_80050720(
                g_SoundTablePtr[6],
                nullptr,
                4
            );
        }
    } else {
        if (func_80050B20(g_SoundTablePtr[6], g_Spyro.m_0x26C) != 0) {
            func_80050A40(g_Spyro.m_0x26C);
            g_Spyro.m_0x26C = -1;
        }
    }

    if (g_Spyro.m_0x278 != g_Spyro.m_animationFrame_0x16) {
        switch (g_Spyro.m_0x14) {
        case 1:
            if (g_Spyro.m_animationFrame_0x16 == 5 || g_Spyro.m_animationFrame_0x16 == 13) {
                int surface = g_Spyro.m_0x114 >> 6;

                func_800506AC(nullptr, D_800602B4[D_80066F54][surface], 0);
                g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;
            }
            break;

        case 2:
            if (g_Spyro.m_animationFrame_0x16 == 7 ||
                g_Spyro.m_animationFrame_0x16 == 9 ||
                g_Spyro.m_animationFrame_0x16 == 0x11 ||
                g_Spyro.m_animationFrame_0x16 == 0) {
                int surface = g_Spyro.m_0x114 >> 6;

                func_800506AC(nullptr, D_800602B4[D_80066F54][surface], 0);
                g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;
            }
            break;

        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            if (D_80066FC4 != nullptr) {
                D_80066FC4();
            }
            break;

        case 13:
            if (g_Spyro.m_animationFrame_0x16 == 2 || g_Spyro.m_animationFrame_0x16 == 5) {
                result = func_80050720(
                    g_SoundTablePtr[0x12],
                    nullptr,
                    0
                );

                g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;

                if (result >= 0 && g_Spyro.m_animationFrame_0x16 == 5) {
                    func_80050CF4(result, 0xC00);
                    func_80050C64(result, 0xE00);
                }
            }
            break;

        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            if (D_80066FC4 != nullptr) {
                D_80066FC4();
            }
            break;

        case 22:
            if (g_Spyro.m_animationFrame_0x16 == 2 || g_Spyro.m_animationFrame_0x16 == 12) {
                int surface = g_Spyro.m_0x114 >> 6;

                func_800506AC(nullptr, D_800602B4[D_80066F54][surface], 0);
                g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;
            }
            break;

        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
            if (D_80066FC4 != nullptr) {
                D_80066FC4();
            }
            break;

        case 31:
            break;

        default:
            if (D_80066FC4 != nullptr) {
                D_80066FC4();
            }
            break;
        }
    }

    if (g_Spyro.m_animationFrame_0x16 != g_Spyro.m_0x278) {
        g_Spyro.m_0x278 = -1;
    }
}

// https://decomp.me/scratch/lELxP
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800350D0);
void func_800350D0(int arg0) {
    
    if (g_Spyro.m_0x20C & 0x8000) {
        return;
    }

    D_80066F38 = (unsigned char *)&g_Pad.store[arg0];

    switch (g_Spyro.m_0x50) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 12:
    case 13:
    case 14:
    case 15:
    case 22:
    case 31:
        func_8002DB8C(&g_Spyro.m_Vector_0xD4);
        break;

    case 5:
        if (g_Spyro.m_0x58 == 0xD) {
            func_8002E00C(&g_Spyro.m_Vector_0xE0);
        } else {
            func_8002DB8C(nullptr);
        }
        break;

    case 6:
    case 17:
    case 46:
        func_8002DB8C(nullptr);
        break;

    case 16:
    case 24:
        break;

    case 21:
        func_8002DED0(&g_Spyro.m_Vector_0x94);
        break;

    default:
        if (D_80067070 != nullptr) {
            D_80067070(arg0);
        }
        break;
    }

    g_Spyro.m_0x5C++;
}

// https://decomp.me/scratch/2Uy9T
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_800351D8);
void func_800351D8(int state) {
    struct {
        Vector3D callbackPosition;  // 0x00
        int pad_0x0C;

        union {
            Vector3D inputVector;   // 0x10
            struct {
                int horizontalInput;    // 0x10
                int verticalInput;      // 0x14
                Vector3D referenceVector; // 0x18
            } fields;
        } input;

        int pad_0x24;
        Vector3D collisionPosition; // 0x28
    } stack;

    CallbackArgument callbackArgument;
    int previousFrame;

    // Clear any pending target before processing the new state.
    if (g_Spyro.m_0x264 >= 0) {
        if (func_80050B20(g_Spyro.m_0x268, g_Spyro.m_0x264) != 0) {
            func_80050A40(g_Spyro.m_0x264);
        }

        g_Spyro.m_0x264 = -1;
    }

    g_Spyro.m_0x278 = -1;

    // Redirect this transition when the associated flag is set.
    if (state == 0x10 && g_Spyro.m_0x1C4 != 0) {
        state = 0x21;
    }

    g_Spyro.m_0x270 = 0x164;
    g_Spyro.m_0x138 = 0;

    switch (state) {
        case 0:
        case 14:
        {
            g_Spyro.m_0x58 = 0;
            g_Spyro.m_0x54 = 0;

            func_8002E2BC();

            g_Spyro.m_0x1BC = 1;

            if (state == 0x25) {
                g_Spyro.m_0x14C = func_8003891C(5, 8);
            } else {
                g_Spyro.m_0x14C = func_8003891C(1, 3);
            }

            g_Spyro.m_0x150 = 0;

            if (D_800670B4 != nullptr) {
                if (state == 0x25) {
                    D_800670B4(0x1F1, 0);
                } else if (state == 0x27) {
                    D_800670B4(0x1DB, 0);
                }
            }
            break;
        }

        case 1:
        case 2:
        case 3:
        case 4:
        case 22:
        {
            g_Spyro.m_0x58 = 1;
            g_Spyro.m_0x54 = 0;

            g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                &g_Spyro.m_Vector_0xA0, 0);

            if (state == 3) {
                if (g_Spyro.m_SmoothedMovementSpeed >= 0x1401) {
                    g_Spyro.m_SmoothedMovementSpeed = 0x1400;
                }

                if (g_Spyro.m_0x50 != 0x14) {
                    func_80050720(
                        ((unsigned char *)g_SoundTablePtr)[0x10],
                        0,
                        0);
                }
            } else if (state == 4) {
                if (g_Spyro.m_0xB0 < 0) {
                    g_Spyro.m_0xB0 = 0;
                }

                func_80050720(
                    ((unsigned char *)g_SoundTablePtr)[0x10],
                    0,
                    0);
            }

            func_8002DB08(0xC00);

            g_Spyro.m_0x14C = 0;
            g_Spyro.m_0x1BC = 1;
            break;
        }

        case 5:
        {
            if (g_Spyro.m_0x58 == 0xA &&
                D_800670FC != nullptr &&
                g_Spyro.m_0x28 < 0) {

                VecCopy(
                    &stack.callbackPosition,
                    &g_Spyro.m_Position);

                stack.callbackPosition.z = -g_Spyro.m_0x28;
                callbackArgument.value = 0;

                D_800670FC(
                    6,
                    0x2E,
                    &stack.callbackPosition,
                    callbackArgument.value);

                D_800670FC(
                    4,
                    0x29,
                    &stack.callbackPosition,
                    callbackArgument.value);
            }

            if (g_Spyro.m_0x58 == 0xD) {
                g_Spyro.m_0x54 = 0;

                if (g_Pad.dpadPressed != 0) {
                    stack.input.fields.horizontalInput = 0;
                    stack.input.fields.verticalInput = 0x7F;
                } else {
                    func_8002B4E4(&stack.input.inputVector, 0);

                    if (ABS(stack.input.fields.horizontalInput) >
                        ABS(stack.input.fields.verticalInput)) {

                        g_Spyro.m_0x54 |= 0x80;
                        g_Spyro.m_0x14C = g_Spyro.m_Position.z;
                    }

                    // Scale the horizontal input into movement units.
                    stack.input.fields.horizontalInput =
                        (((((stack.input.fields.horizontalInput << 3) -
                            stack.input.fields.horizontalInput) << 3) -
                          stack.input.fields.horizontalInput) << 6) >> 7;
                }

                g_Spyro.m_Vector_0x94.x =
                    (stack.input.fields.horizontalInput *
                     Sin(g_Spyro.m_Vector_0x64.z)) >> 12;

                g_Spyro.m_Vector_0x94.y =
                    (-stack.input.fields.horizontalInput *
                     Cos(g_Spyro.m_Vector_0x64.z)) >> 12;

                {
                    int adjustedVerticalInput =
                        stack.input.fields.verticalInput + 0x40;

                    g_Spyro.m_Vector_0x94.z =
                        (((((adjustedVerticalInput << 3) -
                            adjustedVerticalInput) << 3) -
                          adjustedVerticalInput) << 6) >> 7;
                }

                if (g_Spyro.m_Vector_0x94.z >= 0xDC1) {
                    g_Spyro.m_Vector_0x94.z = 0xDC0;
                }

                g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                    &g_Spyro.m_Vector_0x94, 0);
            } else {
                g_Spyro.m_0x58 = 2;

                VecCopy(
                    &g_Spyro.m_Vector_0x94,
                    &g_Spyro.m_Vector_0xA0);

                g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                    &g_Spyro.m_Vector_0xA0, 0);

                g_Spyro.m_Vector_0x94.z = 0xDC0;
                g_Spyro.m_0x54 = 0;

                if (g_Spyro.m_0x50 == 0x1E) {
                    g_Spyro.m_0x14C = 1;
                } else {
                    g_Spyro.m_0x14C = 0;
                }
            }

            g_Spyro.m_0x1BC = 0;

            func_80050720(
                ((unsigned char *)g_SoundTablePtr)[0x22],
                0,
                0);
            break;
        }

        case 6:
        {
            if (g_Spyro.m_0x50 == 0xD) {
                g_Spyro.m_0x54 = 2;
            } else {
                g_Spyro.m_0x54 = 0;
            }

            g_Spyro.m_0x58 = 3;

            g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                &g_Spyro.m_Vector_0xA0, 0);

            g_Spyro.m_0x1BC = 0;
            g_Spyro.m_0x1BD = 1;
            break;
        }

        case 7:
        {
            g_Spyro.m_0x58 = 0;
            g_Spyro.m_0x54 = 0;

            func_8002E2BC();

            g_Spyro.m_0x1BC = 1;
            break;
        }

        case 12:
        {
            g_Spyro.m_0x58 = 4;
            g_Spyro.m_0x54 = 0;

            g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                &g_Spyro.m_Vector_0xA0, 0);

            g_Spyro.m_MovementSpeed = 0x1E80;

            func_8002DB08(0xC00);

            g_Spyro.m_0x1BC = 1;
            g_Spyro.m_0x138 = 0x20000;
            break;
        }

        case 13:
        {
            if (D_800670FC != nullptr) {
                callbackArgument.value = 1;

                D_800670FC(
                    8,
                    0x21,
                    nullptr,
                    callbackArgument.value);
            }

            g_Spyro.m_0x58 = 1;
            g_Spyro.m_0x54 = 0;

            VecNull(&stack.input.fields.referenceVector);

            VecSub(
                &g_Spyro.m_Vector_0x94,
                &stack.input.fields.referenceVector,
                &g_Spyro.m_Vector_0x88);

            VecShiftRight(
                &g_Spyro.m_Vector_0x94, 2);

            VecCopy(
                &g_Spyro.m_Vector_0x88,
                &g_Spyro.m_Vector_0x94);

            if (g_Spyro.m_Vector_0x94.z < 0) {
                g_Spyro.m_Vector_0x94.z = 0;
            }

            g_Spyro.m_0x1BC = 1;

            func_80050720(
                ((unsigned char *)g_SoundTablePtr)[2],
                0,
                0);

            g_Pad.unk3[3] = 0x78;
            g_Pad.unk3[2] = 0xF;
            break;
        }

        case 15:
        {
            int cosineValue;
            int sineValue;

            g_Spyro.m_0x14C = g_Spyro.m_0x58;

            g_Spyro.m_0x58 = 7;
            g_Spyro.m_0x54 = 0;

            if (g_Spyro.m_0x274 >= 0) {
                // Preserve the signed 16-bit lookup value before halving it.
                cosineValue = D_80061C58[g_Spyro.m_0x274];
                g_Spyro.m_Vector_0x94.x = (short)cosineValue >> 1;

                sineValue = D_80061BD8[g_Spyro.m_0x274];
                g_Spyro.m_Vector_0x94.y = (short)sineValue >> 1;

                g_Spyro.m_Vector_0x94.z = 0;
            } else {
                VecNull(&g_Spyro.m_Vector_0x94);
            }

            VecCopy(
                &g_Spyro.m_Vector_0x88,
                &g_Spyro.m_Vector_0x94);

            func_8002DB08(0xC00);

            g_Spyro.m_0x1BC = 1;

            if (state == 8) {
                g_Pad.unk3[1] = 0x2D;
            } else {
                g_Pad.unk3[0] = 0xF;
            }

            if (D_800670FC != nullptr) {
                callbackArgument.value = 0;

                D_800670FC(
                    5,
                    0xA,
                    nullptr,
                    callbackArgument.value);
            }

            if (state == 0x38) {
                func_80050720(
                    ((unsigned char *)g_SoundTablePtr)[0x13],
                    0,
                    0);
            }

            break;
        }

        case 16:
        case 24:
        {
            if (g_Spyro.m_0x58 != 5) {
                g_Spyro.m_0x58 = 5;
                g_Spyro.m_0x54 = 0;

                VecCopy(
                    &g_Spyro.m_Vector_0x94,
                    &g_Spyro.m_Vector_0xA0);

                if (g_Spyro.m_Vector_0x94.z > 0) {
                    g_Spyro.m_Vector_0x94.z = 0;
                }

                g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                    &g_Spyro.m_Vector_0xA0, 0);

                if (g_Spyro.m_SmoothedMovementSpeed < 0x780) {
                    g_Spyro.m_SmoothedMovementSpeed = 0x780;
                }

                if (g_Spyro.m_SmoothedMovementSpeed > 0x1900) {
                    g_Spyro.m_SmoothedMovementSpeed = 0x1900;
                }

                g_Spyro.m_0x1BC = 0;
                g_Spyro.m_0x1BD = 0;
                g_Spyro.m_0x150 = g_Spyro.m_Position.z;
            }
            break;
        }

        case 17:
        {
            if (g_Spyro.m_0x58 != 5) {
                g_Spyro.m_0x150 =
                    g_Spyro.m_Position.z + 0x400;
            }

            g_Spyro.m_0x58 = 2;
            g_Spyro.m_0x54 = 0;

            VecCopy(
                &g_Spyro.m_Vector_0x94,
                &g_Spyro.m_Vector_0xA0);

            g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                &g_Spyro.m_Vector_0xA0, 0);

            g_Spyro.m_Vector_0x94.z = 0xC00;

            g_Spyro.m_0x1BC = 0;
            break;
        }

        case 21:
        {
            int cosineValue;
            int sineValue;

            if (g_Spyro.m_0x58 != 9) {
                if (g_Spyro.m_0x58 == 11 ||
                    g_Spyro.m_0x58 == 12) {

                    func_80050720(
                        ((unsigned char *)g_SoundTablePtr)[7],
                        0,
                        0);

                    VecCopy(
                        &stack.collisionPosition,
                        &g_Spyro.m_Position);

                    stack.collisionPosition.z += 0x400;

                    stack.collisionPosition.z = func_8003EE84(
                        &stack.collisionPosition, 0x800);

                    if (stack.collisionPosition.z != 0 &&
                        collData.D_8006ABA4 != 0 &&
                        D_800670FC != nullptr) {

                        callbackArgument.value = 0;

                        D_800670FC(
                            6,
                            0x2E,
                            &stack.collisionPosition,
                            callbackArgument.value);

                        D_800670FC(
                            4,
                            0x29,
                            &stack.collisionPosition,
                            callbackArgument.value);
                    }

                    g_Spyro.m_0x54 = 3;
                } else {
                    g_Spyro.m_0x54 = 0;
                }

                g_Spyro.m_0x58 = 4;
                g_Spyro.m_0x138 = 0x20000;

                g_Spyro.m_SmoothedMovementSpeed = VecMagnitude(
                    &g_Spyro.m_Vector_0xA0, 0);

                if (g_Spyro.m_SmoothedMovementSpeed < 0x800) {
                    g_Spyro.m_SmoothedMovementSpeed = 0x800;

                    // Preserve the signed 16-bit lookup value before halving it.
                    cosineValue = D_80061C58[g_Spyro.m_Rotation_0x0C.yaw];
                    g_Spyro.m_Vector_0x94.x = (short)cosineValue >> 1;

                    sineValue = D_80061BD8[g_Spyro.m_Rotation_0x0C.yaw];
                    g_Spyro.m_Vector_0x94.y = (short)sineValue >> 1;
                } else {
                    VecCopy(
                        &g_Spyro.m_Vector_0x94,
                        &g_Spyro.m_Vector_0xA0);
                }

                g_Spyro.m_MovementSpeed = 0x1800;
                g_Spyro.m_0x1BC = 0;
                g_Spyro.m_0x14C = 0;

                break;
            }

            g_Spyro.m_0x138 = 0x60000;
            g_Spyro.m_0x54 = 0;

            g_Spyro.m_0x1BC = 0;
            g_Spyro.m_0x14C = 0;
            break;
        }

        case 31:
        {
            g_Spyro.m_0x58 = 8;
            g_Spyro.m_0x54 = 0;

            func_8002DB08(0xC00);

            g_Spyro.m_0x1BC = 1;
            break;
        }

        case 46:
        {
            g_Spyro.m_0x58 = 0xF;
            g_Spyro.m_0x54 = 0;

            VecNull(&g_Spyro.m_Vector_0x94);

            g_Spyro.m_Vector_0x94.z = 0x800;
            g_Spyro.m_0x1BC = 0;
            g_Spyro.m_0x138 = 0x20000;
            break;
        }

        default:
            if (D_800670A8 != nullptr) {
                D_800670A8(state);
            }
            break;
    }

    // Clear per-update fields and record the selected state.
    g_Spyro.m_0x1BE = 0;
    g_Spyro.m_0x1C0 = 0;
    g_Spyro.m_Vector_0x1C8.y = 0;

    g_Spyro.m_0x50 = state;

    previousFrame = g_Spyro.m_0x5C;
    g_Spyro.m_0x5C = 0;
    g_Spyro.m_0x60 = previousFrame;
}

// https://decomp.me/scratch/ZnGK7
//INCLUDE_ASM("asm/nonmatchings/spyroupdate", func_80035D38);
void func_80035D38(void) {
    CallbackArgument callbackArgument;

    if ((g_Spyro.m_0x20C & 0x8000) != 0) {
        return;
    }

    switch (g_Spyro.m_0x50) {
    case 0:
    {
        unsigned int currentState;

        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0) {
            if (D_80066F90 != 0x3E ||
                func_8002B078(g_Spyro.m_0x114) != 4) {

                func_800351D8(5);
                break;
            }
        }

        if (func_8002B078(g_Spyro.m_0x114) == 4) {
            if (g_Pad.dpadPressed != 0) {
                break;
            }

            func_800351D8(9);
            break;
        }

        if (g_Spyro.m_0xC0 >= 4 ||
            g_Spyro.m_0xEC >= 0x17) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(12);
            break;
        }

        if (ABS(g_Spyro.m_0xB0) >= 0x11 ||
            ((g_Pad.state.held & 0xF) != 3 &&
             g_Spyro.m_MovementSpeed != 0)) {

            func_800351D8(1);
            break;
        }

        if (g_Camera.m_CameraMode == 7 ||
            g_Spyro.m_0x240 != 0) {

            if (g_Spyro.m_0x50 == 0) {
                break;
            }

            func_800351D8(0);

            if (D_80062868[g_Spyro.m_0x1C] >= 0x60) {
                g_Spyro.m_0x14 = g_Spyro.m_0x15;
                g_Spyro.m_animationFrame_0x16 = g_Spyro.m_0x17;
            }

            /* Preserve the current state before updating its related fields. */
            g_Spyro.m_0x17 = 0;
            currentState = g_Spyro.m_0x50;
            g_Spyro.m_0x1C = 0x71;
            g_Spyro.m_0x1F0 = 0;
            g_Spyro.m_0x15 = currentState;
            g_Spyro.m_0x1EC = currentState;

        } else if (g_Spyro.m_0x104 != 0) {
            func_800351D8(14);
        } else {
            func_80032C34();
        }

        break;
    }

    case 1:
    {
        int columnIndex;

        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0) {
            func_800351D8(5);
            break;
        }

        if (g_Spyro.m_0xC0 >= 4 ||
            g_Spyro.m_0xEC >= 0x17) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(12);
            break;
        }

        if (g_Spyro.m_0x5C < 0x10) {
            break;
        }

        if (g_Pad.dpadPressed != 0 && g_Spyro.m_SmoothedMovementSpeed == 0) {
            func_800351D8(0);
            break;
        }

        if ((g_Pad.state.held & 0xF) == 3 &&
            g_Spyro.m_0x14C >= 0x10) {

            func_800351D8(0);
            break;
        }

        if (g_Spyro.m_MovementVectorMagnitude < 0x781) {
            break;
        }

        columnIndex = g_Spyro.m_0x114 >> 6;
        func_800506AC(0, D_800602B4[D_80066F54][columnIndex], 0);

        g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;
        func_800351D8(0x16);
        break;
    }

    case 2:
    {
        int columnIndex;

        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0) {
            func_800351D8(5);
            break;
        }

        if (g_Spyro.m_0xC0 >= 4 ||
            g_Spyro.m_0xEC >= 0x17) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(12);
            break;
        }

        if (g_Spyro.m_MovementSpeed == 0) {
            func_800351D8(3);
            break;
        }

        if (AngleDistance12Bit(
                g_Spyro.m_CameraRelativeMovementAngle,
                g_Spyro.m_Vector_0x64.z) >= 0x501) {

            func_800351D8(4);
            break;
        }

        if (g_Spyro.m_MovementVectorMagnitude >= 0xC80) {
            break;
        }

        columnIndex = g_Spyro.m_0x114 >> 6;

        func_800506AC(
            0,
            D_800602B4[D_80066F54][columnIndex],
            0);

        g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;
        func_800351D8(0x16);
        break;
    }

    case 3:
        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0) {
            func_800351D8(5);
            break;
        }

        if (g_Spyro.m_0xC0 >= 4) {
            func_800351D8(6);
            break;
        }

        if (g_Spyro.m_0xEC >= 0x17) {
            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(0xC);
            break;
        }

        if (g_Spyro.m_MovementSpeed != 0) {
            if (g_Spyro.m_0x5C < 0x12) {
                if (AngleDistance12Bit(
                        g_Spyro.m_CameraRelativeMovementAngle,
                        g_Spyro.m_Vector_0x64.z) >= 0x501) {

                    func_800351D8(4);
                    break;
                }
            }

            /* Select the next state using the B8 thresholds. */
            if (g_Spyro.m_SmoothedMovementSpeed >= 0xF01) {
                func_800351D8(2);
            } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x781) {
                func_800351D8(0x16);
            } else {
                func_800351D8(1);
            }

        } else {
            if (g_Spyro.m_SmoothedMovementSpeed == 0) {
                func_800351D8(0);
            }
        }

        break;

    case 4:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0) {
            func_800351D8(5);
            break;
        }

        if (g_Spyro.m_0xC0 >= 4 ||
            g_Spyro.m_0xEC >= 0x17) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(12);
            break;
        }

        if (g_Spyro.m_0x5C < 0x25) {
            break;
        }

        if (g_Pad.dpadPressed != 0) {
            func_800351D8(0);
            break;
        }

        func_800351D8(1);

        g_Spyro.m_SmoothedMovementSpeed = 0x780;
        g_Spyro.m_0xB0 = 0;
        break;
    }

    case 5:
    {
        int collisionResult;
        int initialState;

        if (func_8002B0B8() != 0) {
            break;
        }

        if (g_Spyro.m_0x58 == 0xD) {
            if ((g_Pad.state.pressed & 0x40) != 0) {
                g_Spyro.m_0x1BE = 1;
            }

            /* Check the three-dimensional movement dot product. */
            if (g_Spyro.m_0xC0 == 0 &&
                g_Spyro.m_0x5C >= 0x10 &&
                g_Spyro.m_0xEC < 0x17 &&
                (g_Spyro.m_Vector_0xD4.x * g_Spyro.m_Vector_0x94.x +
                 g_Spyro.m_Vector_0xD4.y * g_Spyro.m_Vector_0x94.y +
                 g_Spyro.m_Vector_0xD4.z * g_Spyro.m_Vector_0x94.z) < 0) {

                func_800351D8(0);
                break;
            }

            if (g_Spyro.m_0x54 != 1) {
                break;
            }

            if (func_8002D328(4) != 0) {
                func_800351D8(0x2F);
                break;
            }

            if (g_Spyro.m_0x1BE != 0) {
                func_800351D8(0x10);
                break;
            }

            if (g_Spyro.m_0x5C >= 0x41) {
                func_800351D8(6);
            }

            break;
        }

        if (g_Spyro.m_0x1BD != 0 &&
            (g_Pad.state.pressed & 0x40) != 0) {

            g_Spyro.m_0x1BE = 1;
        }

        /* Check the three-dimensional movement dot product. */
        if (g_Spyro.m_0xC0 == 0 &&
            g_Spyro.m_0x5C >= 0x10 &&
            g_Spyro.m_0xEC < 0x17 &&
            (g_Spyro.m_Vector_0xD4.x * g_Spyro.m_Vector_0x94.x +
             g_Spyro.m_Vector_0xD4.y * g_Spyro.m_Vector_0x94.y +
             g_Spyro.m_Vector_0xD4.z * g_Spyro.m_Vector_0x94.z) < 0) {

            if (g_Spyro.m_MovementSpeed != 0) {
                if (g_Spyro.m_SmoothedMovementSpeed >= 0xF01) {
                    func_800351D8(2);
                } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x781) {
                    func_800351D8(0x16);
                } else {
                    func_800351D8(1);
                }

            } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x780) {
                func_800351D8(3);
            } else {
                func_800351D8(0);
            }

            func_80050720(
                ((unsigned char *)g_SoundTablePtr)[0x12],
                0,
                0);

            break;
        }

        if (g_Spyro.m_Vector_0x1C8.x != 0) {
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            if (g_Spyro.m_Vector_0xA0.z > 0) {
                g_Spyro.m_Vector_0xA0.z = 0;
            }

            func_800351D8(0x15);

        } else if ((g_Pad.state.pressed & 0x10) != 0 &&
                   D_8006468A != 0) {

            collisionResult = func_8003EE84(
                &g_Spyro.m_Position,
                0x364);

            if (collisionResult == 0) {
                func_800351D8(0x2E);
            }
        }

        if (g_Spyro.m_0x1BD != 0 &&
            g_Spyro.m_0x1BE != 0) {

            if (g_Spyro.m_0x54 == 1) {
                func_800351D8(0x10);
            }

            break;
        }

        /* Save the state before the function that may change it. */
        initialState = g_Spyro.m_0x54;

        if (initialState != 1) {
            break;
        }

        if (func_8002D328(4) != 0) {
            func_800351D8(0x2F);
            break;
        }

        if (g_Spyro.m_0x54 != initialState) {
            break;
        }

        if (g_Spyro.m_Vector_0xA0.z < -0x1900 ||
            g_Spyro.m_0x5C >= 0x79) {

            func_800351D8(6);
        }

        break;
    }

    case 6:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0 &&
            g_Spyro.m_0x1BD != 0) {

            g_Spyro.m_0x1BE = 1;
        }

        if (g_Spyro.m_0xC0 == 0 &&
            g_Spyro.m_0xEC < 0x17) {

            if (g_Spyro.m_MovementSpeed != 0) {
                if (g_Spyro.m_SmoothedMovementSpeed >= 0xF01) {
                    func_800351D8(2);
                } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x781) {
                    func_800351D8(0x16);
                } else {
                    func_800351D8(1);
                }

            } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x780) {
                func_800351D8(3);
            } else {
                func_800351D8(0);
            }

            if (D_800670FC != nullptr) {
                callbackArgument.value = 2;
                D_800670FC(8, 0x21, nullptr, callbackArgument);
            }

            func_80050720(
                ((unsigned char *)g_SoundTablePtr)[0x12],
                0,
                0);

            if (g_Spyro.m_0x60 >= 0x18) {
                g_Pad.unk3[3] = 0x78;
                g_Pad.unk3[2] = 0xF;
            }

            break;
        }

        if (g_Spyro.m_0x54 != 3 &&
            func_8002D328(4) != 0) {

            func_800351D8(0x2F);
            break;
        }

        if (g_Spyro.m_0x1BE != 0 &&
            g_Spyro.m_0x5C >= 0x1F) {

            func_800351D8(0x10);
        }

        break;
    }

    case 7:
    {
        if (func_8002B0B8() == 0) {
            func_800351D8(0);
        }

        break;
    }

    case 12:
    {
        int firstProduct;
        int secondProduct;
        int dotProduct;

        if (func_8002B228() != 0) {
            break;
        }

        if ((g_Pad.state.held & 0xC0) == 0xC0) {
            if (g_Spyro.m_0xEC >= 0xC) {
                /* First two-dimensional dot product. */
                firstProduct =
                    g_Spyro.m_Vector_0xD4.x *
                    g_Spyro.m_Vector_0x94.x;

                secondProduct =
                    g_Spyro.m_Vector_0xD4.y *
                    g_Spyro.m_Vector_0x94.y;

                dotProduct = firstProduct + secondProduct;

                if (dotProduct >= 0) {
                    func_800351D8(0x15);

                    func_80050720(
                        ((unsigned char *)g_SoundTablePtr)[0x22],
                        0,
                        0);

                    g_Spyro.m_0xC0++;
                    g_Spyro.m_Vector_0x94.z = 0xDC0;
                    break;
                }

            } else {
                func_800351D8(0x15);

                func_80050720(
                    ((unsigned char *)g_SoundTablePtr)[0x22],
                    0,
                    0);

                g_Spyro.m_0xC0++;
                g_Spyro.m_Vector_0x94.z = 0xDC0;
                break;
            }
        }

        if (g_Spyro.m_0xC0 >= 4) {
            func_800351D8(0x15);
        } else {
            if (g_Spyro.m_0xEC >= 0x17) {
                /* Second two-dimensional dot product. */
                firstProduct =
                    g_Spyro.m_Vector_0xC8.x *
                    g_Spyro.m_Vector_0x94.x;

                secondProduct =
                    g_Spyro.m_Vector_0xC8.y *
                    g_Spyro.m_Vector_0x94.y;

                dotProduct = firstProduct + secondProduct;

                if (dotProduct < 0) {
                    func_800351D8(6);
                    break;
                }
            }
        }

        if (g_Spyro.m_0x5C >= 0xD &&
            (g_Pad.state.held & 0x80) == 0) {

            func_800351D8(2);
            break;
        }

        if (g_Spyro.m_SmoothedMovementSpeed >= 0xC81 &&
            (g_Spyro.m_MovementVectorMagnitude << 1) < g_Spyro.m_SmoothedMovementSpeed) {

            func_800351D8(0xD);
            break;
        }

        if (g_Spyro.m_Vector_0x1C8.y != 0) {
            func_800351D8(0x3D);
        }

        break;
    }

    case 13:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        if (g_Spyro.m_0x5C >= 0x11 &&
            (g_Spyro.m_0xC0 != 0 ||
             g_Spyro.m_0xEC >= 0x17)) {

            func_800351D8(6);
            break;
        }

        if (g_Spyro.m_0x5C >= 0x29) {
            func_800351D8(0);
        }

        break;
    }

    case 14:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0) {
            func_800351D8(5);
            break;
        }

        if (g_Spyro.m_0xC0 >= 4 ||
            g_Spyro.m_0xEC >= 0x17) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(12);
            break;
        }

        if (g_Camera.m_CameraMode == 7) {
            func_800351D8(0);
            break;
        }

        if (g_Pad.dpadPressed == 0) {
            func_800351D8(1);
            break;
        }

        if (g_Spyro.m_0x104 != 0) {
            break;
        }

        if (g_Spyro.m_0x5C >= 0x1F) {
            func_800351D8(0);
        }

        break;
    }

    case 15:
    {
        if (g_Spyro.m_0x5C < 0x19) {
            break;
        }

        if (g_Spyro.m_Timer < 0) {
            func_800351D8(0x1F);
            break;
        }

        if (g_Spyro.m_0x14C == 0xA) {
            func_800351D8(0x2C);
            break;
        }

        if ((unsigned int)(g_Spyro.m_0x14C - 0xB) < 2) {
            func_800351D8(0x29);
            break;
        }

        if (g_Spyro.m_0xC0 == 0) {
            func_800351D8(0);
        } else {
            func_800351D8(6);
        }

        break;
    }

    case 16:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        if (g_Spyro.m_0xC0 == 0) {
            if (g_Spyro.m_0xEC >= 0x17) {
                func_800351D8(6);
                break;
            }

            if (g_Spyro.m_MovementSpeed > 0) {
                /* Select the next state using the B8 thresholds. */
                if (g_Spyro.m_SmoothedMovementSpeed >= 0xF01) {
                    func_800351D8(2);
                } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x781) {
                    func_800351D8(0x16);
                } else {
                    func_800351D8(1);
                }

            } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x780) {
                func_800351D8(3);
                break;
            } else {
                func_800351D8(0);
                break;
            }

            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(0x15);
            break;
        }

        if (func_8002D328(4) != 0) {
            func_800351D8(0x2F);
            break;
        }

        if (g_Spyro.m_UpdateCounter == 0 ||
            g_Spyro.m_MovementVectorMagnitude < 0x400) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.pressed & 0x10) != 0) {
            func_800351D8(0x11);
            break;
        }

        if (g_Spyro.m_0x1C4 != 0) {
            func_800351D8(0x21);
            break;
        }

        if (g_Spyro.m_Vector_0xA0.z > 0 &&
            g_Spyro.m_0x5C >= 0x11) {

            func_800351D8(6);
            break;
        }

        if (g_Spyro.m_SmoothedMovementSpeed >= 0xC80 ||
            g_Spyro.m_0x5C < 0x11) {

            break;
        }

        func_800351D8(0x18);
        break;
    }

    case 17:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        /* Check the three-dimensional movement dot product. */
        if (g_Spyro.m_0xC0 == 0 &&
            g_Spyro.m_0x5C >= 0x10 &&
            g_Spyro.m_0xEC < 0x17 &&
            (g_Spyro.m_Vector_0xD4.x * g_Spyro.m_Vector_0x94.x +
             g_Spyro.m_Vector_0xD4.y * g_Spyro.m_Vector_0x94.y +
             g_Spyro.m_Vector_0xD4.z * g_Spyro.m_Vector_0x94.z) < 0) {

            if (g_Spyro.m_MovementSpeed == 0) {
                if (g_Spyro.m_SmoothedMovementSpeed >= 0x780) {
                    func_800351D8(3);
                    break;
                } else {
                    func_800351D8(0);
                    break;
                }

            } else {
                if (g_Spyro.m_SmoothedMovementSpeed >= 0xF01) {
                    func_800351D8(2);
                } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x781) {
                    func_800351D8(0x16);
                } else {
                    func_800351D8(1);
                }

                break;
            }
        }

        if ((g_Pad.state.pressed & 0x10) != 0 &&
            D_8006468A != 0) {

            func_800351D8(0x2E);
            break;
        }

        if (func_8002D328(4) != 0) {
            func_800351D8(0x2F);
            break;
        }

        if (g_Spyro.m_Vector_0xA0.z < -0x1900 ||
            g_Spyro.m_0x5C >= 0x79) {

            func_800351D8(6);
        }

        break;
    }

    case 21:
    {
        if (func_8002B228() != 0) {
            break;
        }

        if (g_Spyro.m_0x1BD != 0 &&
            (g_Pad.state.pressed & 0x40) != 0) {

            g_Spyro.m_0x1BE = 1;
        }

        if (g_Spyro.m_0x54 != 3) {
            /* Check the two-dimensional dot product. */
            if (g_Spyro.m_0xEC >= 0x17 &&
                (g_Spyro.m_Vector_0x94.x * g_Spyro.m_Vector_0xD4.x +
                 g_Spyro.m_Vector_0x94.y * g_Spyro.m_Vector_0xD4.y) < 0) {

                func_800351D8(0xD);
                break;
            }

            if (g_Spyro.m_0x54 != 3 &&
                g_Spyro.m_SmoothedMovementSpeed >= 0xC81 &&
                (g_Spyro.m_MovementVectorMagnitude << 1) < g_Spyro.m_SmoothedMovementSpeed) {

                func_800351D8(0xD);
                break;
            }
        }

        if (g_Spyro.m_0xC0 == 0 &&
            g_Spyro.m_0x5C >= 5) {

            if (g_Spyro.m_0x58 == 9) {
                func_800351D8(0x3D);
                break;
            } else {
                func_800351D8(0xC);
                break;
            }
        }

        if (g_Spyro.m_0x1BE != 0 &&
            g_Spyro.m_Vector_0x94.z < 0) {

            func_800351D8(0x10);
            break;
        }

        if (g_Spyro.m_0x14C >= 9 &&
            g_Spyro.m_0x58 == 4) {

            if (g_Spyro.m_0x1BE != 0) {
                func_800351D8(0x10);
            } else {
                func_800351D8(6);
                g_Spyro.m_0x5C = 0x1F;
            }

            break;
        }

        if (g_Spyro.m_0x58 != 9 &&
            g_Spyro.m_Vector_0x1C8.y != 0) {

            func_800351D8(0x19);
        }

        break;
    }

    case 22:
    {
        int firstColumnIndex;
        int secondColumnIndex;

        if (func_8002B0B8() != 0) {
            break;
        }

        if ((g_Pad.state.pressed & 0x40) != 0) {
            func_800351D8(5);
            break;
        }

        if (g_Spyro.m_0xC0 >= 4 ||
            g_Spyro.m_0xEC >= 0x17) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(12);
            break;
        }

        if (g_Spyro.m_MovementVectorMagnitude >= 0xF01 &&
            g_Spyro.m_0x5C >= 0x10) {

            firstColumnIndex = g_Spyro.m_0x114 >> 6;

            func_800506AC(
                0,
                D_800602B4[D_80066F54][firstColumnIndex],
                0);

            g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;
            func_800351D8(2);
            break;
        }

        if (g_Spyro.m_MovementVectorMagnitude < 0x640) {
            if (g_Spyro.m_0x5C >= 0x10) {
                secondColumnIndex = g_Spyro.m_0x114 >> 6;

                func_800506AC(
                    0,
                    D_800602B4[D_80066F54][secondColumnIndex],
                    0);

                g_Spyro.m_0x278 = g_Spyro.m_animationFrame_0x16;
                func_800351D8(1);
            }
        }

        break;
    }

    case 24:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        if (g_Spyro.m_0xC0 == 0) {
            if (g_Spyro.m_0xEC >= 0x17) {
                func_800351D8(6);
                break;
            }

            if (g_Spyro.m_MovementSpeed > 0) {
                if (g_Spyro.m_SmoothedMovementSpeed >= 0xF01) {
                    func_800351D8(2);
                } else if (g_Spyro.m_SmoothedMovementSpeed >= 0x781) {
                    func_800351D8(0x16);
                } else {
                    func_800351D8(0x1);
                }

            } else if (g_Spyro.m_SmoothedMovementSpeed < 0x780) {
                func_800351D8(0);
            } else {
                func_800351D8(3);
            }

            break;
        }

        if ((g_Pad.state.held & 0x80) != 0) {
            func_800351D8(0x15);
            break;
        }

        if (func_8002D328(4) != 0) {
            func_800351D8(0x2F);
            break;
        }

        if (g_Spyro.m_UpdateCounter == 0 ||
            g_Spyro.m_MovementVectorMagnitude < 0x400) {

            func_800351D8(6);
            break;
        }

        if ((g_Pad.state.pressed & 0x10) != 0) {
            func_800351D8(0x11);
            break;
        }

        if (g_Spyro.m_0x1C4 != 0) {
            func_800351D8(0x21);
            break;
        }

        if (g_Spyro.m_Vector_0xA0.z > 0 &&
            g_Spyro.m_0x5C >= 0x11) {

            func_800351D8(6);
            break;
        }

        if (g_Spyro.m_SmoothedMovementSpeed >= 0xF01) {
            func_800351D8(0x10);
        }

        break;
    }

    case 31:
    {
        if (g_Spyro.m_0x5C >= 0x65) {
            func_80032E74();
        }

        break;
    }

    case 46:
    {
        if (func_8002B0B8() != 0) {
            break;
        }

        if (g_Spyro.m_0x54 == 2) {
            func_800351D8(0);
            break;
        }

        if (g_Spyro.m_0x5C >= 0x3D) {
            func_800351D8(6);
        }

        break;
    }

    default:
        if (D_80067010 != nullptr) {
            D_80067010();
        }

        break;
    }
}
