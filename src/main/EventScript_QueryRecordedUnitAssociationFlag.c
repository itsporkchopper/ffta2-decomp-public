#include "types.h"
extern u32 EventScript_GetRecordedUnitAssociation(u32 selector, s32 includeFlagBits);
s32 EventScript_QueryRecordedUnitAssociationFlag(u32 selector, u32 flagIndex)
{
    u32 association = EventScript_GetRecordedUnitAssociation(selector & 0xff, 1);
    switch (flagIndex) {
    case 0:
        if (association & 0x20) return 1;
        break;
    case 1:
        if (association & 0x40) return 1;
        break;
    case 2:
        if (association & 0x80) return 1;
        break;
    }
    return 0;
}
