#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u8 pad[0xc728]; u8 f728[0xc90c - 0xc728]; void *vt; } G;
extern const char gScriptBuiltinTryProcessUnitTileInteractionsArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern G *Battle_GetContext(void);
extern u32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 BattleMapObject_HasEligibleFootprintInteraction(void *, u32, u32, s32);
extern void BattleMapObject_ProcessUnitTileInteractions(void *, s32, u32, u32, void *);
s32 ScriptBuiltin_TryProcessUnitTileInteractions(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinTryProcessUnitTileInteractionsArgumentFormat, &a);
    x = (u8)Unit_GetBattleSlotProperty(a, 0x2e);
    y = (u8)Unit_GetBattleSlotProperty(a, 0x2f);
    vmView->f208 = 0;
    if (BattleMapObject_HasEligibleFootprintInteraction(Battle_GetContext()->f728, x, y, a) != 0) {
        G *g;
        vmView->f208 = 1;
        g = Battle_GetContext();
        BattleMapObject_ProcessUnitTileInteractions(g->f728, a, x, y, Battle_GetContext()->vt);
    }
    return 2;
}
