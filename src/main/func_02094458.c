#include "types.h"
extern void func_02094264();
extern void Battle_RemoveAllUnits();
extern void func_0206ef60();
extern u32 Unit_ResolveSelector();
extern void Unit_RemoveFromBattleWithActor();
void func_02094458(s32 a, u32 b)
{
    if (a != 0) {
        func_02094264(b);
        return;
    }
    if (b == 0xff) {
        Battle_RemoveAllUnits();
        func_0206ef60();
        return;
    }
    Unit_RemoveFromBattleWithActor(Unit_ResolveSelector(b));
}
