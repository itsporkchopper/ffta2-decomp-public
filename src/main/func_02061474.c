#include "types.h"

extern void Battle_CopyCachedUnitOrder(s32 *out, s32 start, s32 n);

void func_02061474(s32 *out, s32 n)
{
    Battle_CopyCachedUnitOrder(out, 0, n);
}
