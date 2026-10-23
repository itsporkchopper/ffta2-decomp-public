#include "types.h"
typedef struct { u8 pad[0x80]; u32 pad0 : 3; s32 f3 : 1; } O;
extern void func_020b1fdc(O *);
void *func_020f67f8(O *o)
{
    if (o == 0) return 0;
    if (!o->f3) return o;
    func_020b1fdc(o);
    return 0;
}
