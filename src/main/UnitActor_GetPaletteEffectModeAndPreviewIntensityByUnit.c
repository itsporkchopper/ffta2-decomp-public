#include "types.h"
typedef struct { u8 pad : 3; u8 f : 1; } F;
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
u32 UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(u32 a, u8 *out)
{
    u8 *r;
    r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    *out = 0;
    if (r == 0) return 0;
    if (((F *)(Battle_GetContext() + 0xc465))->f) *out = 0x1f; else *out = 0;
    return *(u16 *)(r + 0xd8);
}
