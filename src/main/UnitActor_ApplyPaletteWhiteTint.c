#include "types.h"

typedef struct O {
    u8 pad[0xd8];
    u16 fd8;
    u16 fda;
    u8 padd[8];
    void *fe4;
    void *fe8;
    u16 fec;
} O;

extern void UnitActor_UpdatePaletteEffects(O *, s32);
extern void Palette_AddTint(void *, void *, s32, void *, s32);
extern void UnitActor_UpdatePaletteOverride(O *);

void UnitActor_ApplyPaletteWhiteTint(O *o, void *b)
{
    void *x = o->fe8;
    if (o->fd8 == 1) {
        o->fda &= ~0x200;
        UnitActor_UpdatePaletteEffects(o, 0x1f);
        x = o->fe4;
    }
    Palette_AddTint(o->fe4, x, 0x7fff, b, o->fec >> 1);
    UnitActor_UpdatePaletteOverride(o);
}
