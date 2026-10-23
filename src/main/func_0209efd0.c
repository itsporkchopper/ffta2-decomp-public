#include "types.h"
typedef struct { u8 p[0x18]; u16 h; } T;
extern s32 func_02094160(u32 a);
extern s32 func_020b4e18(s32 o, s32 m);
static inline BOOL z(s32 o) { return func_020b4e18(o, 6) == 0; }
s32 func_0209efd0(void *s, u8 *a) {
    T *t;
    s32 o = func_02094160(a[2]);
    if (z(o)) return 0x10;
    t = (T *)func_020b4e18(o, 1);
    if (t != 0) t->h = a[3] | (a[4] << 8);
    return 0x10;
}
