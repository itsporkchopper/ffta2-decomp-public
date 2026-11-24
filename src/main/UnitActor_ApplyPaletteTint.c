#include "types.h"

extern void *UnitActor_GetUnit(void *o);
extern u32 func_02065ea8(void *a);
extern u32 func_02065ec4(void *a);
extern void Palette_TintByGrayLevel(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void Palette_AddTint(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void Palette_Desaturate(u32 a, u32 b, u32 c, u32 d);
extern void UnitActor_BindPaletteOverride(void *o);

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u8 pad2[0xe4 - 0xda];
    u32 e4;
    u32 e8;
    u16 ec;
} O;

void UnitActor_ApplyPaletteTint(O *o, u32 x)
{
    u32 t = (u16)((s32)o->ec >> 1);
    if (t == 0) return;
    if (func_02065ea8(UnitActor_GetUnit(o)) != 0 || func_02065ec4(UnitActor_GetUnit(o)) != 0) {
        Palette_TintByGrayLevel(o->e4, o->e8, x, 0x1f, t);
    } else if (o->d8 != 1) {
        Palette_AddTint(o->e4, o->e8, x, 0x1f, t);
    } else {
        u32 a;
        Palette_Desaturate(o->e4, o->e8, 0x1f, t);
        a = o->e4;
        Palette_AddTint(a, a, x, 0x1f, t);
    }
    UnitActor_BindPaletteOverride(o);
}
