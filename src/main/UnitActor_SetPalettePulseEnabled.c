#include "types.h"

extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
extern void UnitActor_BindPaletteOverride(void *o);
extern void UnitActor_UpdatePaletteEffects(void *o, u32 a);

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u16 da;
    u8 pad2[0xe4 - 0xdc];
    u32 e4;
    u32 e8;
    u16 ec;
} O;

void UnitActor_SetPalettePulseEnabled(O *o, u32 x)
{
    u32 a, b;
    if (x != 0) {
        o->da |= 0x80;
        return;
    }
    o->da &= ~0x80;
    a = o->e4;
    if (a == 0 || (b = o->e8) == 0) return;
    if (o->d8 != 1) {
        MI_CpuCopy8(b, a, o->ec);
        UnitActor_BindPaletteOverride(o);
        return;
    }
    UnitActor_UpdatePaletteEffects(o, 0x1f);
}
