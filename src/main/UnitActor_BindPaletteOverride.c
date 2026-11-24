#include "types.h"

extern void SpriteAnim_InvalidatePaletteUploads(void *a);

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

u32 UnitActor_BindPaletteOverride(O *o)
{
    if (o->f74 == 0) return 0;
    o->f74->f10->f14c = o->e4;
    o->da |= 0x2000;
    SpriteAnim_InvalidatePaletteUploads(o->f74->f10);
    return 1;
}
