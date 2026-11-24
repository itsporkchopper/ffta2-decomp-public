#include "types.h"

u32 UiList_GetVisibleRowCount(u8 *o)
{
    if (o != 0) {
        return *(u8 *)(*(u8 **)(o + 0x7c) + 0x34);
    }
    return 0;
}
