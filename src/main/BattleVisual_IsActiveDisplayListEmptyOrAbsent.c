#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 BattleVisual_IsActiveDisplayListEmpty(u8 *displayContext);

s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void)
{
    if (Battle_GetContext()->displayRuntime == 0) return 1;
    return BattleVisual_IsActiveDisplayListEmpty(Battle_GetContext()->displayRuntime);
}
