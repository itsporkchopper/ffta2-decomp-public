#include "types.h"
typedef struct { u8 p0[4]; u16 f4, f6, f8; u8 fa, fb; u32 fc0 : 1; u32 fcr : 31; u8 q[0x20]; } O;
typedef struct { u32 f0; u32 f4; } I;
extern u8 data_0211cc00[];
extern void func_02009594(void *, s32, s32);
extern void *func_020a370c(void *);
extern u16 *func_020a38e8(void *, s32);
s32 func_0208e3b8(O *o, I *in)
{
    s32 r4, r5;
    u16 *p;
    func_02009594(o, 0, 0x30);
    o->f8 = 0x7fff;
    o->fa = 0x1f;
    if (in->f4 & 0x40) {
        if (in->f4 & 0x100) {
            o->fb = 4;
            r5 = 0x17;
            r4 = 5;
        } else {
            o->fb = 3;
            r5 = 0x16;
            r4 = 4;
        }
        if (in->f4 & 0x80) o->fc0 = 1;
    } else {
        o->fb = 2;
        r5 = 0x15;
        r4 = 3;
    }
    {
        void *d = func_020a370c(data_0211cc00);
        if (d == 0) return 7;
        p = func_020a38e8(d, r5);
        if (p == 0) return 7;
        o->f4 = p ? p[0] : 0;
        o->f6 = p ? p[1] : 0;
    }
    return r4;
}
