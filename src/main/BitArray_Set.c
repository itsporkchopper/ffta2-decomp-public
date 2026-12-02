#include "types.h"

void BitArray_Set(u8 *bitArray, u32 i, s32 v)
{
    u8 m;
    if (bitArray == 0) return;
    m = 1 << (i & 7);
    bitArray[i >> 3] &= m ^ -1;
    if (v != 0) {
        bitArray[i >> 3] |= m;
    }
}
