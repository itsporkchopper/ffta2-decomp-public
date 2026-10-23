#include "types.h"
typedef struct { u8 f0; u8 f1; u8 p2[2]; u32 f4; u8 f8; u8 f9; } S;
extern s32 func_0208f200(void);
extern void func_020920c0(s16 *, s16 *, s16 *, s32, s32, s32);
extern s32 func_02090384(S *, u8, u8);
extern void func_02092154(s16 *, s16 *, s16 *, s32, s32, s32);
s16 func_0209235c(s32 a, s32 b)
{
    S s;
    s16 v10, ve, vc, va, v8;
    s32 t;
    if (func_0208f200() == 0) return 0;
    func_020920c0(&v10, 0, &ve, a, 0, b);
    if (func_02090384(&s, v10, ve) == 0) return 0;
    func_02092154(&vc, &va, &v8, v10, s.f1, ve);
    if ((s.f4 & 0x40) == 0) return va;
    switch (s.f9) {
    case 0:
        v8 = b - (s16)(v8 - 0x10);
        t = v8;
        break;
    case 3:
        vc = a - (s16)(vc - 0x10);
        t = vc;
        break;
    default:
        return va;
    }
    if (s.f8 == 1) t = t / 2;
    return va - t;
}
