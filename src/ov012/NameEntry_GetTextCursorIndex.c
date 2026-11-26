#include "types.h"

u32 NameEntry_GetTextCursorIndex(u8 *textSlots)
{
    return textSlots[0x87];
}
