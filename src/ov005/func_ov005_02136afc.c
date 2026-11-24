#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct G { u8 pad[0x34]; void *h; } G;
extern G *data_ov005_02138dc0;
extern void *func_ov005_02137bdc(void);
extern void *func_ov005_0213402c(s32);
extern s32 func_ov005_02136934(void);
extern void *func_ov005_021344ec(G *, s32, s32);
extern s32 Obj_GetStateById(void *);
extern s32 func_ov005_021364c8(C *, s32, void *);

s32 func_ov005_02136afc(C *c, s32 a)
{
    void *p = func_ov005_02137bdc();
    if (p == 0) {
        p = func_ov005_0213402c(a);
        data_ov005_02138dc0->h = func_ov005_021344ec(data_ov005_02138dc0, func_ov005_02136934(), 1);
    }
    for (;;) {
        if (Obj_GetStateById(data_ov005_02138dc0->h) == 3 && Obj_GetStateById(p) == 3) break;
        c->cb(1);
    }
    return func_ov005_021364c8(c, a, p);
}
