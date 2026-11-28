#include "pad.h"

typedef struct {
    u16 a;
    u8 cnt;
} C;
extern C gSoftResetControl;


u32 SoftReset_IsKeyComboHeld(void)
{
    if (Pad_GetHeld() == 0x30c) {
        if (++gSoftResetControl.cnt >= 10) {
            return 1;
        }
    } else {
        gSoftResetControl.cnt = 0;
    }
    return 0;
}
