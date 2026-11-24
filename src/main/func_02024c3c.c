#include "types.h"

extern s32 Efx_RequestMagicResource(u32, u32);

s32 func_02024c3c(void)
{
    return Efx_RequestMagicResource(0xbb, 1);
}
