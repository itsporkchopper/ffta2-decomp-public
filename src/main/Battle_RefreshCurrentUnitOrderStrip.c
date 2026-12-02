#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32);
extern void Battle_RebuildUnitOrderList(void *, u32);
extern void MenuGraphics_RecenterUnitOrderStrip(u32);
void Battle_RefreshCurrentUnitOrderStrip(s32 recenterStrip)
{
    if (Unit_IsEligibleForCurrentOrderSelection(Battle_GetContext()->currentUnit) == 0) {
        Battle_GetContext()->currentUnit = 0;
        return;
    }
    Battle_RebuildUnitOrderList(&Battle_GetContext()->actorManager, 0);
    if (recenterStrip == 0) return;
    MenuGraphics_RecenterUnitOrderStrip(0);
}
