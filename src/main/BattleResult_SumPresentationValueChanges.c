#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u8 t; u8 op; s16 v; } Sub;
typedef struct {
    u8 pad0[4];
    u16 fl;
    u16 pad6;
    u16 cnt : 8;
    u16 hi : 8;
    u16 padA;
    Sub s[11];
} E;
typedef struct { u8 pad[0x1a]; u8 n : 4; u8 hi : 4; u8 pad1b[0x60 - 0x1b]; E e[5]; } O;

s16 BattleResult_SumPresentationValueChanges(O *o, s16 *b)
{
    s32 i;
    s16 sum;
    s32 j;
    i = sum = 0;
    *b = sum;
    goto cond;
body:
    if ((o->e[i].fl & 1) == 0) goto next;
    if ((o->e[i].fl & 8) == 0) goto next;
    if ((o->e[i].fl & 6) == 0) goto next;
    j = 0;
    goto cond2;
body2:
    if (o->e[i].s[j].t == 1) {
        if (o->e[i].s[j].op == 1) sum = sum + o->e[i].s[j].v;
        if (o->e[i].s[j].op == 2) sum = sum - o->e[i].s[j].v;
    }
    if (o->e[i].s[j].t == 2) {
        if (o->e[i].s[j].op == 1) *b = *b + o->e[i].s[j].v;
        if (o->e[i].s[j].op == 2) *b = *b - o->e[i].s[j].v;
    }
    j++;
cond2:
    if (j < o->e[i].cnt) goto body2;
next:
    i++;
cond:
    if (i < o->n) goto body;
    return sum;
}
