#include "types.h"
extern void SpriteResource_DecodeAnimationTable(void *a, void *b);
extern void Mem_Free(void *p);
typedef struct { u8 pad[0x14]; void *f14; u8 pad2[0xc]; void *f24; } O;
void func_0206f360(O *o)
{
    SpriteResource_DecodeAnimationTable(o->f24, o->f14);
    Mem_Free(o->f14);
    o->f14 = 0;
}
