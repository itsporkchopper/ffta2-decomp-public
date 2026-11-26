#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 func_ov007_02133480(u32 a, u32 id, s32 flag);
extern u32 _fmul(u32 a, u32 b);
extern s32 _ffix(u32 a);
extern u32 _fflt(s32 a);

s32 ClanPub_CalculateAdjustedGrowthStage(u32 a, u32 id, s32 flag)
{
    s32 v = Unit_GetProperty(a, 0xe);
    u32 m = func_ov007_02133480(a, id, flag);
    return _ffix(_fmul(_fflt(v), m));
}
