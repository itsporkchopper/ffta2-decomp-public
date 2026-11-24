#include "types.h"

extern void func_02090384(void *b);
extern void *Unit_GetBattleSlotProperty(void *a, s32 b);
extern s32 func_020428e0(void *a, void *b);

s32 func_0205f3d4(void *a)
{
    u32 buf[3];
    func_02090384(buf);
    return func_020428e0(Unit_GetBattleSlotProperty(a, 0x45), buf);
}
