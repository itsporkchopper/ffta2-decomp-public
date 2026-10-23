#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} E;

typedef struct L {
    struct L *next;
} L;

extern struct { u8 pad[0x2b6]; u8 f2b6; u8 p[5]; s32 f2bc; } data_0212eb3c;
extern E data_0212eb58[];
extern E data_0212ed98[];
extern u32 data_0212edd8[];
extern u8 data_0212eb54[];
extern u8 *func_020672ec(void);
extern s32 func_02087b14(void);
extern void func_02030454(u32 a);
extern void func_0205ec60(L *l, s32 a);
extern s32 func_020d6320(void);
extern void func_02009594(void *p, u32 v, u32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_02087b3c(void)
{
    s32 i;
    E *e;
    L *l;
    E *e2;
    u32 *w;

    l = *(L **)(func_020672ec() + 0xc358);
    if (func_02087b14() == 0) {
        return;
    }
    i = 0;
    goto c1;
b1:
    e = &data_0212eb58[i];
    if (e->f4) func_02030454(e->f4);
    if (e->f14) func_02030454(e->f14);
    if (e->f8) func_02030454(e->f8);
    if (e->fc) func_02030454(e->fc);
    if (e->f10) func_02030454(e->f10);
    if (l != 0) {
        func_0205ec60(l, 1);
        l = l->next;
    }
    i++;
c1:
    if (i < data_0212eb3c.f2b6) goto b1;
    i = 0;
    goto c2;
b2:
    if (i == 1) {
        if (func_020d6320() == 0) goto n2;
    }
    e2 = &data_0212ed98[i];
    if (e2->f4) func_02030454(e2->f4);
    if (e2->f14) func_02030454(e2->f14);
    if (e2->f8) func_02030454(e2->f8);
    if (e2->fc) func_02030454(e2->fc);
    if (e2->f10) func_02030454(e2->f10);
n2:
    i++;
c2:
    if (i < 2) goto b2;
    w = data_0212edd8;
    if (w[0]) func_02030454(w[0]);
    if (w[1]) func_02030454(w[1]);
    if (w[2]) func_02030454(w[2]);
    if (w[3]) func_02030454(w[3]);
    func_02009594(data_0212eb54, 0, 0x2a8);
    data_0212eb3c.f2bc = -1;
}
