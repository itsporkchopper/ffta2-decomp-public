#include "types.h"
extern u8 *Battle_GetContext(void);
extern void Battle_ClearArrowFrameAndInstances(void);
extern s32 BattleVisual_GetArrowDirectionBetweenPoints(u32, u32, u32, u32);
extern void BattleVisual_LoadArrowFrame(u8 *, s32, u32, u32);
void Battle_LoadArrowFrameFromWorldPositions(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    s32 r;
    Battle_ClearArrowFrameAndInstances();
    if (e != 0) {
        r = -1;
    } else {
        r = BattleVisual_GetArrowDirectionBetweenPoints(a, b, c, d);
    }
    {
        u8 *p = Battle_GetContext();
        BattleVisual_LoadArrowFrame(p + 0xc5e0, r, f, *(u32 *)(*(u8 **)(Battle_GetContext() + 0xc454) + 8));
    }
}
