#include "types.h"
extern s32 func_0205e9f4(u32 o, s32 k);
extern u32 Unit_GetProperty(u32 o, s32 k);
extern u32 BattleSlot_GetProperty(u32 p, s32 k);
static inline BOOL fl(u32 o)
{
    return (BattleSlot_GetProperty(Unit_GetProperty(o, 1), 0x38) & 0x8000) != 0;
}
BOOL func_02063524(u32 o)
{
    if (func_0205e9f4(o, 0x189) != 0) {
        if (!fl(o)) return 1;
    }
    return 0;
}
