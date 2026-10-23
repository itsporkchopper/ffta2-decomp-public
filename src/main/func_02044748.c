#include "types.h"
typedef struct { u8 x, y; } P;
extern s32 func_02090384(void *out, s32 x, s32 y);
extern void func_02090140(u8 *w, u8 *h);
extern s32 func_020428e0(void *p, void *buf);
extern s32 func_0209235c(s16 x, s16 y);
extern s32 func_02011d18(s32 x);
extern BOOL func_02044270(void *p);
s32 func_02044748(P *out, void *handle, s32 x, s32 y, s8 dx, s8 dy, s32 range, s32 flag) {
    struct { u8 hh, ww; u8 pad[2]; u8 buf[12]; } L;
    s32 cnt, i, v, x2, y2, res, ar, ok;
    if (func_02090384(L.buf, x, y) == 0) return 0;
    func_02090140(&L.ww, &L.hh);
    v = func_020428e0(handle, L.buf);
    cnt = 0;
    i = 1;
    goto cond;
body:
    x2 = x + dx * i;
    y2 = dy * i + y;
    if (x2 < 0 || y2 < 0 || x2 >= L.ww || y2 >= L.hh) goto done;
    if (func_02090384(L.buf, (u8)x2, (u8)y2) == 0) goto next;
    if (flag != 0) {
        res = func_0209235c(x2 * 32 + 16, y2 * 32 + 16);
        ok = res <= v;
    } else {
        res = func_0209235c(x2 * 32 + 16, y2 * 32 + 16);
        ok = res >= v;
    }
    ar = func_02011d18(res);
    if (ok) {
        if (func_02011d18(ar - v) > ((range - i + 2) << 4)) goto done;
    } else {
        if (func_02011d18(v - ar) > ((range - i + 3) << 4)) goto next;
    }
    if (func_02044270(L.buf)) {
        if (out != 0) {
            out[cnt].x = x2;
            out[cnt].y = y2;
        }
        cnt++;
    }
next:
    i++;
cond:
    if (i <= range) goto body;
done:
    return cnt;
}
