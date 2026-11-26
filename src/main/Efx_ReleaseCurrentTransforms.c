#include "types.h"

extern void EfxTransform_ReleaseAll(void);

void Efx_ReleaseCurrentTransforms(void)
{
    EfxTransform_ReleaseAll();
}
