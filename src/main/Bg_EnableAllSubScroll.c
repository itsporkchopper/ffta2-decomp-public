#include "types.h"

extern u8 gSubBgScrollEnabled[];

#pragma opt_strength_reduction off
void Bg_EnableAllSubScroll(void)
{
    s32 i = 0;
    goto cond;
body:
    gSubBgScrollEnabled[i] = 1;
    i++;
cond:
    if (i < 4) goto body;
}
