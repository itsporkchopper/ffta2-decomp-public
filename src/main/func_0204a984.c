#include "types.h"
extern BOOL func_0204a954(u32 v);
s32 func_0204a984(u32 v)
{
    if (func_0204a954(v)) return v & 0x1f;
    return -1;
}
