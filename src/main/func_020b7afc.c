#include "types.h"

typedef struct {
    u32 a : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 1;
    u32 e : 1;
    u32 rest : 6;
} W;

extern u32 Unit_GetProperty(s32 o, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 func_020b6b4c(s16 n, void *p, s32 o, W *w);
extern s32 func_020b7218(s16 n, void *p, void *b, s32 o, s32 d, W *w);

static inline BOOL t1(s32 o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
static inline BOOL t4(s32 o) { return (Unit_GetProperty(o, 8) & 4) != 0; }

s32 func_020b7afc(s32 n, void *buf, s32 obj)
{
    void *p = 0;
    W w;
    s32 r;
    u16 d = Unit_GetProperty(obj, 0x1f);
    s32 ok = 1;
    s32 h;

    if (!t1(obj)) {
        if (!t4(obj)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        return 0;
    }
    if (buf != 0) {
        MI_CpuFill8(buf, 0, n * 8);
        p = (u8 *)buf + (n / 2) * 8;
    }
    MI_CpuFill8(&w, 0, 4);
    w.e = 1;
    w.d = 1;
    w.b = 3;
    w.c = 1;
    w.a = 0x57;
    h = n / 2;
    r = func_020b7218(func_020b6b4c(h, p, obj, &w), p, buf, obj, d, &w);
    if (p != 0) {
        MI_CpuFill8(p, 0, h * 8);
    }
    return r;
}
