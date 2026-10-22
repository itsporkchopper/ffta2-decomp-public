#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 f8;
    s16 fc;
    u8 pade[2];
    s32 f10;
    s32 f14;
    s32 f18;
} Node;

extern struct { u32 p0; u32 p4; Node *p8; u32 pc; } data_02127cfc;
extern u8 data_02127d04[];
extern void func_020223c0(u32);
extern Node *func_02030214(u32, u32);
extern s32 func_0208f200(void);
extern void func_0208a5f0(s16 *, s16 *, s16 *, u32, u32);
extern double func_02017ff8(s32);
extern s32 func_02017f20(double);
extern void func_02085864(Node *, u8 *);

s32 func_02022ca0(u32 a, u32 b, u32 c)
{
    Node *n;
    s16 x, y, z;

    if (data_02127cfc.p8 == 0) func_020223c0(data_02127cfc.pc);
    n = func_02030214(0x1c, 2);
    n->f8 = a;
    n->fc = (c | (b << 8)) + 1;
    if (func_0208f200() != 0) {
        func_0208a5f0(&x, &y, &z, b, c);
        n->f10 = (x << 12) / 100;
        n->f14 = (-y << 12) / 100;
        n->f18 = func_02017f20(128.0 * (0.2 * func_02017ff8(z)));
    }
    func_02085864(n, data_02127d04);
    return n->fc;
}
