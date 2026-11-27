#include "types.h"

extern void Efx_RequestHandleRelease(void);

void Efx_RequestHandleReleaseThunk(void)
{
    Efx_RequestHandleRelease();
}
