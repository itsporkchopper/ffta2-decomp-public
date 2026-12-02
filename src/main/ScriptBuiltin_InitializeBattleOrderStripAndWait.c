#include "battle_context.h"
extern void Battle_ClearCurrentUnitSetMarker(void);
extern s32 MenuGraphics_InitializeBattleOrderUnitStrip(void);
extern BattleContext *Battle_GetContext(void);
extern void UnitSelection_WaitUntilIdle(u32 taskContextAddress);
s32 ScriptBuiltin_InitializeBattleOrderStripAndWait(void *vmContext, u32 functionId)
{
    s32 yieldDelay;
    Battle_ClearCurrentUnitSetMarker();
    yieldDelay = 1;
w:
    if (MenuGraphics_InitializeBattleOrderUnitStrip() == 0) {
        Battle_GetContext()->task->yield(yieldDelay);
        goto w;
    }
    UnitSelection_WaitUntilIdle((u32)Battle_GetContext()->task);
    return 2;
}
