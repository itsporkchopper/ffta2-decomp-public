#include "types.h"

typedef struct { u8 b0; u8 pad[3]; s32 f4; } E9C;
extern E9C gPartyMenuEntryModeAndInitialUnitStorage;

s32 PartyMenu_GetInitialSelectedUnit(void)
{
    return gPartyMenuEntryModeAndInitialUnitStorage.f4;
}
