#include "types.h"
extern void func_020427d8(void);
extern void func_02042724(void);
extern u32 func_02049090(u32 a, u32 b, u32 c, void (*d)(void));
u32 func_020490e8(u32 a, u32 b, u32 c, u32 d)
{
    return func_02049090(a, b, c, d ? func_020427d8 : func_02042724);
}
