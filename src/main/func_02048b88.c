#include "types.h"
typedef struct { u16 a; } S;
extern S *func_020cb3bc(void);
BOOL func_02048b88(void)
{
    u32 v = func_020cb3bc()->a;
    BOOL r = 1;
    if (v != 0x13 && v != 0x14) r = 0;
    return r != 0;
}
