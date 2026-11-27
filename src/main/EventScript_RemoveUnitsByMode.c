#include "types.h"
extern void EventScript_RemoveBattleUnitsByMode();
extern void Battle_RemoveAllUnits();
extern void Battle_ClearMapObjects();
extern u32 Unit_ResolveSelector();
extern void Unit_RemoveFromBattleWithActor();
void EventScript_RemoveUnitsByMode(s32 a, u32 b)
{
    if (a != 0) {
        EventScript_RemoveBattleUnitsByMode(b);
        return;
    }
    if (b == 0xff) {
        Battle_RemoveAllUnits();
        Battle_ClearMapObjects();
        return;
    }
    Unit_RemoveFromBattleWithActor(Unit_ResolveSelector(b));
}
