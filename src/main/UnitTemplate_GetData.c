#include "types.h"
typedef struct { u8 b[28]; } E;
extern E *SystemData_GetTable(s32 n);
E *UnitTemplate_GetData(s32 i)
{
    E *t = SystemData_GetTable(0);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x71) i = 0x71;
    return &t[i];
}
