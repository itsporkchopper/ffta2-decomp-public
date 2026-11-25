#include "types.h"
u8 Text_EncodeAsciiLetter(s32 asciiCode)
{
    if (asciiCode >= 0x61) return asciiCode - 0x45;
    return asciiCode - 0x3f;
}
