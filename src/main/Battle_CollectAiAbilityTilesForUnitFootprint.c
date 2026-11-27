#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 f0; u8 pad[0x10004]; u8 t[1]; } S;

extern u16 Unit_GetNthWeapon(u32 a, u32 b);
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 a, u32 b, u32 c);
extern s32 Battle_BuildAbilityTileList(u8 *buf, u32 a, u16 b, u16 c, u32 d, u32 e, u32 f, s32 g, s32 h);
extern u32 Dir_AppendUniquePosition(u32 a, u32 b, u32 c, u32 d, u32 e);

#pragma opt_strength_reduction off
u32 Battle_CollectAiAbilityTilesForUnitFootprint(S *s, u32 a, u32 idx, u32 b, u16 c, u8 d, u8 e)
{
    u8 buf[0x14];
    s32 cnt;
    u16 id;
    s32 k;
    u32 acc;
    s32 n;
    s32 m;
    u8 *base;
    id = Unit_GetNthWeapon(s->f0, 0);
    base = (u8 *)s + 8 + 0x10000 + idx * 2;
    cnt = Unit_GetFootprintTiles(buf, b, d, e);
    acc = 0;
    k = 0;
    goto kc;
kb:
    {
        u8 y = ((Pr *)(buf + 1))[k].x;
        u8 x = ((Pr *)buf)[k].x;
        n = Battle_BuildAbilityTileList(base, s->f0, id, c, 0x11, x, y, (s8)x, (s8)y);
    }
    m = 0;
    goto mc;
mb:
    acc = Dir_AppendUniquePosition(a, ((Pr *)base)[m].x, ((Pr *)base)[m].y, acc, idx);
    m++;
mc:
    if (m < n) goto mb;
    k++;
kc:
    if (k < cnt) goto kb;
    return acc;
}
