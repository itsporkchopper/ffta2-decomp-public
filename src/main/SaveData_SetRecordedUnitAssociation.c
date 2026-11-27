#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
void SaveData_SetRecordedUnitAssociation(u32 i, u8 v)
{
    u8 *p = SaveData_GetSecondaryBlockThunk() + 0x1ec;
    u8 *q = p + 0x1400;
    if (i >= 0x12) i = 0x11;
    q[i] = v;
}
