#include "types.h"
#pragma opt_strength_reduction off

typedef struct { void *p; u32 b; u32 c; } E;
typedef struct { s32 n; E e[1]; } L;
typedef struct { u8 pad0[0x10]; u8 b10; u8 b11; u8 pad1[0x34 - 0x12]; u8 b34; } S;

extern void EfxPool_ApplyDirectionFlags(u32 *out, u32 a);
extern void EfxPool_CreateInstanceFromArguments(void *a, void *cb, u32 z, u32 b, u32 c, u32 x);
extern s32 BattleVisual_ItemEffectNoOpCallback(void);

s32 BattleVisual_CreateItemEffectInstances(S *s, L *l)
{
    u32 x = 0;
    s32 i;
    EfxPool_ApplyDirectionFlags(&x, s->b34);
    i = 0;
    goto cond;
body:
    EfxPool_CreateInstanceFromArguments(l->e[i].p, BattleVisual_ItemEffectNoOpCallback, 0, s->b10, s->b11, x);
    i++;
cond:
    if (i < l->n) goto body;
    return -1;
}
