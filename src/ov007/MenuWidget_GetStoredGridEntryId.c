#include "types.h"

u32 MenuWidget_GetStoredGridEntryId(u8 *s)
{
    if (s == 0) return 0xffff;
    if (s[0x7c] != 10) return 0xffff;
    return *(u16 *)(s + 0x86);
}
