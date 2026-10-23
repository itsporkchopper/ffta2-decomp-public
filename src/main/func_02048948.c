#include "types.h"
extern u32 func_0204820c(u32 c);
extern u16 func_02048274(u32 a, u32 b, s32 t);
u16 func_02048948(u32 c, s32 t)
{
    u32 g = func_0204820c(c);
    return func_02048274(c, (u16)(g | (g << 5) | (g << 10)), t);
}
