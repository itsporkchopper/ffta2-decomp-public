#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 f80;
    u8 pad84[0x98 - 0x84];
    u32 f98_0 : 6;
    u32 f98_6 : 1;
    u32 f98_r : 25;
    u32 f9c;
    void *fa0;
} O;

extern void func_020dd2e4(void *h);
extern void *func_020dd178(u32 id, u32 *out);

s32 func_020dd648(O *o)
{
    u32 out;
    u32 id;
    void *h;

    if (o == 0) {
        return 0;
    }
    h = o->fa0;
    id = o->f80;
    if (h != 0) {
        func_020dd2e4(h);
    }
    o->fa0 = func_020dd178(id, &out);
    o->f9c = 0;
    if (o->fa0 == 0) {
        if (out != 0) {
            o->f9c = id;
            return 0;
        }
    }
    o->f98_6 = 1;
    return 1;
}
