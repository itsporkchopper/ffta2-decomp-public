#include "types.h"

typedef struct { u8 pad[0x64]; u8 f64[8]; u32 f6c; u8 f70; u8 f71; } N;
typedef struct { u8 pad[0x1c]; u32 f1c; } Q;
typedef struct { u8 pad[0xc]; Q *f0c; u8 *f10; u8 *f14; } O;

extern s32 func_02045548(u32 v);
extern void func_0206e018(u32 a, u8 *b, u8 *c);
extern u32 func_020b5424(u32 a, u32 b);
extern s32 func_020475bc(s32 a, s32 b);
extern void func_02047564(u32 a, s8 *b, s8 *c);
extern N *func_0207d27c(O *o, u32 v);
extern u32 func_0205d828(void *a, u32 b);
extern void func_0205b684(void *a, u32 b, u32 c, void *d, u32 e, u32 f, u32 g);

#pragma opt_propagation off
void func_0207d55c(O *o, u32 a, u32 b, u32 c, u32 flag, u8 dir) {
    struct { u8 c4[4]; s8 d[2]; } w;
    s32 r;
    N *n;
    u32 x, y;

    if (func_02045548((u16)o->f0c->f1c)) {
        func_0206e018(a, &w.c4[3], &w.c4[2]);
        func_0206e018(b, &w.c4[1], &w.c4[0]);
        w.c4[3] = func_020b5424(a, 0x2e);
        w.c4[2] = func_020b5424(a, 0x2f);
        w.d[1] = w.c4[3] - w.c4[1];
        w.d[0] = w.c4[2] - w.c4[0];
        r = func_020475bc(w.d[1], w.d[0]);
    } else {
        s32 t0, t1, m;
        func_02047564(dir, &w.d[1], &w.d[0]);
        t1 = w.d[1];
        m = -1;
        t0 = w.d[0];
        t1 = t1 * m;
        t0 = t0 * m;
        w.d[0] = t0;
        w.d[1] = t1;
        r = func_020475bc(w.d[1], w.d[0]);
    }
    n = func_0207d27c(o, c);
    if (n == 0) return;
    if (flag != 0) {
        if (n->f71 == 0) goto go;
        return;
    }
    if (n->f71 < 1) return;
go:
    n->f71 = ((volatile N *)n)->f71 + 1;
    x = func_0205d828(o->f14 + 0x1b8 + 0x9c00, b);
    y = func_0205d828(o->f14 + 0x1b8 + 0x9c00, c);
    func_0205b684(o->f14 + 0x1b8 + 0x9c00, x, y, n->f64, n->f70, r, flag);
}
