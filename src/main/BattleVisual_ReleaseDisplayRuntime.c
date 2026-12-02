#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void BattleVisual_ReleaseDisplayResources(u8 *displayContext);
extern void Mem_Free(u8 *ptr);

void BattleVisual_ReleaseDisplayRuntime(void)
{
    if (Battle_GetContext()->displayRuntime == 0) return;
    BattleVisual_ReleaseDisplayResources(Battle_GetContext()->displayRuntime);
    Mem_Free(Battle_GetContext()->displayRuntime);
    Battle_GetContext()->displayRuntime = 0;
}
