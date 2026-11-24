#include "types.h"
typedef struct { u8 b[72]; } E;
extern E *SystemData_GetTable(s32 n);
E *UnitType_GetData(s32 i)
{
    E *t = SystemData_GetTable(1);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0xa2) i = 0xa2;
    return &t[i];
}
