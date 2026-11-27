#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
extern s32 Unit_IsTileOutsidePositiveYDirection(u32 a, u32 b, u32 c);
extern u32 Unit_FindAtTile(u32 a, u32 b);
extern s32 Battle_GetAbilityTargetResultClass(u32 a, u32 b, u32 c, u32 d);
s32 Battle_FindEligibleAbilityTargetTile(u32 a, u8 *b, u8 *c, s32 d, u32 e, u16 f)
{
    s32 i = 0;
    u32 t;
    goto cond;
body:
    if (Unit_IsTileOutsidePositiveYDirection(a, c[0], c[1]) != 0) {
        t = Unit_FindAtTile(c[0], c[1]);
        if (t != 0) {
            if (Battle_GetAbilityTargetResultClass(e, f, a, t) != 0) {
                b[0] = c[0];
                b[1] = c[1];
                return 1;
            }
        }
    }
    i++;
    c += 2;
cond:
    if (i < d) goto body;
    return 0;
}
