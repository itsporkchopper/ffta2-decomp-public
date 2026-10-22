#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 h44[5];
    u16 h4e;
    u16 h50;
} Q;

typedef struct {
    Q *q;
    u8 pad4[0x5c - 4];
    u16 h5c[5];
    u16 h66;
    u16 h68;
    u16 h6a;
} P;

extern void func_ov011_02140f58(P *, s32, s32);

void func_ov011_02140e7c(P *p, s32 flag) {
    Q *q = p->q;
    s32 i;
    if (q == 0) {
        return;
    }
    i = 0;
    goto c;
b:
    func_ov011_02140f58(p, (u8)i, flag);
    q->h44[i] = p->h5c[i];
    i++;
c:
    if (i < 5) goto b;
    p->h66 = 0;
    q->h4e = p->h68;
    q->h50 = p->h6a;
}
