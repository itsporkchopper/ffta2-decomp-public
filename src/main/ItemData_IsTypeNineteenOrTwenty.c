#include "types.h"
typedef struct { u16 a; } S;
extern S *ItemData_GetRecord(void);
BOOL ItemData_IsTypeNineteenOrTwenty(void)
{
    u32 v = ItemData_GetRecord()->a;
    BOOL r = 1;
    if (v != 0x13 && v != 0x14) r = 0;
    return r != 0;
}
