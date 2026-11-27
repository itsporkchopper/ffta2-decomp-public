#include "types.h"
#pragma opt_strength_reduction off

typedef struct { void *p; u16 h4; u16 h6; u16 h8; u16 ha; } E;
typedef struct { s32 n; E e[1]; } L;
typedef struct { u16 h0; u16 h2; u8 pad[0x34]; } Ent;
typedef struct {
    u8 pad0[0x1a];
    u8 cnt : 4;
    u8 pad1 : 4;
    u8 pad2[0x64 - 0x1b];
    Ent ent[1];
} Q;
typedef struct { u8 pad[0x35]; u8 b35; } S;

extern void Color_RequestZeroAddressAllocationFallback(void);
extern Q *Battle_GetPrimaryActionUnitList(S *s);
extern Q *Battle_GetNextActionUnitEntry(S *s, Q *q);
extern void *BattleVisual_FindItemEffectResourceEntry(u32 id, L *l);
extern s32 BattleVisual_RequestItemEffectResource(u32 id, E *e);

#pragma opt_propagation off
void BattleVisual_RequestActionItemEffectResources(S *s, L *l)
{
    s32 i;
    Q *q;
    u32 t = s->b35;
    if (t != 1 && t != 8 && t != 9) goto go;
    Color_RequestZeroAddressAllocationFallback();
go:
    q = Battle_GetPrimaryActionUnitList(s);
    goto qcond;
qbody:
    i = 0;
    goto icond;
ibody:
    if (BattleVisual_FindItemEffectResourceEntry(*(u16 *)((u8 *)q + 0x66 + i * 0x38), l) == 0) {
        if (BattleVisual_RequestItemEffectResource(*(u16 *)((u8 *)q + 0x66 + i * 0x38), &l->e[l->n]) != 0) l->n++;
    }
    i++;
icond:
    if (i < q->cnt) goto ibody;
    q = Battle_GetNextActionUnitEntry(s, q);
qcond:
    if (q != 0) goto qbody;
}
