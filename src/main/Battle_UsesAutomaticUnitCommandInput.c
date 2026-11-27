#include "types.h"
extern s32 Unit_GetProperty(u32 a, s32 b);
extern s32 Unit_TestFlag(u32 a, s32 b);
static inline BOOL c4(u32 o) { return (Unit_GetProperty(o, 8) & 4) != 0; }
static inline BOOL c1(u32 o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
BOOL Battle_UsesAutomaticUnitCommandInput(u32 o)
{
    BOOL a = c4(o);
    BOOL b;
    BOOL r;
    { BOOL t = c1(o); if (t | a) r = 1; else r = 0; }
    b = 0;
    if (Unit_TestFlag(o, 0x1e) != 0 || Unit_TestFlag(o, 0x1d) != 0 || Unit_TestFlag(o, 0xa) != 0) b = 1;
    if (b != 0) r = 1;
    return r != 0;
}
