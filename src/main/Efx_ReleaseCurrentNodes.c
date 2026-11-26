#include "types.h"

extern void EfxNode_ReleaseAll(void);

void Efx_ReleaseCurrentNodes(void)
{
    EfxNode_ReleaseAll();
}
