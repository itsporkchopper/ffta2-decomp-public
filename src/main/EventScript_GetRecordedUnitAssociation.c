#include "types.h"
extern u32 SaveData_GetRecordedUnitAssociation(u32 a);
u32 EventScript_GetRecordedUnitAssociation(u32 a, s32 b)
{
    u32 r;
    u32 m;
    if (a < 0xc0) return 0;
    r = SaveData_GetRecordedUnitAssociation((a - 0xc0) & 0xff);
    m = r & 0x1f;
    if (m == 0) return 0;
    if (b == 0) return m & 0xff;
    return r;
}
