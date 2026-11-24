#include "types.h"

typedef struct { u8 pad[0x5b]; u8 f5b; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct { u8 pad[0x74]; N *f74; } O;

extern u32 func_02058054(O *, N *);
extern void UnitActor_BindPaletteOverrideThunk(O *);

void func_020580dc(O *o)
{
    N *n = o->f74;
    u8 old;
    u32 r;
    if (n == 0) return;
    old = n->p10->f5b;
    r = func_02058054(o, n);
    if (r != old) {
        UnitActor_BindPaletteOverrideThunk(o);
    }
}
