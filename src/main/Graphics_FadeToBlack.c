#include "types.h"

extern void func_02088020(u32 a, s32 b, s32 c, s32 d);

void Graphics_FadeToBlack(u32 a, s32 w)
{
    func_02088020(a, 0, -0x10000, w);
}
