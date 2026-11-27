#include "types.h"
extern u8 data_0211d36c[];
extern u8 *data_02131168;
extern void ScriptVm_ReadArguments(u32 a, u8 *fmt, u32 *p);
extern void func_020c3940(u8 *g, u32 a);
s32 ScriptBuiltin_QueueAiUnitTurn(u32 o)
{
    u32 x;
    ScriptVm_ReadArguments(o, data_0211d36c, &x);
    func_020c3940(data_02131168, (u8)x);
    return 2;
}
