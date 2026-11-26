#include "types.h"
extern u32 UiObj_SetHitTestEnabled(u32 a, u32 b);
u32 MenuWidget_SetNestedListHitTestEnabled(u8 *a, u32 b)
{
    return UiObj_SetHitTestEnabled(*(u32 *)(*(u8 **)(a + 0xb4) + 0x1d8), b != 0);
}
