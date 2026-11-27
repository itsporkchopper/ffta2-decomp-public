#include "types.h"

u32 MenuWidget_GetCurrentGridCellEntryId(u8 *s)
{
    s32 i;
    if (s == 0) return 0xffff;
    if (s[0x7c] != 10) return 0xffff;
    i = *(s16 *)(s + 0x704);
    if (i >= 400) return 0xffff;
    return *(u16 *)(s + 0x88 + i * 4);
}
