#include "types.h"

u32 UiList_GetVisibleColumnCount(u8 *list)
{
    if (list != 0) {
        return *(u8 *)(*(u8 **)(list + 0x7c) + 0x35);
    }
    return 0;
}
