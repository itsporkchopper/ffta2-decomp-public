#include "types.h"

typedef struct { u16 f0; u16 pad; s32 chan; } G;

extern G gGxDisplayState;
extern u16 gGxSavedDisplayMode[];

void func_02003500(void)
{
    u32 v = *(volatile u32 *)0x04000000;
    gGxDisplayState.f0 = 0;
    gGxSavedDisplayMode[0] = (v & 0x30000) >> 16;
    *(volatile u32 *)0x04000000 = v & ~0x30000;
}
