#include "types.h"

extern void Efx_IsHandleSequenceActive(u32, u32);

void Efx_IsHandleSequenceTagOneActive(u32 a)
{
    Efx_IsHandleSequenceActive(a, 1);
}
