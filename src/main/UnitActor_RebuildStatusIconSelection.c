#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u32 w[3];
    u32 f0c;
    u32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    u8 b18;
} S;
extern u32 Unit_TestFlagSafe(void *w, u32 b);
extern s32 UnitActor_GetStatusIconIndex(s32 id, void *w);
extern s32 _s32_div_f(s32 a, s32 b);
void UnitActor_RebuildStatusIconSelection(void *a, S *p, s32 flag)
{
    s32 ok;
    s32 bi;
    s32 i;
    s32 wi;
    s32 v;
    p->w[0] = 0;
    p->w[1] = 0;
    p->w[2] = 0;
    p->b14 = 0;
    ok = 1;
    i = 0;
    goto c1;
b1:
    if (Unit_TestFlagSafe(a, i) != 0) {
        wi = i >> 5;
        bi = i & 0x1f;
        if (flag != 0) {
            if (UnitActor_GetStatusIconIndex(i, a) == -1) {
                goto n1;
            }
        }
        p->w[wi] |= 1 << bi;
        p->b14 = p->b14 + 1;
        if (i == p->b15) {
            ok = 0;
        }
    }
n1:
    i++;
c1:
    if (i < 0x49) {
        goto b1;
    }
    if (p->b14 != 0 && ok != 0) {
        i = 0;
        goto c2;
b2:
        if (p->w[i >> 5] & (1 << (i & 0x1f))) {
            p->b15 = i;
            goto out;
        }
        i++;
c2:
        if (i < 0x49) {
            goto b2;
        }
    }
out:
    if (p->b14 == 0) {
        return;
    }
    v = _s32_div_f(0xb4, p->b14);
    p->b17 = v;
    if (p->b17 < 0x2d) {
        p->b17 = 0x2d;
    } else if (p->b17 > 0x5a) {
        p->b17 = 0x5a;
    }
    p->b18 = p->b17 >> 2;
}
