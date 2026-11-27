#include "types.h"

extern u32 MenuWidget_SelectGridEntryById(void *s, u32 id);

u32 MenuWidget_TrySelectGridEntryById(u8 *s, u32 id)
{
    if (s == 0) return 0;
    if (s[0x7c] != 10) return 0;
    return MenuWidget_SelectGridEntryById(s, id);
}
