#include "types.h"

typedef struct { u8 pad[8]; u8 b8; } O;
extern s32 func_02094160(u32);
extern s32 Unit_GetProperty(O *, s32);

static inline BOOL z6(O *o) { return Unit_GetProperty(o, 6) == 0; }

void func_020976a0(u32 a)
{
    O *o;
    if (a < 0xc0) return;
    if (a > 0xd1) return;
    o = (O *)func_02094160(a);
    if (!z6(o)) {
        o->b8 = 0;
    }
}
