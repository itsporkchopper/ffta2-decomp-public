#include "types.h"
typedef struct { u8 p[0x10]; u32 f10; u8 p2[4]; u8 b18; u8 b19; u8 b1a; u8 b1b; } T;
extern u8 *Battle_GetContext(void);
extern T *func_02082a50(u8 *g);
extern void func_02082a30(u8 *g, T *t);
s32 func_020c3940(u32 a, u8 b)
{
    T *t = func_02082a50(Battle_GetContext());
    t->b1b |= 1;
    t->b1a = b;
    func_02082a30(Battle_GetContext(), t);
    t->f10 = 0;
    return 1;
}
