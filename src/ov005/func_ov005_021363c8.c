#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct S { u8 pad[0x158]; s32 v; } S;
extern S *data_ov005_02138dc0;
extern void func_020a2ae8(s32);

void func_ov005_021363c8(C *c, s32 a, s32 b)
{
w:
    if (a != 0) {
        s32 d = a - b;
        if (d >= 0) {
            data_ov005_02138dc0->v -= b;
            a = d;
            c->cb(1);
            goto w;
        } else {
            data_ov005_02138dc0->v -= a;
            c->cb(1);
            a = 0;
            goto w;
        }
    }
    func_020a2ae8(0x15);
    c->cb(8);
}
