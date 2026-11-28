#include "types.h"
typedef struct { u8 pad[0xc0]; void *f0c0; } H;
extern const char gScriptBuiltinEnsureUnitTileSearchRequestArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern H *UnitActor_FindByUnit(u8 *a, s32 b);
extern void Map_GetTileDimensions(u8 *a, u8 *b);
extern void *Battle_AllocateTileSearchRequest(u8 a, u8 b);
extern void Battle_InitializeTileSearchRequestFromUnit(void *p, s32 x);
extern u8 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern void Battle_EnqueueTileSearchRequest(void *p);
s32 ScriptBuiltin_EnsureUnitTileSearchRequest(void *self, u32 functionId)
{
    s32 x;
    u8 a, b;
    H *h;
    ScriptVm_ReadArguments(self, gScriptBuiltinEnsureUnitTileSearchRequestArgumentFormat, &x);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, x);
    if (h != 0) {
        if (h->f0c0 != 0) return 2;
        Map_GetTileDimensions(&a, &b);
        h->f0c0 = Battle_AllocateTileSearchRequest(a, b);
        Battle_InitializeTileSearchRequestFromUnit(h->f0c0, x);
        ((u8 *)h->f0c0)[0x12] = Unit_GetBattleSlotProperty(x, 0x2e);
        ((u8 *)h->f0c0)[0x13] = Unit_GetBattleSlotProperty(x, 0x2f);
        Battle_EnqueueTileSearchRequest(h->f0c0);
    }
    return 2;
}
