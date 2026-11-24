#include "types.h"
typedef struct { u16 f0; u16 pad; s32 chan; } G;
extern G gGxDisplayState;
extern u16 gGxSavedDisplayMode[];
void func_0200353c(void)
{
    u32 m;
    gGxDisplayState.f0 = 1;
    m = gGxSavedDisplayMode[0];
    if (m != 0) {
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x30000) | (m << 16);
    } else {
        *(volatile u32 *)0x04000000 |= 0x10000;
    }
}
