#include "types.h"
extern u32 Unit_GetProperty(u32 a, u32 b);
static inline BOOL bit(u32 o)
{
    return (Unit_GetProperty(o, 8) & 1) != 0;
}
s32 Battle_GetUnitTileHighlightCode(u32 a)
{
    return bit(a) ? 2 : 1;
}
