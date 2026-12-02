#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 Unit_GetProperty(u32, u32);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern void UnitActor_Release();
extern void Unit_RemoveFromBattle();
static inline BOOL f8(u32 a) { return (Unit_GetProperty(a, 8) & 8) != 0; }
void Unit_RemoveFromBattleWithActor(u32 unit)
{
    u8 *p = &Battle_GetContext()->spriteResourceCache.unk_0000[0x1b8];
    u32 unitActor;
    if (f8(unit)) {
        unitActor = UnitActor_FindByUnit(p + 0x9c00, unit);
        if (unitActor != 0) UnitActor_Release(p + 0x9c00, unitActor);
    }
    Unit_RemoveFromBattle(unit);
}
