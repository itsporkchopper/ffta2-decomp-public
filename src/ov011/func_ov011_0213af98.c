#include "types.h"

extern s32 func_ov011_0213af3c(void *, void *);
extern void func_0208a780(void *, void *, s32, s32, s32 (*)(void *, void *));

void func_ov011_0213af98(void *base, s32 n) {
    u32 stk[27];
    func_0208a780(stk, base, 0xc, n, func_ov011_0213af3c);
}
