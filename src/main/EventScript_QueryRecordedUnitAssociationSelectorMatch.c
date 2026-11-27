#include "types.h"
extern u32 EventScript_GetRecordedUnitAssociation(u32 a, s32 b);
s32 EventScript_QueryRecordedUnitAssociationSelectorMatch(u32 a, u32 b)
{
    u32 r = EventScript_GetRecordedUnitAssociation(a & 0xff, 0);
    return ((r + 0xbf) & 0xff) == b;
}
