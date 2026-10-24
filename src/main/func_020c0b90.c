#pragma opt_propagation off
#include "types.h"
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; } P;
typedef struct { u8 pad[4]; u8 f4; u8 f5; } A;
typedef struct { u8 pad[0xc0]; P *fc0; } B;
extern u32 func_0205d820(B *b);
extern u32 func_020b5424(u32 a, u32 b);
extern s32 func_020c09ac(u32 c, u32 d, u32 e, u32 f);
extern s32 func_020c09ec(B *b, u32 j, u32 i, u32 n);
s32 func_020c0b90(A *a, B *b, u32 c, u32 d)
{
    u16 n;
    u32 v = func_020b5424(func_0205d820(b), 0x34);
    u8 z;
    u8 j;
    u8 i;
    if (b->fc0 == 0) {
        return func_020c09ac(c, d, a->f4, a->f5) != 0 ? 1 : 0;
    }
    i = 0; z = i;
    goto oc;
ob:
    j = z;
    goto ic;
ib:
    n = v;
    if (func_020c09ac(c, d, j, i) == 0) {
        if (func_020c09ec(b, j, i, n) != 0) return 1;
    }
    j++;
ic:
    if (j < b->fc0->f10) goto ib;
    i++;
oc:
    if (i < b->fc0->f11) goto ob;
    return 0;
}
