#include "types.h"
s32 ItemIcon_GetBankIndex(u32 a)
{
    s32 v = a >> 8;
    if (v < 0) return 0;
    if (v > 2) return 2;
    return v;
}
