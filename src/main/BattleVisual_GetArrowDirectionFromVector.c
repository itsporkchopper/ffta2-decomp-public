#include "types.h"
const u8 gBattleVisualArrowDirectionByAngleSector[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7 };
extern s32 FX_Atan2Idx(s32, s32);
u8 BattleVisual_GetArrowDirectionFromVector(s32 a, s32 b)
{
    u32 r = (u16)(FX_Atan2Idx(b, a) + 0x800);
    return gBattleVisualArrowDirectionByAngleSector[r >> 12];
}
