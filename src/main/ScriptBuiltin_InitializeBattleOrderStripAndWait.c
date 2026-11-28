#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern void Battle_ClearCurrentUnitSetMarker(void);
extern s32 MenuGraphics_InitializeBattleOrderUnitStrip(void);
extern u8 *Battle_GetContext(void);
extern void UnitSelection_WaitUntilIdle(u32 a);
s32 ScriptBuiltin_InitializeBattleOrderStripAndWait(void)
{
    s32 t;
    Battle_ClearCurrentUnitSetMarker();
    t = 1;
w:
    if (MenuGraphics_InitializeBattleOrderUnitStrip() == 0) {
        ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
        goto w;
    }
    UnitSelection_WaitUntilIdle(*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    return 2;
}
