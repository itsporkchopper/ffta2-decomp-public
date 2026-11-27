#include "types.h"
typedef struct { u8 b[12]; } E;
extern E *SystemData_GetTable(s32 n);
E *AbilityEntry_GetData(s32 i)
{
    E *t = SystemData_GetTable(3);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x2d1) i = 0x2d1;
    return &t[i];
}
