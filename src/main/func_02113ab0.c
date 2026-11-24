#include "types.h"
extern s32 Inventory_GetOwnedCount(void);
s32 func_02113ab0(s32 a)
{
    if (Inventory_GetOwnedCount() <= 0) a = -1;
    return a;
}
