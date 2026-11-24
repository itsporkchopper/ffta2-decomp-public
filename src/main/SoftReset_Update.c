#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3;
} S;
extern S gSoftResetControl;

extern u32 SoftReset_IsKeyComboHeld(void);
extern void func_02113ddc(u32 a);
extern void OS_WaitVBlankIntr(void);
extern void func_02003500(void);
extern void OS_Sleep(u32 a);
extern void OS_ResetSystem(u32 a);

void SoftReset_Update(void)
{
    gSoftResetControl.f0 = SoftReset_IsKeyComboHeld();
    if (!(gSoftResetControl.f0 & 1)) {
        gSoftResetControl.f3 = 0;
    } else {
        if (++gSoftResetControl.f3 > 0x3c) {
            gSoftResetControl.f0 = gSoftResetControl.f0 & ~1;
            gSoftResetControl.f2 = 0;
            gSoftResetControl.f3 = 0;
        }
    }
    if (gSoftResetControl.f1 != 0) {
        return;
    }
    if (gSoftResetControl.f0 == 0) {
        return;
    }
    func_02113ddc(0);
    OS_WaitVBlankIntr();
    func_02003500();
    *(vu32 *)0x04001000 &= ~0x10000;
    OS_WaitVBlankIntr();
    OS_WaitVBlankIntr();
    OS_Sleep(300);
    OS_ResetSystem(*(u32 *)0x027ffc20 + 1);
}
