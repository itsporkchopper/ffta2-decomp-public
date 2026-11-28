#include "types.h"

s32 UiList_GetTopRowStartIndex(u8 *o)
{
    return *(s16 *)(o + 0x9e) * *(s16 *)(o + 0xa6);
}
