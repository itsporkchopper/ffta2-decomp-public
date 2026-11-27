#include "types.h"

typedef struct I { s16 a; s8 b; s8 c; } I;
typedef struct O { u32 f0, f4, f8; s16 fc; s8 fe; s8 ff; u8 pad[0x10]; u32 f20, f24, f28, f2c; } O;
extern void Efx_ReleaseBg3PayloadBuffers(O *o);

void Efx_InitializeBg3PayloadState(O *o, I *i)
{
    o->f0 = 0;
    o->f4 = 0;
    o->f8 = 0;
    o->fc = i->a;
    o->fe = i->b;
    o->ff = i->c;
    o->f20 = 0;
    o->f24 = 0;
    o->f28 = 0;
    o->f2c = 0;
    Efx_ReleaseBg3PayloadBuffers(o);
}
