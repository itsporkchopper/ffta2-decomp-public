#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 UiWindow_GetFixedPointValueState(void);
extern void UiWindow_HideFixedPointValue(void);
void Battle_DisableCursorHeightWindow(void)
{
    Battle_GetContext()->battleFlags &= ~2;
    if (UiWindow_GetFixedPointValueState() == 6) return;
    if (UiWindow_GetFixedPointValueState() == 0) return;
    UiWindow_HideFixedPointValue();
}
