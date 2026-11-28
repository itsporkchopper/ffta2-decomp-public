#include "types.h"

void ItemSelect_ClearCategoryFilterBit(u8 *selectionState, s32 categoryId)
{
    if (selectionState == 0) return;
    *(u16 *)(selectionState + 0x86) &= ~(1 << categoryId);
}
