#include "types.h"
typedef struct { u32 a, b; } P8;
extern P8 *func_02102a10(void);
extern s32 func_02102a1c(void);
extern void func_02102a2c(void);
void func_020a64fc(P8 *s)
{
    P8 *t = func_02102a10();
    s32 n = func_02102a1c();
    P8 q = *s;
    t[n] = q;
    func_02102a2c();
}
