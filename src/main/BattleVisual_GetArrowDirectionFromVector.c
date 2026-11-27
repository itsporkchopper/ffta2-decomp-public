#include "types.h"
extern const u8 data_0211b198[];
extern s32 FX_Atan2Idx(s32, s32);
u8 BattleVisual_GetArrowDirectionFromVector(s32 a, s32 b)
{
    u32 r = (u16)(FX_Atan2Idx(b, a) + 0x800);
    return data_0211b198[r >> 12];
}
