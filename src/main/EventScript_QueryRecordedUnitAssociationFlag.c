#include "types.h"
extern u32 EventScript_GetRecordedUnitAssociation(u32 a, s32 b);
s32 EventScript_QueryRecordedUnitAssociationFlag(u32 a, u32 b)
{
    u32 r = EventScript_GetRecordedUnitAssociation(a & 0xff, 1);
    switch (b) {
    case 0:
        if (r & 0x20) return 1;
        break;
    case 1:
        if (r & 0x40) return 1;
        break;
    case 2:
        if (r & 0x80) return 1;
        break;
    }
    return 0;
}
