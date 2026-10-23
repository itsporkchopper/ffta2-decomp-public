#include "types.h"

extern void func_0203e398(void *p);
extern void func_0201f188(void *p);
extern void func_020a27ac(void);
extern void func_020a256c(void);

typedef struct {
    u32 fa0;
    u32 fa4;
    u32 fa8;
    u32 fac;
    u32 fb0;
} H;

#pragma opt_common_subs off
u32 func_0203db14(u8 *g)
{
    H *h = (H *)(g + 0x5000 + 0xfa0);
    u32 r = h->fa0;
    goto c;
b:
    func_0203e398(g);
c:
    if (h->fa4 != 0) goto b;
    if (((H *)(g + 0x5fa0))->fac != 0) {
        func_0201f188((void *)((H *)(g + 0x5fa0))->fac);
    }
    if (((H *)(g + 0x5fa0))->fb0 != 0) {
        func_0201f188((void *)((H *)(g + 0x5fa0))->fb0);
    }
    ((H *)(g + 0x5fa0))->fac = 0;
    ((H *)(g + 0x5fa0))->fb0 = 0;
    if ((((H *)(g + 0x5fa0))->fa8 & 4) == 0) {
        func_020a27ac();
        func_020a256c();
    }
    return r;
}
