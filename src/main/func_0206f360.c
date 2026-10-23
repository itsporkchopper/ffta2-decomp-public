#include "types.h"
extern void func_0203c9f0(void *a, void *b);
extern void func_0201f188(void *p);
typedef struct { u8 pad[0x14]; void *f14; u8 pad2[0xc]; void *f24; } O;
void func_0206f360(O *o)
{
    func_0203c9f0(o->f24, o->f14);
    func_0201f188(o->f14);
    o->f14 = 0;
}
