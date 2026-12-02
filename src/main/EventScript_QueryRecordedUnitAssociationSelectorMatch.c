#include "types.h"
extern u32 EventScript_GetRecordedUnitAssociation(u32 selector, s32 includeFlagBits);
s32 EventScript_QueryRecordedUnitAssociationSelectorMatch(u32 selector, u32 expectedSelector)
{
    u32 selectorCode = EventScript_GetRecordedUnitAssociation(selector & 0xff, 0);
    return ((selectorCode + 0xbf) & 0xff) == expectedSelector;
}
