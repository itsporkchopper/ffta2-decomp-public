#include "types.h"
typedef struct { u8 b[8]; } E;
extern E *SystemData_GetTable(s32 n);
E *SystemData_GetWorldMapAreaNodeRange(s32 i)
{
    E *t = SystemData_GetTable(8);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x14) i = 0x14;
    return &t[i];
}
