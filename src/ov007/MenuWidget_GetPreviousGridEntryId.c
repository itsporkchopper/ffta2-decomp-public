#include "types.h"

extern u32 MenuWidget_FindAdjacentGridEntryByOrder(void *s, u32 f);

u32 MenuWidget_GetPreviousGridEntryId(u8 *s)
{
    if (s == 0) return 0xffff;
    if (s[0x7c] != 10) return 0xffff;
    return MenuWidget_FindAdjacentGridEntryByOrder(s, 1);
}
