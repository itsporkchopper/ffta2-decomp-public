#include "types.h"

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
    s32 f14;
} Node;

typedef struct { s16 x, y, z; } V3;

extern Node *func_02022f40(u8);
extern s32 func_0208f200(void);
extern void func_02092234(s16 *, s16 *, s16 *, u32, u32);
extern void func_02091fe4(s16 *, s16 *, s16 *, s32, s32, s32);
extern s32 func_0208fb5c(V3 *);
extern double func_02017ff8(s32);
extern s32 func_02017f20(double);

s32 func_02022fac(u8 key, u32 a, u32 b, s32 c, s8 d, s8 e)
{
    Node *n;
    V3 t;
    s16 ox, oy, oz;
    s16 x, y, z;

    n = func_02022f40(key);
    if (n == 0) return 0;
    if (func_0208f200() != 0) {
        func_02092234(&x, &y, &z, a, b);
        x = x + c;
        y = y + d;
        t.x = x;
        t.y = y;
        z = z + e;
        t.z = z;
        func_02091fe4(&ox, &oy, &oz, x, y, z);
        n->fc = (ox << 12) / 100;
        n->f10 = (-oy << 12) / 100;
        oz = oz + func_0208fb5c(&t);
        n->f14 = func_02017f20(128.0 * (0.2 * func_02017ff8(oz)));
    }
    return 1;
}
