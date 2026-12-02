#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void MenuGraphics_SetUnitStripScrollingEnabled(u32);
void Battle_SetUnitSelectionEnabled(u32 enabled)
{
    Battle_GetContext()->battleFlags &= ~1;
    if (enabled != 0) {
        Battle_GetContext()->battleFlags |= 1;
    }
    MenuGraphics_SetUnitStripScrollingEnabled((Battle_GetContext()->battleFlags & 1) != 0);
}
