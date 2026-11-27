#include "types.h"
extern u32 EventScript_GetRecordedUnitAssociation(u32 a, s32 b);
s32 EventScript_HasRecordedUnitAssociation(u32 a)
{
    return EventScript_GetRecordedUnitAssociation(a & 0xff, 0) != 0;
}
