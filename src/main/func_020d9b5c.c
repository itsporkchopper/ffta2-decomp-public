#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de00[];
typedef struct S { u8 pad0[0x208]; s32 f208; u8 pad1[0xc4]; u8 *f2d0; } S;
typedef struct T { u8 pad[0x114]; u16 h114; u8 pad2[0xe]; s32 *f124; } T;
#pragma opt_lifetimes off
s32 func_020d9b5c(S *s)
{
    T *t = (T *)s->f2d0;
    s32 i;
    s32 r;
    func_01ff9218(s, data_0211de00, &i);
    if (i >= t->h114) r = 0; else r = t->f124[i];
    s->f208 = r;
    return 2;
}
