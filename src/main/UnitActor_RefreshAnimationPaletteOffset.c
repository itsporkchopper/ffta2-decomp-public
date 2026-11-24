#include "types.h"

typedef struct { u8 pad[0x5b]; u8 f5b; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct { u8 pad[0x74]; N *f74; } O;

extern u32 UnitActor_UpdateAnimationPaletteOffset(O *, N *);
extern void UnitActor_BindPaletteOverrideThunk(O *);

void UnitActor_RefreshAnimationPaletteOffset(O *o)
{
    N *n = o->f74;
    u8 old;
    u32 r;
    if (n == 0) return;
    old = n->p10->f5b;
    r = UnitActor_UpdateAnimationPaletteOffset(o, n);
    if (r != old) {
        UnitActor_BindPaletteOverrideThunk(o);
    }
}
