#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct { u8 pad[0x74]; N *f74; u8 pad2[0x62]; u16 fda; } O;

extern u32 UnitActor_ArePaletteUpdatesEnabled(O *);
extern u32 UnitActor_GetDirection(O *);
extern u32 func_02058bd8(void *, O *, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(O *, u32);
extern void *UnitActor_GetUnit(O *);
extern u32 func_02065d80(void *);
extern u32 func_02065d94(void *);
extern void func_0206606c(O *, u32);
extern void func_0205eb34(O *, u32);

u32 UnitActor_LoadAnimation(void *w, O *o, u32 a, u32 b, u32 c, u32 d)
{
    u32 t, r;
    t = UnitActor_ArePaletteUpdatesEnabled(o);
    r = func_02058bd8(w, o, a, b, 0, c, UnitActor_GetDirection(o), d, t);
    if (r == 0) return r;
    UnitActor_SetPaletteUpdatesEnabled(o, t);
    if (func_02065d80(UnitActor_GetUnit(o)) == 2) {
        if (func_02065d94(UnitActor_GetUnit(o)) == 0) {
            o->f74->p10->f144 |= 0x80000;
        }
    }
    func_0206606c(o, (o->fda & 4) != 0);
    func_0205eb34(o, (o->fda & 0x10) != 0);
    return r;
}
