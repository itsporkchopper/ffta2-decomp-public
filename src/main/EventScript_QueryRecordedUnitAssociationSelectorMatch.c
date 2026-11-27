#include "types.h"
extern u32 func_02113b0c(u32 a, s32 b);
s32 EventScript_QueryRecordedUnitAssociationSelectorMatch(u32 a, u32 b)
{
    u32 r = func_02113b0c(a & 0xff, 0);
    return ((r + 0xbf) & 0xff) == b;
}
