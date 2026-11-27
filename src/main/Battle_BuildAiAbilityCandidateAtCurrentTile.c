#include "types.h"

typedef struct { u32 f0; u8 pad4[0x4]; u8 w; u8 h; } S;
typedef struct { u8 x, y; } Pr;

extern s32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 a, u32 b, u32 c);
extern s32 Battle_BuildAbilityTileList(u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h);
extern s32 Battle_ScoreAiAbilityFootprint(void *s, u8 *base, u32 n, u32 b, u32 x, u32 y, u32 z);
extern u8 *Battle_AllocateAiPositionCandidate(void *s);
extern void MI_CpuFill8(u8 *p, u32 v, u32 n);
extern s32 Rand_NextU16(void);

typedef struct { u32 f0; u8 f4; u8 f5; u8 pad6[2]; u8 w; u8 h; u8 pad[0x1084 - 0xa]; s32 n; } T;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
s32 Battle_BuildAiAbilityCandidateAtCurrentTile(T *s, u32 b, u32 c)
{
    s32 cnt;
    s32 j;
    u8 *base;
    Pr *p;
    Pr *q;
    s32 n;
    s32 r;
    s32 k;
    Pr buf[10];
    u8 *e;
    s32 x, y;
    x = Unit_GetBattleSlotProperty(c, 0x2e);
    y = Unit_GetBattleSlotProperty(c, 0x2f);
    cnt = Unit_GetFootprintTiles((u8 *)buf, c, x & 0xff, y & 0xff);
    base = (u8 *)s + 8 + 0x10000;
    n = Battle_BuildAbilityTileList(base, s->f0, 0, b, 1, s->f4, s->f5, (s8)s->f4, (s8)s->f5);
    if (n == 0) {
        return 0;
    }
    s->n = 0;
    k = 0;
    goto kc;
kb:
    j = 0;
    p = &((Pr *)base)[k];
    goto jc;
jb:
    q = &buf[j];
    if (p->x == q->x && p->y == q->y) {
        r = Battle_ScoreAiAbilityFootprint(s, base, n, b, s->f4, s->f5, s->f0);
        if (r != 0) {
            if (r > 0xff) r = 0xff;
            if (r < 0) r = 0;
            e = Battle_AllocateAiPositionCandidate(s);
            if (e == 0) {
                return s->n;
            }
            MI_CpuFill8(e + 4, 0, 4);
            e[6] = r;
            e[7] = Rand_NextU16() % 256;
            e[2] = s->f4;
            e[3] = s->f5;
            e[0] = s->f4;
            e[1] = s->f5;
            return s->n;
        }
    }
    j++;
jc:
    if (j < cnt) goto jb;
    k++;
kc:
    if (k < n) goto kb;
    return 0;
}
