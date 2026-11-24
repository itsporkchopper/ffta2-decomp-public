#include "types.h"
extern u8 data_0211d388[];
extern u8 *data_02131168;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p);
extern u32 func_020c3f30(u8 *g, u32 a);
s32 func_020c1498(u8 *o)
{
    u32 x;
    ScriptVm_ReadArguments(o, data_0211d388, &x);
    *(u32 *)(o + 0x208) = func_020c3f30(data_02131168, x);
    return 2;
}
