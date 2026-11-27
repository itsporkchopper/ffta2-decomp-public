#include "types.h"

extern s32 Unit_ResolveSelector(s32);
extern void func_0209703c(s32, s32, s32);
extern s32 EventScript_QueueUnitTurn(s32, s32);

s32 EventScript_SetUnitTilePositionAndTurn(s32 a, s32 x, s32 y, s32 c)
{
    s32 h = Unit_ResolveSelector(a);
    if (h == 0) {
        return 0;
    }
    func_0209703c(h, x, y);
    return EventScript_QueueUnitTurn(h, c);
}
