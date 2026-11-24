#include "types.h"

extern u32 UnitActor_GetSourcePalette(u32 a, void *o, u32 *out);

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u8 pad2[0xe4 - 0xda];
    u32 e4;
    u8 pad3[0xec - 0xe8];
    u16 ec;
} O;

u32 UnitActor_GetPaletteData(u32 a, O *o, u32 *out)
{
    u32 t;
    if (o->d8 != 1 || (t = o->e4) == 0) {
        return UnitActor_GetSourcePalette(a, o, out);
    }
    *out = t;
    return o->ec;
}
