#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32 unit);
extern s32 MenuGraphics_RefreshUnitStripFromCachedOrder(void);
extern void UnitSelection_WaitUntilIdle(void *self);
typedef struct { u8 pad[0xc]; void (*yield)(s32); } TaskYieldView;
void Battle_RefreshCurrentUnitStripAndWait(TaskYieldView *yieldContext)
{
    if (Battle_GetContext()->currentUnit == 0)
        return;
    if (Unit_IsEligibleForCurrentOrderSelection(Battle_GetContext()->currentUnit) == 0) {
        Battle_GetContext()->currentUnit = 0;
        return;
    }
w:
    if (MenuGraphics_RefreshUnitStripFromCachedOrder() == 0) {
        yieldContext->yield(1);
        goto w;
    }
    UnitSelection_WaitUntilIdle(yieldContext);
}
