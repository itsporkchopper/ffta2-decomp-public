#include "types.h"

typedef struct { s32 m[16]; } M44;
extern s16 data_02114774[];
extern void func_0200213c(M44 *, s32, s32);
extern void func_020021a8(void *, M44 *, void *);

#pragma opt_propagation off
void func_ov000_01ffd364(void *p, s32 a)
{
    M44 m;
    s32 i = ((s32)(u16)a >> 4) * 2;
    s32 cs = data_02114774[i + 1];
    s32 sn = data_02114774[i];
    func_0200213c(&m, sn, cs);
    func_020021a8(p, &m, p);
}
