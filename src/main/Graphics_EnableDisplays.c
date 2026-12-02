#include "types.h"

extern void Graphics_RequestSwapAndWaitForVBlankCount(u32 requestedVBlankCount);
extern void GX_DispOn(void);

void Graphics_EnableDisplays(void)
{
    Graphics_RequestSwapAndWaitForVBlankCount(1);
    GX_DispOn();
    *(vu32 *)0x04001000 |= 0x10000;
}
