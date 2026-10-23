#include "types.h"

extern void func_0203dc10(void *a);

typedef struct {
    u8 pad[0x14c];
    u32 f14c;
} R;

typedef struct {
    u8 pad[0x10];
    R *f10;
} Q;

typedef struct {
    u8 pad[0x74];
    Q *f74;
    u8 pad2[0xda - 0x78];
    u16 da;
    u8 pad3[0xe4 - 0xdc];
    u32 e4;
} O;

u32 func_0205eca8(O *o)
{
    if (o->f74 == 0) return 0;
    o->f74->f10->f14c = o->e4;
    o->da |= 0x2000;
    func_0203dc10(o->f74->f10);
    return 1;
}
