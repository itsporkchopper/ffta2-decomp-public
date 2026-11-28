#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32 a); } BattleOrderStripWaitTaskPrefixView;
extern void Battle_ClearCurrentUnitSetMarker(void);
extern s32 MenuGraphics_InitializeBattleOrderUnitStrip(void);
extern u8 *Battle_GetContext(void);
extern void UnitSelection_WaitUntilIdle(u32 taskContextAddress);
s32 ScriptBuiltin_InitializeBattleOrderStripAndWait(void *vmContext, u32 functionId)
{
    s32 yieldDelay;
    Battle_ClearCurrentUnitSetMarker();
    yieldDelay = 1;
w:
    if (MenuGraphics_InitializeBattleOrderUnitStrip() == 0) {
        ((BattleOrderStripWaitTaskPrefixView *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->yieldCallback(yieldDelay);
        goto w;
    }
    UnitSelection_WaitUntilIdle(*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    return 2;
}
