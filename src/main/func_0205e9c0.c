#include "types.h"

extern void *func_0205d820(void *o);
extern u32 func_02065fb4(void *a);
extern u32 func_02065d94(void *a);

typedef struct {
    u8 pad[0x58];
    u16 f58;
} O;

void func_0205e9c0(O *o, u32 x)
{
    void *t = func_0205d820(o);
    if (func_02065fb4(t) != 0) return;
    if (func_02065d94(t) == 0) {
        o->f58 = x;
    }
}
