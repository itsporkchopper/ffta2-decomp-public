#include "types.h"

typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    u32 pad : 8;
    u32 b24 : 1;
    u32 b25 : 1;
    u32 pad26 : 6;
} Fl;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern u16 func_020b6f68(s32 n, void *out, void *w, Fl *f);
extern s32 func_020b7218(s32 n, void *tmp, void *out, void *w, u32 a, Fl *f);

s32 func_020b7378(s32 n, u8 *out, void *w)
{
    Fl f;
    u8 *tmp = 0;
    u32 sel;
    s32 half;
    s32 r;

    sel = (u16)Unit_GetProperty(w, 0x1f);
    MI_CpuFill8(&f, 0, 4);
    f.b24 = 1;
    f.b25 = 1;
    f.mid = 3;
    if (out != 0) {
        MI_CpuFill8(out, 0, n << 3);
        tmp = out + (n / 2) * 8;
    }
    half = n / 2;
    r = func_020b7218((s16)func_020b6f68((s16)half, tmp, w, &f), tmp, out, w, sel, &f);
    if (tmp != 0) {
        MI_CpuFill8(tmp, 0, half << 3);
    }
    return r;
}
