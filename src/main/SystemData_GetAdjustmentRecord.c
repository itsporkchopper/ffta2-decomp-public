#include "types.h"
typedef struct { u8 b[20]; } E;
extern E *SystemData_GetTable(s32 n);
E *SystemData_GetAdjustmentRecord(s32 i)
{
    E *t = SystemData_GetTable(12);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x7f) i = 0x7f;
    return &t[i];
}
