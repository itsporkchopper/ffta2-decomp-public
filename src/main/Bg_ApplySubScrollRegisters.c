#include "types.h"

extern u8 gSubBgScrollEnabled[];
extern u32 gSubBgScrollX[];
extern u32 gSubBgScrollY[];
extern void Graphics_FlushPendingScreenBrightness(void);

#pragma opt_strength_reduction off
void Bg_ApplySubScrollRegisters(void)
{
    s32 i;

    Graphics_FlushPendingScreenBrightness();
    i = 0;
    goto cond;
body:
    if (gSubBgScrollEnabled[i] != 0) {
        switch (i) {
        case 0:
            *(vu32 *)0x04001010 = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        case 1:
            *(vu32 *)0x04001014 = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        case 2:
            *(vu32 *)0x04001018 = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        case 3:
            *(vu32 *)0x0400101c = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
}
