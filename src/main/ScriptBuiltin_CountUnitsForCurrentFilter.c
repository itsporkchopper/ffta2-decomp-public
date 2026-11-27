#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_020990c0(void);
extern s32 UnitList_CollectUnits(s32, s32, s32, s32);
s32 ScriptBuiltin_CountUnitsForCurrentFilter(S *s)
{
    s->f208 = UnitList_CollectUnits(func_020990c0(), 0, 0, 0x18);
    return 2;
}
