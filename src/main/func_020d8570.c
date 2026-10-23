#include "types.h"
typedef struct { u8 pad[4]; s32 f4; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
extern struct { u32 f0; u32 f4; } data_02131634;
extern void func_0201dd54(void);
extern u32 func_0201db30(s32, void *, s32, s32);
extern void func_020d7318(void);
s32 func_020d8570(S *s)
{
    if (s->f2d0->f4 != 0) {
        func_0201dd54();
        data_02131634.f4 = 0;
        data_02131634.f0 = func_0201db30(6, (void *)func_020d7318, 0, 0xa9);
    }
    return 2;
}
