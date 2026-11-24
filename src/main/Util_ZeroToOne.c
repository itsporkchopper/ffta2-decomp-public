#include "types.h"

s32 Util_ZeroToOne(s32 a)
{
    if (a == 0) {
        return 1;
    }
    return a;
}
