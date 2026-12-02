#include "types.h"
extern u32 EventScript_GetRecordedUnitAssociation(u32 assignedSelector, s32 includeFlagBits);
s32 EventScript_HasRecordedUnitAssociation(u32 assignedSelector)
{
    return EventScript_GetRecordedUnitAssociation(assignedSelector & 0xff, 0) != 0;
}
