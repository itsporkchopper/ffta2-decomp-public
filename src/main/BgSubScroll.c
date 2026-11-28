#include "types.h"

// linker-alias: gSubBgScrollX gSubBgScrollEnabled 4 .bss
// linker-alias: gSubBgScrollY gSubBgScrollEnabled 20 .bss
struct {
    u8 enabled[4];
    u32 x[4];
    u32 y[4];
} gSubBgScrollEnabled;

extern u32 gSubBgScrollX[4];
extern u32 gSubBgScrollY[4];


#pragma opt_strength_reduction off
void Bg_EnableAllSubScroll(void)
{
    s32 i = 0;
    goto cond;
body:
    gSubBgScrollEnabled.enabled[i] = 1;
    i++;
cond:
    if (i < 4) goto body;
}

extern void Graphics_FlushPendingScreenBrightness(void);

#pragma opt_strength_reduction off
void Bg_ApplySubScrollRegisters(void)
{
    s32 i;

    Graphics_FlushPendingScreenBrightness();
    i = 0;
    goto cond;
body:
    if (gSubBgScrollEnabled.enabled[i] != 0) {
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


#pragma opt_strength_reduction reset

void Bg_SetSubScrollEnabled(s32 i, u8 subScrollEnabled)
{
    gSubBgScrollEnabled.enabled[i] = subScrollEnabled;
}


void Bg_SetSubScroll(s32 i, s32 a, s32 b)
{
    gSubBgScrollX[i] = a;
    gSubBgScrollY[i] = b;
}
