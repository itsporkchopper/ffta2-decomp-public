#include "types.h"
typedef struct { u32 pad : 9; s32 f : 1; } B;
typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; u16 h8; u16 ha; } T;
typedef struct { u8 pad[0x42]; u8 b42; } W;
extern T *func_020bcb88(void);
extern s32 func_020d0c50(s32 a);
extern B *func_020bca7c(void);
extern void func_020bcf10(void);
extern W *func_02083348(void);
extern void func_02089458(u32 a);
extern void func_0208947c(u32 a, u32 b, u32 c, u32 d);
extern void func_020894b8(s32 a);
#pragma opt_lifetimes off
s32 func_0209c930(void *self, u32 c0)
{
    T *t;
    u32 id;
    u32 c;
    u32 hi;
    u32 w;
    u32 lo;
    t = func_020bcb88();
    id = (u16)(((u8 *)c0)[2] | (((u8 *)c0)[3] << 8));
    hi = (((u8 *)c0)[5] >> 4) & 1;
    lo = ((u8 *)c0)[5] & 0xf;
    c = ((u8 *)c0)[4];
    w = func_020d0c50(0x16);
    if (func_020bca7c()->f == 0) func_020bcf10();
    if (id == 0xffff) {
        if (func_020bca7c()->f != 0) {
            id = t->ha;
            c = t->b5;
            hi = t->b4;
            lo = t->b7;
            w = t->b6;
        } else {
            id = t->h8;
            c = t->b1;
            hi = t->b0;
            lo = t->b3;
        }
        if (c == 0xff) {
            c = func_02083348()->b42;
            lo = 0;
            switch (c) {
            case 1: lo = 1; break;
            case 2: lo = 1; break;
            case 3: lo = 2; break;
            case 4: lo = 1; break;
            }
        }
    }
    func_02089458(id);
    func_0208947c(c, lo, hi, w);
    func_020894b8(1);
    return 0x1a;
}
