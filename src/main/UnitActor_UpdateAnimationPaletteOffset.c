#include "types.h"

typedef struct { u8 pad[0x5b]; u8 f5b; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct { u8 pad[0xc]; u32 fc; u8 pad2[0xda - 0x10]; u16 fda; } O;

extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDataProperty(u32, u32);
extern void UnitActor_BindPaletteOverrideThunk(O *);

static inline BOOL bit(O *o) { return (Unit_GetProperty(o->fc, 8) & 1) != 0; }

u32 UnitActor_UpdateAnimationPaletteOffset(O *o, N *n)
{
    u8 v;
    if (bit(o)) {
        v = Unit_GetDataProperty(o->fc, 0x58);
        if (o->fda & 0x100) v = 1;
    } else {
        v = Unit_GetDataProperty(o->fc, 0x57);
        if (o->fda & 0x100) v = 0;
    }
    if (v != n->p10->f5b) {
        n->p10->f5b = v;
        UnitActor_BindPaletteOverrideThunk(o);
    }
    return v;
}
