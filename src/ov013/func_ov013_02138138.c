#include "types.h"

typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; } T;

extern u8 *func_ov013_021361bc(void);
extern s32 func_ov013_02136230(s32 a, s32 b);
extern void func_ov013_02136030(s32 a, s32 b);
extern s32 func_ov013_0213614c(T *t, s32 n);

s32 func_ov013_02138138(s32 a, u16 b, u16 c, u16 d, u16 e)
{
    T t;
    s32 r;

    func_ov013_021361bc();
    r = func_ov013_02136230(1, 2);
    if (r != 0) {
        return r;
    }
    func_ov013_02136030(0x1e, a);
    t.f0 = 0x1e;
    t.f2 = b;
    t.f4 = c;
    t.f6 = d;
    t.f8 = e;
    r = func_ov013_0213614c(&t, 10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
