#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *func_020cb068(s32 a);
extern s32 func_02047104(s32 a);
BOOL func_020470d0(s32 a)
{
    if (func_02047104(a) == 0) return 0;
    return func_020cb068(a)->b == 0x13;
}
