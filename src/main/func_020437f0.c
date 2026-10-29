#include "types.h"
typedef struct { s32 v[3]; } R;
extern const s32 data_02119b74[];
extern s32 func_02002b70(s32 x);
extern s32 func_02002b60(s32 a, s32 b);
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void func_020437f0(s32 *out, R *m) {
    volatile R *vm = (volatile R *)m;
    s32 a = vm[0].v[0];
    s32 b = vm[1].v[1];
    s32 c = vm[2].v[2];
    s32 tr;
    s32 s, inv, i, j, k, d0, d1, d2;
    tr = (s32)((u32)a + (u32)b + (u32)c);
    if (tr >= 0) {
        s = func_02002b70((s32)((u32)tr + 0x1000));
        out[3] = (s32)((((s64)s << 11) + 0x800) >> 12);
        inv = func_02002b60(0x800, s);
        d0 = (s32)((u32)m[2].v[1] - (u32)m[1].v[2]);
        out[0] = FM(d0, inv);
        d1 = (s32)((u32)m[0].v[2] - (u32)m[2].v[0]);
        out[1] = FM(d1, inv);
        d2 = (s32)((u32)m[1].v[0] - (u32)m[0].v[1]);
        out[2] = FM(d2, inv);
    } else {
        i = 0;
        if (m[1].v[1] > m[0].v[0]) i = 1;
        if (m[2].v[2] > m[i].v[i]) i = 2;
        j = data_02119b74[i];
        k = data_02119b74[j];
        s = func_02002b70((s32)((u32)m[i].v[i] - ((u32)m[j].v[j] + (u32)m[k].v[k]) + 0x1000));
        out[i] = s >> 1;
        inv = s;
        if (s != 0) inv = func_02002b60(0x800, s);
        out[j] = fxm((s32)((u32)m[i].v[j] + (u32)m[j].v[i]), inv);
        out[k] = fxm((s32)((u32)m[k].v[i] + (u32)m[i].v[k]), inv);
        out[3] = fxm((s32)((u32)m[k].v[j] - (u32)m[j].v[k]), inv);
    }
}
