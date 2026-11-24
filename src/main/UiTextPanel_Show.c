#include "types.h"
typedef struct { u8 pad0[0x7c]; u32 w7c; u8 pad[1]; u8 f81; u16 h82; u8 pad2[2]; s8 s86; } P;
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern P *func_020df128(s32, u32);
extern P *UiTextPanel_FindById(s32);
extern P *func_020df214(s32, u32);
extern void func_020dea48(P *, u32);
extern s32 func_020deaac(P *);
extern s32 func_020de914(P *, s32, u32, u32);
s32 UiTextPanel_Show(s32 a, s32 b, u32 c, u32 d)
{
    P *q;
    if (data_02131644.f14 == 0) return 0;
    if (b == -1) return 0;
    q = func_020df128(a, d);
    if (q != 0) {
        if (q->w7c == b && q->h82 == c && q->s86 == a && q->f81 == d) {
            if (func_020deaac(q) < 5) return 1;
        }
        func_020dea48(q, 1);
    }
    q = UiTextPanel_FindById(b);
    if (q != 0) func_020dea48(q, 1);
    q = func_020df214(a, c);
    if (q == 0) return 0;
    return func_020de914(q, b, d, c);
}
