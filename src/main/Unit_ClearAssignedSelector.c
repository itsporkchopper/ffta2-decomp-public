#include "types.h"

typedef struct { u8 pad[8]; u8 b8; } O;
extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(O *, s32);

static inline BOOL z6(O *o) { return Unit_GetProperty(o, 6) == 0; }

void Unit_ClearAssignedSelector(u32 a)
{
    O *o;
    if (a < 0xc0) return;
    if (a > 0xd1) return;
    o = (O *)Unit_ResolveSelector(a);
    if (!z6(o)) {
        o->b8 = 0;
    }
}
