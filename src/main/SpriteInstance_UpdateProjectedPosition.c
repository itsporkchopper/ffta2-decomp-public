#include "types.h"

typedef struct { s16 x, y, z; } V;
typedef struct {
    u8 p0[0x14]; V f14; V f1a; V f20; s16 f26[4]; u8 p1[0x42 - 0x2e]; u16 f42;
    u8 p2[0x4c - 0x44]; s32 (*f4c)(void *, void *); void *f50;
} L;
typedef struct {
    u8 p0[0x144]; u32 f144; u16 f148_pad; u8 p1[0x148 - 0x148]; u8 p2[0];
} A;

extern s16 data_02119aa4[];
extern s16 data_02119aa6[];
extern s16 func_0209235c(s32 a, s32 b);
extern void func_02092058(void *dst, void *src);
extern s32 func_0208fb5c(void *v);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void SpriteInstance_UpdateProjectedPosition(u8 *a, L *b)
{
    struct { s32 saved; V v4; V va; V v10; V v16; V v1c; } l;
    s32 r4 = (*(u32 *)(a + 0x144) & 0x80000) != 0;
    s32 changed = 0;

    if (b->f14.x == b->f1a.x && b->f14.z == b->f1a.z && b->f14.y == b->f1a.y
        && b->f42 == *(u16 *)(a + 0x148)) {
        goto end;
    }
    if (b->f4c != 0) {
        s32 r = b->f4c(b, b->f50);
        if (r < 0) {
            return;
        }
        if (r > 0) {
            changed = 1;
        }
    }
    l.saved = b->f20.z;
    if (r4 == 0) {
        u32 t = *(u16 *)(a + 0x148);
        if (t == 0x64 || t == 0x129) {
            l.v1c.x = b->f14.x;
            l.v1c.z = b->f14.z;
            l.v10 = b->f14;
            l.v1c.y = func_0209235c(b->f14.x, b->f14.z);
            if (((volatile V *)&l.v1c)->y > b->f14.y || *(u16 *)(a + 0x148) == 0x129) {
                if (*(u16 *)(a + 0x148) != 0x64) {
                    l.v1c.y = ((volatile V *)&l.v1c)->y - 0x10;
                }
                l.v10.y = ((volatile V *)&l.v1c)->y;
            } else {
                l.v1c.y = b->f14.y;
                l.v10.y = b->f14.y;
                if (*(u16 *)(a + 0x148) == 0x129) {
                    l.v1c.y = ((volatile V *)&l.v1c)->y - 0x10;
                }
            }
            func_02092058(&b->f20, &l.v1c);
            func_02092058(&l.v16, &l.v10);
            b->f20.z = l.v16.z + func_0208fb5c(&l.v10);
        } else {
            l.v1c.x = b->f14.x;
            l.v1c.z = b->f14.z;
            l.v1c.y = func_0209235c(b->f14.x, b->f14.z);
            if (l.v1c.y < b->f14.y) {
                l.v1c.y = b->f14.y;
            }
            func_02092058(&b->f20, &b->f14);
            func_02092058(&l.v16, &l.v1c);
            b->f20.z = l.v16.z + func_0208fb5c(&l.v1c);
        }
    } else {
        u32 i;
        l.va.x = b->f14.x + 0x20;
        l.va.z = b->f14.z + 0x20;
        l.va.y = b->f14.y;
        func_02092058(&b->f20, &b->f14);
        func_02092058(&l.v4, &l.va);
        b->f20.z = l.v4.z + func_0208fb5c(&b->f14);
        i = 0;
        goto lc;
lb:
            l.va.x = b->f14.x + data_02119aa4[i * 2];
            l.va.z = b->f14.z + data_02119aa6[i * 2];
            func_02092058(&l.v4, &l.va);
            l.v4.z = l.v4.z + func_0208fb5c(&l.va);
            b->f26[i] = l.v4.z;
            i++;
lc:
            if (i < 4) goto lb;
    }
    b->f1a.x = b->f14.x;
    b->f1a.y = b->f14.y;
    b->f1a.z = b->f14.z;
    if (changed != 0) {
        b->f20.z = l.saved;
    }
end:
    b->f42 = *(u16 *)(a + 0x148);
}
