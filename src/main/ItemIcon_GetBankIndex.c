#include "types.h"
s32 ItemIcon_GetBankIndex(u32 itemId)
{
    s32 v = itemId >> 8;
    if (v < 0) return 0;
    if (v > 2) return 2;
    return v;
}
