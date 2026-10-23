#include "types.h"

typedef struct O {
    u8 pad0[0x278];
    s16 h278;
    u8 pad27a[2];
    void *p27c;
    s32 f280;
    u8 pad284[4];
    s32 f288;
    u8 pad28c[0x350 - 0x28c];
    u32 flag0 : 1;
} O;
extern void func_02050630(O *o);
extern void func_0208610c(void *p);

void func_020505e4(O *o)
{
    func_02050630(o);
    if (o->p27c != 0) {
        if (o->flag0) {
            func_0208610c(o->p27c);
        }
        o->p27c = 0;
        o->h278 = 0;
        o->f280 = 0;
    }
    o->f288 = 6;
}
