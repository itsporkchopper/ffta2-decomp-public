#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void func_0206dcc8();
extern void func_0206dcf8();
typedef struct { u8 p[0x1a]; u8 f1a; } O;
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
void func_02094d6c(u32 a, s32 b)
{
    O *o;
    if (z6(a)) return;
    o = (O *)Unit_GetProperty(a, 1);
    if (o == 0) return;
    if (b != 0) {
        o->f1a |= 4;
        func_0206dcc8(a);
    } else {
        o->f1a &= ~4;
        func_0206dcf8(a);
    }
}
