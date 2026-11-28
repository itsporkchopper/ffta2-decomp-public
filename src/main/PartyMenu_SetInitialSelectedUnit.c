#include "types.h"

typedef struct { u8 b0; u8 pad[3]; s32 f4; } E9C;
extern E9C gPartyMenuEntryModeAndInitialUnitStorage;

void PartyMenu_SetInitialSelectedUnit(s32 initialSelectedUnit)
{
    gPartyMenuEntryModeAndInitialUnitStorage.f4 = initialSelectedUnit;
}
