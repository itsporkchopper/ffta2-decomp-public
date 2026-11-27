#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
typedef struct { V4 r[4]; } M44;
extern void MTX_Identity44_(M44 *);
extern void Vec3_NormalizeWithZeroW(V4 *);
extern void Vec3_CrossProductFx32(V4 *, V4 *, V4 *);

void Mtx_BuildBasisFromZDirection(M44 *out, V4 *bp, V4 *ap)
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
    Vec3_NormalizeWithZeroW(&b);
    Vec3_CrossProductFx32(&a, &b, &c);
    if (c.x == 0 && c.y == 0 && c.z == 0) {
        m.r[0].x = 0;
        m.r[0].z = b.y;
        m.r[1].x = b.y;
        m.r[1].y = 0;
        m.r[2] = b;
        *ap = m.r[1];
    } else {
        Vec3_NormalizeWithZeroW(&c);
        Vec3_CrossProductFx32(&b, &c, &a);
        m.r[0] = c;
        t = a;
        m.r[1] = t;
        m.r[2] = b;
        *ap = t;
    }
done:
    *out = m;
}
