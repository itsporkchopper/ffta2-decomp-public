#include "types.h"
typedef struct { u8 pad[6]; u8 f6; u8 pad2[5]; } E;
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern s32 ItemAbility_BuildLearningRows(u8 *o, u32 h, u32 k, E *buf);
extern BOOL func_020bbf0c(E *e, u32 add, s32 flag);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
#pragma opt_strength_reduction off
u32 func_020bbf5c(u8 *o, s32 a, s32 b) {
    E buf[3];
    s32 i;
    u32 h;
    u32 r;
    s32 j;
    s32 n;
    r = 0;
    if (z(o) || a < 0) return 0;
    i = 0;
    goto ci;
bi:
    h = ((u16 *)(o + 0x44))[i];
    if (h == 0) goto ni;
    n = ItemAbility_BuildLearningRows(o, h, 3, buf);
    j = 0;
    goto cj;
bj:
    if (*(u8 *)((u8 *)buf + 6 + j * 12) != 0) {
        r |= func_020bbf0c((E *)((u8 *)buf + j * 12), a, b);
        if (r != 0 && b != 0) return r;
    }
    j++;
cj:
    if (j < n) goto bj;
ni:
    i++;
ci:
    if (i < 5) goto bi;
    if (r != 0 && b == 0) *(u16 *)(o + 0xa) |= 0x2000;
    return r;
}
