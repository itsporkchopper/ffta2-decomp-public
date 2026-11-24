#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct { u8 pad[0x74]; N *f74; u8 pad2[0x60]; u16 fda; } O;

void UnitActor_ForceLayerPalettes(O *o, u32 v)
{
    if (o->f74 == 0) return;
    o->f74->p10->f144 &= ~0x10000;
    if (v == 0) return;
    o->f74->p10->f144 |= 0x10000;
}
