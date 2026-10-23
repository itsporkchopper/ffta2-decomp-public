#include "types.h"

typedef struct { u8 x; u8 type; s16 v; } E;
typedef struct { u8 pad[4]; u16 f4; u16 pad6; u16 cnt : 8; u16 b8 : 1; u16 b9 : 1; u16 rest : 6; u16 padA; E e[1]; } H;

extern s32 func_02089508(void);
extern s32 func_02011d18(s32 v);
extern void func_0206ee84(void *a, s32 b, u32 c, s32 d);

static inline s32 is16(void) { return func_02089508() == 0x10; }

void func_0207d910(void *a, H *h, void *c) {
    s32 i;
    s32 n;
    if (is16() != 0) return;
    if (h->f4 & 0x4000) return;
    if (!(h->f4 & 1)) return;
    n = h->cnt;
    i = 0;
    goto cond;
body:
    switch (h->e[i].type) {
    case 1:
        func_0206ee84(a, func_02011d18(h->e[i].v), h->f4 & 0x2000, 0);
        break;
    case 2:
        func_0206ee84(a, func_02011d18(h->e[i].v), h->f4 & 0x2000, 1);
        break;
    }
    if (c != 0 && h->b9 != 0) {
        func_0206ee84(c, func_02011d18(h->e[i].v), h->f4 & 0x2000, 1);
    }
    i++;
cond:
    if (i < n) goto body;
}
