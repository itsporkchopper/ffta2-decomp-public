#include "types.h"

extern void Battle_CopyCachedUnitOrder(s32 *out, s32 start, s32 n);

void Battle_CopyCachedUnitOrderFromStart(s32 *out, s32 n)
{
    Battle_CopyCachedUnitOrder(out, 0, n);
}
