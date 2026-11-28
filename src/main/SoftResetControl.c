#include "pad.h"

typedef struct {
    u8 comboReady;
    u8 inhibitMask;
    u8 heldPolls;
    u8 readyFrames;
    u8 tailStorage[4];
} SoftResetControl;

SoftResetControl gSoftResetControl = {0};

extern void MI_CpuFill8(void *, u32, u32);
extern void SoftReset_SetInhibit(u32);
extern void Sleep_SetEnabled(u32);
extern void OS_WaitVBlankIntr(void);
extern void GX_DispOff(void);
extern void OS_Sleep(u32);
extern void OS_ResetSystem(u32);

void SoftReset_Init(void)
{
    MI_CpuFill8(&gSoftResetControl, 0, 4);
    SoftReset_SetInhibit(0);
}

u32 SoftReset_IsKeyComboHeld(void)
{
    if (Pad_GetHeld() == 0x30c) {
        if (++gSoftResetControl.heldPolls >= 10) {
            return 1;
        }
    } else {
        gSoftResetControl.heldPolls = 0;
    }
    return 0;
}

void SoftReset_Update(void)
{
    gSoftResetControl.comboReady = SoftReset_IsKeyComboHeld();
    if (!(gSoftResetControl.comboReady & 1)) {
        gSoftResetControl.readyFrames = 0;
    } else {
        if (++gSoftResetControl.readyFrames > 0x3c) {
            gSoftResetControl.comboReady = gSoftResetControl.comboReady & ~1;
            gSoftResetControl.heldPolls = 0;
            gSoftResetControl.readyFrames = 0;
        }
    }
    if (gSoftResetControl.inhibitMask != 0) {
        return;
    }
    if (gSoftResetControl.comboReady == 0) {
        return;
    }
    Sleep_SetEnabled(0);
    OS_WaitVBlankIntr();
    GX_DispOff();
    *(vu32 *)0x04001000 &= ~0x10000;
    OS_WaitVBlankIntr();
    OS_WaitVBlankIntr();
    OS_Sleep(300);
    OS_ResetSystem(*(u32 *)0x027ffc20 + 1);
}

void SoftReset_ClearInhibit(u32 n)
{
    gSoftResetControl.inhibitMask = gSoftResetControl.inhibitMask & ~(1 << n);
}

void SoftReset_SetInhibit(u32 n)
{
    gSoftResetControl.inhibitMask = gSoftResetControl.inhibitMask | (1 << n);
}
