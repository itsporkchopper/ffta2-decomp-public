#include "types.h"
extern s32 Unit_ResolveSelector(u32 a);
s32 EventScript_QueryUnitIsContextUnit(u32 a)
{
    s32 r = 0;
    s32 x = Unit_ResolveSelector(a & 0xff);
    s32 y = Unit_ResolveSelector(0x7f);
    if (x != 0) {
        if (x == y) r = 1;
    }
    return r;
}
