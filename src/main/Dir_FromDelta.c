#include "types.h"
extern s32 abs(s32 a);
s32 Dir_FromDelta(s32 a, s32 b)
{
    if (abs(a) > abs(b)) {
        if (a < 0) return 1;
        return 2;
    }
    if (b < 0) return 3;
    return 0;
}
