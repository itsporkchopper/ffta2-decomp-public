#include "types.h"
typedef struct { u8 b[8]; } E;
extern E *SystemData_GetTable(s32 n);
E *SystemData_GetEntryResourceRecord(s32 i)
{
    E *t = SystemData_GetTable(10);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x1ff) i = 0x1ff;
    return &t[i];
}
