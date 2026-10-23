#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *func_020cb068(s32 a);
extern s32 func_02047518(s32 a);
BOOL func_020474c0(s32 a)
{
    S *s = func_020cb068(a);
    if (func_02047518(a) == 0) return 0;
    return s->b == 5;
}
