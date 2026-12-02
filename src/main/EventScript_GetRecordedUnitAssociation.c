#include "types.h"
extern u32 SaveData_GetRecordedUnitAssociation(u32 i);
u32 EventScript_GetRecordedUnitAssociation(u32 selector, s32 includeFlagBits)
{
    u32 association;
    u32 selectorCode;
    if (selector < 0xc0) return 0;
    association = SaveData_GetRecordedUnitAssociation((selector - 0xc0) & 0xff);
    selectorCode = association & 0x1f;
    if (selectorCode == 0) return 0;
    if (includeFlagBits == 0) return selectorCode & 0xff;
    return association;
}
