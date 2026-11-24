#include "types.h"

extern u32 FX_GetSqrtResult(void);

u32 FX_Sqrt(s32 a)
{
    if (a <= 0) {
        return 0;
    }
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile u32 *)0x040002b8 = 0;
    *(volatile u32 *)0x040002bc = a;
    return FX_GetSqrtResult();
}
