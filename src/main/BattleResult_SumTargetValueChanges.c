#include "types.h"
typedef struct {
    u32 flags;
    s32 f4;
    s32 f8;
    u8 pad[0x1c];
    u32 f28_0 : 4;
    u32 on : 1;
} E;
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void BattleResult_SumTargetValueChanges(E *effectResults, s32 n, s16 *x, s16 *y)
{
    s32 i;
    s32 off;
    E *p;
    *x = 0;
    *y = 0;
    i = 0;
    goto cond;
body:
    off = i * 0x2c;
    p = (E *)((u8 *)effectResults + off);
    if (!p->on) {
        if (p->flags & 1) {
            if (p->flags & 4) *x += p->f8;
            if (p->flags & 8) *y += *(s32 *)((u8 *)effectResults + 8 + off);
        }
        if (p->flags & 2) {
            if (p->flags & 4) *x -= *(s32 *)((u8 *)effectResults + 8 + off);
            if (p->flags & 8) *y -= *(s32 *)((u8 *)effectResults + 8 + off);
        }
    }
    i++;
cond:
    if (i < n) goto body;
}
