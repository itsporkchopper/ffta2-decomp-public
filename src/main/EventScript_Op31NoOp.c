#include "types.h"
extern void func_02096a50(u32, u32, s32);
s32 EventScript_Op31NoOp(void *o, u8 *p)
{
    func_02096a50(p[2], p[3], -1);
    return 0x10;
}
