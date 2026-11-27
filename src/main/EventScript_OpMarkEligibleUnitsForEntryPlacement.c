#include "types.h"
extern void Battle_MarkEligibleUnitsForEntryPlacement(void);
s32 EventScript_OpMarkEligibleUnitsForEntryPlacement(void) { Battle_MarkEligibleUnitsForEntryPlacement(); return 0x10; }
