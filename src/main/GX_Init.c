#include "types.h"

typedef struct { s32 f0; s32 chan; } GxDisplayState;

extern GxDisplayState gGxDisplayState;
extern u16 gGxSavedDisplayMode[];
extern void GX_InitGXState(void);
extern s32 OS_GetLockID(void);
extern void OS_Terminate(void);
extern void MI_DmaFill32(s32, u32, u32, u32);
extern void MIi_CpuClear32(u32, u32, u32);

void GX_Init(void)
{
    s32 lockId;

    *(volatile u16 *)0x04000304 |= 0x8000;
    *(volatile u16 *)0x04000304 = (*(volatile u16 *)0x04000304 & 0xfffffdf1) | 0xe | 0x200;
    *(volatile u16 *)0x04000304 |= 1;
    GX_InitGXState();
    if (gGxSavedDisplayMode[1] == 0) {
        do {
            lockId = OS_GetLockID();
            if (lockId == -3) {
                OS_Terminate();
            }
            gGxSavedDisplayMode[1] = lockId;
        } while (gGxSavedDisplayMode[1] == 0);
    }
    *(volatile u16 *)0x04000004 = 0;
    *(volatile u32 *)0x04000000 = 0;
    if (gGxDisplayState.chan != -1) {
        MI_DmaFill32(gGxDisplayState.chan, 0x04000008, 0, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        MI_DmaFill32(gGxDisplayState.chan, 0x04001000, 0, 0x70);
    } else {
        MIi_CpuClear32(0, 0x04000008, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        MIi_CpuClear32(0, 0x04001000, 0x70);
    }
    *(volatile u16 *)0x04000020 = 0x100;
    *(volatile u16 *)0x04000026 = 0x100;
    *(volatile u16 *)0x04000030 = 0x100;
    *(volatile u16 *)0x04000036 = 0x100;
    *(volatile u16 *)0x04001020 = 0x100;
    *(volatile u16 *)0x04001026 = 0x100;
    *(volatile u16 *)0x04001030 = 0x100;
    *(volatile u16 *)0x04001036 = 0x100;
}
