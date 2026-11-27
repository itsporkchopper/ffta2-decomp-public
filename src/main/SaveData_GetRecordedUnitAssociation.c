#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
u8 SaveData_GetRecordedUnitAssociation(u32 i)
{
    u8 *p = SaveData_GetSecondaryBlockThunk() + 0x1ec;
    u8 *q = p + 0x1400;
    if (i >= 0x12) i = 0x11;
    return q[i];
}
