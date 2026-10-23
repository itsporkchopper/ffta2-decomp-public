#include "types.h"

typedef struct { u8 pad[0x8c]; s32 f8c; } Q;
typedef struct { s32 f0; Q *f4; } G;
extern G data_02131644;
extern void func_020e54b0(s32, s32);

void func_020dafbc(s32 a)
{
    Q *q = data_02131644.f4;
    s32 v;
    if (q == 0 || (v = q->f8c) == 0) return;
    func_020e54b0(v, a == 0);
}
