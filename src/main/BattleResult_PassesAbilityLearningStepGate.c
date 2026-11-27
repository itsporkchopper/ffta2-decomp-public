#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u16 f64; u8 pad[0x36]; } E;
typedef struct {
    u8 pad0[0x1a];
    u8 cnt : 4;
    u8 pad1 : 4;
    u8 pad2 : 5;
    u8 flag : 1;
    u8 pad3 : 2;
    u8 pad4[0x64 - 0x1c];
    E e[1];
} S;

s32 BattleResult_PassesAbilityLearningStepGate(S *s)
{
    s32 i;
    if (s->flag) return 1;
    i = 0;
    goto cond;
body:
    if (s->e[i].f64 & 0x80) return 0;
    i++;
cond:
    if (i < ((volatile S *)s)->cnt) goto body;
    return 1;
}
