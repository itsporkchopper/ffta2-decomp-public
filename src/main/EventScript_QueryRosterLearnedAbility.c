#include "types.h"
extern s32 UnitRoster_HasLearnedAbility(s32 a, s32 b);
s32 EventScript_QueryRosterLearnedAbility(s32 a)
{
    return UnitRoster_HasLearnedAbility(a, 1);
}
