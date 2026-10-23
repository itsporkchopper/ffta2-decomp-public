#include "types.h"
typedef struct { u8 p[0xc]; void (*cb)(s32); } W;
extern void func_0201f4f8(u32 v);
void func_020caa5c(W *w, u32 v)
{
    func_0201f4f8((u16)v);
    for (;;) {
        w->cb(1);
    }
}
