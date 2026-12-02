#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *Mem_AllocHeap5Tail(s32 size);
extern void BattleVisual_LoadIndicatorDisplayResources(u8 *displayContext, s32 yieldContext);

void BattleVisual_EnsureDisplayRuntime(s32 yieldContext)
{
    BattleContext *battleContext;
    if (Battle_GetContext()->displayRuntime != 0) return;
    battleContext = Battle_GetContext();
    battleContext->displayRuntime = Mem_AllocHeap5Tail(0x6ec);
    BattleVisual_LoadIndicatorDisplayResources(Battle_GetContext()->displayRuntime, yieldContext);
}
