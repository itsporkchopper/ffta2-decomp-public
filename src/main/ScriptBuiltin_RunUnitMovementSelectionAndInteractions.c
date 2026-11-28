#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinRunUnitMovementSelectionAndInteractionsArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(u32 a);
extern void Battle_SetMovementTileInteractionResult();
extern s32 Battle_RunUnitMovementSelection(u8 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u32 g);
extern void Unit_GetTilePosition(s32 a, u8 *b, u8 *c);
extern void BattleMapObject_ProcessUnitTileInteractions(u8 *p, s32 a, s32 b, s32 c, u32 d);
extern void UnitActorManager_AdjustUnitOrderReadinessCost(u8 *p, s32 a);
extern void Battle_RefreshUnitOrderStripAndWait(u32 a);
s32 ScriptBuiltin_RunUnitMovementSelectionAndInteractions(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a, b, c, d, e, f;
    u8 x, y;
    u8 *g;
    ScriptVm_ReadArguments(self, gScriptBuiltinRunUnitMovementSelectionAndInteractionsArgumentFormat, &a, &b, &c, &d, &e, &f);
    Battle_RequestFirstCachedOrderUnitPreviewAndWait(*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    Battle_SetMovementTileInteractionResult(0);
    g = Battle_GetContext();
    self->f208 = Battle_RunUnitMovementSelection(g + 0x1b8 + 0x9c00, a, b, c, d, e, f, *(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    if (self->f208 != 0) {
        Unit_GetTilePosition(a, &x, &y);
        g = Battle_GetContext();
        BattleMapObject_ProcessUnitTileInteractions(g + 0x328 + 0xc400, a, x, y, *(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
        Battle_SetMovementTileInteractionResult();
        UnitActorManager_AdjustUnitOrderReadinessCost(Battle_GetContext() + 0x1b8 + 0x9c00, 0x1e);
        Battle_RefreshUnitOrderStripAndWait(*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    }
    return 2;
}
