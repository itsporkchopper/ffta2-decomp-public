#include "types.h"
extern void *Unit_GetBattleSlotProperty(void *a, s32 b);
extern void func_02042d8c(void *a, void *b, void *c);
void Unit_IsTileTraversable(void *a, void *b, void *c)
{
    void *r = Unit_GetBattleSlotProperty(a, 0x45);
    func_02042d8c(r, b, c);
}
