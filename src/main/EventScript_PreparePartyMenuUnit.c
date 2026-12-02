#include "types.h"

extern void EventScript_SetSceneMode(s32);
extern void PartyMenu_SetInitialSelectedUnit(s32);

void EventScript_PreparePartyMenuUnit(s32 initialSelectedUnit)
{
    EventScript_SetSceneMode(0xe);
    PartyMenu_SetInitialSelectedUnit(initialSelectedUnit);
}
