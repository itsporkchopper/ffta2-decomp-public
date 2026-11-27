#include "types.h"

typedef struct O { u8 pad[0x10]; u32 f10, f14; u16 f18; u16 pad2; u32 f1c, f20, f24, f28, f2c; } O;
extern void Mem_FreeAny(u32 p);

void Efx_ReleaseBg3PayloadBuffers(O *o)
{
    if (o->f20 != 0) {
        Mem_FreeAny(o->f20);
        o->f20 = 0;
    }
    if (o->f24 != 0) {
        Mem_FreeAny(o->f24);
        o->f24 = 0;
    }
    if (o->f28 != 0) {
        Mem_FreeAny(o->f28);
        o->f28 = 0;
    }
    if (o->f2c != 0) {
        Mem_FreeAny(o->f2c);
        o->f2c = 0;
    }
    o->f10 = 0;
    o->f14 = 0;
    o->f18 = 0;
    o->f1c = 0;
}
