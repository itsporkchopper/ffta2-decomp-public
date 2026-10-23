#include "types.h"
u8 *func_020c0d74(u8 *o)
{
    return o + 0x80 + *(s32 *)(o + 0x74) * 0x802;
}
