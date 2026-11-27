#include "types.h"
extern u8 *Battle_GetContext(void);
extern u32 Unit_GetProperty(u32, u32);
extern u32 UnitActor_FindByUnit();
extern void UnitActor_Release();
extern void Unit_RemoveFromBattle();
static inline BOOL f8(u32 a) { return (Unit_GetProperty(a, 8) & 8) != 0; }
void Unit_RemoveFromBattleWithActor(u32 a)
{
    u8 *p = Battle_GetContext() + 0x1b8;
    u32 r;
    if (f8(a)) {
        r = UnitActor_FindByUnit(p + 0x9c00, a);
        if (r != 0) UnitActor_Release(p + 0x9c00, r);
    }
    Unit_RemoveFromBattle(a);
}
