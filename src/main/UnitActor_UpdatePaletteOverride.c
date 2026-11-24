#include "types.h"

typedef struct O {
    u8 pad[0xe4];
    void *fe4;
    u8 pade8[4];
    u16 fec;
} O;

extern s32 UnitActor_ArePaletteUpdatesEnabled(O *);
extern void UnitActor_BindPaletteOverride(O *);
extern void *UnitActor_GetUnit(O *);
extern void func_020d399c(void *, void *, u32);

void UnitActor_UpdatePaletteOverride(O *o)
{
    if (UnitActor_ArePaletteUpdatesEnabled(o) != 0) {
        UnitActor_BindPaletteOverride(o);
    } else {
        func_020d399c(UnitActor_GetUnit(o), o->fe4, o->fec);
    }
}
