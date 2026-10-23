#include "types.h"
extern u8 *func_02053150(s32 id);
extern void func_02056640(u8 *o, u32 i, s32 on);
void func_020566b0(s32 id, u32 i)
{
    u8 *o = func_02053150(id);
    if (o == 0) return;
    func_02056640(o, i, 0);
}
