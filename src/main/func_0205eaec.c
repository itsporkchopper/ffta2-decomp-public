#include "types.h"

extern void *func_0205d820(void *o);
extern u32 func_02065d94(void *a);

typedef struct {
    u8 pad[0x4c];
    u32 f4c;
    u32 f50;
    u8 pad2[0xf4 - 0x54];
    u8 f4;
} O;

void func_0205eaec(O *o, u32 a, u32 b)
{
    void *t = func_0205d820(o);
    if (o->f4 & 0x10) return;
    if (func_02065d94(t) == 0) {
        o->f4c = a;
        o->f50 = b;
    }
}
