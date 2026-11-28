#include "types.h"
typedef struct { u8 pad[8]; u8 f8; u8 f9; } T;
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinPlaceOrRepositionUnitArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern T *Unit_GetProperty(s32 a, s32 b);
extern void Unit_SetBattleDirectionIfAllowed(s32 a, s32 b);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 a);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *p, s32 a);
extern void Unit_PlaceInBattle(s32 a, s32 b, s32 c, s32 d);
extern void *UnitActor_GetOrCreateDefault(u8 *p, s32 a);
extern void UnitActor_SetAlpha(void *p, s32 a);
s32 ScriptBuiltin_PlaceOrRepositionUnit(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a, b, c, d, e, f;
    s32 id;
    void *p;
    s32 n, t;
    T *tt;
    ScriptVm_ReadArguments(self, gScriptBuiltinPlaceOrRepositionUnitArgumentFormat, &a, &b, &c, &d, &e, &f);
    id = a;
    if (id == 0) {
        self->f208 = 0;
        goto out;
    }
    if (UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, id) != 0) {
        tt = Unit_GetProperty(a, 1);
        tt->f8 = b;
        tt->f9 = c;
        Unit_SetBattleDirectionIfAllowed(a, (u8)d);
        UnitActor_SyncBattleSlotDirectionAndPlacement(a);
        t = 1;
    w1:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) {
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
            goto w1;
        }
    } else {
        Unit_PlaceInBattle(a, (u8)b, (u8)c, (u8)d);
        p = UnitActor_GetOrCreateDefault(Battle_GetContext() + 0x1b8 + 0x9c00, a);
        UnitActor_SetAlpha(p, 1);
        t = 1;
    w2:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0 || *(u32 *)(Battle_GetContext() + 0x3000 + 0xdd0) != 0) {
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
            goto w2;
        }
        n = t = 1;
        for (;;) {
            n += f;
            if (e <= n) break;
            UnitActor_SetAlpha(p, (u8)n);
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
        }
        UnitActor_SetAlpha(p, (u8)e);
    }
    self->f208 = 1;
out:
    return 2;
}
