#include "types.h"
extern u32 Unit_GetNthWeapon(u32 a, s32 b);
extern s32 Battle_BuildAbilityTileList(u8 *p, u32 a, u32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
s32 Battle_IsTileInAiAbilityTileList(u32 *self, s32 a, s32 b, s32 c, u8 d, u8 e)
{
    u8 *p = (u8 *)self + 8 + 0x10000;
    u32 n;
    s32 cnt;
    s32 i;
    n = Unit_GetNthWeapon(self[0], 0);
    cnt = Battle_BuildAbilityTileList(p, self[0], n, a, 0x10, b, c, (s8)d, (s8)e);
    i = 0;
    goto cd;
bd:
    if (d == ((u8 (*)[2])p)[i][0] && e == ((u8 (*)[2])p)[i][1]) return 1;
    i++;
cd:
    if (i < cnt) goto bd;
    return 0;
}
