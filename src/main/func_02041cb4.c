#include "types.h"

typedef struct { void *a; u32 b; } S;

typedef struct F {
    u8 pad0[4];
    u32 f4;
} F;

typedef struct B {
    u32 f[18];
} B;

extern void func_0200c148(B *);
extern S func_0200c878(F *);
extern BOOL func_0200c3b8(B *, S);
extern u32 func_02041c98(F *);
extern void func_0200c83c(F *);
extern s32 func_0200c56c(B *, u32, u32);
extern void func_0200c470(B *);

BOOL func_02041cb4(F *f)
{
    B b;
    S s;
    s32 n;
    s32 chunk;
    u32 p;

    func_0200c148(&b);
    s = func_0200c878(f);
    if (!func_0200c3b8(&b, s)) {
        return 0;
    }
    n = func_02041c98(f);
    func_0200c83c(f);
    p = f->f4;
    for (;;) {
        if (n > 0x800) {
            chunk = 0x800;
            n -= 0x800;
        } else {
            chunk = n;
            n = 0;
        }
        if (chunk != func_0200c56c(&b, p, chunk)) {
            func_0200c470(&b);
            return 0;
        }
        if (n > 0) {
            p += chunk;
            continue;
        }
        break;
    }
    func_0200c470(&b);
    return 1;
}
