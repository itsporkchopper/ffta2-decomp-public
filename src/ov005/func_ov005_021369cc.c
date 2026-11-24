#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct G { u8 pad[0x34]; void *h; } G;
extern G *data_ov005_02138dc0;
extern s32 func_ov005_02136934(void);
extern void *func_ov005_021344ec(G *, s32, s32);
extern s32 Obj_GetStateById(void *);
extern void Pad_ClearPressed(void);
extern u32 Pad_GetPressed(void);
extern u32 func_020ca450(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 func_020ca90c(s32, u8, u8);
extern void func_020ca4ac(void);
extern void *func_ov005_0213402c(s32);
extern s32 func_ov005_021364c8(C *, s32, void *);

s32 func_ov005_021369cc(C *c, s32 a)
{
    u8 x, y;
    u32 r;
    s32 n = 0;
    void *p;
    data_ov005_02138dc0->h = func_ov005_021344ec(data_ov005_02138dc0, func_ov005_02136934(), 1);
w1:
    if (Obj_GetStateById(data_ov005_02138dc0->h) != 3) {
        c->cb(1);
        goto w1;
    }
    Pad_ClearPressed();
    for (;;) {
        r = Pad_GetPressed();
        if (func_020ca450() & 2) {
            if (Touch_GetPos(&x, &y) != 0) {
                if (func_020ca90c(0, x, y) == 0) {
                    r = 1;
                    func_020ca4ac();
                }
            }
        }
        if (r & 3) break;
        if (n++ >= 0x78) break;
        c->cb(1);
    }
    p = func_ov005_0213402c(a);
w2:
    if (Obj_GetStateById(p) != 3) {
        c->cb(1);
        goto w2;
    }
    return func_ov005_021364c8(c, a, p);
}
