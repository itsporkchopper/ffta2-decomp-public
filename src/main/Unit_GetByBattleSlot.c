#include "types.h"

extern s32 func_020b58a8(s32 a);

s32 Unit_GetByBattleSlot(s32 a)
{
    if (a == -1) {
        return 0;
    }
    return func_020b58a8(a);
}
