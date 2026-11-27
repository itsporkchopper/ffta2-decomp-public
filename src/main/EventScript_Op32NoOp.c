#include "types.h"
extern void func_02096a54(u32, u32);
s32 EventScript_Op32NoOp(void *o, u8 *p)
{
    func_02096a54(p[2], p[3]);
    return 0x10;
}
