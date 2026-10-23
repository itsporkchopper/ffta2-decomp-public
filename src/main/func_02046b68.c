#include "types.h"
extern s32 func_02011d18(s32 a);
extern s32 func_020bb9e0(s32 a, s32 b, s32 *c, s32 d);
extern s32 func_020b5424(s32 a, s32 b);
extern s32 func_020b5980(s32 a, s32 b);
extern s32 func_02062228(s32 a, s32 b);
extern s32 func_0205d368(s8 *buf, s32 t, s32 a, s32 b);
extern s32 func_02046a84(s32 a, s32 x, s32 y, s32 bx, s32 by);
extern s32 func_02046b28(s8 *a, s8 *b);
extern void func_020110d0(s8 *base, s32 n, s32 size, void *cmp, s32 z);
s32 func_02046b68(s8 *out, s32 ptr, s32 x, s32 y, u16 mode)
{
    s32 arr[3];
    s8 tmp[2];
    s8 buf[16];
    s32 n, count, flag, idx, found, r8, t, m, j, i, k;
    s8 *q;
    n = func_020bb9e0(5, 0, arr, 12);
    flag = count = 0;
    switch (mode) {
    case 5: case 6: case 7: case 8: case 9: case 10:
        if (out != 0) {
            out[0] = x;
            out[1] = y;
        }
        count++;
        flag = 1;
    case 1: case 2: case 3: case 4:
        r8 = func_020b5424(ptr, 0x45);
        for (idx = 0; idx < n; idx++) {
            t = arr[idx];
            if (func_020b5980(t, 2) != 0) continue;
            if (flag != 0) {
                if (func_02062228(ptr, t) != 0) continue;
            } else {
                if (func_02062228(ptr, t) == 0) continue;
            }
            m = func_0205d368(buf, t, func_020b5424(t, 0x2e) & 0xff, func_020b5424(t, 0x2f) & 0xff);
            found = 0;
            for (j = 0; j < m; j++) {
                q = &buf[j * 2];
                if (func_02046a84(r8, x, y, q[0], q[1]) != 0) {
                    found = 1;
                    break;
                }
            }
            if (found != 0) {
                if (out != 0) {
                    out[count * 2] = q[0];
                    out[count * 2 + 1] = q[1];
                }
                count++;
            }
        }
    }
    if (out != 0 && count != 0) {
        for (i = 0; i < count; i++) {
            out[i * 2] -= x;
            out[i * 2 + 1] -= y;
        }
        if (mode == 2) {
            for (k = 1; k < count; k++) {
                if (func_02011d18(out[0] + out[k * 2]) + func_02011d18(out[1] + out[k * 2 + 1]) == 0) {
                    k = (k == 1) ? 2 : 1;
                    q = &out[k * 2];
                    tmp[0] = q[0];
                    tmp[1] = q[1];
                    out[k * 2] = out[0];
                    q[1] = out[1];
                    out[0] = tmp[0];
                    out[1] = tmp[1];
                    break;
                }
            }
        } else {
            func_020110d0(out, count, 2, func_02046b28, 0);
        }
        for (i = 0; i < count; i++) {
            out[i * 2] += x;
            out[i * 2 + 1] += y;
        }
    }
    return count;
}
