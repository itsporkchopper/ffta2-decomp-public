#include "types.h"

void func_ov012_02135af8(u8 *o, s32 i)
{
    if (i >= o[0x86]) return;
    *(s32 *)(o + 0x88) = i;
    if (i >= 0) o[0x87] = i;
}
