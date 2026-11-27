#include "types.h"

extern s32 Unit_ResolveSelector(s32 a);
extern s32 EventPath_CopyPoints(u8 *p, s32 a, s32 b);
extern u32 Map_GetMaskedTileFlags(s32 a, s32 b);
extern void MI_CpuCopy8(void *d, void *s, u32 n);
extern void MI_CpuFill8(void *d, s32 v, u32 n);
extern void UnitActor_AnnotateMovementPathByUnit(s32 a, u8 *p);
extern void UnitActor_BeginMovementPathByUnit(s32 a, s32 b, u8 *p, s32 c);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 EventScript_QueueUnitMoveFromPath(u8 *p, s32 a1, s32 a2, s32 a3, s32 e4, s32 e5, s32 e6)
{
    u32 f;
    u8 *e;
    s32 i;
    s32 m;
    s32 n;
    s32 q;
    

    q = Unit_ResolveSelector(a1);
    if (q == 0) {
        return 0;
    }
    if (EventPath_CopyPoints(p, a2, e5) == 0) {
        return 0;
    }
    if (e6 != 0) {
        n = 0;
        i = 0;
        goto c1;
    b1:
        e = p + i * 4;
        f = Map_GetMaskedTileFlags(e[2], e[3]);
        if ((f & 2) == 0) {
            if ((f & 0x200) == 0) {
                n++;
                if (e[1] == 0xff) {
                    goto d1;
                }
            }
        }
        i++;
    c1:
        if (i < 16) goto b1;
    d1:
        m = 0;
        i = 0;
        goto c2;
    b2:
        e = p + i * 4;
        f = Map_GetMaskedTileFlags(e[2], e[3]);
        if ((f & 2) != 0) goto mv;
        if ((f & 0x200) == 0) goto inc;
    mv:
        if (e[1] == 0xff) {
            goto out;
        }
        MI_CpuCopy8(p + (i + 1) * 4, p + i * 4, (16 - (i + 1 + m)) * 4);
        m++;
        MI_CpuFill8(p + (16 - m) * 4, 0, 4);
        goto c2;
    inc:
        i++;
    c2:
        if (i < n) goto b2;
    }
out:
    UnitActor_AnnotateMovementPathByUnit(q, p);
    UnitActor_BeginMovementPathByUnit(q, a3, p, e4);
    return q;
}
