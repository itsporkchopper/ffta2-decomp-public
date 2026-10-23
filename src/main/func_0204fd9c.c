#include "types.h"

typedef struct O {
    u8 pad0[0x278];
    s16 h278;
    u8 pad27a[2];
    void *p27c;
    s32 f280;
    u8 pad284[0x350 - 0x284];
    u32 flag0 : 1;
} O;
extern void func_0204fde0(O *o);
extern void func_0208610c(void *p);

void func_0204fd9c(O *o)
{
    func_0204fde0(o);
    if (o->p27c == 0) return;
    if (o->flag0) {
        func_0208610c(o->p27c);
    }
    o->p27c = 0;
    o->h278 = 0;
    o->f280 = 0;
}
