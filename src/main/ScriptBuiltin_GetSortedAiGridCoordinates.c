#include "types.h"
extern u8 data_0211d3a4[];
extern u8 *data_02131168;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p, u32 *q, u32 **r);
extern u32 Array_GetSortedGridCoordinates(u8 *g, u32 a, u8 *b, u8 *c);
s32 ScriptBuiltin_GetSortedAiGridCoordinates(u8 *o)
{
    u32 *p, *q;
    u32 v;
    u8 b5, b4;
    ScriptVm_ReadArguments(o, data_0211d3a4, &v, (u32 *)&p, &q);
    *(u32 *)(o + 0x208) = Array_GetSortedGridCoordinates(data_02131168, v, &b5, &b4);
    *p = b5;
    *q = b4;
    return 2;
}
