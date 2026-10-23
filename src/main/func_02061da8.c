#include "types.h"

typedef struct F {
    u8 p0[7];
    u8 b7;
} F;

extern s32 func_020b4e18(s32 a, s32 b);
extern s32 func_020635d0(s32 a, s32 b);
extern s32 func_02062f24(s32 a);
extern void func_02062f00(s32 a, s32 b, s32 c);
extern F *func_020cb59c(s32 a);
extern u8 *func_020b5424(s32 a, s32 b);
extern s32 func_020669c4(s32 a);

static inline s32 chk(s32 id)
{
    return (func_020b4e18(id, 8) & 0x20) != 0;
}

s32 func_02061da8(s32 a)
{
    s32 r;
    F *f;
    if (a == 0) return 0;
    if (chk(a)) return 0;
    r = 0;
    if (func_020635d0(a, 0x13) != 0) {
        r = func_02062f24(a);
        if (r != 0) *(u8 *)(func_020b4e18(r, 1) + 0x23) = 0;
        func_02062f00(r, 0x14, 0);
        f = func_020cb59c(0x14);
        if (f->b7 != 0xff) func_020b5424(r, 0x40)[f->b7] = 0;
        func_02062f00(a, 0x13, 0);
        f = func_020cb59c(0x13);
        if (f->b7 != 0xff) func_020b5424(a, 0x40)[f->b7] = 0;
    }
    if (func_020635d0(a, 0x14) != 0) {
        s32 t = func_020669c4(a);
        if (t != 0) func_02061da8(t);
    }
    return r;
}
