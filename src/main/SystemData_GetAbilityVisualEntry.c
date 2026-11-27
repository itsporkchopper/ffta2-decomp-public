#include "types.h"
typedef struct { u8 b[24]; } E;
extern E *SystemData_GetTable(s32 n);
E *SystemData_GetAbilityVisualEntry(s32 i)
{
    E *t = SystemData_GetTable(5);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x335) i = 0x335;
    return &t[i];
}
