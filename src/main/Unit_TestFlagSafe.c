#include "types.h"

extern u32 Unit_GetProperty(void *w, s32 id);
extern u32 BitArray_Test(u32 a, u32 b);

u32 Unit_TestFlagSafe(void *w, u32 b)
{
    u32 v = Unit_GetProperty(w, 0x27);

    if (v == 0) {
        return 0;
    }
    return BitArray_Test(v, b);
}
