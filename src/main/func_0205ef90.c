#include "types.h"

typedef struct O {
    u8 pad0[0xd8];
    u16 fd8;
    u16 fda;
    u8 pad1[8];
    void *fe4;
    void *fe8;
    u16 fec;
} O;

extern void *func_0205d820(O *o);
extern s32 func_020635d0(void *a, s32 i);
extern u8 *func_020cb59c(s32 i);
extern void func_02009650();
extern void func_0205eca8(O *o);

void func_0205ef90(O *o)
{
    s32 i = 0;
    u8 *p;
    o->fda &= ~0x200;
    o->fd8 = 0;
    goto cond;
body:
    if (func_020635d0(func_0205d820(o), i) != 0) {
        p = func_020cb59c(i);
        if (p[1] != 0) {
            o->fd8 = p[1];
            goto done;
        }
    }
    i++;
cond:
    if (i < 0x49) goto body;
done:
    if (o->fe4 != 0 && o->fe8 != 0) {
        func_02009650(o->fe8, o->fe4, o->fec);
        func_0205eca8(o);
    }
}
