#include "types.h"

void UiList_SetItemDrawCallback(u8 *o, u32 v)
{
    if (o != 0) {
        *(u32 *)(o + 0xc8) = v;
    }
}
