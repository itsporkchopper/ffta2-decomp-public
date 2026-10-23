#include "types.h"
typedef struct { u8 b0; u8 p[0x12]; u8 b13; } C;
typedef struct { u8 p[9]; u8 b9; } D;
extern C *func_020cb288(u32 id);
extern void *func_020caed0(s32 n);
extern u8 *func_020bd270(void);
extern D *func_020cb2cc(u32 id);
extern s32 func_0210ac3c(void);
extern float func_020195a4(u32 v);
extern u32 func_0201951c(float v);
u32 func_020f4f40(u32 id, s32 flag)
{
    C *c;
    float f;
    u32 v;
    u32 t;
    D *d;
    s16 m;
    float x;
    c = func_020cb288(id);
    if (c == 0) return 0;
    t = c->b0;
    m = t == 4 ? 10 : 100;
    v = c->b13 * m;
    if (v > 9999) v = 9999;
    if (t == 4) return v;
    if (v == 0) return 0;
    if (flag != 0) {
        f = 1.0f;
        if (func_020caed0(12) != 0) {
            d = func_020cb2cc(func_020bd270()[0x2000 + 0x5e8]);
            if (d->b9 != 0) {
                f = (float)(100 - d->b9) / 100.0f;
            }
        }
        if (func_0210ac3c() != 0) f *= 0.5f;
        if (f != 1.0f) {
            x = func_020195a4(v);
            x *= f;
            v = func_0201951c(x);
            if (v == 0) v = 1;
        }
    }
    return v;
}
