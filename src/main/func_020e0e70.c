#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern u8 *UiTextPanel_FindInUseBySelectors(u32, u32);
s32 func_020e0e70(u32 a, u32 b)
{
    u8 *p;
    if (gUiWindows.f14 == 0) return -1;
    p = UiTextPanel_FindInUseBySelectors(a, b);
    if (p != 0) return *(s32 *)(p + 0x7c);
    return -1;
}
