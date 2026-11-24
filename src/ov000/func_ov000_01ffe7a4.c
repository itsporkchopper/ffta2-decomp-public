#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
typedef struct { V4 r[4]; } M44;
extern void MTX_Identity44_(M44 *);
extern void func_ov000_01ffe4d8(V4 *);
extern void func_ov000_01ffe0d8(V4 *, V4 *, V4 *);

void func_ov000_01ffe7a4(M44 *out, V4 *bp, V4 *ap)
{
    V4 t;
    M44 m;
    V4 c;
    V4 b;
    V4 a;

    a = *ap;
    b = *bp;
    MTX_Identity44_(&m);
    if (bp->x == 0 && bp->y == 0 && bp->z == 0) {
        goto done;
    }
    func_ov000_01ffe4d8(&b);
    func_ov000_01ffe0d8(&a, &b, &c);
    if (c.x == 0 && c.y == 0 && c.z == 0) {
        m.r[0] = b;
        m.r[1].y = 0;
        m.r[1].z = b.y;
        m.r[2].x = b.y;
        m.r[2].z = 0;
        *ap = m.r[2];
    } else {
        func_ov000_01ffe4d8(&c);
        func_ov000_01ffe0d8(&b, &c, &a);
        m.r[0] = b;
        m.r[1] = c;
        t = a;
        m.r[2] = t;
        *ap = t;
    }
done:
    *out = m;
}
