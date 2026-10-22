#include "types.h"

typedef struct {
    s32 m[12];
} M43;

extern void func_02002c00(s32 v);
extern s32 func_02002bc8(void);
extern void func_02009544(const M43 *src, M43 *dst);

s32 func_020016b8(const M43 *src, M43 *dst) {
    M43 tmp;
    M43 *p;
    s32 c0, c1, c2;
    s32 det;
    s32 inv;
    s32 k1, k2, k3, k4, k5, k6;
    s32 a0, a1, a2, a3, a4, a5, a6, a7, a8;

    if (src == dst) {
        p = &tmp;
    } else {
        p = dst;
    }
    a5 = src->m[5];
    a6 = src->m[6];
    a3 = src->m[3];
    a8 = src->m[8];
    c1 = ((s64)a3 * a8 - (s64)a5 * a6 + 0x800) >> 12;
    a4 = src->m[4];
    a7 = src->m[7];
    c0 = ((s64)a4 * a8 - (s64)a5 * a7 + 0x800) >> 12;
    c2 = ((s64)a3 * a7 - (s64)a4 * a6 + 0x800) >> 12;
    a0 = src->m[0];
    a1 = src->m[1];
    a2 = src->m[2];
    det = ((s64)a0 * c0 - (s64)a1 * c1 + (s64)a2 * c2 + 0x800) >> 12;
    if (det == 0) {
        return -1;
    }
    func_02002c00(det);
    k1 = ((s64)src->m[1] * src->m[8] - (s64)src->m[7] * src->m[2]) >> 12;
    k2 = ((s64)src->m[1] * src->m[5] - (s64)src->m[4] * src->m[2]) >> 12;
    k3 = ((s64)src->m[0] * src->m[8] - (s64)src->m[6] * src->m[2]) >> 12;
    k4 = ((s64)src->m[0] * src->m[5] - (s64)src->m[3] * src->m[2]) >> 12;
    inv = func_02002bc8();
    p->m[0] = ((s64)inv * c0) >> 12;
    k1 = ((s64)inv * k1) >> 12;
    p->m[1] = -k1;
    p->m[2] = ((s64)inv * k2) >> 12;
    k1 = ((s64)inv * c1) >> 12;
    p->m[3] = -k1;
    p->m[4] = ((s64)inv * k3) >> 12;
    k1 = ((s64)inv * k4) >> 12;
    p->m[5] = -k1;
    p->m[6] = ((s64)inv * c2) >> 12;
    k5 = ((s64)src->m[0] * src->m[7] - (s64)src->m[6] * src->m[1]) >> 12;
    k1 = ((s64)inv * k5) >> 12;
    p->m[7] = -k1;
    k6 = ((s64)src->m[0] * src->m[4] - (s64)src->m[3] * src->m[1]) >> 12;
    p->m[8] = ((s64)inv * k6) >> 12;
    k1 = ((s64)p->m[0] * src->m[9] + (s64)p->m[3] * src->m[10] + (s64)p->m[6] * src->m[11]) >> 12;
    p->m[9] = -k1;
    k1 = ((s64)p->m[1] * src->m[9] + (s64)p->m[4] * src->m[10] + (s64)p->m[7] * src->m[11]) >> 12;
    p->m[10] = -k1;
    k1 = ((s64)p->m[2] * src->m[9] + (s64)p->m[5] * src->m[10] + (s64)p->m[8] * src->m[11]) >> 12;
    p->m[11] = -k1;
    if (p == &tmp) {
        func_02009544(&tmp, dst);
    }
    return 0;
}
