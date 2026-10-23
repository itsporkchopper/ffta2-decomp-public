#include "types.h"
typedef struct { u8 *p; u8 pad[6]; u8 lim; u8 cur; } S;
BOOL func_020bbf0c(S *s, u32 add, s32 flag) {
    u32 nv;
    u32 lim;
    if (s->cur & 0x80) return 0;
    lim = s->lim;
    nv = (u8)(s->cur + add);
    if (nv >= lim) nv = (u8)(lim | 0x80);
    if (flag == 0) {
        if (s->p != 0) *s->p = nv;
        s->cur = nv;
    }
    return (nv & 0x80) != 0;
}
