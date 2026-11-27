#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *Mem_AllocHeap5Tail(s32 a);
extern void BattleVisual_LoadIndicatorDisplayResources(u8 *a, s32 b);

void BattleVisual_EnsureDisplayRuntime(s32 a)
{
    u8 *g;
    if (*(u8 **)(Battle_GetContext() + 0xc000 + 0x924) != 0) return;
    g = Battle_GetContext();
    *(u8 **)(g + 0xc000 + 0x924) = Mem_AllocHeap5Tail(0x6ec);
    BattleVisual_LoadIndicatorDisplayResources(*(u8 **)(Battle_GetContext() + 0xc000 + 0x924), a);
}
