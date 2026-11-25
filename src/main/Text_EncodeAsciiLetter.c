#include "types.h"
u8 Text_EncodeAsciiLetter(s32 v)
{
    if (v >= 0x61) return v - 0x45;
    return v - 0x3f;
}
