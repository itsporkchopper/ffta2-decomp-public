#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
BOOL Battle_IsRuntimeIdleOrSpriteRequestsPending(void)
{
    if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) return 1;
    return Battle_GetContext()->runtimeActivityCount == 0;
}
