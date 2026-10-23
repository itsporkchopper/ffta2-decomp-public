#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern s32 func_0205d774(u32 a, u32 b);
extern u32 func_02090298(u32 a, u32 b);
extern u32 func_020b5424(u32 o, s32 k);
extern void func_020110d0(u32 *list, s32 n, s32 sz, void *cmp, s32 z);
extern s32 func_0205cc84(u32 o, s32 a, s32 b);
extern void func_02009650(void *src, void *dst, s32 n);
extern s32 func_02062fc8(u32 *a, u32 *b);
extern s32 func_02063058(u32 *a, u32 *b);
extern s32 func_02063100(u32 *a, u32 *b);
s32 func_02063204(u32 *list, s32 n, u8 *pairs, s32 cnt)
{
    u32 out[12];
    u8 *p;
    s32 i;
    s32 j;
    u32 t;
    s32 w;
    u32 f;
    if (cnt == 0) return 0;
    if (n == 0) return 0;
    w = 0;
    i = 0;
    goto cond;
body:
    p = pairs + i * 2;
    if (func_0205d774(p[0], p[1]) != 0) goto next;
    f = func_02090298(p[0], p[1]);
    if (f & 0x200) {
        j = 0;
        goto c2;
b2:
        t = list[j];
        if (t != 0) {
            if (((u8 *)func_020b5424(t, 0x45))[1] == 4) {
                out[w] = t;
                list[j] = 0;
                w++;
                goto next;
            }
        }
        j++;
c2:
        if (j < n) goto b2;
        i = i;
        goto next;
    }
    if (f & 0x10) {
        func_020110d0(list, n, 4, func_02062fc8, 0);
        t = list[0];
        if (t == 0) goto end;
        if (func_0205cc84(t, (s8)p[0], (s8)p[1]) == 0) goto next;
        out[w] = t;
        list[0] = 0;
        w++;
    } else if (f & 0x2) {
        func_020110d0(list, n, 4, func_02063058, 0);
        t = list[0];
        if (t == 0) goto end;
        if (func_0205cc84(t, (s8)p[0], (s8)p[1]) == 0) goto next;
        out[w] = t;
        list[0] = 0;
        w++;
    } else {
        func_020110d0(list, n, 4, func_02063100, 0);
        t = list[0];
        if (t == 0) goto end;
        if (func_0205cc84(t, (s8)p[0], (s8)p[1]) == 0) goto next;
        out[w] = t;
        list[0] = 0;
        w++;
    }
next:
    i++;
cond:
    if (i < cnt) goto body;
end:
    if (w != 0) func_02009650(out, list, w * 4);
    return w;
}
