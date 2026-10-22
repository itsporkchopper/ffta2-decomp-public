#include "types.h"

typedef struct { s32 def; } A;

extern A *data_0211ec28[];

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

s32 func_020080e8(u32 idx, s32 v)
{
    u32 s;
    A *a;
    s32 old;

    s = func_02008b2c();
    a = data_0211ec28[idx];
    old = a->def;
    a->def = v;
    func_02008b40(s);
    return old;
}
