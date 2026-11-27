#include "types.h"
extern s32 Battle_BuildAbilityTileList(u8 *out, s32 ptr, u16 pA, u16 pB, u32 flags, u8 a5, s32 a6, s8 a7, s32 a8);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
BOOL Battle_IsTileInBothAbilityTileSets(s32 a, u16 b, u16 c, u8 d, s32 e, s8 f, s32 g) {
    u8 buf[0x200];
    s32 j = 0;
    s32 n;
    s32 k;
    BOOL found;
    goto cj;
bj:
    n = Battle_BuildAbilityTileList(buf, a, b, c, j, d, e, f, g);
    if (n == 0) return 0;
    found = 0;
    k = 0;
    goto ck;
bk:
    if ((u8)f == buf[k * 2] && (u8)g == (buf + 1)[k * 2]) {
        found = 1;
        goto done;
    }
    k++;
ck:
    if (k < n) goto bk;
done:
    if (found == 0) return 0;
    j++;
cj:
    if (j < 2) goto bj;
    return 1;
}
