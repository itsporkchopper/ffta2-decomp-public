#include "types.h"
typedef struct { u8 p[0xc]; void (*cb)(s32); } W;
extern void func_0208a55c(u32 a, u32 b, u32 c);
extern s32 func_0208a5bc(void);
void func_020cab04(W *w, u32 a)
{
    func_0208a55c(a, 0x10, 0);
    for (;;) {
        if (func_0208a5bc() != 0) return;
        w->cb(1);
    }
}
