#include "types.h"
extern s32 abs(s32 x);
s32 Dir_FromDelta(s32 deltaX, s32 deltaY)
{
    if (abs(deltaX) > abs(deltaY)) {
        if (deltaX < 0) return 1;
        return 2;
    }
    if (deltaY < 0) return 3;
    return 0;
}
