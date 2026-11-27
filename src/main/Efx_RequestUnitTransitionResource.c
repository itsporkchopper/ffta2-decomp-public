#include "types.h"

extern void Efx_RequestMagicResource(u32, u32);

void Efx_RequestUnitTransitionResource(void)
{
    Efx_RequestMagicResource(0x18f, 1);
}
