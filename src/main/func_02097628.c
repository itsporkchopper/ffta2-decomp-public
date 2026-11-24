#include "types.h"

typedef struct { u8 pad[8]; u8 b8; } O;
extern s32 func_02094160(u32);
extern s32 Unit_GetProperty(O *, s32);

static inline BOOL z6(O *o) { return Unit_GetProperty(o, 6) == 0; }

void func_02097628(u32 a, u32 b)
{
    O *o;
    if (a < 0xc0) return;
    if (a > 0xd1) return;
    if (func_02094160(a) != 0) return;
    if (b >= 0xc0 && b <= 0xd1) return;
    o = (O *)func_02094160(b);
    if (Unit_GetProperty(o, 3) != 0) return;
    if (!z6(o)) {
        o->b8 = a;
    }
}
