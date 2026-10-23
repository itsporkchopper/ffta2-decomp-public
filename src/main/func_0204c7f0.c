#include "types.h"

typedef struct O {
    u8 pad0[8]; s16 id; u8 pad1[0xa]; u32 f14; u32 f18;
    u8 pad2[0x100]; u32 f11c; u8 pad3[0x28]; u32 f148;
} O;
typedef struct F { u32 pad : 6; u32 b6 : 1; } F;
extern O *func_0204c124(void);
extern u32 func_0204c0b0(u32 a, u32 *b, u32 c, u32 d);

s32 func_0204c7f0(O *a)
{
    O *o = func_0204c124();
    u32 r;
    if (((F *)&o->f148)->b6 == 0) {
        r = func_0204c0b0(o->f11c, &o->f14, a->f148, 1);
    } else {
        r = func_0204c0b0(o->f11c, &o->f14, a->f148, 8);
    }
    o->f18 = r;
    return o->id;
}
