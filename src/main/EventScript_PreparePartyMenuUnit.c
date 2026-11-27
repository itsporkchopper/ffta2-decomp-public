#include "types.h"

extern void func_020894f8(s32);
extern void PartyMenu_SetInitialSelectedUnit(s32);

void EventScript_PreparePartyMenuUnit(s32 a)
{
    func_020894f8(0xe);
    PartyMenu_SetInitialSelectedUnit(a);
}
