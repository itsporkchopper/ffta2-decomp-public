#include "types.h"

extern void Efx_RequestMagicResource(u32, u32);

void Efx_RequestDelayedUnitTransitionResource(void)
{
    Efx_RequestMagicResource(0x18f, 2);
}
