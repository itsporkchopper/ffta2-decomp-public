#include "types.h"
extern u8 *func_020bca7c(void);
void SaveData_SetRecordedUnitAssociation(u32 i, u8 v)
{
    u8 *p = func_020bca7c() + 0x1ec;
    u8 *q = p + 0x1400;
    if (i >= 0x12) i = 0x11;
    q[i] = v;
}
