#include "types.h"

typedef struct O { u8 pad[0xf7]; u8 f7; u8 f8; } O;
extern void func_02009594(void *p, u32 v, u32 n);

void func_02028638(O *o, u8 a, u8 b)
{
    func_02009594(o, 0, 0xfc);
    o->f7 = a;
    o->f8 = b;
}
