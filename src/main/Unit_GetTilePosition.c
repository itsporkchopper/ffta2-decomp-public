#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void UnitActor_GetTilePosition(u8 *, u8 *, u8 *);
void Unit_GetTilePosition(u32 a, u8 *b, u8 *c)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) {
        *b = Unit_GetBattleSlotProperty(a, 0x2e);
        *c = Unit_GetBattleSlotProperty(a, 0x2f);
        return;
    }
    UnitActor_GetTilePosition(r, b, c);
}
