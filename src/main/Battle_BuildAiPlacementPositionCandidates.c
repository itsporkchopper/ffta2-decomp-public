#include "types.h"

typedef struct { u32 f0; u8 pad4[4]; u8 w; u8 h; u8 pad[0x1084 - 0xa]; s32 n; } S;
typedef struct { u8 f[8]; } E;
typedef struct { u8 x, y; } Pr;

extern s32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Battle_CheckAbilityPlacementTile(u32 a, u32 b, u8 x, u8 y);
extern u8 *Battle_GetAiGridCellRecord(S *s, u8 x, u8 y);
extern E *Battle_AllocateAiPositionCandidate(S *s);
extern u32 Rand_NextU32(u32 a);

#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Battle_BuildAiPlacementPositionCandidates(S *s, u32 b, u32 c)
{
    E *e;
    u8 *q;
    u8 jj;
    s32 i;
    u8 ux;
    u8 uy;
    s32 j;
    ux = Unit_GetBattleSlotProperty(c, 0x2e);
    uy = Unit_GetBattleSlotProperty(c, 0x2f);
    s->n = 0;
    j = 0;
    goto jc;
jb:
    jj = j;
    i = 0;
    goto ic;
ib:
    {
        if (Battle_CheckAbilityPlacementTile(s->f0, b, (u8)i, jj) == 0) {
            goto next;
        }
        q = Battle_GetAiGridCellRecord(s, (u8)i, jj);
        e = Battle_AllocateAiPositionCandidate(s);
        if (e == 0) {
            return s->n;
        }
        *(Pr *)(e->f + 4) = *(Pr *)q;
        *(Pr *)(e->f + 6) = *(Pr *)(q + 2);
        e->f[7] = Rand_NextU32(0);
        e->f[0] = i;
        e->f[1] = jj;
        e->f[2] = ux;
        e->f[3] = uy;
        e->f[6] = 0xff - q[0];
    }
next:
    i++;
ic:
    if (i < s->w) goto ib;
    j++;
jc:
    if (j < s->h) goto jb;
    return s->n;
}
