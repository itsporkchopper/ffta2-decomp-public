#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; u8 pad2[0x14]; s32 f2c; u8 pad3[0x20]; void *f50; } data_02130174;
extern void *data_0213050c;
extern void func_021128b4(void);
extern void func_020a1b3c(s32);
extern void *func_021143f0(s32, s32);
extern void func_02009650(void *, void *, s32);
extern void func_0208610c(void *);
#pragma opt_propagation off
void func_020abad0(void) {
    func_021128b4();
    func_020a1b3c(0);
    data_02130174.f14 = 11;
    data_02130174.f2c = 0;
    {void *q = func_021143f0(4, 0x579c); void *a = data_02130174.f50; data_0213050c = q; func_02009650(a, q, 0x579c);}
    func_0208610c(data_02130174.f50);
    data_02130174.f50 = 0;
}
