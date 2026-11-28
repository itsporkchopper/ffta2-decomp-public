#include "types.h"
extern char abs_fffffa24[];
u32 UiObj_GetPostRenderEffectDepth(u8 *object)
{
    if (object != 0) {
        return *(u32 *)(object + 0x74) + (u32)abs_fffffa24;
    }
    return 0;
}
